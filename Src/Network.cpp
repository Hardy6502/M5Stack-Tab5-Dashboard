#include "Config.h"
#include "Secrets.h"
#include "TlsRoots.h"
#include <M5Unified.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <LittleFS.h>
#include <ArduinoOTA.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include <esp_task_wdt.h>

extern lv_obj_t *lbl_city_header;
extern lv_obj_t *lbl_status;
extern lv_obj_t *compact_weather_icon;
extern lv_obj_t *lbl_cur_temp;
extern lv_obj_t *lbl_cur_desc;
extern lv_obj_t *lbl_indoor_env;
extern lv_obj_t *compact_indoor_env;
extern lv_obj_t *lbl_cur_details;
extern lv_obj_t *icon_cur_container;
extern lv_obj_t *card_alert;
extern lv_obj_t *lbl_alert;
extern lv_obj_t *card_trash;
extern lv_obj_t *lbl_trash;
extern lv_obj_t *lbl_st_name[2];
extern lv_obj_t *lbl_st_price1[2];
extern lv_obj_t *lbl_st_price2[2];
extern lv_obj_t *lbl_day_name[5];
extern lv_obj_t *icon_day_container[5];
extern lv_obj_t *lbl_day_temp[5];
extern lv_obj_t *lbl_tk_status;
extern lv_obj_t *btn_found[6];
extern lv_obj_t *lbl_found[6];
extern lv_obj_t *btn_wifi_found[6];
extern lv_obj_t *lbl_wifi_found[6];
extern lv_obj_t *lbl_setup_msg;
extern String foundWifiSsids[6];

extern void drawWeatherIcon(lv_obj_t *parent, int code, float scale);
extern const char *getWeekdayName(const char *dateStr, int index);

Preferences prefs;

static bool isNetworkBusy = false;
static bool otaInitialized = false;

struct BusyGuard
{
    bool &flag;
    BusyGuard(bool &f) : flag(f)
    {
        flag = true;
        setCpuFrequencyMhz(CPU_FREQ_TURBO_MHZ);
    }
    ~BusyGuard()
    {
        setCpuFrequencyMhz(CPU_FREQ_IDLE_MHZ);
        flag = false;
    }
};

// ==========================================
// 0. AUTOMATISCHE ENV.III SENSOR-ERKENNUNG (SHT30 @ 0x44)
// ==========================================
static uint8_t sht30Crc8(const uint8_t *data, int len)
{
    uint8_t crc = 0xFF;
    for (int i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
        {
            crc = (crc & 0x80) ? ((crc << 1) ^ 0x31) : (crc << 1);
        }
    }
    return crc;
}

void updateEnv3Sensor()
{
    if (!M5.Ex_I2C.scanID(0x44))
    {
        if (hasEnv3Sensor)
        {
            hasEnv3Sensor = false;
            if (lbl_indoor_env)
                lv_obj_set_hidden(lbl_indoor_env, true);
            if (compact_indoor_env)
                lv_obj_set_hidden(compact_indoor_env, true);
            if (lbl_cur_details)
                lv_obj_set_pos(lbl_cur_details, 10, 146);
        }
        return;
    }

    uint8_t cmd[2] = {0x2C, 0x06};
    if (!M5.Ex_I2C.writeRegister(0x44, cmd[0], &cmd[1], 1, 100000))
    {
        return;
    }
    delay(16);

    uint8_t raw[6] = {0};
    if (!M5.Ex_I2C.readRegister(0x44, 0x00, raw, 6, 100000))
    {
        if (!M5.Ex_I2C.start(0x44, true, 100000) || !M5.Ex_I2C.read(raw, 6, true))
        {
            M5.Ex_I2C.stop();
            return;
        }
    }

    if (sht30Crc8(raw, 2) == raw[2] && sht30Crc8(raw + 3, 2) == raw[5])
    {
        uint16_t rawT = ((uint16_t)raw[0] << 8) | raw[1];
        uint16_t rawH = ((uint16_t)raw[3] << 8) | raw[4];
        float t = -45.0f + 175.0f * ((float)rawT / 65535.0f);
        float h = 100.0f * ((float)rawH / 65535.0f);

        if (isfinite(t) && isfinite(h))
        {
            hasEnv3Sensor = true;
            env3Temp = t;
            env3Hum = constrain(h, 0.0f, 100.0f);

            if (lbl_indoor_env)
            {
                char inBuf[48];
                snprintf(inBuf, sizeof(inBuf), tr(appCfg.lang_idx, STR_INDOOR_FMT), env3Temp, env3Hum);
                lv_label_set_text(lbl_indoor_env, inBuf);
                lv_obj_set_hidden(lbl_indoor_env, false);
            }
            if (compact_indoor_env)
            {
                char compactInBuf[48];
                snprintf(compactInBuf, sizeof(compactInBuf), tr(appCfg.lang_idx, STR_INDOOR_FMT), env3Temp, env3Hum);
                lv_label_set_text(compact_indoor_env, compactInBuf);
                lv_obj_set_hidden(compact_indoor_env, false);
            }
            if (lbl_cur_details)
            {
                lv_obj_set_pos(lbl_cur_details, 10, 174);
            }
        }
    }
}

