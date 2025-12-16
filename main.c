#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "../include/scheduler.h"

void vApplicationIdleHook(void) {}
void vApplicationTickHook(void) {}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Kullanim: ./freertos_sim giris.txt\n");
        return 1;
    }

    printf("--- FreeRTOS Scheduler Baslatiliyor ---\n");

    // 1. Hazırlık
    init_scheduler(argv[1]);

    // 2. MOTORU CALISTIR (Bu fonksiyon asla geri dönmez)
    vTaskStartScheduler();

    // Buraya gelirse bir hata var demektir
    printf("Hata: Scheduler baslatilamadi (Yetersiz RAM?)\n");
    return 0;
}