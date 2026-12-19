#ifndef LANG_H
#define LANG_H

#include <Arduino.h>

enum Language : uint8_t {
    LANG_DE = 0,
    LANG_EN = 1,
    LANG_ES = 2
};

enum StringId {
    STR_TODAY = 0,
    STR_TOMORROW,
    STR_DAY_FALLBACK,
    STR_NIGHT_BTN,
    STR_UPDATE_BTN,
    STR_SETUP_BTN,
    STR_STARTING,
    STR_UPDATING,
    STR_UPDATED_AT,
    STR_NOW,
    STR_WEATHER_LOADING,
    STR_FEELS_LIKE,
    STR_HUMIDITY,
    STR_WIND,
    STR_TREND_3H,
    STR_TREND_RISING,
    STR_TREND_FALLING,
    STR_TREND_STABLE,
    STR_PRESS_IMPROVING,
    STR_PRESS_UNSETTLED,
    STR_SUN,
    STR_CLOCK_UNIT,
    STR_DWD_CHECKING,
    STR_DWD_NONE,
    STR_TRASH_LOADING,
    STR_TRASH_PICKUP,
    STR_TRASH_NONE,
    STR_FUEL_TITLE,
    STR_UNASSIGNED,
    STR_CLOSED,
    STR_CHART_TITLE_FMT,
    STR_W_CLEAR,
    STR_W_PARTLY_CLOUDY,
    STR_W_FOG,
    STR_W_DRIZZLE,
    STR_W_RAIN,
    STR_W_SNOW,
    STR_W_SHOWERS,
    STR_W_THUNDERSTORM,
    STR_W_FREEZING_DRIZZLE,
    STR_W_FREEZING_RAIN,
    STR_W_SNOW_GRAIN,
    STR_W_SNOW_SHOWERS,
    STR_W_THUNDERSTORM_HAIL,
    STR_BRIGHTNESS_ACTIVE,
    STR_BRIGHTNESS_DIM,
    STR_IDLE_DIM_DELAY,
    STR_NIGHT_START,
    STR_NIGHT_END,
    STR_CHART_TEMPERATURE,
    STR_CHART_RAIN,
    STR_W_UNKNOWN,
    // Setup Screen & Tabs
    STR_SETUP_TITLE,
    STR_CANCEL,
    STR_SAVE,
    STR_TAB_WIFI,
    STR_TAB_FUEL,
    STR_TAB_SYS,
    STR_LBL_SSID,
    STR_LBL_PASS,
    STR_LBL_CITY,
    STR_BTN_SEARCH_CITY,
    STR_LBL_THEME,
    STR_LBL_LANG,
    STR_CITY_SAVED_HINT,
    STR_CITY_NOT_FOUND,
    STR_FUEL1_LBL,
    STR_FUEL2_LBL,
    STR_BTN_SEARCH_10KM,
    STR_BTN_CLEAR_LIST,
    STR_TK_PROMPT,
    STR_TK_SEARCHING,
    STR_TK_FOUND_FMT,
    STR_SELECTED_ST_HDR,
    STR_SLOT_FREE,
    // System Tab
    STR_SYS_HW_FMT,
    STR_SYS_NET_FMT,
    STR_SYS_CONN,
    STR_SYS_DISC,
    // Wi-Fi Scan, ENV.III & Screenshot Toggle
    STR_BTN_WIFI_SCAN,
    STR_WIFI_SCANNING,
    STR_WIFI_NONE_FOUND,
    STR_INDOOR_FMT,
    STR_LBL_SCREENSHOT,
    STR_COUNT
};

static const char* const LANG_STRINGS[3][STR_COUNT] = {
    // 0: DEUTSCH
    {
        "Heute", "Morgen", "Tag", "Nacht", "Update", "Setup",
        "Starte...", "Aktualisiere...", "Stand: %.5s Uhr", "aktuell",
        "Lade Wetter...", "Gefuehlt", "Feuchte", "Wind",
        "Trend (3h)", "steigend", "fallend", "stabil",
        "Besserung", "Unbestaendig", "Sonne", "Uhr",
        "DWD: Pruefe Wetterwarnungen...", "DWD: Keine aktiven Wetterwarnungen",
        "Abfuhr: Lade Kalender...", "Abfuhr", "Abfuhr: Keine Termine im ICS gefunden",
        "SPRITPREISE (TANKERKOENIG)", "--- Nicht belegt ---", "Geschlossen",
        "24h Verlauf (%s): Temp (%.1f - %.1f C) | Max. Regenrisiko: %d%%",
        "Klarer Himmel", "Leicht bewoelkt", "Nebel", "Nieselregen",
        "Regen", "Schneefall", "Regenschauer", "Gewitter",
        "Gefrierender Nieselregen", "Gefrierender Regen", "Schneekoerner",
        "Schneeschauer", "Gewitter mit Hagel",
        "Helligkeit bei Aktivitaet", "Helligkeit bei Dimmung",
        "Dimmung nach", "Nachtschaltung von", "Nachtschaltung bis",
        "Temperatur", "Regenrisiko", "Unbekannt",
        "Tab5 Einstellungen", "Abbrechen", "Speichern",
        "Netzwerk, Ort & Anzeige", "Tankstellen", "System",
        "WLAN Name (SSID):", "WLAN Passwort:", "Stadt / Ort:", "Stadt suchen",
        "Farbpalette (Theme):", "Sprache / Language:",
        "Koordinaten uebernommen! 'Speichern' druecken.", "Stadt nicht gefunden!",
        "Spritsorte 1:", "Spritsorte 2:", "Umkreis suchen (10 km)", "Liste leeren",
        "Druecke 'Umkreis suchen', um Tankstellen auszuwaehlen:",
        "Suche Tankstellen im 10 km Umkreis...", "%d gefunden. Antippen zum Hinzufuegen:",
        "Ausgewaehlte Tankstellen (max. 2):", "--- frei ---",
        "CPU-Modell:   %s (Rev %d)\nCPU-Takt:     %lu MHz (Idle 80 / Turbo 360)\nLaufzeit:     %lu Std. %lu Min.\nFlash-Gr.:    %.1f MB (Sketch: %.2f MB)\nSRAM Belegt:  %.0f / %.0f KB (Frei: %.0f KB)\nPSRAM Belegt: %.2f / %.1f MB (Frei: %.2f MB)",
        "WLAN-Status:  %s (%d dBm, Ch %ld)\nIP / OTA:     %s (m5stack-tab5.local)\nNTP-Server:   %s\nSensor/Icons: %s\nMAC-Adresse:  %s\nC6-Firmware:  %s",
        "Verbunden", "Getrennt",
        "Scan", "Suche WLAN-Netze...", "Keine WLAN-Netze gefunden.",
        "Innen: %.1f C | %.0f%%",
        "SD-Screenshots:"
    },
    // 1: ENGLISH
    {
        "Today", "Tomorrow", "Day", "Night", "Update", "Setup",
        "Starting...", "Updating...", "Updated: %.5s", "now",
        "Loading weather...", "Feels like", "Humidity", "Wind",
        "Trend (3h)", "rising", "falling", "steady",
        "improving", "unsettled", "Sun", "",
        "DWD: Checking weather alerts...", "DWD: No active weather alerts",
        "Trash: Loading schedule...", "Pickup", "Trash: No dates found in ICS",
        "FUEL PRICES (TANKERKOENIG)", "--- Unassigned ---", "Closed",
        "24h Trend (%s): Temp (%.1f - %.1f C) | Max. Rain Risk: %d%%",
        "Clear Sky", "Partly Cloudy", "Fog", "Drizzle",
        "Rain", "Snowfall", "Rain Showers", "Thunderstorm",
        "Freezing drizzle", "Freezing rain", "Snow grains",
        "Snow showers", "Thunderstorm with hail",
        "Brightness when active", "Dimmed brightness",
        "Dim after", "Night mode from", "Night mode until",
        "Temperature", "Rain risk", "Unknown",
        "Tab5 Settings", "Cancel", "Save",
        "Network, Location & Display", "Gas Stations", "System",
        "Wi-Fi Name (SSID):", "Wi-Fi Password:", "City / Location:", "Search City",
        "Color Palette (Theme):", "Language / Sprache:",
        "Coordinates updated! Press 'Save'.", "City not found!",
        "Fuel Type 1:", "Fuel Type 2:", "Search Radius (10 km)", "Clear List",
        "Press 'Search Radius' to select gas stations:",
        "Searching stations within 10 km...", "%d found. Tap to add:",
        "Selected Stations (max. 2):", "--- free ---",
        "CPU Model:    %s (Rev %d)\nCPU Clock:    %lu MHz (Idle 80 / Turbo 360)\nUptime:       %lu h %lu min\nFlash Size:   %.1f MB (Sketch: %.2f MB)\nSRAM Used:    %.0f / %.0f KB (Free: %.0f KB)\nPSRAM Used:   %.2f / %.1f MB (Free: %.2f MB)",
        "Wi-Fi Status: %s (%d dBm, Ch %ld)\nIP / OTA:     %s (m5stack-tab5.local)\nNTP Server:   %s\nSensor/Icons: %s\nMAC Address:  %s\nC6 Firmware:  %s",
        "Connected", "Disconnected",
        "Scan", "Scanning Wi-Fi...", "No Wi-Fi networks found.",
        "Indoor: %.1f C | %.0f%%",
        "SD Screenshots:"
    },
    // 2: ESPAÑOL
    {
        "Hoy", "Manana", "Dia", "Noche", "Actualizar", "Ajustes",
        "Iniciando...", "Actualizando...", "Actualizado: %.5s", "ahora",
        "Cargando clima...", "Sensacion", "Humedad", "Viento",
        "Tendencia (3h)", "subiendo", "bajando", "estable",
        "mejorando", "inestable", "Sol", "",
        "DWD: Comprobando alertas...", "DWD: Sin alertas meteorologicas",
        "Basura: Cargando calendario...", "Recogida", "Basura: Sin fechas en ICS",
        "PRECIOS COMBUSTIBLE", "--- Sin asignar ---", "Cerrado",
        "Evolucion 24h (%s): Temp (%.1f - %.1f C) | Riesgo lluvia max.: %d%%",
        "Cielo despejado", "Parcialmente nublado", "Niebla", "Llovizna",
        "Lluvia", "Nevada", "Chubascos", "Tormenta",
        "Llovizna helada", "Lluvia helada", "Granulos de nieve",
        "Chubascos de nieve", "Tormenta con granizo",
        "Brillo activo", "Brillo atenuado",
        "Atenuar despues", "Modo nocturno desde", "Modo nocturno hasta",
        "Temperatura", "Riesgo de lluvia", "Desconocido",
        "Ajustes Tab5", "Cancelar", "Guardar",
        "Red, Ubicacion y Pantalla", "Gasolineras", "Sistema",
        "Nombre Wi-Fi (SSID):", "Contrasena Wi-Fi:", "Ciudad / Lugar:", "Buscar ciudad",
        "Paleta de colores:", "Idioma / Language:",
        "Coordenadas actualizadas! Pulse 'Guardar'.", "Ciudad no encontrada!",
        "Combustible 1:", "Combustible 2:", "Buscar radio (10 km)", "Vaciar lista",
        "Pulse 'Buscar radio' para elegir gasolineras:",
        "Buscando gasolineras en 10 km...", "%d encontradas. Toque para anadir:",
        "Gasolineras seleccionadas (max. 2):", "--- libre ---",
        "Modelo CPU:   %s (Rev %d)\nReloj CPU:    %lu MHz (Idle 80 / Turbo 360)\nActividad:    %lu h %lu min\nMemoria Flash:%.1f MB (Sketch: %.2f MB)\nSRAM Usada:   %.0f / %.0f KB (Libre: %.0f KB)\nPSRAM Usada:  %.2f / %.1f MB (Libre: %.2f MB)",
        "Estado Wi-Fi: %s (%d dBm, Ch %ld)\nIP / OTA:     %s (m5stack-tab5.local)\nServidor NTP: %s\nSensor/Iconos:%s\nDireccion MAC:%s\nFirmware C6:  %s",
        "Conectado", "Desconectado",
        "Buscar", "Buscando redes Wi-Fi...", "No se encontraron redes.",
        "Interior: %.1f C | %.0f%%",
        "Capturas SD:"
    }
};

static const char* const LANG_WDAYS[3][7] = {
    { "So", "Mo", "Di", "Mi", "Do", "Fr", "Sa" },
    { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" },
    { "Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab" }
};

inline const char* tr(uint8_t langIdx, StringId id) {
    if (langIdx > 2) langIdx = 0;
    return LANG_STRINGS[langIdx][id];
}

inline const char* trWday(uint8_t langIdx, int wday) {
    if (langIdx > 2) langIdx = 0;
    if (wday < 0 || wday > 6) wday = 0;
    return LANG_WDAYS[langIdx][wday];
}

#endif // LANG_H