// ==========================================
// 1. PERSISTENTE EINSTELLUNGEN (NVS)
// ==========================================
void loadSettings()
{
    prefs.begin("tab5_cfg", true);
    appCfg.ssid = prefs.getString("ssid", SECRET_WIFI_SSID);
    appCfg.pass = prefs.getString("pass", SECRET_WIFI_PASS);
    appCfg.city = prefs.getString("city", SECRET_DEFAULT_CITY);
    appCfg.lat = prefs.getString("lat", SECRET_DEFAULT_LAT);
    appCfg.lon = prefs.getString("lon", SECRET_DEFAULT_LON);
    appCfg.tk_key = SECRET_TANKERKOENIG_KEY;
    appCfg.fuel1 = prefs.getString("fuel1", "e5");
    appCfg.fuel2 = prefs.getString("fuel2", "diesel");
    appCfg.theme_idx = prefs.getUChar("theme", 0);
    appCfg.lang_idx = prefs.getUChar("lang", 0);
    appCfg.large_text_mode = prefs.getBool("large_text", false);
    uint8_t legacyDashboardMode = prefs.getUChar("dash_mode", 0);
    if (legacyDashboardMode == 2)
    {
        appCfg.dashboard_mode = 2;
        appCfg.large_text_mode = false;
    }
    else if (legacyDashboardMode == 1)
    {
        if (appCfg.large_text_mode)
        {
            appCfg.dashboard_mode = 1;
        }
        else
        {
            appCfg.dashboard_mode = 2;
        }
    }
    else
    {
        appCfg.dashboard_mode = 0;
        if (appCfg.large_text_mode)
            appCfg.dashboard_mode = 1;
    }
    appCfg.trash_note = prefs.getString("trash", "");
    appCfg.brightness_active = prefs.getUChar("bright_active", BRIGHTNESS_DAY);
    appCfg.brightness_dim = prefs.getUChar("bright_dim", BRIGHTNESS_IDLE);
    appCfg.idle_dim_minutes = prefs.getUShort("idle_dim_min", 2);
    appCfg.night_start_minute = prefs.getUShort("night_start", 1320);
    appCfg.night_end_minute = prefs.getUShort("night_end", 390);

    if (appCfg.theme_idx > 4)
        appCfg.theme_idx = 0;
    if (appCfg.lang_idx > 2)
        appCfg.lang_idx = 0;
    if (appCfg.dashboard_mode > 2)
        appCfg.dashboard_mode = 0;
    if (appCfg.brightness_active < 5)
        appCfg.brightness_active = 5;
    if (appCfg.brightness_dim > appCfg.brightness_active)
        appCfg.brightness_dim = appCfg.brightness_active;
    if (appCfg.idle_dim_minutes > 240)
        appCfg.idle_dim_minutes = 240;
    if (appCfg.night_start_minute >= 1440)
        appCfg.night_start_minute = 1320;
    if (appCfg.night_end_minute >= 1440)
        appCfg.night_end_minute = 390;

    appCfg.wifi_ch = prefs.getInt("wifi_ch", 0);
    if (prefs.getBytesLength("wifi_bssid") == 6)
    {
        prefs.getBytes("wifi_bssid", appCfg.bssid, 6);
        appCfg.has_bssid = (appCfg.wifi_ch > 0);
    }
    else
    {
        appCfg.has_bssid = false;
    }

    for (int i = 0; i < 2; i++)
    {
        char kId[16], kName[16];
        snprintf(kId, sizeof(kId), "st_id_%d", i);
        snprintf(kName, sizeof(kName), "st_nm_%d", i);
        appCfg.stations[i].id = prefs.getString(kId, "");
        appCfg.stations[i].name = prefs.getString(kName, "");
    }
    prefs.end();
}

void saveSettings()
{
    prefs.begin("tab5_cfg", false);
    prefs.putString("ssid", appCfg.ssid);
    prefs.putString("pass", appCfg.pass);
    prefs.putString("city", appCfg.city);
    prefs.putString("lat", appCfg.lat);
    prefs.putString("lon", appCfg.lon);
    prefs.putString("fuel1", appCfg.fuel1);
    prefs.putString("fuel2", appCfg.fuel2);
    prefs.putUChar("theme", appCfg.theme_idx);
    prefs.putUChar("lang", appCfg.lang_idx);
    prefs.putBool("large_text", appCfg.large_text_mode);
    prefs.putUChar("dash_mode", appCfg.dashboard_mode);
    prefs.putString("trash", appCfg.trash_note);
    prefs.putUChar("bright_active", appCfg.brightness_active);
    prefs.putUChar("bright_dim", appCfg.brightness_dim);
    prefs.putUShort("idle_dim_min", appCfg.idle_dim_minutes);
    prefs.putUShort("night_start", appCfg.night_start_minute);
    prefs.putUShort("night_end", appCfg.night_end_minute);

    for (int i = 0; i < 2; i++)
    {
        char kId[16], kName[16];
        snprintf(kId, sizeof(kId), "st_id_%d", i);
        snprintf(kName, sizeof(kName), "st_nm_%d", i);
        prefs.putString(kId, appCfg.stations[i].id);
        prefs.putString(kName, appCfg.stations[i].name);
    }
    prefs.end();
}

void resetWifiFastConnect()
{
    appCfg.wifi_ch = 0;
    appCfg.has_bssid = false;
    prefs.begin("tab5_cfg", false);
    prefs.remove("wifi_ch");
    prefs.remove("wifi_bssid");
    prefs.end();
}

void saveWifiFastConnectData()
{
    int32_t curCh = WiFi.channel();
    uint8_t *curBssid = WiFi.BSSID();
    if (curCh > 0 && curBssid != NULL)
    {
        if (curCh != appCfg.wifi_ch || memcmp(curBssid, appCfg.bssid, 6) != 0)
        {
            appCfg.wifi_ch = curCh;
            memcpy(appCfg.bssid, curBssid, 6);
            appCfg.has_bssid = true;

            prefs.begin("tab5_cfg", false);
            prefs.putInt("wifi_ch", appCfg.wifi_ch);
            prefs.putBytes("wifi_bssid", appCfg.bssid, 6);
            prefs.end();
        }
    }
}

// ==========================================
// 2. WLAN FAST-CONNECT, SCANNER, OTA & 24/7 WÄCHTER
// ==========================================
static unsigned long wifiConnectStartMs = 0;
static unsigned long lastReconnectCheckMs = 0;
static unsigned long lastInitialFetchAttemptMs = 0;
static bool fastConnectTried = false;

