# 📋 DOKUMENTASI JALUR KABEL SENSOR SUHU & OLED (VERSI FINAL JOSS)

Yo blay! Ini dokumentasi resmi racikan kabel projek IoT lu yang udah fiks jalan. Kagak pake bahasa baku yang bikin puyeng, langsung to the point pake bahasa tongkrongan biar lu gampang bongkar pasangnya lagi nanti.

---

## 🛠️ Bahan-Bahan Alur Listrik (Pinout Kunci)
Di NodeMCU V3 lu (posisi gantung sebelah kanan), pin yang kita paksa kerja cuma ada di bagian atas baris kanan. Inget kuncinya blay: **Satu baris horizontal di breadboard itu satu aliran, jangan dicampur jantan ama betina biar kagak meledak!**

---

## 🔌 1. Jalur Gardu Listrik Utama (Power Rails)
Biar OLED ama sensor DHT22 putih lu dapet bensin (setrum), kita bikin jembatan dari NodeMCU ke tiang vertikal sebelah kanan breadboard (yang ada garis merah [+] ama biru [-]):

* 🔴 **Setrum Utama (3V3):** Dari lubang baris pin **3V** NodeMCU (Baris nomor 6), ditarik pake kabel jembatan joss langsung nancep ke tiang vertikal panjang tanda **PLUS (+)** warna merah.
* 🔵 **Ground Utama (GND):** Dari lubang baris pin **G** NodeMCU (Baris nomor 7), ditarik pake kabel dicolok langsung ke tiang vertikal panjang tanda **MINUS (-)** warna biru.

*Sekarang tiang merah udah resmi mengandung setrum 3.3 Volt, dan tiang biru udah megang Ground.*

---

## 🖥️ 2. Jalur Layar OLED Memanjang (Lapak Atas: Baris 1-4)
Layar OLED lu ditancep rapi di kolom paling kanan (`j`) baris 1 sampai 4. Urutan kabel datanya ditarik langsung ke otak NodeMCU:

1. **Pin SDA OLED (Baris 1):** Hubungin dari baris 1 lurus horizontal, colok ke baris pin **D2 NodeMCU** (Baris nomor 3).
2. **Pin SCK OLED (Baris 2):** Hubungin dari baris 2 lurus horizontal, colok ke baris pin **D1 NodeMCU** (Baris nomor 2).
3. **Pin VCC OLED (Baris 3):** Hubungin dari baris 3 lurus horizontal, colok langsung ke tiang vertikal **PLUS (+)** merah.
4. **Pin GND OLED (Baris 4):** Hubungin dari baris 4 lurus horizontal, colok langsung ke tiang vertikal **MINUS (-)** biru.

---

## 🌡️ 3. Jalur Sensor DHT22 Putih (Lapak Tengah)
Sensor suhu lu dipasang pake kabel Female-to-Male melayang, ujung jarumnya (Male) dikunci di baris sisa yang kosong biar mandiri:

1. **Kabel Cokelat (Data OUT):** Colokin ujung jarumnya ke baris pin **D4 NodeMCU** (Baris nomor 5). *Ini otaknya biar suhu kebaca di komputer.*
2. **Kabel Merah (Power +):** Colokin langsung nyari temen di tiang vertikal **PLUS (+)** merah.
3. **Kabel Hitam (Ground -):** Colokin langsung nyari temen di tiang vertikal **MINUS (-)** biru.

---

## 🔍 Kamus Istilah Layar (Biar Kagak Nanya Lagi)
Pas layarnya nyala, kan muncul dua data tuh blay:
* **Temp (`33.6 C`):** Kependekan dari *Temperature*, alias suhu ruangan kamar lu. Makin gede angkanya, makin gerah.
* **Hum (`65.1 %`):** Kependekan dari *Humidity*, alias kelembapan udara. Angka segini mah udah adem bener cocok buat rebahan.

---

## 🚀 Cara Pancing ke Bot Telegram
Hardware lu udah fiks 100% kelar. Kalo lu mau chat-an ama bot Telegram-nya, tinggal lakuin ini blay:
1. Nyalain **Hotspot HP** lu.
2. Ganti nama Hotspotnya (SSID) jadi: `SENSOR_SUHU` (pastiin huruf gede semua, jangan typo).
3. Ganti password Hotspotnya jadi: `12345678`
4. Di kodingan, jangan lupa ganti `#define CHAT_ID` pake **angka ID unik** lu (bukan username bot). Tanya ke `@userinfobot` di Telegram buat tau angka ID lu.

Dah blay, simpen dokumentasi ini baik-baik. Kalo kabelnya kepentil atau lepas, lu tinggal liat contekan baris angka di atas! JOSS! 🔥
