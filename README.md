# FreeRTOS PC Scheduler Simulation (4-Level Priority Scheduler)

## Proje Tanımı
Bu proje, FreeRTOS işletim sisteminin görev (task) zamanlayıcısının (scheduler) çalışma prensiplerini,
PC üzerinde POSIX (Linux / Windows / WSL) ortamında simüle etmek amacıyla geliştirilmiştir.

Projede, gerçek zamanlı görevler ve kullanıcı görevleri birlikte ele alınarak,
öncelik tabanlı çok seviyeli bir görev sıralayıcı tasarlanmış ve FreeRTOS görev yapısı kullanılarak modellenmiştir.

---

## Projenin Amacı
- FreeRTOS çekirdeğinin ve görev zamanlama mantığının öğrenilmesi
- Görev öncelikleri, zaman dilimleri (tick) ve bağlam değişimlerinin gözlemlenmesi
- Gerçek zamanlı ve kullanıcı görevlerinin birlikte yönetilmesinin simülasyonu
- Çok seviyeli öncelikli bir scheduler mimarisinin uygulanması

---

## Scheduler Mimarisi (4 Seviyeli Öncelik Yapısı)

### Seviye 1 – Gerçek Zamanlı Görevler (Öncelik 0)
- First Come First Served (FCFS) algoritması kullanılır
- Kesintisiz çalışır (preempt edilmez)
- Tamamlanmadan daha düşük öncelikli görevler çalışamaz

### Seviye 2–4 – Kullanıcı Görevleri (Öncelik 1–3)
- 3 seviyeli geri beslemeli görev sıralayıcı (Multilevel Feedback Queue)
- Zaman kuantumu 1 saniyedir
- Görev askıya alındıkça önceliği düşürülür
- En alt seviyede Round Robin algoritması uygulanır

Daha yüksek öncelikli bir görev sisteme geldiğinde,
çalışmakta olan düşük öncelikli görev askıya alınır.

---

## Görev Yaşam Döngüsü
1. Görevler giriş dosyasından sisteme alınır
2. Varış zamanı geldiğinde READY durumuna geçer
3. Önceliğine göre uygun kuyruğa yerleştirilir
4. Çalıştığı her saniye terminale bilgi mesajı yazdırır
5. Askıya alındığında:
   - Önceliği düşürülür
   - Uygun kuyruğa tekrar eklenir
6. Görev süresi dolduğunda veya 20 saniyeye ulaştığında sonlandırılır

Her görev terminal çıktısında kendine özgü bir renk ile gösterilir.

---

## Görev Giriş Dosyası (giris.txt)
Her satır aşağıdaki formatta tanımlanır:

<varış_zamanı>, <öncelik>, <çalışma_süresi>

Örnek:
12, 0, 1
12, 1, 2
13, 3, 6

Açıklamalar:
- Varış zamanı: Görevin sisteme giriş zamanı
- Öncelik: 0 = Gerçek zamanlı, 1–3 = Kullanıcı görevi
- Çalışma süresi: Görevin toplam çalışma süresi (saniye)

---

## Proje Dosya Yapısı
FreeRTOS_PC_Scheduler/
├── FreeRTOS/
│   ├── include/
│   ├── portable/ThirdParty/GCC/Posix/
│   └── source/
├── src/
│   ├── main.c
│   ├── scheduler.c
│   ├── scheduler.h
│   └── tasks.c
├── Makefile
├── giris.txt
└── README.md

---

## Gereksinimler
- İşletim Sistemi: Linux, macOS veya Windows (WSL / MinGW)
- Derleyici: gcc
- FreeRTOS Kernel
- FreeRTOS POSIX Portu

---

## Derleme ve Çalıştırma

1. Proje klasörüne girin:
   cd FreeRTOS_PC_Scheduler

2. Derleme:
   make

3. Çalıştırma:
   ./freertos_sim giris.txt

---

## Beklenen Çıktı
- Görevlerin başlama, çalıştırılma, askıya alınma ve sonlandırılma bilgileri
- Her saniye çalışan görevlerin terminale yazdırılması
- Renkli çıktı sayesinde görev zaman dilimlerinin net şekilde ayırt edilmesi

---

## Değerlendirme Kriterleri
- Projenin derlenebilir ve çalışır olması (%40)
- FreeRTOS görev yapısının doğru kullanımı (%30)
- Teknik rapor içeriği (%20)
- Kod düzeni, yorumlar ve dokümantasyon (%10)

---

## Grup Çalışması
- Proje GitHub üzerinden grup temsilcisi tarafından yüklenmiştir
- Tüm grup üyeleri en az bir commit gerçekleştirmiştir
- Commit yapmayan üyeler değerlendirmeye alınmaz

---

## Kaynaklar
- FreeRTOS Resmi Dokümantasyonu
- FreeRTOS POSIX Port Kaynak Kodları
- İşletim Sistemleri Ders Notları

---

## Lisans
Bu proje eğitim amaçlı hazırlanmıştır.