void initOtaService()
{
    if (otaInitialized)
        return;
    ArduinoOTA.setHostname("m5stack-tab5");
    ArduinoOTA.setPassword(SECRET_OTA_PASS);

    ArduinoOTA.onStart([]()
                       {
        setCpuFrequencyMhz(CPU_FREQ_TURBO_MHZ);
        esp_task_wdt_delete(NULL);
        M5.Display.setBrightness(BRIGHTNESS_DAY);
        lv_label_set_text(lbl_status, "OTA Update...");
        lv_timer_handler(); });

    ArduinoOTA.onEnd([]()
                     {
        esp_task_wdt_add(NULL);
        lv_label_set_text(lbl_status, "OTA OK - Reboot...");
        lv_timer_handler(); });

    ArduinoOTA.onError([](ota_error_t error)
                       {
        (void)error;
        esp_task_wdt_add(NULL);
        lv_label_set_text(lbl_status, "OTA Error!"); });

    ArduinoOTA.begin();
    otaInitialized = true;
}

void initWifiNonBlocking()
{
    WiFi.persistent(false);
    WiFi.setSleep(true);
    WiFi.setAutoReconnect(true);
    WiFi.mode(WIFI_STA);

    wifiConnectStartMs = millis();
    if (appCfg.has_bssid)
    {
        fastConnectTried = true;
        WiFi.begin(appCfg.ssid.c_str(), appCfg.pass.c_str(), appCfg.wifi_ch, appCfg.bssid, true);
    }
    else
    {
        fastConnectTried = false;
        WiFi.begin(appCfg.ssid.c_str(), appCfg.pass.c_str());
    }
}

