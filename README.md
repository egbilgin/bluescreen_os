# FreeRTOS PC Scheduler Simulation (4-Level Priority Scheduler)

## 📌 Proje Tanımı
Bu proje, **FreeRTOS görev (task) zamanlayıcısının (scheduler)** çalışma prensiplerini,
PC üzerinde **POSIX (Linux / Windows / WSL)** ortamında simüle etmek amacıyla geliştirilmiştir.

Çalışma kapsamında:
- Gerçek zamanlı görevler için **FCFS (First Come First Served)**,
- Kullanıcı görevleri için **3 seviyeli geri beslemeli çoklu kuyruk (Multilevel Feedback Queue - MLFQ)**

kullanan **4 seviyeli öncelikli bir scheduler** tasarlanmış ve FreeRTOS görev mekanizması ile modellenmiştir.

---

## 🎯 Projenin Amacı
- FreeRTOS çekirdeğini ve görev zamanlama mantığını kavramak  
- Görev önceliği, zaman dilimi (tick), askıya alma ve devam ettirme kavramlarını gözlemlemek  
- Gerçek zamanlı (real-time) ve kullanıcı görevlerinin birlikte nasıl yönetildiğini göstermek  
- Çok seviyeli öncelikli bir scheduler mimarisini uygulamalı olarak incelemek  

---

## 🧠 Scheduler Mimarisi (4 Seviyeli Öncelik Yapısı)

### 1️⃣ Seviye – Gerçek Zamanlı Görevler (Öncelik 0)
- **FCFS algoritması** kullanılır
- Kesintisiz çalışır (preempt edilmez)
- Tamamlanmadan daha düşük öncelikli görevler çalışamaz

### 2️⃣–4️⃣ Seviye – Kullanıcı Görevleri (Öncelik 1–3)
- **3 seviyeli geri beslemeli scheduler**
- Zaman kuantumu: **1 saniye**
- Görev askıya alındıkça önceliği düşürülür
- En alt seviyede **Round Robin** algoritması uygulanır

📌 Daha yüksek öncelikli bir görev geldiğinde, düşük öncelikli görev askıya alınır.

---

## 🔄 Görev Yaşam Döngüsü
1. Görev, giriş dosyasından (giris.txt) sisteme alınır  
2. Varış zamanı geldiğinde **READY** durumuna geçer  
3. Önceliğine göre uygun kuyruğa yerleştirilir  
4. Çalışırken her saniye durum mesajı üretir  
5. Askıya alınırsa:
   - Önceliği düşürülür
   - Uygun kuyruğa geri eklenir  
6. Süresi dolunca veya 20 saniyeye ulaşınca sonlanır  

Her görev terminalde **kendine özgü renk** ile gösterilir.

---

## 📥 Görev Giriş Dosyası (giris.txt)
Her satır şu formatta tanımlanır:

