#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <lvgl.h>
#include "Lang.h"

constexpr uint8_t  BRIGHTNESS_DAY       = 145;
constexpr uint8_t  BRIGHTNESS_IDLE      = 85;
constexpr uint8_t  BRIGHTNESS_NIGHT     = 0;

constexpr uint32_t CPU_FREQ_IDLE_MHZ    = 80;
constexpr uint32_t CPU_FREQ_TURBO_MHZ   = 360;

constexpr uint32_t HTTP_TIMEOUT_MS      = 8000;
constexpr uint32_t UPDATE_INTERVAL_MS   = 900000;
constexpr uint32_t BATTERY_INTERVAL_MS  = 15000;
constexpr uint32_t TOUCH_WAKE_MS        = 30000;
constexpr uint32_t IDLE_DIM_MS          = 120000;
constexpr uint32_t WDT_TIMEOUT_SEC      = 15;

constexpr const char* FALLBACK_NTP      = "pool.ntp.org";
constexpr const char* TIMEZONE          = "CET-1CEST,M3.5.0,M10.5.0/3";

struct ThemePalette {
    const char* name;
    uint32_t bg_main;
    uint32_t bg_card;
    uint32_t border_card;
    uint32_t text_main;
    uint32_t text_muted;
    uint32_t accent1;
    uint32_t accent2;
};

struct SavedStation {
    String id;
    String name;
};

struct FoundStation {
    String id;
    String name;
    String brand;
    String place;
    float  dist;
};

struct AppConfig {
    String ssid;
    String pass;
    String city;
    String lat;
    String lon;
    String tk_key;
    String fuel1;
    String fuel2;
    uint8_t theme_idx;
    uint8_t lang_idx;
    bool large_text_mode;
    uint8_t dashboard_mode;
    bool    enable_screenshot;
    String trash_note;
    uint8_t brightness_active;
    uint8_t brightness_dim;
    uint16_t idle_dim_minutes;
    uint16_t night_start_minute;
    uint16_t night_end_minute;
    int32_t wifi_ch;
    uint8_t bssid[6];
    bool    has_bssid;
    SavedStation stations[2];
};

extern AppConfig appCfg;
extern FoundStation searchResults[10];
extern int searchResultCount;
extern String localNtpServer;
extern bool initialFetchDone;
extern bool isNightMode;
extern bool manualNightOverride;
extern bool isIdleDimmed;
extern bool hasLittleFsIcons;
extern bool hasEnv3Sensor;
extern float env3Temp;
extern float env3Hum;
extern volatile bool pendingScreenshot;
extern unsigned long lastTouchActivityMs;
void applyLargeTextMode();
void syncCompactDashboard();
void buildCompactDashboard();
void buildDashboard();
void buildSetupScreen();
void setDwdMarqueeText(lv_obj_t *label, const char *text);

extern float hourlyTemps5d[120];
extern int   hourlyRain5d[120];
extern char  dayLabels5d[5][16];
extern int   selectedChartDay;

void loadSettings();
void saveSettings();
void resetWifiFastConnect();
void saveWifiFastConnectData();
void initWifiNonBlocking();
void initOtaService();
void handleNetworkLoop();
void scanWifiNetworks();
void updateEnv3Sensor();
bool lookupCityCoordinates(const String &cityName, String &outMsg);
void searchNearbyStations();
void fetchFuelPrices();
void fetchTrashCalendar();
void fetchWeatherAlerts();
void fetchAirQuality(int &outAqi, float &outUv);
void fetchAllData();

void initLvglLittleFsDriver();
void applyActiveTheme();
void applyActiveLanguage();
void selectChartDay(int dayIdx);
void buildDashboard();
void buildSetupScreen();
void updateClockAndNightMode();
void updateBatteryLabel();
void refreshSystemTab();
void updateSelectedStationsLabel();

#endif // CONFIG_H