void scanWifiNetworks()
{
    if (isNetworkBusy)
        return;
    BusyGuard guard(isNetworkBusy);

    lv_label_set_text(lbl_setup_msg, tr(appCfg.lang_idx, STR_WIFI_SCANNING));
    lv_timer_handler();
    esp_task_wdt_reset();

    int n = WiFi.scanNetworks(false, false);
    esp_task_wdt_reset();

    if (n <= 0)
    {
        for (int i = 0; i < 6; i++)
            lv_obj_set_hidden(btn_wifi_found[i], true);
        lv_label_set_text(lbl_setup_msg, tr(appCfg.lang_idx, STR_WIFI_NONE_FOUND));
        WiFi.scanDelete();
        return;
    }

    int count = 0;
    for (int i = 0; i < n && count < 6; i++)
    {
        String ssid = WiFi.SSID(i);
        if (ssid.length() == 0)
            continue;

        bool duplicate = false;
        for (int j = 0; j < count; j++)
        {
            if (foundWifiSsids[j] == ssid)
            {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
            continue;

        foundWifiSsids[count] = ssid;
        char itemBuf[64];
        snprintf(itemBuf, sizeof(itemBuf), "%s (%ld dBm)", ssid.c_str(), (long)WiFi.RSSI(i));
        lv_label_set_text(lbl_wifi_found[count], itemBuf);
        lv_obj_set_hidden(btn_wifi_found[count], false);
        count++;
    }

    for (int i = count; i < 6; i++)
    {
        lv_obj_set_hidden(btn_wifi_found[i], true);
    }

    lv_label_set_text(lbl_setup_msg, "");
    WiFi.scanDelete();
}

void handleNetworkLoop()
{
    unsigned long now = millis();

    if (!initialFetchDone && fastConnectTried && WiFi.status() != WL_CONNECTED && (now - wifiConnectStartMs > 6000))
    {
        fastConnectTried = false;
        appCfg.has_bssid = false;
        WiFi.disconnect();
        WiFi.begin(appCfg.ssid.c_str(), appCfg.pass.c_str());
    }
    if (now - lastReconnectCheckMs > 30000)
    {
        lastReconnectCheckMs = now;
        if (WiFi.status() != WL_CONNECTED)
        {
            lv_label_set_text(lbl_status, "WiFi Reconnect...");
            WiFi.disconnect();
            WiFi.begin(appCfg.ssid.c_str(), appCfg.pass.c_str());
        }
    }
    if (!initialFetchDone && WiFi.status() == WL_CONNECTED &&
        (lastInitialFetchAttemptMs == 0 || now - lastInitialFetchAttemptMs >= 30000))
    {
        lastInitialFetchAttemptMs = now;
        saveWifiFastConnectData();
        initOtaService();
        localNtpServer = WiFi.gatewayIP().toString();
        configTzTime(TIMEZONE, localNtpServer.c_str(), FALLBACK_NTP);
        delay(250);
        updateClockAndNightMode();
        fetchAllData();
    }
}
// ==========================================
// 3. GEHÄRTETE HTTP/TLS HILFSFUNKTIONEN
// ==========================================
static bool performHttpsGet(const char *host, const char *uri, String &outPayload)
{
    if (WiFi.status() != WL_CONNECTED)
        return false;
    esp_task_wdt_reset();
    WiFiClientSecure client;
    client.setCACert(ISRG_ROOT_X1_PEM);
    client.setTimeout(HTTP_TIMEOUT_MS / 1000);
    HTTPClient http;
    http.setConnectTimeout(HTTP_TIMEOUT_MS);
    http.setTimeout(HTTP_TIMEOUT_MS);
    http.setReuse(false);
    if (!http.begin(client, host, 443, uri, true))
    {
        return false;
    }
    int httpCode = http.GET();
    esp_task_wdt_reset();
    bool success = false;
    if (httpCode == HTTP_CODE_OK)
    {
        int contentLen = http.getSize();
        if (contentLen <= 32768)
        {
            outPayload = http.getString();
            success = (outPayload.length() > 10 && outPayload.length() <= 32768);
        }
    }
    http.end();
    return success;
}
static String urlEncode(const String &str)
{
    String encoded = "";
    for (size_t i = 0; i < str.length(); i++)
    {
        char c = str.charAt(i);
        if (isalnum((unsigned char)c) || c == '-' || c == '_' || c == '.' || c == '~')
        {
            encoded += c;
        }
        else if (c == ' ')
        {
            encoded += "%20";
        }
        else
        {
            char buf[5];
            snprintf(buf, sizeof(buf), "%%%02X", (unsigned char)c);
            encoded += buf;
        }
    }
    return encoded;
}
// ==========================================
// 4. GEOCODING, TANKERKÖNIG & ICS-KALENDER
// ==========================================
bool lookupCityCoordinates(const String &cityName, String &outMsg)
{
    if (isNetworkBusy)
    {
        outMsg = "Busy...";
        return false;
    }
    BusyGuard guard(isNetworkBusy);
    if (WiFi.status() != WL_CONNECTED)
    {
        outMsg = "No WiFi!";
        return false;
    }
    char host[32];
    snprintf(host, sizeof(host), "geocoding-api.%s", "open-meteo.com");
    const char *apiLang = (appCfg.lang_idx == LANG_EN) ? "en" : ((appCfg.lang_idx == LANG_ES) ? "es" : "de");
    String uri = "/v1/search?name=" + urlEncode(cityName) + "&count=1&language=" + String(apiLang) + "&format=json";
    String payload;
    if (!performHttpsGet(host, uri.c_str(), payload))
    {
        outMsg = "Connection / Timeout Error.";
        return false;
    }
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok || doc["results"].size() == 0)
    {
        outMsg = tr(appCfg.lang_idx, STR_CITY_NOT_FOUND);
        return false;
    }
    float lat = doc["results"][0]["latitude"] | 0.0f;
    float lon = doc["results"][0]["longitude"] | 0.0f;
    const char *foundName = doc["results"][0]["name"] | cityName.c_str();
    const char *country = doc["results"][0]["country"] | "";
    if (!isfinite(lat) || !isfinite(lon) || (lat == 0.0f && lon == 0.0f))
    {
        outMsg = "Invalid coordinates.";
        return false;
    }
    appCfg.city = String(foundName);
    appCfg.lat = String(lat, 4);
    appCfg.lon = String(lon, 4);
    char msgBuf[112];
    snprintf(msgBuf, sizeof(msgBuf), "OK: %s (%s) -> Lat: %s | Lon: %s",
             foundName, country, appCfg.lat.c_str(), appCfg.lon.c_str());
    outMsg = String(msgBuf);
    return true;
}
static const char *formatFuelLabel(const String &fuelType)
{
    if (fuelType == "e5")
        return appCfg.large_text_mode ? "E05" : "E5";
    if (fuelType == "e10")
        return appCfg.large_text_mode ? "E10" : "E10";
    return appCfg.large_text_mode ? "DSL" : "Diesel";
}
void searchNearbyStations()
{
    if (isNetworkBusy)
        return;
    BusyGuard guard(isNetworkBusy);
    if (WiFi.status() != WL_CONNECTED)
    {
        lv_label_set_text(lbl_tk_status, "No WiFi!");
        return;
    }
    if (appCfg.tk_key.length() < 10 || appCfg.tk_key.startsWith("DEIN_"))
    {
        lv_label_set_text(lbl_tk_status, "Missing API-Key in Secrets.h!");
        return;
    }
    lv_label_set_text(lbl_tk_status, tr(appCfg.lang_idx, STR_TK_SEARCHING));
    lv_timer_handler();
    char host[32];
    snprintf(host, sizeof(host), "creativecommons.%s", "tankerkoenig.de");
    char uri[256];
    int uriLen = snprintf(uri, sizeof(uri), "/json/list.php?lat=%s&lng=%s&rad=10&sort=dist&type=all&apikey=%s",
                          appCfg.lat.c_str(), appCfg.lon.c_str(), appCfg.tk_key.c_str());
    if (uriLen < 0 || uriLen >= (int)sizeof(uri))
        return;
    String payload;
    if (!performHttpsGet(host, uri, payload))
    {
        lv_label_set_text(lbl_tk_status, "Timeout / API Error");
        return;
    }
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok || !(doc["ok"] | false))
    {
        lv_label_set_text(lbl_tk_status, "API Error (check key/coords)");
        return;
    }
    JsonArray stations = doc["stations"];
    searchResultCount = 0;
    for (JsonObject st : stations)
    {
        if (searchResultCount >= 6)
            break;
        searchResults[searchResultCount].id = String(st["id"] | "");
        searchResults[searchResultCount].brand = String(st["brand"] | "");
        searchResults[searchResultCount].name = String(st["name"] | "");
        searchResults[searchResultCount].place = String(st["place"] | "");
        searchResults[searchResultCount].dist = st["dist"] | 0.0f;
        String btnTxt = searchResults[searchResultCount].brand;
        if (btnTxt.length() == 0)
            btnTxt = searchResults[searchResultCount].name;
        btnTxt += " (" + searchResults[searchResultCount].place + ", " + String(searchResults[searchResultCount].dist, 1) + " km)";
        lv_label_set_text(lbl_found[searchResultCount], btnTxt.c_str());
        lv_obj_set_hidden(btn_found[searchResultCount], false);
        searchResultCount++;
    }
    for (int i = searchResultCount; i < 6; i++)
    {
        lv_obj_set_hidden(btn_found[i], true);
    }
    char msg[64];
    snprintf(msg, sizeof(msg), tr(appCfg.lang_idx, STR_TK_FOUND_FMT), searchResultCount);
    lv_label_set_text(lbl_tk_status, msg);
}
void fetchFuelPrices()
{
    String idsParam = "";
    int count = 0;
    for (int i = 0; i < 2; i++)
    {
        if (appCfg.stations[i].id.length() > 5)
        {
            if (count > 0)
                idsParam += ",";
            idsParam += appCfg.stations[i].id;
            count++;
            lv_label_set_text(lbl_st_name[i], appCfg.stations[i].name.c_str());
        }
        else
        {
            lv_label_set_text(lbl_st_name[i], tr(appCfg.lang_idx, STR_UNASSIGNED));
            lv_label_set_text(lbl_st_price1[i], "");
            lv_label_set_text(lbl_st_price2[i], "");
        }
    }
    if (count == 0 || WiFi.status() != WL_CONNECTED || appCfg.tk_key.startsWith("DEIN_"))
        return;
    char host[32];
    snprintf(host, sizeof(host), "creativecommons.%s", "tankerkoenig.de");
    char uri[256];
    int uriLen = snprintf(uri, sizeof(uri), "/json/prices.php?ids=%s&apikey=%s",
                          idsParam.c_str(), appCfg.tk_key.c_str());
    if (uriLen < 0 || uriLen >= (int)sizeof(uri))
        return;
    String payload;
    if (!performHttpsGet(host, uri, payload))
        return;
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok || !(doc["ok"] | false))
        return;
    JsonObject prices = doc["prices"];
    const char *f1Label = formatFuelLabel(appCfg.fuel1);
    const char *f2Label = formatFuelLabel(appCfg.fuel2);
    float p1Vals[2] = {99.0f, 99.0f};
    float p2Vals[2] = {99.0f, 99.0f};
    bool isOpen[2] = {false, false};
    float minP1 = 99.0f;
    for (int i = 0; i < 2; i++)
    {
        String id = appCfg.stations[i].id;
        if (id.length() > 5 && !prices[id].isNull())
        {
            const char *status = prices[id]["status"] | "closed";
            if (strcmp(status, "open") == 0)
            {
                isOpen[i] = true;
                float p1 = prices[id][appCfg.fuel1] | 0.0f;
                float p2 = prices[id][appCfg.fuel2] | 0.0f;
                if (isfinite(p1) && p1 > 0.1f)
                {
                    p1Vals[i] = p1;
                    if (p1 < minP1)
                        minP1 = p1;
                }
                if (isfinite(p2) && p2 > 0.1f)
                {
                    p2Vals[i] = p2;
                }
            }
        }
    }
    for (int i = 0; i < 2; i++)
    {
        String id = appCfg.stations[i].id;
        if (id.length() <= 5)
            continue;
        if (isOpen[i])
        {
            bool isCheapest = (minP1 < 90.0f && fabs(p1Vals[i] - minP1) < 0.0005f);
            String titleStr = isCheapest ? ("* " + appCfg.stations[i].name) : appCfg.stations[i].name;
            lv_label_set_text(lbl_st_name[i], titleStr.c_str());
            char b1[32], b2[32];
            if (p1Vals[i] < 90.0f)
                snprintf(b1, sizeof(b1), "%s: %.3f", f1Label, p1Vals[i]);
            else
                snprintf(b1, sizeof(b1), "%s: ---", f1Label);
            if (p2Vals[i] < 90.0f)
                snprintf(b2, sizeof(b2), "%s: %.3f", f2Label, p2Vals[i]);
            else
                snprintf(b2, sizeof(b2), "%s: ---", f2Label);
            lv_label_set_text(lbl_st_price1[i], b1);
            lv_label_set_text(lbl_st_price2[i], b2);
            if (isCheapest)
            {
                lv_obj_set_style_text_color(lbl_st_name[i], lv_color_hex(0x22C55E), 0);
                lv_obj_set_style_text_color(lbl_st_price1[i], lv_color_hex(0x22C55E), 0);
            }
        }
        else
        {
            lv_label_set_text(lbl_st_name[i], appCfg.stations[i].name.c_str());
            lv_label_set_text(lbl_st_price1[i], tr(appCfg.lang_idx, STR_CLOSED));
            lv_label_set_text(lbl_st_price2[i], "");
        }
    }
}
static String sanitizeGermanUmlauts(String txt)
{
    txt.replace("ä", "ae");
    txt.replace("Ä", "Ae");
    txt.replace("ö", "oe");
    txt.replace("Ö", "Oe");
    txt.replace("ü", "ue");
    txt.replace("Ü", "Ue");
    txt.replace("ß", "ss");
    return txt;
}
static bool isValidYyyymmdd(const String &s)
{
    if (s.length() != 8)
        return false;
    for (int i = 0; i < 8; i++)
    {
        if (!isdigit((unsigned char)s.charAt(i)))
            return false;
    }
    return true;
}
static String formatIcsDateLabel(const String &yyyymmdd, const String &todayStr, const String &tomorrowStr)
{
    if (yyyymmdd == todayStr)
        return String(tr(appCfg.lang_idx, STR_TODAY));
    if (yyyymmdd == tomorrowStr)
        return String(tr(appCfg.lang_idx, STR_TOMORROW));
    if (!isValidYyyymmdd(yyyymmdd))
        return yyyymmdd;
    int y = yyyymmdd.substring(0, 4).toInt();
    int m = yyyymmdd.substring(4, 6).toInt();
    int d = yyyymmdd.substring(6, 8).toInt();
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int yCalc = y;
    if (m < 3)
        yCalc -= 1;
    int w = (yCalc + yCalc / 4 - yCalc / 100 + yCalc / 400 + t[m - 1] + d) % 7;
    char buf[36];
    snprintf(buf, sizeof(buf), "%s, %02d.%02d.", trWday(appCfg.lang_idx, w), d, m);
    return String(buf);
}
void fetchTrashCalendar()
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 10))
    {
        lv_label_set_text(lbl_trash, tr(appCfg.lang_idx, STR_TRASH_LOADING));
        return;
    }
    int curYear = timeinfo.tm_year + 1900;
    char todayBuf[36];
    snprintf(todayBuf, sizeof(todayBuf), "%04d%02d%02d",
             curYear, timeinfo.tm_mon + 1, timeinfo.tm_mday);
    String todayStr = String(todayBuf);
    time_t tomorrowEpoch = mktime(&timeinfo) + 86400;
    struct tm tomorrowTm;
    localtime_r(&tomorrowEpoch, &tomorrowTm);
    char tomorrowBuf[36];
    snprintf(tomorrowBuf, sizeof(tomorrowBuf), "%04d%02d%02d",
             tomorrowTm.tm_year + 1900, tomorrowTm.tm_mon + 1, tomorrowTm.tm_mday);
    String tomorrowStr = String(tomorrowBuf);
    String nextDate = "99999999";
    String nextSummary = "";
    int yearsToScan[2] = {curYear, curYear + 1};
    for (int yIdx = 0; yIdx < 2; yIdx++)
    {
        esp_task_wdt_reset();
        char icsPath[64];
        snprintf(icsPath, sizeof(icsPath), "/Calender_%04d.ics", yearsToScan[yIdx]);
        if (!LittleFS.exists(icsPath))
            continue;
        File f = LittleFS.open(icsPath, "r");
        if (!f || f.isDirectory())
        {
            if (f)
                f.close();
            continue;
        }
        String curEventDate = "";
        String curEventSummary = "";
        bool inEvent = false;
        char lineBuf[192];
        uint16_t lineGuard = 0;
        while (f.available() && lineGuard < 5000)
        {
            lineGuard++;
            size_t len = f.readBytesUntil('\n', lineBuf, sizeof(lineBuf) - 1);
            lineBuf[len] = '\0';
            if (len == sizeof(lineBuf) - 1 && lineBuf[len - 1] != '\r')
            {
                while (f.available() && f.read() != '\n')
                {
                }
            }
            String line = String(lineBuf);
            line.trim();
            if (line == "BEGIN:VEVENT")
            {
                inEvent = true;
                curEventDate = "";
                curEventSummary = "";
            }
            else if (line == "END:VEVENT")
            {
                if (inEvent && isValidYyyymmdd(curEventDate) && curEventDate >= todayStr && curEventSummary.length() > 0)
                {
                    if (curEventDate < nextDate)
                    {
                        nextDate = curEventDate;
                        nextSummary = curEventSummary;
                    }
                    else if (curEventDate == nextDate)
                    {
                        if (nextSummary.indexOf(curEventSummary) == -1 && nextSummary.length() < 96)
                        {
                            nextSummary += " + " + curEventSummary;
                        }
                    }
                }
                inEvent = false;
            }
            else if (inEvent)
            {
                if (line.startsWith("DTSTART"))
                {
                    int colonIdx = line.indexOf(':');
                    if (colonIdx != -1 && line.length() >= (size_t)(colonIdx + 9))
                    {
                        curEventDate = line.substring(colonIdx + 1, colonIdx + 9);
                    }
                }
                else if (line.startsWith("SUMMARY:"))
                {
                    curEventSummary = sanitizeGermanUmlauts(line.substring(8));
                    curEventSummary.trim();
                }
            }
        }
        f.close();
        if (nextDate != "99999999")
            break;
    }
    if (nextDate != "99999999" && nextSummary.length() > 0)
    {
        String dateLabel = formatIcsDateLabel(nextDate, todayStr, tomorrowStr);
        String bannerTxt = String(tr(appCfg.lang_idx, STR_TRASH_PICKUP)) + " (" + dateLabel + "): " + nextSummary;
        lv_label_set_text(lbl_trash, bannerTxt.c_str());
        if (nextDate == todayStr || nextDate == tomorrowStr)
        {
            lv_obj_set_style_bg_color(card_trash, lv_color_hex(0xFACC15), 0); // Sonnengelb
            lv_obj_set_style_text_color(lbl_trash, lv_color_hex(0x0F172A), 0);
        }
        else
        {
            lv_obj_set_style_bg_color(card_trash, lv_color_hex(0x7DD3FC), 0); // Hellblau
            lv_obj_set_style_text_color(lbl_trash, lv_color_hex(0x0F172A), 0);
        }
    }
    else
    {
        lv_obj_set_style_bg_color(card_trash, lv_color_hex(0x7DD3FC), 0);
        lv_label_set_text(lbl_trash, tr(appCfg.lang_idx, STR_TRASH_NONE));
        lv_obj_set_style_text_color(lbl_trash, lv_color_hex(0x0F172A), 0);
    }
}
void fetchWeatherAlerts()
{
    if (WiFi.status() != WL_CONNECTED)
        return;
    char host[32];
    snprintf(host, sizeof(host), "api.%s", "brightsky.dev");
    char uri[128];
    snprintf(uri, sizeof(uri), "/alerts?lat=%s&lon=%s", appCfg.lat.c_str(), appCfg.lon.c_str());
    String payload;
    if (!performHttpsGet(host, uri, payload))
        return;
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok)
        return;
    JsonArray alerts = doc["alerts"];
    if (alerts.size() > 0)
    {
        const char *headline = (appCfg.lang_idx == LANG_DE)
                                   ? (alerts[0]["headline_de"] | alerts[0]["headline_en"] | "Wetterwarnung")
                                   : (alerts[0]["headline_en"] | alerts[0]["headline_de"] | "Weather Alert");
        const char *severity = alerts[0]["severity"] | "minor";
        uint32_t bgCol = 0xCA8A04;
        if (strcmp(severity, "moderate") == 0)
            bgCol = 0xEA580C;
        else if (strcmp(severity, "severe") == 0 || strcmp(severity, "extreme") == 0)
            bgCol = 0xDC2626;
        lv_obj_set_style_bg_color(card_alert, lv_color_hex(bgCol), 0);
        setDwdMarqueeText(lbl_alert, headline);
        lv_obj_set_style_text_color(lbl_alert, lv_color_hex(0xFFFFFF), 0);
    }
    else
    {
        lv_obj_set_style_bg_color(card_alert, lv_color_hex(0x166534), 0);
        setDwdMarqueeText(lbl_alert, tr(appCfg.lang_idx, STR_DWD_NONE));
        lv_obj_set_style_text_color(lbl_alert, lv_color_hex(0xDCFCE7), 0);
    }
}
void fetchAirQuality(int &outAqi, float &outUv)
{
    outAqi = -1;
    outUv = -1.0f;
    if (WiFi.status() != WL_CONNECTED)
        return;
    char host[40];
    snprintf(host, sizeof(host), "air-quality-api.%s", "open-meteo.com");
    char uri[256];
    snprintf(uri, sizeof(uri),
             "/v1/air-quality?latitude=%s&longitude=%s&current=european_aqi,uv_index",
             appCfg.lat.c_str(), appCfg.lon.c_str());
    String payload;
    if (!performHttpsGet(host, uri, payload))
        return;
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok)
        return;
    outAqi = doc["current"]["european_aqi"] | -1;
    outUv = doc["current"]["uv_index"] | -1.0f;
    if (!isfinite(outUv))
        outUv = -1.0f;
}
// ==========================================
// 5. WETTER-ABRUF, SONNENZEITEN & 120H-CACHE
// ==========================================
static void getWeatherStyle(int code, const char *&outText, uint32_t &outColor)
{
    uint8_t l = appCfg.lang_idx;
    if (code == 0)
    {
        outText = tr(l, STR_W_CLEAR);
        outColor = 0xFBBF24;
        return;
    }
    if (code >= 1 && code <= 3)
    {
        outText = tr(l, STR_W_PARTLY_CLOUDY);
        outColor = 0x60A5FA;
        return;
    }
    if (code == 45 || code == 48)
    {
        outText = tr(l, STR_W_FOG);
        outColor = 0x94A3B8;
        return;
    }
    if (code >= 51 && code <= 55)
    {
        outText = tr(l, STR_W_DRIZZLE);
        outColor = 0x38BDF8;
        return;
    }
    if (code == 56 || code == 57)
    {
        outText = tr(l, STR_W_FREEZING_DRIZZLE);
        outColor = 0x67E8F9;
        return;
    }
    if (code >= 61 && code <= 65)
    {
        outText = tr(l, STR_W_RAIN);
        outColor = 0x0EA5E9;
        return;
    }
    if (code == 66 || code == 67)
    {
        outText = tr(l, STR_W_FREEZING_RAIN);
        outColor = 0x7DD3FC;
        return;
    }
    if (code >= 71 && code <= 75)
    {
        outText = tr(l, STR_W_SNOW);
        outColor = 0xE0F2FE;
        return;
    }
    if (code == 77)
    {
        outText = tr(l, STR_W_SNOW_GRAIN);
        outColor = 0xE0F2FE;
        return;
    }
    if (code >= 80 && code <= 82)
    {
        outText = tr(l, STR_W_SHOWERS);
        outColor = 0x0284C7;
        return;
    }
    if (code == 85 || code == 86)
    {
        outText = tr(l, STR_W_SNOW_SHOWERS);
        outColor = 0xBAE6FD;
        return;
    }
    if (code == 95)
    {
        outText = tr(l, STR_W_THUNDERSTORM);
        outColor = 0xC084FC;
        return;
    }
    if (code == 96 || code == 99)
    {
        outText = tr(l, STR_W_THUNDERSTORM_HAIL);
        outColor = 0xC084FC;
        return;
    }
    outText = tr(l, STR_W_UNKNOWN);
    outColor = 0x94A3B8;
}
void fetchAllData()
{
    if (isNetworkBusy)
        return;
    BusyGuard guard(isNetworkBusy);
    updateBatteryLabel();
    updateEnv3Sensor();
    lv_label_set_text(lbl_city_header, appCfg.city.c_str());
    fetchTrashCalendar();
    if (WiFi.status() != WL_CONNECTED)
    {
        lv_label_set_text(lbl_status, "WiFi...");
        return;
    }
    lv_label_set_text(lbl_status, tr(appCfg.lang_idx, STR_UPDATING));
    lv_timer_handler();
    fetchFuelPrices();
    fetchWeatherAlerts();
    int curAqi = -1;
    float curUv = -1.0f;
    fetchAirQuality(curAqi, curUv);
    char host[32];
    snprintf(host, sizeof(host), "api.%s", "open-meteo.com");
    char uri[512];
    int uriLen = snprintf(uri, sizeof(uri),
                          "/v1/forecast?latitude=%s&longitude=%s"
                          "&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m,surface_pressure"
                          "&hourly=temperature_2m,precipitation_probability,precipitation,surface_pressure"
                          "&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset"
                          "&timezone=Europe%%2FBerlin&forecast_days=5",
                          appCfg.lat.c_str(), appCfg.lon.c_str());
    if (uriLen < 0 || uriLen >= (int)sizeof(uri))
        return;
    String payload;
    if (!performHttpsGet(host, uri, payload))
    {
        lv_label_set_text(lbl_status, "Timeout / Offline");
        return;
    }
    JsonDocument doc;
    if (deserializeJson(doc, payload) != DeserializationError::Ok)
    {
        lv_label_set_text(lbl_status, "JSON Error");
        return;
    }
    if (doc["daily"]["time"].size() < 5 || doc["hourly"]["temperature_2m"].size() < 24)
    {
        lv_label_set_text(lbl_status, "Incomplete Data");
        return;
    }
    initialFetchDone = true;
    uint8_t l = appCfg.lang_idx;
    float curTemp = doc["current"]["temperature_2m"] | 0.0f;
    float appTemp = doc["current"]["apparent_temperature"] | 0.0f;
    int humidity = doc["current"]["relative_humidity_2m"] | 0;
    float wind = doc["current"]["wind_speed_10m"] | 0.0f;
    float curPress = doc["current"]["surface_pressure"] | 1013.0f;
    int curCode = doc["current"]["weather_code"] | 0;
    const char *curTime = doc["current"]["time"] | "";
    if (!isfinite(curTemp))
        curTemp = 0.0f;
    if (!isfinite(appTemp))
        appTemp = curTemp;
    if (!isfinite(wind))
        wind = 0.0f;
    if (!isfinite(curPress))
        curPress = 1013.0f;
    const char *wDesc = "";
    uint32_t wCol = 0xFFFFFF;
    getWeatherStyle(curCode, wDesc, wCol);
    drawWeatherIcon(icon_cur_container, curCode, 1.15f);
    if (compact_weather_icon)
        drawWeatherIcon(compact_weather_icon, curCode, 2.0f);
    char buf[32];
    snprintf(buf, sizeof(buf), "%.1f C", curTemp);
    lv_label_set_text(lbl_cur_temp, buf);
    lv_obj_set_style_text_color(lbl_cur_temp, lv_color_hex(wCol), 0);
    lv_label_set_text(lbl_cur_desc, wDesc);
    for (int i = 0; i < 5; i++)
    {
        const char *dateStr = doc["daily"]["time"][i] | "2026-01-01";
        int dCode = doc["daily"]["weather_code"][i] | 0;
        float tMax = doc["daily"]["temperature_2m_max"][i] | 0.0f;
        float tMin = doc["daily"]["temperature_2m_min"][i] | 0.0f;
        if (!isfinite(tMax))
            tMax = 0.0f;
        if (!isfinite(tMin))
            tMin = 0.0f;
        const char *wName = getWeekdayName(dateStr, i);
        snprintf(dayLabels5d[i], sizeof(dayLabels5d[i]), "%s", wName);
        lv_label_set_text(lbl_day_name[i], wName);
        drawWeatherIcon(icon_day_container[i], dCode, 0.85f);
        char tempBuf[32];
        snprintf(tempBuf, sizeof(tempBuf), "%.0f / %.0f C", tMax, tMin);
        lv_label_set_text(lbl_day_temp[i], tempBuf);
    }
    const char *srRaw = doc["daily"]["sunrise"][0] | "";
    const char *ssRaw = doc["daily"]["sunset"][0] | "";
    char sunBuf[32] = "--:-- - --:--";
    if (strlen(srRaw) >= 16 && strlen(ssRaw) >= 16)
    {
        snprintf(sunBuf, sizeof(sunBuf), "%.5s - %.5s", srRaw + 11, ssRaw + 11);
    }
    int totalHours = doc["hourly"]["temperature_2m"].size();
    if (totalHours > 120)
        totalHours = 120;
    bool hasHourlyPress = (doc["hourly"]["surface_pressure"].size() >= 24);
    bool hasHourlyRain = (doc["hourly"]["precipitation_probability"].size() >= (size_t)totalHours);
    bool hasHourlyMm = (doc["hourly"]["precipitation"].size() >= (size_t)totalHours);
    float todayPress[24];
    for (int h = 0; h < 120; h++)
    {
        if (h < totalHours)
        {
            float tVal = doc["hourly"]["temperature_2m"][h] | curTemp;
            int rVal = hasHourlyRain ? (doc["hourly"]["precipitation_probability"][h] | 0) : 0;
            float mmVal = hasHourlyMm ? (doc["hourly"]["precipitation"][h] | 0.0f) : 0.0f;
            if (rVal == 0 && isfinite(mmVal) && mmVal > 0.0f)
            {
                if (mmVal >= 1.0f)
                    rVal = 85;
                else if (mmVal >= 0.3f)
                    rVal = 60;
                else
                    rVal = 35;
            }
            if (!isfinite(tVal))
                tVal = curTemp;
            hourlyTemps5d[h] = tVal;
            hourlyRain5d[h] = constrain(rVal, 0, 100);
        }
        else
        {
            hourlyTemps5d[h] = curTemp;
            hourlyRain5d[h] = 0;
        }
        if (h < 24)
        {
            float pVal = hasHourlyPress ? (doc["hourly"]["surface_pressure"][h] | curPress) : curPress;
            todayPress[h] = isfinite(pVal) ? pVal : curPress;
        }
    }
    int curHour = (strlen(curTime) >= 13) ? atoi(curTime + 11) : 0;
    if (curHour < 0 || curHour > 23)
        curHour = 0;
    int targetHour = (curHour + 3 < 24) ? (curHour + 3) : 23;
    float tempDiff3h = hourlyTemps5d[targetHour] - curTemp;
    float pressDiff3h = todayPress[targetHour] - curPress;
    const char *tempTrend = tr(l, STR_TREND_STABLE);
    if (tempDiff3h >= 0.8f)
        tempTrend = tr(l, STR_TREND_RISING);
    else if (tempDiff3h <= -0.8f)
        tempTrend = tr(l, STR_TREND_FALLING);
    const char *pressTrend = tr(l, STR_TREND_STABLE);
    if (pressDiff3h >= 1.2f)
        pressTrend = tr(l, STR_PRESS_IMPROVING);
    else if (pressDiff3h <= -1.2f)
        pressTrend = tr(l, STR_PRESS_UNSETTLED);
    char aqiUvBuf[48];
    if (curAqi >= 0 && curUv >= 0.0f)
    {
        snprintf(aqiUvBuf, sizeof(aqiUvBuf), "AQI: %d | UV: %.1f", curAqi, curUv);
    }
    else
    {
        snprintf(aqiUvBuf, sizeof(aqiUvBuf), "%.0f hPa (%s)", curPress, pressTrend);
    }
    char detailBuf[220];
    snprintf(detailBuf, sizeof(detailBuf),
             "%s: %.1f C | %s: %d%% | %s: %.0f km/h\n"
             "%s: %+.1f C (%s) | %s\n"
             "%s: %s %s | %.0f hPa (%s)",
             tr(l, STR_FEELS_LIKE), appTemp, tr(l, STR_HUMIDITY), humidity, tr(l, STR_WIND), wind,
             tr(l, STR_TREND_3H), tempDiff3h, tempTrend, aqiUvBuf,
             tr(l, STR_SUN), sunBuf, tr(l, STR_CLOCK_UNIT), curPress, pressTrend);
    lv_label_set_text(lbl_cur_details, detailBuf);
    selectChartDay(selectedChartDay);
    char statusBuf[32];
    if (strlen(curTime) >= 16)
    {
        snprintf(statusBuf, sizeof(statusBuf), tr(l, STR_UPDATED_AT), curTime + 11);
    }
    else
    {
        snprintf(statusBuf, sizeof(statusBuf), "%s", tr(l, STR_NOW));
    }
    lv_label_set_text(lbl_status, statusBuf);
    syncCompactDashboard();
}