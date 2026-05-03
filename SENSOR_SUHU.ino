#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

const unsigned char termometer_logo [] PROGMEM = {
    0x0E, 0x00, // ##.
    0x11, 0x00, // #..#
    0x11, 0x00, // #..#
    0x11, 0x00, // #..#
    0x11, 0x00, // #..#
    0x11, 0x00, // #..#
    0x11, 0x00, // #..#
    0x1F, 0x80, // #####.
    0x1F, 0x80, // #####.
    0x1F, 0x80, // #####.
    0x1F, 0x80, // #####.
    0x1F, 0x80, // #####.
    0x0E, 0x00, // ##.
    0x04, 0x00, // ..#.
};

const char* ssid = "WIFI_NAME";
const char* password = "WIFI_PASS";

#define BOT_TOKEN "BOT_TOKEN"
#define CHAT_ID "CHAT_ID"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 5    
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;
const long interval = 5000; 
int reconnectCount = 0;
const int MAX_RECONNECT = 10;

void setupWiFi() {
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        reconnectCount++;
        
        if (reconnectCount >= MAX_RECONNECT) {
            Serial.println("\nFailed to connect. Restarting...");
            ESP.restart();
        }
    }
    
    Serial.println("\nConnected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

void setupDisplay() {
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;);
    }
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0,0);
    display.println("System Ready");
    display.display();
    delay(1000);
}

void setup() {
    Serial.begin(115200);
    
    dht.begin();
    setupDisplay();
    
    setupWiFi();
    
    client.setInsecure();

    sendTelegramNotification("System Online", "Perangkat telah aktif!");
}

void displaySensorData(float temperature, float humidity) {
    display.clearDisplay();
    
    display.setTextSize(1);
    display.setCursor(0,0);
    display.print("Temperature:");
    display.setTextSize(2);
    display.setCursor(0,10);
    display.print(temperature, 1);
    display.print(" C");
    
    display.setTextSize(1);
    display.setCursor(0, 35);
    display.print("Humidity:");
    display.setTextSize(2);
    display.setCursor(0, 45);
    display.print(humidity, 1);
    display.print(" %");
    
    display.drawBitmap(
        100,
        10,
        termometer_logo, 
        16,
        14,
        WHITE
    );
    
    display.display(); 
}

void sendTelegramNotification(String title, String message) {
    if (WiFi.status() != WL_CONNECTED) {
        setupWiFi();
    }
    
    String fullMessage = title + "\n" + message;
    
    bool sent = bot.sendMessage(CHAT_ID, fullMessage, "");
    
    if (sent) {
        Serial.println("Telegram notification sent successfully");
    } else {
        Serial.println("Failed to send Telegram notification");
    }
}

void handleTelegramMessages() {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    
    while (numNewMessages) {
        for (int i = 0; i < numNewMessages; i++) {
            String chat_id = String(bot.messages[i].chat_id);
            String text = bot.messages[i].text;
            
            if (text == "/start") {
                String welcome = "Selamat datang! Berikut adalah informasi sensor:\n\n";
                welcome += "🤖 Bot Monitoring Suhu dan Kelembaban\n";
                welcome += "Gunakan perintah /suhu untuk mendapatkan data terkini\n";
                welcome += "Gunakan perintah /help untuk bantuan";
                
                bot.sendMessage(chat_id, welcome, "");
            }
            else if (text == "/suhu") {
                float temperature = dht.readTemperature();
                float humidity = dht.readHumidity();
                
                if (!isnan(temperature) && !isnan(humidity)) {
                    String message = "🌡️ Data Sensor Terkini:\n";
                    message += "Suhu: " + String(temperature, 1) + " °C\n";
                    message += "Kelembaban: " + String(humidity, 1) + " %";
                    
                    bot.sendMessage(chat_id, message, "");
                } else {
                    bot.sendMessage(chat_id, "Gagal membaca data sensor.", "");
                }
            }
            else if (text == "/help") {
                String help = "Daftar Perintah:\n";
                help += "/start - Memulai bot\n";
                help += "/suhu - Dapatkan data suhu terkini\n";
                help += "/help - Tampilkan bantuan";
                
                bot.sendMessage(chat_id, help, "");
            }
        }
        
        numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
}

void loop() { unsigned long currentMillis = millis();
    
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;

        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();
        
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Gagal membaca sensor DHT!");
            return;
        }
        
        Serial.printf("Suhu: %.1f°C, Kelembaban: %.1f%%\n", temperature, humidity);
        
        displaySensorData(temperature, humidity);
    }
    
    handleTelegramMessages();
}
