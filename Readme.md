# M5Stack Tab5 Smart Weather & Fuel Dashboard

Ein hochperformantes, vollständig lokalisiertes 24/7-Dauer-Dashboard (Deutsch, English, Español) für das **M5Stack Tab5** (`1280 × 720` Touch-Display) auf Basis von **ESP32-P4**, **ESP32-C6** (`esp_hosted` SDIO) und **LVGL 9**.

<p align="center">
  <img src="Screenshots/Mainscreen.png" alt="M5Stack Tab5 Dashboard Screenshot" width="750">
</p>


![PlatformIO](https://shields.io)
![LVGL](https://shields.io)
![Languages](https://shields.io)

## ✨ Highlights & Funktionen

- **Live-Wetter & Trend-Analyse (Open-Meteo):** Aktuelle Temperatur, gefühlte Temperatur, Luftfeuchtigkeit, Windgeschwindigkeit, Luftdruck inkl. 3h-Tendenz, Sonnenauf- & -untergang, Europäischer Luftqualitätsindex (`AQI`) sowie `UV-Index`.
- **Interaktive 5-Tage-Vorschau & 24h-Chart:** Antippen einer Tageskarte lädt den stündlichen Temperatur- und Regenrisiko-Verlauf (inkl. Niederschlags-Fallback). Eine **rote vertikale Linie** markiert auf der heutigen Kurve die aktuelle Uhrzeit.
- **Automatische M5Stack ENV.III Unterstützung (Plug & Play):** Erkennt beim Start automatisch einen am Grove Port A angeschlossenen **ENV.III Sensor** (`SHT30` @ `0x44`) und zeigt die reale **Raumtemperatur & Raumluftfeuchtigkeit** direkt in der Wetterkarte an.
- **DWD-Unwetterwarnungen (Bright Sky):** Farblich codiertes Live-Warnbanner mit flüssiger Laufschrift.
- **Lokaler Müllkalender (`LittleFS` `.ics`):** Liest lokale `.ics`-Dateien (`Calender_YYYY.ics` inkl. Jahreswechsel-Unterstützung und `Sample_Calender.ics`-Vorlage). Zeigt normale Termine auf **Hellblau** und Heute/Morgen auf **Sonnengelb**.
- **Spritpreis-Monitor (Tankerkönig):** Überwacht bis zu 2 frei wählbare Tankstellen im 10-km-Umkreis für Super E5, Super E10 oder Diesel und hebt den Bestpreis grün hervor.
- **Mehrsprachigkeit (DE / EN / ES):** Umschaltung zwischen **Deutsch**, **English** und **Español** zur Laufzeit – inklusive Dashboard, Wetterbeschreibungen, Wochentagen und vollständigem Setup-Menü.
- **5 Farbpaletten (Themes):** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost* und *Summer Breeze* inkl. thematischer PNG-Icon-Einfärbung.
- **Integrierter WLAN-Scanner im Setup:** Scannt verfügbare 2,4-GHz-Netzwerke direkt über den Touchscreen (inkl. Signalstärke in `dBm`) und übernimmt die ausgewählte SSID per Antippen.
- **24/7-Betrieb, Nachtmodus & OTA:** Dynamischer CPU-Takt (`80 MHz` Idle / `360 MHz` Turbo), automatische Nachtabschaltung (`22:00 – 06:30 Uhr`), 15s-Watchdog, WiFi-Fast-Connect (`BSSID`-Cache) und drahtlose `ArduinoOTA`-Updates.


## Projektstruktur

```text
├── data/                         # LittleFS-Dateien (Wetter-PNGs & .ics-Abfuhrkalender)
├── include/
│   ├── Config.h                  # Globale Konfiguration, Konstanten & Strukturen
│   ├── Lang.h                    # Mehrsprachige UI-Tabelle (DE / EN / ES)
│   └── Secrets.h                 # Zugangsdaten & API-Keys (nicht in Git!)
├── src/
│   ├── main.cpp                  # Setup, Watchdog, Touch- & Timer-Loop
│   ├── Network.cpp               # WLAN Fast-Connect, OTA, HTTPS-APIs & ICS-Parser
│   └── UI.cpp                    # LVGL-Dashboard, Charts, Themes & Setup-Menü
└── platformio.ini                # ESP32-P4 Board- & Partitionseinstellungen
```

## Installation & Inbetriebnahme

1. **Zugangsdaten anlegen:** Erstelle `include/Secrets.h` mit `SECRET_WIFI_SSID`, `SECRET_WIFI_PASS`, `SECRET_DEFAULT_CITY`, `SECRET_DEFAULT_LAT`, `SECRET_DEFAULT_LON`, `SECRET_TANKERKOENIG_KEY` und `SECRET_OTA_PASS`.
2. **LittleFS-Dateien hochladen (einmalig per USB):**
   ```bash
   pio run --target uploadfs
   ```
3. **Firmware kompilieren & flashen (USB oder kabellos per OTA):**
   ```bash
   pio run --target upload
   ```
