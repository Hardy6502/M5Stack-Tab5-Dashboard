# Technical Program Description – M5Stack Tab5 Smart Dashboard

This document describes the software architecture, data flow, reliability mechanisms, and user interface of the 24/7 weather, waste collection calendar, and fuel price dashboard for the **M5Stack Tab5**.

---

## 1. Hardware & System Architecture

The M5Stack Tab5 utilizes a dual-chip architecture:
- **Main Processor (`ESP32-P4`):** Drives the capacitive `1280 × 720` MIPI-DSI display, the LVGL 9 graphics stack, touch input, audio feedback, and the **LittleFS** flash filesystem.
- **Wireless Coprocessor (`ESP32-C6`):** Handles Wi-Fi (`2.4 GHz`) and TLS networking via an SDIO interface (`esp_hosted`).

### Dynamic Power Management
- **CPU Frequency Scaling (`BusyGuard`):** Runs at **`80 MHz`** during idle operation to minimize power draw and heat, automatically boosting to **`360 MHz`** during HTTPS/TLS transfers, touch interactions, and OTA updates.
- **3-Stage Display Brightness:**
  - *Active (Daytime, `06:30–22:00`):* Brightness **`145`**.
  - *Idle Dim (Daytime after 2 minutes without touch):* Brightness **`85`**.
  - *Night Mode (`22:00–06:30` or manual "Night" button):* Brightness **`0`** (backlight completely off). Touching the screen wakes the display for **30 seconds** (`BRIGHTNESS_IDLE`).

---

## 2. Software Modules & Data Sources

### `include/Lang.h` – Full Localization (DE / EN / ES)
A centralized flash-resident lookup table (`LANG_STRINGS[3][STR_COUNT]`) dynamically translates all dashboard labels, weather descriptions, weekday names, status messages, and the entire 3-tab Setup Menu (including tab headers and the System tab) at runtime without requiring a reboot in **Deutsch**, **English**, and **Español**.

### `src/Network.cpp` – Networking, APIs & LittleFS Calendar
All HTTPS requests execute via `performHttpsGet()` with strict payload size limits (`<= 32 KB`), timeouts (`8 seconds`), and hardware watchdog resets (`esp_task_wdt_reset()`):
1. **Open-Meteo Weather & Geocoding API:**
   - Fetches current conditions (temperature, apparent temperature, humidity, wind speed, surface pressure), 5-day daily summaries, and 120 hours of hourly forecast data.
   - **Rain Probability Fallback:** If the regional DWD model (ICON-D2) returns `0%` for `precipitation_probability` while forecasting measurable precipitation (`precipitation > 0.0 mm`), the parser derives a realistic probability (`35%` / `60%` / `85%`).
2. **Open-Meteo Air Quality API:** Retrieves the European Air Quality Index (`european_aqi`) and current `UV Index`.
3. **Bright Sky API (DWD):** Queries official German Weather Service alerts and color-codes the alert banner green, yellow, orange, or red by severity.
4. **Tankerkönig API:**
   - Radius search (`10 km`) in the Setup Menu to select up to **2 favorite gas stations** (with automatic FIFO replacement).
   - Fetches live prices for E5, E10, or Diesel and highlights the cheapest open station with `* ` and green text.
5. **Local ICS Waste Collection Calendar (`fetchTrashCalendar()`):**
   - Parses `/Calender_YYYY.ics` (automatically scanning `curYear` and `curYear + 1` across year boundaries, e.g. `Calender_2026.ics` and `Calender_2027.ics`; sample template provided at `data/Sample_Calender.ics`) directly from LittleFS flash—working reliably even offline.
   - Colors the dedicated waste banner **Light Blue (`#7DD3FC`)** for upcoming dates and **Sunny Yellow (`#FACC15`)** with dark text when pickup is **Today** or **Tomorrow**.
6. **Automatic ENV.III Sensor Detection (`updateEnv3Sensor()`):**
   - Pings I²C address `0x44` (`M5.Ex_I2C.scanID(0x44)`) to automatically detect an **M5Stack ENV.III Unit** (SHT30) connected to Grove Port A.
   - When present, reads indoor temperature and relative humidity every 15 seconds with CRC-8 verification and displays them in the same font size (`lv_font_montserrat_20`) right below the current weather description.


### `src/UI.cpp` – User Interface & Themes
- **5 Color Palettes:** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost*, and *Summer Breeze* dynamically update backgrounds, card borders, accent colors, and PNG icon recoloring (`lv_obj_set_style_image_recolor`).
- **Interactive 24h Dual-Axis Chart:** Displays temperature (left Y-axis) and rain probability percentage (right Y-axis) for the selected day. When viewing "Today", a **vertical red marker line (`line_now`)** tracks the current time to the minute.
- **Setup Menu (`scr_setup`):** Features three fully localized tabs (*Wi-Fi & Location*, *Gas Stations*, *System*) with an on-screen keyboard and live hardware diagnostics (CPU clock, SRAM, PSRAM, Wi-Fi RSSI, and ESP32-C6 firmware version).


---

## 3. Reliability & Security (24/7 Operation)

- **Wi-Fi Fast-Connect:** Persists channel and router `BSSID` in NVS flash (`Preferences`) to reconnect within a few hundred milliseconds after reboot or signal drop.
- **Hardware Watchdog (`15 s`):** Automatically resets the device if any task hangs.
- **Password-Protected OTA & Git Protection:** Supports wireless firmware updates via `m5stack-tab5.local` secured with `SECRET_OTA_PASS`. Credentials (`include/Secrets.h`) and personal calendars (`data/Calender_*.ics`) are excluded via `.gitignore`, while `include/Secrets.h.example` and `data/Sample_Calender.ics` serve as ready-to-use repository templates.
