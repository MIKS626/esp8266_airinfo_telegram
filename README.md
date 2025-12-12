# ESP8266 AirInfo Telegram 
A compact environmental monitoring system based on **ESP8266**, **DHT11**, **SSD1306 OLED**, and **Telegram Bot API**.  
The device displays live temperature and humidity data on the OLED screen and can automatically send updates to Telegram.

---

## Features
- Real-time temperature and humidity monitoring  
- Clean system-style OLED interface  
- Telegram bot control and remote monitoring  
- Automatic alerts when values change significantly  
- Adjustable auto-message interval  
- Adjustable change-threshold for notifications  
- NTP time synchronization  
- Optimized update cycle for stability and low latency  

---

## Hardware
| Component | Description |
|----------|-------------|
| ESP8266 (Wemos D1 Mini / similar) | Main controller |
| DHT11 Sensor | Temperature & humidity |
| SSD1306 OLED 128x64 | Display |
| CYD ESP32 / ESP8266 Platform | Depending on chosen board |
| Jumper Wires | Connections |

---

## Wiring Diagram

**DHT11 → ESP8266**
| DHT11 Pin | ESP8266 Pin |
|-----------|-------------|
| VCC | 3.3V |
| DATA | D3 |
| GND | GND |

**SSD1306 OLED → ESP8266 (I2C)**
| OLED Pin | ESP8266 Pin |
|----------|-------------|
| VCC | 3.3V |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

---

## Installation

1. Install Arduino IDE  
2. Install required libraries:  
   - `ESP8266WiFi`  
   - `WiFiClientSecure`  
   - `UniversalTelegramBot`  
   - `NTPClient`  
   - `DHT sensor library`  
   - `Adafruit GFX`  
   - `Adafruit SSD1306`  
3. Select your ESP8266 board (e.g., Wemos D1 Mini)  
4. Insert your WiFi credentials and Telegram bot token in the code  
5. Upload firmware  

---

## Telegram Bot Commands

| Command | Description |
|--------|-------------|
| `/status` | Sends current temperature and humidity |
| `/setmsgtime <seconds>` | Sets auto-message interval (min 10 sec) |
| `/setmsgwchange <percent>` | Sets required % change for notifications |

Examples:
   /setmsgtime 30
   /setmsgwchange 5


---

## OLED Interface

The screen shows:
- Current time (NTP-synchronized)
- System status
- Live temperature + progress bar
- Live humidity + progress bar
- Telegram connection status

The layout uses a simple monitoring-style frame for clarity and readability.

---

## Auto-Notifications  
The device checks temperature/humidity changes every configured interval.  
A message is sent automatically when:

- Temperature changes by more than the threshold  
- Humidity changes by more than the threshold  
- Or the device is initialized (first reading)

---

## License
This project is released under the **MIT License**.

---

## Contributing
Pull requests and feature improvements are welcome.

---

## Contact
If you encounter bugs or have ideas for improvements, create an Issue in the repository.

telegram: https://t.me/mukhailosgarage
