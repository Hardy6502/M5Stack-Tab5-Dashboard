# Technische Programmbeschreibung – M5Stack Tab5 Smart Dashboard

Dieses Dokument beschreibt die Software-Architektur, den Datenfluss, die Sicherheitsmechanismen sowie die Benutzeroberfläche des 24/7-Wetter-, Abfallkalender- und Spritpreis-Dashboards für das **M5Stack Tab5**.

---

## 1. Hardware- & Systemarchitektur

Das M5Stack Tab5 nutzt eine Dual-Chip-Architektur:
- **Hauptprozessor (`ESP32-P4`):** Steuert das kapazitive `1280 × 720` MIPI-DSI-Display, den LVGL-9-Grafikstack, die Touch-Eingaben, die Audioausgabe sowie das **LittleFS**-Dateisystem im Flash.
- **Funk-Koprozessor (`ESP32-C6`):** Übernimmt WLAN (`2,4 GHz`) und TLS-Verbindungen über eine SDIO-Schnittstelle (`esp_hosted`).

### Dynamisches Power-Management
- **CPU-Frequenzskalierung (`BusyGuard`):** Im Leerlauf läuft der ESP32-P4 stromsparend mit **`80 MHz`**. Sobald Netzwerkanfragen (HTTPS/TLS), Touch-Aktionen oder ein OTA-Update aktiv sind, taktet das System automatisch auf **`360 MHz`** hoch.
- **3-Stufen-Displayhelligkeit:**
  - *Aktiv (Tagsüber, `06:30–22:00` Uhr):* Helligkeit **`145`**.
  - *Ruhemodus (Tagsüber nach 2 Minuten ohne Berührung):* Helligkeit **`85`**.
  - *Nachtmodus (`22:00–06:30` Uhr oder manuell über „Nacht“):* Helligkeit **`0`** (Backlight komplett aus). Ein Antippen des Bildschirms weckt das Display für **30 Sekunden** auf (`BRIGHTNESS_IDLE`).

---

## 2. Software-Module & Datenquellen

### `include/Lang.h` – Vollständige Mehrsprachigkeit (DE / EN / ES)
Eine zentrale Flash-String-Tabelle (`LANG_STRINGS[3][STR_COUNT]`) übersetzt sämtliche Dashboard-Labels, Wetterbeschreibungen, Wochentage, Statusmeldungen sowie das komplette Setup-Menü (inklusive aller 3 Tab-Reiter und des System-Tabs) zur Laufzeit ohne Neustart in **Deutsch**, **English** und **Español**.

### `src/Network.cpp` – Netzwerk, APIs & LittleFS-Kalender
Alle HTTPS-Abrufe laufen über `performHttpsGet()` mit strikter Längenbegrenzung (`<= 32 KB`), Timeouts (`8 Sekunden`) und Hardware-Watchdog-Resets (`esp_task_wdt_reset()`):
1. **Open-Meteo Weather & Geocoding API:**
   - Liefert aktuelle Messwerte (Temperatur, gefühlte Temperatur, Luftfeuchtigkeit, Wind, Luftdruck), 5-Tage-Vorhersage sowie 120 Stunden Vorhersagedaten (`hourly`).
   - **Regenrisiko-Absicherung:** Falls das lokale DWD-Modell (ICON-D2) `0 %` für `precipitation_probability` meldet, aber eine Niederschlagsmenge (`precipitation > 0.0 mm`) berechnet wurde, leitet das System automatisch einen realistischen Prozentwert (`35 %` / `60 %` / `85 %`) ab.
2. **Open-Meteo Air Quality API:** Fragt den europäischen Luftqualitätsindex (`european_aqi`) und den aktuellen `UV-Index` ab.
3. **Bright Sky API (DWD):** Ruft amtliche Wetterwarnungen des Deutschen Wetterdienstes ab und färbt das Warnbanner je nach Warnstufe grün, gelb, orange oder rot.
4. **Tankerkönig API:**
   - Umkreissuche (`10 km` Radius) im Setup-Menü zur Auswahl von bis zu **2 Stamm-Tankstellen** (mit automatischem FIFO-Wechsel).
   - Live-Preisabfrage für E5, E10 oder Diesel; die günstigste geöffnete Station wird automatisch mit `* ` und grüner Schrift markiert.
5. **Lokaler ICS-Abfuhrkalender (`fetchTrashCalendar()`):**
   - Liest `/Calender_YYYY.ics` (inkl. automatischem Jahreswechsel-Scan für `curYear` und `curYear + 1`, z. B. `Calender_2026.ics` und `Calender_2027.ics`; Vorlage unter `data/Sample_Calender.ics`) direkt aus dem LittleFS-Flash – funktioniert auch komplett offline.
   - Färbt das eigene Müllkalender-Banner **Hellblau (`#7DD3FC`)** für zukünftige Termine und **Sonnengelb (`#FACC15`)** mit dunkler Schrift, wenn eine Abholung **Heute** oder **Morgen** ansteht.

6. **Automatische ENV.III Sensor-Erkennung (`updateEnv3Sensor()`):**
   - Prüft per I²C-Ping (`M5.Ex_I2C.scanID(0x44)`), ob ein **M5Stack ENV.III Unit** (SHT30) am Grove Port A angeschlossen ist.
   - Liest bei angeschlossenem Sensor alle 15 Sekunden Temperatur und relative Luftfeuchtigkeit mit CRC-8-Prüfung aus und blendet sie in derselben Schriftgröße (`lv_font_montserrat_20`) unterhalb der Wetterbeschreibung ein.


### `src/UI.cpp` – Benutzeroberfläche & Themes
- **5 Farbpaletten:** *Midnight Slate*, *AMOLED Black*, *Warm Espresso*, *Nordic Frost* und *Summer Breeze* passen Hintergründe, Kartenrahmen, Akzentfarben und PNG-Icon-Einfärbungen (`lv_obj_set_style_image_recolor`) dynamisch an.
- **Interaktives 24h-Dual-Axis-Diagramm:** Zeigt Temperatur (linke Y-Achse) und Regenrisiko in Prozent (rechte Y-Achse) für den ausgewählten Tag an. Bei Auswahl von „Heute“ markiert eine **rote senkrechte Linie (`line_now`)** minutengenau die aktuelle Uhrzeit.
- **Setup-Menü (`scr_setup`):** Bietet drei vollständig lokalisierte Tabs (*WLAN & Standort*, *Tankstellen*, *System*) mit Bildschirmtastatur und Live-Hardware-Diagnose (CPU-Takt, SRAM, PSRAM, WLAN-Pegel, ESP32-C6-Firmwareversion).

---

## 3. Zuverlässigkeit & Sicherheit (24/7-Betrieb)

- **Wi-Fi Fast-Connect:** Speichert Kanal und Router-`BSSID` im NVS-Flash (`Preferences`), um beim Neustart oder Reconnect innerhalb weniger hundert Millisekunden wieder verbunden zu sein.
- **Hardware-Watchdog (`15 s`):** Startet das System automatisch neu, falls ein Task blockieren sollte.
- **Passwortgeschütztes OTA & Git-Schutz:** Ermöglicht kabellose Firmware-Updates über `m5stack-tab5.local` mit Passwort-Authentifizierung (`SECRET_OTA_PASS`). Zugangsdaten (`include/Secrets.h`) und persönliche Kalender (`data/Calender_*.ics`) sind über `.gitignore` geschützt, während `include/Secrets.h.example` und `data/Sample_Calender.ics` als Vorlagen bereitstehen.
