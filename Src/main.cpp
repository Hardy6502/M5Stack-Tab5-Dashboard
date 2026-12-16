#include "Config.h"
#include <M5Unified.h>
#include <ArduinoOTA.h>
#include <esp_task_wdt.h>
#include <SD_MMC.h>

// ==========================================
// GLOBALE ZUSTANDSVARIABLEN
// ==========================================
AppConfig appCfg;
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

static void executeSdScreenshot()
{
    setCpuFrequencyMhz(CPU_FREQ_TURBO_MHZ);
    esp_task_wdt_reset();

    // Tab5 microSD-Pins (4-Bit SDIO)
    SD_MMC.setPins(43, 44, 39, 40, 41, 42);
    if (!SD_MMC.begin("/sdcard", true, false, SDMMC_FREQ_DEFAULT))
    {
        M5.Speaker.tone(400, 150);
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
        return;
    }

    char filename[32] = {0};
    for (int i = 1; i <= 999; i++)
    {
        snprintf(filename, sizeof(filename), "/screen_%03d.bmp", i);
        if (!SD_MMC.exists(filename))
            break;
    }

    File file = SD_MMC.open(filename, FILE_WRITE);
    if (!file)
    {
        SD_MMC.end();
        M5.Speaker.tone(400, 150);
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
        return;
    }

    uint32_t w = M5.Display.width();
    uint32_t h = M5.Display.height();
    uint32_t rowBytes = w * 3;
    uint32_t padSize = (4 - (rowBytes % 4)) % 4;
    uint32_t imgSize = (rowBytes + padSize) * h;
    uint32_t fileSize = 54 + imgSize;

    uint8_t *lineBuf = (uint8_t *)heap_caps_malloc(rowBytes + 8, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!lineBuf)
    {
        file.close();
        SD_MMC.end();
        M5.Speaker.tone(400, 150);
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
        return;
    }

    uint8_t bmpHeader[54] = {
        'B', 'M',
        (uint8_t)(fileSize), (uint8_t)(fileSize >> 8), (uint8_t)(fileSize >> 16), (uint8_t)(fileSize >> 24),
        0, 0, 0, 0,
        54, 0, 0, 0,
        40, 0, 0, 0,
        (uint8_t)(w), (uint8_t)(w >> 8), (uint8_t)(w >> 16), (uint8_t)(w >> 24),
        (uint8_t)(h), (uint8_t)(h >> 8), (uint8_t)(h >> 16), (uint8_t)(h >> 24),
        1, 0, 24, 0, 0, 0, 0, 0,
        (uint8_t)(imgSize), (uint8_t)(imgSize >> 8), (uint8_t)(imgSize >> 16), (uint8_t)(imgSize >> 24),
        0x13, 0x0B, 0, 0, 0x13, 0x0B, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    file.write(bmpHeader, 54);

    uint8_t pad[4] = {0, 0, 0, 0};
    for (int y = (int)h - 1; y >= 0; y--)
    {
        M5.Display.readRect(0, y, w, 1, (lgfx::rgb888_t *)lineBuf);
        for (uint32_t x = 0; x < w; x++)
        {
            uint8_t tmp = lineBuf[x * 3];
            lineBuf[x * 3] = lineBuf[x * 3 + 2];
            lineBuf[x * 3 + 2] = tmp;
        }
        file.write(lineBuf, rowBytes);
        if (padSize > 0)
            file.write(pad, padSize);
        if ((y & 0x3F) == 0)
            esp_task_wdt_reset();
    }

    free(lineBuf);
    file.close();
    SD_MMC.end();

    M5.Speaker.tone(1600, 60);
    delay(70);
    M5.Speaker.tone(1900, 80);
    setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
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
    initLvglLittleFsDriver();

    lv_init();
    lv_tick_set_cb(my_tick_get_cb);

    uint32_t screenW = M5.Display.width();
    uint32_t screenH = M5.Display.height();
    size_t bufSize = screenW * 80 * sizeof(uint16_t);
    lv_buf1 = (uint8_t *)heap_caps_malloc(bufSize, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!lv_buf1)
    {
        lv_buf1 = (uint8_t *)malloc(bufSize);
    }

    disp = lv_display_create(screenW, screenH);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, lv_buf1, NULL, bufSize, LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    buildDashboard();
    buildSetupScreen();
    applyActiveTheme();
    applyActiveLanguage();

    // Ersten Sensor-Check & Kalender-Scan sofort ausführen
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
            if (M5.Display.getBrightness() != BRIGHTNESS_IDLE)
            {
                M5.Display.setBrightness(BRIGHTNESS_IDLE);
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
        if (idleTime > IDLE_DIM_MS)
        {
            if (!isIdleDimmed)
            {
                isIdleDimmed = true;
                M5.Display.setBrightness(BRIGHTNESS_IDLE);
            }
        }
        else
        {
            if (isIdleDimmed)
            {
                isIdleDimmed = false;
                M5.Display.setBrightness(BRIGHTNESS_DAY);
            }
        }
    }

    // 5. CPU nach Touch-Aktivität nach 3 Sek. wieder in Stromspar-Takt (80 MHz) versetzen
    if (getCpuFrequencyMhz() > CPU_FREQ_IDLE_MHZ && idleTime > 3000)
    {
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
    }

    lv_timer_handler();

    if (pendingScreenshot)
    {
        pendingScreenshot = false;
        executeSdScreenshot();
    }
    delay(5);
}
