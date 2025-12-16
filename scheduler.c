#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "../include/scheduler.h"

// RENK KODLARI (Terminalde renkli çıktı için)
#define ANSI_RESET   "\x1b[0m"
#define ANSI_RED     "\x1b[31m"
#define ANSI_GREEN   "\x1b[32m"
#define ANSI_YELLOW  "\x1b[33m"
#define ANSI_BLUE    "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CYAN    "\x1b[36m"

// Global Değişkenler
Task job_list[MAX_TASKS];
int total_tasks = 0;
int current_time = 0;

// Mevcut çalışan görev
Task* current_task = NULL;

// Kuyruklar
QueueHandle_t xQueueRT;
QueueHandle_t xQueue1;
QueueHandle_t xQueue2;
QueueHandle_t xQueue3;

// Görev rengini ID'ye göre seçelim
const char* get_color(int id) {
    int c = id % 6;
    switch(c) {
        case 0: return ANSI_RED;
        case 1: return ANSI_GREEN;
        case 2: return ANSI_YELLOW;
        case 3: return ANSI_BLUE;
        case 4: return ANSI_MAGENTA;
        case 5: return ANSI_CYAN;
        default: return ANSI_RESET;
    }
}

// Dosya okuma (Değişmedi)
void load_tasks(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) { perror("Dosya acilamadi"); exit(1); }
    char line[100];
    int id_counter = 0;
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) < 3) continue;
        int arrival, priority, burst;
        if (sscanf(line, "%d, %d, %d", &arrival, &priority, &burst) == 3) {
            job_list[total_tasks].id = id_counter++;
            job_list[total_tasks].arrival_time = arrival;
            job_list[total_tasks].priority = priority;
            job_list[total_tasks].burst_time = burst;
            job_list[total_tasks].remaining_time = burst;
            job_list[total_tasks].state = TASK_READY;
            job_list[total_tasks].start_time = -1;
            total_tasks++;
        }
    }
    fclose(file);
}

