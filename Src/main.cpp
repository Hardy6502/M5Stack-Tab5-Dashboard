#include "Config.h"
#include <M5Unified.h>
#include <ArduinoOTA.h>
#include <esp_task_wdt.h>
#include <esp_system.h>

// ==========================================
// GLOBALE ZUSTANDSVARIABLEN
// ==========================================
AppConfig appCfg;
extern lv_obj_t *scr_main;
extern lv_obj_t *scr_compact;
FoundStation searchResults[10];
int searchResultCount = 0;
String localNtpServer = "";
bool initialFetchDone = false;
bool isNightMode = false;
bool manualNightOverride = false;
bool isIdleDimmed = false;
bool hasLittleFsIcons = false;
bool hasEnv3Sensor = false;
float env3Temp = 0.0f;
float env3Hum = 0.0f;
unsigned long lastTouchActivityMs = 0;

float hourlyTemps5d[120];
int hourlyRain5d[120];
char dayLabels5d[5][16] = {"Heute", "Tag 2", "Tag 3", "Tag 4", "Tag 5"};
int selectedChartDay = 0;

static lv_display_t *disp;
static uint8_t *lv_buf1 = nullptr;
static unsigned long lastWeatherUpdateMs = 0;
static unsigned long lastBatteryUpdateMs = 0;
static unsigned long lastClockUpdateMs = 0;

// ==========================================
// LVGL DISPLAY & TOUCH TREIBER
// ==========================================
static void my_disp_flush(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    lv_draw_sw_rgb565_swap(px_map, w * h);
    M5.Display.pushImage(area->x1, area->y1, w, h, (uint16_t *)px_map);
    lv_display_flush_ready(display);
}

static void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    auto t = M5.Touch.getDetail();
    if (t.isPressed())
    {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = t.x;
        data->point.y = t.y;
        lastTouchActivityMs = millis();
        setCpuFrequencyMhz(CPU_FREQ_TURBO_MHZ);
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

static uint32_t my_tick_get_cb(void)
{
    return millis();
}

// ==========================================
// SETUP & HAUPTSCHLEIFE (24/7)
// ==========================================
void setup()
{
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Ex_I2C.begin();

    setCpuFrequencyMhz(CPU_FREQ_TURBO_MHZ);
    M5.Display.setRotation(3);
    M5.Display.setBrightness(BRIGHTNESS_DAY);

    // Hardware Watchdog aktivieren (15 Sek., ESP-IDF 5 / Arduino-ESP32 v3 API)
    esp_task_wdt_config_t wdt_config = {
        .timeout_ms = WDT_TIMEOUT_SEC * 1000,
        .idle_core_mask = 0,
        .trigger_panic = true};
    esp_task_wdt_init(&wdt_config);
    esp_task_wdt_add(NULL);

    loadSettings();
    M5.Display.setBrightness(appCfg.brightness_active);

    lv_init();
    lv_tick_set_cb(my_tick_get_cb);
    initLvglLittleFsDriver();

    uint32_t screenW = M5.Display.width();
    uint32_t screenH = M5.Display.height();
    size_t bufSize = screenW * 80 * sizeof(uint16_t);
    lv_buf1 = (uint8_t *)heap_caps_malloc(bufSize, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!lv_buf1)
    {
        lv_buf1 = (uint8_t *)malloc(bufSize);
    }
    if (!lv_buf1)
    {
        Serial.println("Critical: LVGL display buffer allocation failed");
        esp_restart();
    }

    disp = lv_display_create(screenW, screenH);
    if (!disp)
    {
        Serial.println("Critical: LVGL display creation failed");
        esp_restart();
    }
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, lv_buf1, NULL, bufSize, LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_indev_t *indev = lv_indev_create();
    if (!indev)
    {
        Serial.println("Critical: LVGL input device creation failed");
        esp_restart();
    }
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    buildDashboard();
    buildCompactDashboard();
    buildSetupScreen();
    applyActiveTheme();
    applyActiveLanguage();
    applyLargeTextMode();
    lv_screen_load(appCfg.dashboard_mode == 2 ? scr_compact : scr_main);

    updateEnv3Sensor();
    updateBatteryLabel();
    fetchTrashCalendar();

    initWifiNonBlocking();
    lastTouchActivityMs = millis();
    setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
}

void loop()
{
    esp_task_wdt_reset();
    M5.update();
    ArduinoOTA.handle();
    handleNetworkLoop();

    unsigned long now = millis();

    // 1. Sekündliche Uhrzeit & Nachtmodus-Prüfung
    if (now - lastClockUpdateMs >= 1000)
    {
        lastClockUpdateMs = now;
        updateClockAndNightMode();
    }

    // 2. Akku & ENV.III Raumklima alle 15 Sekunden aktualisieren
    if (now - lastBatteryUpdateMs >= BATTERY_INTERVAL_MS)
    {
        lastBatteryUpdateMs = now;
        updateBatteryLabel();
        updateEnv3Sensor();
    }

    // 3. Wetter-, Warnungs-, Sprit- & Kalender-Update alle 15 Minuten
    if (now - lastWeatherUpdateMs >= UPDATE_INTERVAL_MS)
    {
        lastWeatherUpdateMs = now;
        fetchAllData();
    }

    // 4. Intelligentes Display-Dimming (Nachtmodus & Tages-Ruhemodus)
    unsigned long idleTime = now - lastTouchActivityMs;
    if (isNightMode || manualNightOverride)
    {
        if (idleTime < TOUCH_WAKE_MS)
        {
            if (M5.Display.getBrightness() != appCfg.brightness_active)
            {
                M5.Display.setBrightness(appCfg.brightness_active);
            }
        }
        else
        {
            if (M5.Display.getBrightness() != BRIGHTNESS_NIGHT)
            {
                M5.Display.setBrightness(BRIGHTNESS_NIGHT);
            }
            if (!isNightMode && idleTime > 60000)
            {
                manualNightOverride = false;
            }
        }
    }
    else
    {
        if (idleTime > (unsigned long)appCfg.idle_dim_minutes * 60000UL)
        {
            if (!isIdleDimmed)
            {
                isIdleDimmed = true;
                M5.Display.setBrightness(appCfg.brightness_dim);
            }
        }
        else
        {
            if (isIdleDimmed)
            {
                isIdleDimmed = false;
                M5.Display.setBrightness(appCfg.brightness_active);
            }
        }
    }

    // 5. CPU nach Touch-Aktivität nach 3 Sek. wieder in Stromspar-Takt (80 MHz) versetzen
    if (getCpuFrequencyMhz() > CPU_FREQ_IDLE_MHZ && idleTime > 3000)
    {
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
    }

    lv_timer_handler();
    delay(5);
}
