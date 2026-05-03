Proyek iseng tapi fungsional buat mantau suhu & kelembaban ruangan. Pake **ESP32** biar bisa konek internet, **DHT11** buat baca cuaca, sama **OLED** biar keliatan keren di meja. Plus, lu bisa intip suhunya lewat **Telegram Bot** pas lagi di luar.

## 🔧 Fitur Mantap
- **Real-time Monitoring:** Suhu & lembab langsung tampil di OLED (ada logo termometernya).
- **Remote Check:** Tinggal chat bot Telegram, suhunya langsung dikirim.
- **Auto Notify:** Bot otomatis ngasih tau kalau alatnya baru 'bangun' (online).
- **Simple Setup:** Kagak ribet, tinggal colok dan flash.

## 🛠️ Bahan-Bahan (BOM)
| Komponen         | Keterangan                    |
|------------------|-------------------------------|
| **ESP32**        | Otaknya (Mikrokontroler)      |
| **Sensor DHT11** | Yang ngerasain suhu & lembab  |
| **OLED SSD1306** | Layar mini 128x64 I2C         |
| **WiFi**         | Jalur internet si ESP32       |
| **Telegram Bot** | Jembatan buat remote suhu     |

## 📦 Library (Wajib Ada Blayy)
Biar kodenya jalan, jangan lupa install library ini di Arduino IDE:
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `DHT sensor library`
- `WiFi` & `WiFiClientSecure`
- `UniversalTelegramBot`
- `ArduinoJson`

## 🔌 Wiring (Jalur Kabel)
Atur pin-nya kayak gini biar nggak konslet:
| Komponen      | ESP32 Pin  |
|---------------|------------|
| **DHT11 Data**| GPIO 5     |
| **OLED SDA**  | GPIO 21    |
| **OLED SCL**  | GPIO 22    |
| **VCC**       | 3.3V / 5V  |
| **GND**       | GND        |

> **Note:** Kalau sensor DHT11 lu nggak kebaca, coba tambahin resistor pull-up 10k di pin datanya.

## 📲 Setting Telegram Bot
1. Cari **@BotFather** di Telegram.
2. Ketik `/newbot`, ikutin stepnya sampe dapet **Bot Token**.
3. Buat tau ID Telegram lu, chat **@myidbot**.

## 📋 Command Bot
- `/start` - Sapaan awal.
- `/suhu`  - Cek suhu & kelembaban detik ini.
- `/help`  - Cara pakenya.

## 🚀 Cara Gas (Usage)
1. *Clone* atau *download* repo ini.
2. Buka di Arduino IDE.
3. Edit bagian ini pake data punya lu:

```cpp
const char* ssid = "NAMA_WIFI_LU";
const char* password = "PASSWORD_WIFI_LU";
```

#define BOT_TOKEN "TOKEN_DARI_BOTFATHER"
#define CHAT_ID "ID_TELE_LU"

4. **Flash!** Pencet tombol upload di Arduino IDE.
5. **Pantau Serial Monitor:** Set baud rate ke 115200 biar lu bisa liat si ESP32 lagi nyari WiFi apa kagak[cite: 1].
6. **Tes Bot:** Kalau udah konek, coba chat `/suhu` ke bot lu. Kalau dibales, berarti lu fix jago[cite: 1].

## 🖼️ Tampilan di Layar OLED

Layar OLED 0.96 inch lu bakal nampilin data yang *clean*:
- Suhu dalam derajat Celcius (°C)[cite: 1].
- Kelembaban dalam persen (%)[cite: 1].
- Ada logo termometer kecil biar tampilannya nggak polosan banget[cite: 1].

## 🔐 Keamanan (Penting!)

Bot ini pake `WiFiClientSecure` dengan mode `setInsecure()`[cite: 1]. Singkatnya, ini biar simpel karena nggak perlu ribet urusan sertifikat SSL[cite: 1]. 
- **Aman buat:** Penggunaan pribadi atau di rumah sendiri[cite: 1].
- **Kurang aman buat:** Kalau lu mau sebarin massal atau buat proyek kantor yang rawan di-hack. Kalau buat itu, mending pelajarin SSL yang beneran[cite: 1].

## 📄 Lisensi

Proyek ini pake lisensi **MIT**[cite: 1]. Artinya, lu bebas mau modif, mau sebarin, atau mau dipake buat belajar bareng temen-temen lu[cite: 1].

---

💡 **Oprekan by:** [@hndrapratamaa](https://github.com/hndrapratamaa) — *Bikin rumah makin pinter lewat sentuhan IoT!*
