#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ─── SENSORS ───────────────────────────
#define DHTPIN D3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

Adafruit_SSD1306 display(128, 64, &Wire);

// ─── WiFi ──────────────────────────────
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

// ─── Telegram ──────────────────────────
const char* botToken = "YOUR_BOT_TOKEN";
String chatID = "YOUR_CHATID";

WiFiClientSecure secured_client;
UniversalTelegramBot bot(botToken, secured_client);
int lastUpdateId = 0;

// ─── NTP (Time) ─────────────────────────
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 2 * 3600, 60000);

// ─── Variables ─────────────────────────
float lastTemp = 0, lastHum = 0;
float currentTemp = 0, currentHum = 0;

unsigned long lastDHT = 0;
unsigned long lastDisplay = 0;
unsigned long lastBotCheck = 0;
unsigned long lastAutoMsg = 0;

unsigned long autoMsgInterval = 60000;    // 60 sec
float changeThreshold = 5.0;              // %

const int botCheckInterval = 2000;        // 2 sec
const int dhtInterval = 2000;             // 2 sec
const int displayInterval = 500;          // 0.5 sec

// ───────────────────────────────────────
// PROTOTYPES
void updateDisplay();
void sendStatus(String chat_id);
void handleNewMessages(int num);
void drawBar(int percent, int x, int y, int w, int h);

// ───────────────────────────────────────
// SETUP
void setup() {
  Serial.begin(115200);
  dht.begin();
  Wire.begin();

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(10, 25);
  display.println("SYSTEM BOOTING...");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  secured_client.setInsecure();
  timeClient.begin();
  timeClient.update();

  display.clearDisplay();
  display.setCursor(20, 25);
  display.println("SYSTEM ONLINE");
  display.display();
  delay(800);
}

// ───────────────────────────────────────
// LOOP
void loop() {
  timeClient.update();

  // Read DHT11
  if (millis() - lastDHT >= dhtInterval) {
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t)) currentTemp = t;
    if (!isnan(h)) currentHum = h;

    lastDHT = millis();
  }

  // Update display
  if (millis() - lastDisplay >= displayInterval) {
    updateDisplay();
    lastDisplay = millis();
  }

  // Telegram polling
  if (millis() - lastBotCheck >= botCheckInterval) {
    int newMessages = bot.getUpdates(lastUpdateId);
    if (newMessages > 0) handleNewMessages(newMessages);
    lastBotCheck = millis();
  }

  // Automatic status message
  if (millis() - lastAutoMsg >= autoMsgInterval) {
    float tempDiff = abs(currentTemp - lastTemp);
    float humDiff = abs(currentHum - lastHum);

    bool changed =
      (lastTemp == 0 && lastHum == 0) ||
      (tempDiff >= lastTemp * changeThreshold / 100.0) ||
      (humDiff >= lastHum * changeThreshold / 100.0);

    if (changed) {
      sendStatus(chatID);
      lastTemp = currentTemp;
      lastHum = currentHum;
    }

    lastAutoMsg = millis();
  }
}

// ───────────────────────────────────────
// OLED DISPLAY
void updateDisplay() {
  display.clearDisplay();

  display.drawRect(0, 0, 128, 64, WHITE);

  display.setCursor(5, 5);
  display.printf("%02d:%02d:%02d",
                 timeClient.getHours(),
                 timeClient.getMinutes(),
                 timeClient.getSeconds());

  display.setCursor(75, 5);
  display.print("SYS: OK");

  display.setCursor(5, 17);
  display.printf("TEMP: %.1f C", currentTemp);
  drawBar(map(currentTemp, 0, 40, 0, 100), 60, 25, 60, 6);

  display.setCursor(5, 37);
  display.printf("HUM : %.0f %%", currentHum);
  drawBar(map(currentHum, 0, 100, 0, 100), 60, 45, 60, 6);

  display.setCursor(5, 54);
  display.print("TELEGRAM: READY");

  display.display();
}

// ───────────────────────────────────────
// SEND STATUS MESSAGE
void sendStatus(String chat_id) {
  timeClient.update();
  String msg =
    "⏱ Time: " + String(timeClient.getHours()) + ":" +
    String(timeClient.getMinutes()) + ":" +
    String(timeClient.getSeconds()) + "\n" +
    "🌡 Temperature: " + String(currentTemp) + "°C\n" +
    "💧 Humidity: " + String(currentHum) + "%";

  bot.sendMessage(chat_id, msg, "");
}

// ───────────────────────────────────────
// TELEGRAM COMMANDS
void handleNewMessages(int num) {
  for (int i = 0; i < num; i++) {
    String text = bot.messages[i].text;
    String chat_id = bot.messages[i].chat_id;

    if (text == "/status") {
      sendStatus(chat_id);
    }
    else if (text.startsWith("/setmsgtime ")) {
      int v = text.substring(12).toInt();
      if (v >= 10) {
        autoMsgInterval = v * 1000;
        bot.sendMessage(chat_id, "✔ Interval set to: " + String(v) + " sec", "");
      } else {
        bot.sendMessage(chat_id, "Minimum is 10 sec!", "");
      }
    }
    else if (text.startsWith("/setmsgwchange ")) {
      int v = text.substring(15).toInt();
      if (v >= 1 && v <= 100) {
        changeThreshold = v;
        bot.sendMessage(chat_id, "✔ Threshold set to: " + String(v) + "%", "");
      } else {
        bot.sendMessage(chat_id, "Value must be 1-100%", "");
      }
    }
    else {
      bot.sendMessage(chat_id,
        "/status\n"
        "/setmsgtime <sec>\n"
        "/setmsgwchange <percent>", "");
    }

    lastUpdateId = bot.messages[i].update_id + 1;
  }
}

// ───────────────────────────────────────
// PROGRESS BAR
void drawBar(int percent, int x, int y, int w, int h) {
  percent = constrain(percent, 0, 100);
  int fw = map(percent, 0, 100, 0, w);
  display.drawRect(x, y, w, h, WHITE);
  display.fillRect(x + 1, y + 1, fw - 2, h - 2, WHITE);
}
