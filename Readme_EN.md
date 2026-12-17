# M5Stack Tab5 Smart Weather & Fuel Dashboard

A high-performance, fully localized 24/7 always-on dashboard (**Deutsch, English, Español**) for the **M5Stack Tab5** (`1280 × 720` touch display) powered by **ESP32-P4**, **ESP32-C6** (`esp_hosted` SDIO), and **LVGL 9**.

<p align="center">
  <img src="Screenshots/Mainscreen.png" alt="M5Stack Tab5 Dashboard Screenshot" width="750">
</p>

![PlatformIO](https://shields.io)
![LVGL](https://shields.io)
![Languages](https://shields.io)

## ✨ Highlights & Features

- **Real-Time Weather & Trend Analytics (Open-Meteo):** Current temperature, apparent temperature, humidity, wind speed, surface pressure with a 3h barometric trend, sunrise/sunset times, European Air Quality Index (`AQI`), and `UV Index`.
- **Interactive 5-Day Forecast & 24h Chart:** Tap any daily card to load its hourly temperature and rain probability curve (with precipitation mm fallback). A **red vertical marker line** tracks the current time on today's chart.
- **Automatic M5Stack ENV.III Support (Plug & Play):** Automatically detects an **ENV.III Sensor** (`SHT30` @ `0x44`) connected to Grove Port A and displays live **indoor temperature and humidity** directly inside the weather card.
- **DWD Severe Weather Alerts (Bright Sky):** Color-coded live alert banner with smooth circular scrolling text.
- **Local Waste Collection Calendar (`LittleFS` `.ics`):** Parses local `.ics` schedules (`Calender_YYYY.ics` with automatic year-boundary rollover and included `Sample_Calender.ics` template). Highlights standard pickups in **Light Blue** and Today/Tomorrow pickups in **Sunny Yellow**.
- **Fuel Price Monitor (Tankerkönig):** Tracks up to 2 selectable gas stations within a 10 km radius for Super E5, Super E10, or Diesel and highlights the lowest price in green.
- **Full Multi-Language Support (DE / EN / ES):** Switch dynamically between **Deutsch**, **English**, and **Español** at runtime—translating the dashboard, weather descriptions, weekdays, and the complete Setup Menu.
- **5 Color Palettes (Themes):** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost*, and *Summer Breeze* with theme-adaptive PNG weather icon recoloring.
- **Built-in Wi-Fi Scanner in Setup:** Scans nearby 2.4 GHz Wi-Fi networks directly on the touchscreen (displaying signal strength in `dBm`) and fills in the selected SSID with a single tap.
- **24/7 Operation, Night Mode & OTA:** Dynamic CPU scaling (`80 MHz` idle / `360 MHz` turbo), automatic night screen-off (`22:00 – 06:30`), 15s hardware watchdog, Wi-Fi Fast-Connect (`BSSID` cache), and wireless `ArduinoOTA` updates.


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
