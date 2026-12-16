# M5Stack Tab5 Smart Weather & Fuel Dashboard

Ein hochperformantes, vollständig lokalisiertes 24/7-Dauer-Dashboard (Deutsch, English, Español) für das **M5Stack Tab5** (`1280 × 720` Touch-Display) auf Basis von **ESP32-P4**, **ESP32-C6** (`esp_hosted` SDIO) und **LVGL 9**.

<p align="center">
  <img src="Screenshots/Mainscreen.png" alt="M5Stack Tab5 Dashboard Screenshot" width="750">
</p>


![PlatformIO](https://shields.io)
![LVGL](https://shields.io)
![Languages](https://shields.io)

## Highlights & Funktionen

- **Aktuelles Wetter & Trend-Analyse (Open-Meteo):** Echtzeit-Temperatur, gefühlte Temperatur, Luftfeuchtigkeit, Windgeschwindigkeit, Luftdruck mit 3-Stunden-Barometer-Tendenz, Sonnenauf- & -untergang, Luftqualität (`AQI`) und `UV-Index`.
- **Interaktive 5-Tage-Vorhersage & 24h-Chart:** Antippen einer der 5 Tageskarten lädt sofort den stündlichen Temperatur- und Regenrisiko-Verlauf (inkl. Niederschlags-mm-Fallback) für diesen Tag. Im heutigen Tagesverlauf markiert eine **rote senkrechte Linie** die aktuelle Uhrzeit.
- **DWD-Unwetterwarnungen (Bright Sky):** Farblich codiertes Live-Warnbanner mit Laufschrift.
- **Eigenes Müllkalender-Banner (LittleFS `.ics`):** Zeigt den nächsten anstehenden Abholtermin direkt aus den lokalen Jahres-ICS-Dateien (`Abfuhrkalender-Waldsolms-YYYY.ics`) in **Hellblau** (zukünftig) bzw. **Sonnengelb** (Heute/Morgen).
- **Live-Spritpreise (Tankerkönig):** Überwacht bis zu 2 frei wählbare Tankstellen im 10-km-Umkreis für E5, E10 oder Diesel und hebt den **Bestpreis automatisch in Grün** hervor.
- **5 Farbpaletten & 3 Sprachen live umschaltbar:** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost* und *Summer Breeze* sowie **Deutsch, English und Español** (inkl. Setup-Menü) direkt über den Touchscreen konfigurierbar.
- **24/7-Energie- & Schutzfunktionen:** Automatische Nachtabschaltung (Helligkeit `0` zwischen `22:00` und `06:30` Uhr, aufweckbar per Touch für 30 Sekunden), dynamische CPU-Taktung (`80 MHz` Idle / `360 MHz` Turbo), Wi-Fi Fast-Connect (`BSSID`/Kanal-Caching), Hardware-Watchdog (`15 s`) und passwortgeschützte **OTA-Updates**.
- **Integrierter WLAN-Scanner im Setup:** Scannt verfügbare 2,4-GHz-Netzwerke direkt über den Touchscreen (inkl. Signalstärke in `dBm`) und übernimmt die ausgewählte SSID per Antippen.
- **Automatische M5Stack ENV.III Unterstützung (Plug & Play):** Erkennt beim Start automatisch einen am Grove Port A angeschlossenen **ENV.III Sensor** (`SHT30` @ `0x44`) und zeigt die reale **Raumtemperatur & Raumluftfeuchtigkeit** direkt in der Wetterkarte an.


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