// --- ASIL MANTIK BURADA ---
void simulation_task(void *pvParameters) {
    printf("Simulasyon Basladi (Zaman: 0 sn)\n");

    while (1) {
        // 1. ZAMANAŞIMI KONTROLÜ (20 sn kuralı)
        for (int i = 0; i < total_tasks; i++) {
            if (job_list[i].state != TASK_COMPLETED && job_list[i].state != TASK_TERMINATED) {
                if ((current_time - job_list[i].arrival_time) >= 20) {
                    job_list[i].state = TASK_TERMINATED;
                    printf("%s%d.0000 sn\tproses zamanasimi\t(id:%04d oncelik:%d kalan sure:%d sn)%s\n", 
                        get_color(job_list[i].id), current_time, job_list[i].id, 
                        job_list[i].priority, job_list[i].remaining_time, ANSI_RESET);
                }
            }
        }

        // 2. YENİ GELEN GÖREVLERİ KUYRUĞA EKLE
        for (int i = 0; i < total_tasks; i++) {
            if (job_list[i].arrival_time == current_time) {
                Task* t = &job_list[i];
                printf("%s%d.0000 sn\tproses basladi\t\t(id:%04d oncelik:%d kalan sure:%d sn)%s\n", 
                    get_color(t->id), current_time, t->id, t->priority, t->burst_time, ANSI_RESET);
                
                // Uygun kuyruğa at
                if (t->priority == 0) xQueueSend(xQueueRT, &t, 0);
                else xQueueSend(xQueue1, &t, 0); // Kullanıcı görevleri hep Q1'den başlar (Varsayım)
            }
        }

        // 3. ÇALIŞACAK GÖREVİ SEÇ (Priority Scheduling)
        Task* next_task = NULL;
        
        // Önce RT Kuyruğuna bak
        if (uxQueueMessagesWaiting(xQueueRT) > 0) {
            xQueueReceive(xQueueRT, &next_task, 0); // Kuyruktan al
        } 
        // Yoksa Q1
        else if (uxQueueMessagesWaiting(xQueue1) > 0) {
            xQueueReceive(xQueue1, &next_task, 0);
        }
        // Yoksa Q2
        else if (uxQueueMessagesWaiting(xQueue2) > 0) {
            xQueueReceive(xQueue2, &next_task, 0);
        }
        // Yoksa Q3
        else if (uxQueueMessagesWaiting(xQueue3) > 0) {
            xQueueReceive(xQueue3, &next_task, 0);
        }

        // 4. GÖREVİ YÜRÜTME MANTIĞI
        if (next_task != NULL) {
            // Eğer task ölmüşse (timeout) boşver, yenisine bak
            if (next_task->state == TASK_TERMINATED) {
                // Hiçbir şey yapma, döngü başa dönsün
            } 
            else {
                // Yürütülüyor mesajı
                printf("%s%d.0000 sn\tproses yurutuluyor\t(id:%04d oncelik:%d kalan sure:%d sn)%s\n", 
                     get_color(next_task->id), current_time + 1, next_task->id, 
                     next_task->priority, next_task->remaining_time, ANSI_RESET);
                
                next_task->remaining_time--; // Süreyi azalt
                
                // Görev Bitti mi?
                if (next_task->remaining_time <= 0) {
                    next_task->state = TASK_COMPLETED;
                    printf("%s%d.0000 sn\tproses sonlandi\t\t(id:%04d oncelik:%d kalan sure:0 sn)%s\n", 
                         get_color(next_task->id), current_time + 1, next_task->id, 
                         next_task->priority, ANSI_RESET);
                } 
                else {
                    // Bitmedi, ne yapacağız?
                    if (next_task->priority == 0) {
                        // RT görevi: Kesilmez, tekrar RT kuyruğunun BAŞINA koy (FCFS mantığı bozulmasın diye aslında devam etmeli ama simülasyon adımlı)
                        // Basitlik için RT kuyruğunun en önüne geri atıyoruz (Front)
                        xQueueSendToFront(xQueueRT, &next_task, 0);
                    } 
                    else {
                        // Kullanıcı görevi: Cezalandır ve düşür
                        int old_q = next_task->priority;
                        
                        // Öncelik düşürme mantığı (1 -> 2, 2 -> 3, 3 -> 3)
                        if (next_task->priority == 1) next_task->priority = 2;
                        else if (next_task->priority == 2) next_task->priority = 3;
                        
                        printf("%s%d.0000 sn\tproses askida\t\t(id:%04d oncelik:%d kalan sure:%d sn)%s\n", 
                            get_color(next_task->id), current_time + 1, next_task->id, 
                            old_q, next_task->remaining_time, ANSI_RESET);

                        // Yeni kuyruğa at
                        if (next_task->priority == 2) xQueueSend(xQueue2, &next_task, 0);
                        else xQueueSend(xQueue3, &next_task, 0); // Q3 ise hep Q3 (Round Robin)
                    }
                }
            }
        }

        // 5. ZAMANI İLERLET
        vTaskDelay(pdMS_TO_TICKS(1000)); // 1 saniye bekle
        current_time++;

        // Çıkış koşulu (Bütün işler bitti mi?)
        // Şimdilik 50 saniye sınır koyalım sonsuz dönmesin
        if (current_time > 50) {
            printf("Simulasyon Zamani Doldu.\n");
            vTaskEndScheduler();
        }
    }
}

void init_scheduler(const char* filename) {
    load_tasks(filename);

    // Kuyrukları Oluştur
    xQueueRT = xQueueCreate(20, sizeof(Task*)); // Pointer taşıyoruz
    xQueue1  = xQueueCreate(20, sizeof(Task*));
    xQueue2  = xQueueCreate(20, sizeof(Task*));
    xQueue3  = xQueueCreate(20, sizeof(Task*));

    if (!xQueueRT || !xQueue1 || !xQueue2 || !xQueue3) {
        printf("Kuyruk hatasi!\n"); exit(1);
    }

    // Simulasyon taskını başlat
    xTaskCreate(simulation_task, "SimTask", configMINIMAL_STACK_SIZE * 4, NULL, tskIDLE_PRIORITY + 2, NULL);
}