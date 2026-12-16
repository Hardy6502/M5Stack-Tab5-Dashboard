# M5Stack Tab5 Smart Weather & Fuel Dashboard

A high-performance, fully localized 24/7 always-on dashboard (**Deutsch, English, Español**) for the **M5Stack Tab5** (`1280 × 720` touch display) powered by **ESP32-P4**, **ESP32-C6** (`esp_hosted` SDIO), and **LVGL 9**.

<p align="center">
  <img src="Screenshots/Mainscreen.png" alt="M5Stack Tab5 Dashboard Screenshot" width="750">
</p>

![PlatformIO](https://shields.io)
![LVGL](https://shields.io)
![Languages](https://shields.io)

## Highlights & Features

- **Current Weather & Trend Analysis (Open-Meteo):** Real-time temperature, feels-like temperature, humidity, wind speed, surface pressure with a 3-hour barometric trend, sunrise & sunset times, European Air Quality Index (`AQI`), and `UV Index`.
- **Interactive 5-Day Forecast & 24h Chart:** Tapping any of the 5 daily cards immediately loads its hourly temperature and rain probability curve (including a precipitation mm fallback) into the dual-axis chart. On today's chart, a **vertical red line** marks the exact current time.
- **DWD Severe Weather Alerts (Bright Sky):** Color-coded live alert banner with scrolling ticker text.
- **Dedicated Waste Collection Banner (LittleFS `.ics`):** Reads upcoming pickup dates directly from local yearly `.ics` files (`Abfuhrkalender-Waldsolms-YYYY.ics`) in **Light Blue** (upcoming) or **Sunny Yellow** (Today/Tomorrow).
- **Live Fuel Prices (Tankerkönig):** Monitors up to 2 selectable gas stations within a 10 km radius for E5, E10, or Diesel and automatically highlights the **lowest price in green**.
- **5 Color Palettes & 3 Languages Live-Switchable:** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost*, and *Summer Breeze*, plus **Deutsch, English, and Español** (including the entire Setup Menu) configurable directly via touchscreen.
- **24/7 Power & Protection Features:** Automatic night screen-off (brightness `0` between `22:00` and `06:30`, wake-on-touch for 30 seconds), dynamic CPU frequency scaling (`80 MHz` idle / `360 MHz` turbo), Wi-Fi Fast-Connect (`BSSID`/channel caching), hardware watchdog (`15 s`), and password-protected **OTA updates**.
- **Built-in Wi-Fi Scanner in Setup:** Scans nearby 2.4 GHz Wi-Fi networks directly on the touchscreen (displaying signal strength in `dBm`) and fills in the selected SSID with a single tap.
- **Automatic M5Stack ENV.III Support (Plug & Play):** Automatically detects an **ENV.III Sensor** (`SHT30` @ `0x44`) connected to Grove Port A and displays live **indoor temperature and humidity** directly inside the weather card.

## Project Structure

```text
├── data/                         # LittleFS assets (weather PNG icons & .ics calendars)
├── include/
│   ├── Config.h                  # Global configuration, constants & data structures
│   ├── Lang.h                    # Multi-language UI string table (DE / EN / ES)
│   └── Secrets.h                 # Credentials & API keys (excluded from Git!)
├── src/
│   ├── main.cpp                  # Setup, hardware watchdog, touch & timer loop
│   ├── Network.cpp               # Wi-Fi Fast-Connect, OTA, HTTPS APIs & ICS parser
│   └── UI.cpp                    # LVGL dashboard, charts, themes & setup menu
└── platformio.ini                # ESP32-P4 board & partition configuration
```

## Installation & Setup

1. **Create Credentials:** Create `include/Secrets.h` with `SECRET_WIFI_SSID`, `SECRET_WIFI_PASS`, `SECRET_DEFAULT_CITY`, `SECRET_DEFAULT_LAT`, `SECRET_DEFAULT_LON`, `SECRET_TANKERKOENIG_KEY`, and `SECRET_OTA_PASS`.
2. **Upload LittleFS Filesystem (once via USB):**
   ```bash
   pio run --target uploadfs
   ```
3. **Build & Flash Firmware (USB or wirelessly via OTA):**
   ```bash
   pio run --target upload
   ```
