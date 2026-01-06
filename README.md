# Arduino & ESP32 ile Sürtünme Katsayısı Ölçüm Projesi 🏎️

Bu proje, Marmara Üniversitesi BÖTE bölümü Fiziksel Programlama dersi için **Berat Arda Torunler** tarafından geliştirilmiştir.

## 🎯 Projenin Amacı
Eğik düzlem (rampa) üzerindeki bir aracın farklı zeminlerdeki (Karton, Zımpara, Mikrofiber Bez) hareketini inceleyerek; **hız, ivme ve kinetik sürtünme katsayısını ($\mu_k$)** hesaplamak ve bu verileri buluta (IoT) aktarmaktır.

## 🛠️ Kullanılan Donanımlar
* **ESP32** (Wi-Fi Mikrodenetleyici)
* **2x IR Kızılötesi Sensör** (Başlangıç ve Bitiş)
* **I2C LCD Ekran** (16x2)
* **Fiziksel Rampa** (h=23cm, x=34cm)

## 💻 Kullanılan Teknolojiler
* **ThingSpeak:** Verilerin grafiksel analizi ve depolanması.
* **Blynk IoT:** Cep telefonundan anlık veri takibi.
* **C++ / Arduino IDE:** Yazılım dili.

## 📊 Nasıl Çalışır?
1.  Kullanıcı sistemden zemin tipini seçer (1, 2 veya 3).
2.  Araç rampadan serbest bırakılır.
3.  Sensörler geçiş sürelerini mikrosaniye hassasiyetinde ölçer.
4.  Fizik formülleri ($a = 2x/t^2$) ile ivme ve sürtünme hesaplanır.
5.  Sonuçlar LCD ekrana yazılır ve Wi-Fi ile telefona gönderilir.
