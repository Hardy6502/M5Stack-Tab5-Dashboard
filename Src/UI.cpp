#include "Config.h"
#include <M5Unified.h>
#include <WiFi.h>
#include <LittleFS.h>
#include <esp_task_wdt.h>
#include <time.h>

#if __has_include("esp_hosted.h")
#include "esp_hosted.h"
#define HAS_ESP_HOSTED 1
#endif

// ==========================================
// 1. FÜNF FARBPALETTEN (THEMES)
// ==========================================
const ThemePalette THEMES[5] = {
    {"Midnight Slate", 0x0F131C, 0x1B2232, 0x2D384E, 0xFFFFFF, 0x94A3B8, 0x38BDF8, 0xFBBF24},
    {"AMOLED Black", 0x000000, 0x121417, 0x262A30, 0xF8FAFC, 0x9CA3AF, 0x10B981, 0x06B6D4},
    {"Warm Espresso", 0x1A1310, 0x291E19, 0x45332B, 0xFDF6EC, 0xC7B299, 0xF59E0B, 0xEA580C},
    {"Nordic Frost", 0xF1F5F9, 0xFFFFFF, 0xCBD5E1, 0x0F172A, 0x475569, 0x0284C7, 0xEA580C},
    {"Summer Breeze", 0xFEF9E7, 0xFFFFFF, 0xFDE68A, 0x1E293B, 0x64748B, 0x0EA5E9, 0xF97316}};

// ==========================================
// 2. UI-OBJEKTE (SCREENS & WIDGETS)
// ==========================================
// Die Bildschirme werden zentral ueber lv_obj_t-Zeiger verwaltet, damit
// andere Module (z. B. Network.cpp) Daten aktualisieren koennen.
// scr_main: normale und grosse Ansicht, scr_compact: kompakte Uebersicht,
// scr_setup: Einstellungsbildschirm.
lv_obj_t *scr_main;
lv_obj_t *scr_setup;
lv_obj_t *scr_compact;
// Objekte der kompakten Statuszeile und der linken Wetter-/Forecast-Spalte.
lv_obj_t *compact_city;
lv_obj_t *compact_clock;
lv_obj_t *compact_status;
lv_obj_t *compact_battery;
lv_obj_t *compact_weather_icon;
lv_obj_t *compact_weather_temp;
lv_obj_t *compact_weather_desc;
lv_obj_t *compact_weather_details;
lv_obj_t *compact_indoor_env;
lv_obj_t *compact_alert;
lv_obj_t *compact_trash;
lv_obj_t *compact_fuel_title;
lv_obj_t *compact_fuel_name[2];
lv_obj_t *compact_fuel_price1[2];
lv_obj_t *compact_fuel_price2[2];
lv_obj_t *compact_alert_card;
lv_obj_t *compact_trash_card;

lv_obj_t *lbl_city_header;
lv_obj_t *lbl_clock;
lv_obj_t *lbl_battery;
lv_obj_t *lbl_status;
lv_obj_t *btn_cam;
lv_obj_t *lbl_btn_cam;
lv_obj_t *lbl_btn_night;
lv_obj_t *lbl_btn_refresh;
lv_obj_t *lbl_btn_setup;

lv_obj_t *card_current;
lv_obj_t *lbl_cur_temp;
lv_obj_t *lbl_cur_desc;
lv_obj_t *lbl_indoor_env;
lv_obj_t *lbl_cur_details;
lv_obj_t *icon_cur_container;

lv_obj_t *card_alert;
lv_obj_t *lbl_alert;

lv_obj_t *card_trash;
lv_obj_t *lbl_trash;

lv_obj_t *card_fuel;
lv_obj_t *lbl_f_title;
lv_obj_t *lbl_st_name[2];
lv_obj_t *lbl_st_price1[2];
lv_obj_t *lbl_st_price2[2];

lv_obj_t *day_cards[5];
lv_obj_t *lbl_day_name[5];
lv_obj_t *icon_day_container[5];
lv_obj_t *lbl_day_temp[5];

lv_obj_t *card_chart;
lv_obj_t *chart_hourly;
lv_obj_t *line_now;
lv_chart_series_t *ser_temp;
lv_chart_series_t *ser_rain;
lv_obj_t *lbl_chart_range;
lv_obj_t *lbl_y_max;
lv_obj_t *lbl_y_mid;
lv_obj_t *lbl_y_min;
lv_obj_t *compact_card_forecast;
lv_obj_t *compact_chart_hourly;
lv_obj_t *compact_line_now;
lv_obj_t *compact_lbl_chart_range;
lv_obj_t *compact_lbl_temp_legend;
lv_obj_t *compact_lbl_rain_legend;
lv_obj_t *compact_lbl_y_max;
lv_obj_t *compact_lbl_y_mid;
lv_obj_t *compact_lbl_y_min;
lv_chart_series_t *compact_ser_temp;
lv_chart_series_t *compact_ser_rain;

lv_obj_t *ta_ssid;
lv_obj_t *ta_pass;
lv_obj_t *ta_city;
lv_obj_t *dd_theme;
lv_obj_t *dd_lang;
lv_obj_t *dd_dashboard;
lv_obj_t *lbl_coords_preview;
lv_obj_t *lbl_tab_screenshot;
lv_obj_t *sw_screenshot;
lv_obj_t *lbl_setup_msg;
lv_obj_t *kb_setup;

lv_obj_t *lbl_setup_title;
lv_obj_t *lbl_setup_cancel;
lv_obj_t *lbl_setup_save;
lv_obj_t *tv_setup;
lv_obj_t *sl_brightness_active;
lv_obj_t *sl_brightness_dim;
lv_obj_t *lbl_brightness_active;
lv_obj_t *lbl_brightness_dim;
lv_obj_t *dd_idle_dim_delay;
lv_obj_t *lbl_idle_dim_delay;
lv_obj_t *ta_night_start;
lv_obj_t *ta_night_end;
lv_obj_t *lbl_night_start;
lv_obj_t *lbl_night_end;
lv_obj_t *lbl_tab_ssid;
lv_obj_t *lbl_btn_wifi_scan;
lv_obj_t *lbl_tab_pass;
lv_obj_t *lbl_tab_city;
lv_obj_t *lbl_btn_search_city;
lv_obj_t *lbl_tab_theme;
lv_obj_t *lbl_tab_lang;
lv_obj_t *lbl_fuel1_hdr;
lv_obj_t *lbl_fuel2_hdr;
lv_obj_t *lbl_btn_tk_search;
lv_obj_t *lbl_btn_tk_clear;

lv_obj_t *btn_wifi_found[6];
lv_obj_t *lbl_wifi_found[6];
String foundWifiSsids[6];

lv_obj_t *dd_fuel1;
lv_obj_t *dd_fuel2;
lv_obj_t *lbl_tk_status;
lv_obj_t *lbl_selected_list;
lv_obj_t *btn_found[6];
lv_obj_t *lbl_found[6];

lv_obj_t *lbl_sys_left;
lv_obj_t *lbl_sys_right;
lv_obj_t *lbl_chart_temp_legend;
lv_obj_t *lbl_chart_rain_legend;

// Zentrale, manuell anpassbare Statusleistenwerte.
// Gleiche Objekt-Y-Werte reichen wegen verschiedener Fontmetriken nicht immer;
// alle Statusleisten-Container haben deshalb die gleiche Höhe und werden
// horizontal/vertikal in ihrem Container zentriert.
static constexpr lv_coord_t STATUS_BAR_Y = 18;
static constexpr lv_coord_t STATUS_BAR_HEIGHT = 36;

// Eigene zentrale Werte für die Setup-Kopfzeile.
// Diese Werte sind bewusst von der Dashboard-Statuszeile getrennt,
// weil Setup-Buttons eine eigene Hoehe und Ausrichtung haben.
static constexpr lv_coord_t SETUP_HEADER_Y = 18;
static constexpr lv_coord_t SETUP_HEADER_HEIGHT = 36;

// Gemeinsame Formatierung fuer Statusleisten-Textfelder. Die 36 px hohe
// Objektbox und Montserrat 20 sorgen fuer gleiche Grundpositionierung.
static void styleStatusLabel(lv_obj_t *obj)
{
    if (!obj)
        return;
    lv_obj_set_height(obj, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, 0);
    // Montserrat 20 wird in allen Statusleistenobjekten und Status-Buttonlabels
    // verwendet. Das Polster teilt die freie Hohe der 36 px hohen Leiste gleich auf.
    lv_obj_set_style_pad_top(obj, 8, 0);
    lv_obj_set_style_pad_bottom(obj, 8, 0);
}

static void styleCityLabel(lv_obj_t *obj)
{
    if (!obj)
        return;

    lv_obj_set_height(obj, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_font(obj, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_top(obj, 0, 0);
    lv_obj_set_style_pad_bottom(obj, 0, 0);
}

// Aktiviert bei zu langem oder in die Nachbarspalte hineinreichendem
// Stadtnamen eine zirkulaere Laufschrift. Kurze Namen bleiben geclippt.
static void updateCityMarquee(lv_obj_t *city, lv_coord_t neighbor_x)
{
    if (!city)
        return;

    lv_point_t text_size;
    const char *text = lv_label_get_text(city);
    const lv_font_t *font = lv_obj_get_style_text_font(city, LV_PART_MAIN);
    lv_text_get_size(&text_size, text, font, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);

    lv_coord_t city_x = lv_obj_get_x(city);
    lv_coord_t city_width = lv_obj_get_width(city);
    lv_coord_t text_right =
        city_x + (city_width + text_size.x) / 2;

    if (text_size.x > city_width ||
        (neighbor_x >= 0 && text_right > neighbor_x))
    {
        lv_label_set_long_mode(city, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
        lv_obj_set_style_anim_duration(city, 16000, LV_PART_MAIN);
    }
    else
    {
        lv_label_set_long_mode(city, LV_LABEL_LONG_MODE_CLIP);
    }
}

static void enableDwdMarquee(lv_obj_t *label)
{
    if (!label)
        return;

    lv_label_set_long_mode(label, LV_LABEL_LONG_MODE_SCROLL_CIRCULAR);
    lv_obj_set_style_anim_duration(label, 24000, LV_PART_MAIN);
}

// Setzt den DWD-Text mehrfach hintereinander, damit die Laufschrift auch
// bei Meldungen, die alleine in das Feld passen wuerden, aktiv bleibt.
void setDwdMarqueeText(lv_obj_t *label, const char *text)
{
    if (!label)
        return;

    if (!text)
        text = "";

    lv_label_set_text_fmt(label,
                          "   %s     •     %s     •     %s     •     %s     ",
                          text, text, text, text);
    enableDwdMarquee(label);
}

// ==========================================
// 3. LITTLEFS TREIBER FÜR PNG-ICONS
// ==========================================
// LVGL kann LittleFS ueber diese Callbacks als eigenes Laufwerk 'L:' nutzen.
// Die Routinen uebersetzen LVGL-Dateizugriffe auf die ESP32-LittleFS-API.
static void *fs_open_cb(lv_fs_drv_t *drv, const char *path, lv_fs_mode_t mode)
{
    (void)drv;
    const char *m = (mode == LV_FS_MODE_WR) ? "w" : "r";
    String fullPath = String(path);
    if (!fullPath.startsWith("/"))
    {
        fullPath = "/" + fullPath;
    }
    File f = LittleFS.open(fullPath, m);
    if (!f || f.isDirectory())
        return NULL;
    File *fp = new File(f);
    return (void *)fp;
}

static lv_fs_res_t fs_close_cb(lv_fs_drv_t *drv, void *file_p)
{
    (void)drv;
    File *fp = (File *)file_p;
    if (fp)
    {
        fp->close();
        delete fp;
    }
    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_read_cb(lv_fs_drv_t *drv, void *file_p, void *buf, uint32_t btr, uint32_t *br)
{
    (void)drv;
    File *fp = (File *)file_p;
    if (!fp || !br)
        return LV_FS_RES_INV_PARAM;
    *br = fp->read((uint8_t *)buf, btr);
    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_seek_cb(lv_fs_drv_t *drv, void *file_p, uint32_t pos, lv_fs_whence_t whence)
{
    (void)drv;
    File *fp = (File *)file_p;
    if (!fp)
        return LV_FS_RES_INV_PARAM;
    SeekMode sm = SeekSet;
    if (whence == LV_FS_SEEK_CUR)
        sm = SeekCur;
    else if (whence == LV_FS_SEEK_END)
        sm = SeekEnd;
    fp->seek(pos, sm);
    return LV_FS_RES_OK;
}

static lv_fs_res_t fs_tell_cb(lv_fs_drv_t *drv, void *file_p, uint32_t *pos_p)
{
    (void)drv;
    File *fp = (File *)file_p;
    if (!fp || !pos_p)
        return LV_FS_RES_INV_PARAM;
    *pos_p = fp->position();
    return LV_FS_RES_OK;
}

void initLvglLittleFsDriver()
{
    if (!LittleFS.begin(false))
    {
        if (!LittleFS.begin(true))
        {
            hasLittleFsIcons = false;
            return;
        }
    }
    static lv_fs_drv_t fs_drv;
    lv_fs_drv_init(&fs_drv);
    fs_drv.letter = 'L';
    fs_drv.open_cb = fs_open_cb;
    fs_drv.close_cb = fs_close_cb;
    fs_drv.read_cb = fs_read_cb;
    fs_drv.seek_cb = fs_seek_cb;
    fs_drv.tell_cb = fs_tell_cb;
    lv_fs_drv_register(&fs_drv);

    hasLittleFsIcons =
        LittleFS.exists("/clear.png") ||
        LittleFS.exists("/partly-cloudy.png") ||
        LittleFS.exists("/cloudy.png") ||
        LittleFS.exists("/fog.png") ||
        LittleFS.exists("/rain.png") ||
        LittleFS.exists("/snow.png") ||
        LittleFS.exists("/thunderstorm.png");
}

// ==========================================
// 4. WETTER-ICONS & LOKALISIERTE WOCHENTAGE
// ==========================================
const char *getWeekdayName(const char *dateStr, int index)
{
    if (index == 0)
        return tr(appCfg.lang_idx, STR_TODAY);
    int y, m, d;
    if (sscanf(dateStr, "%d-%d-%d", &y, &m, &d) == 3)
    {
        static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
        if (m < 3)
            y -= 1;
        int w = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
        return trWday(appCfg.lang_idx, w);
    }
    return tr(appCfg.lang_idx, STR_DAY_FALLBACK);
}

static const char *getAvailableWmoIcon(int code)
{
    const char *preferred = "cloudy.png";
    const char *fallback = "cloudy.png";

    switch (code)
    {
    case 0:
        preferred = "clear.png";
        fallback = "clear.png";
        break;
    case 1:
    case 2:
        preferred = "partly-cloudy.png";
        fallback = "cloudy.png";
        break;
    case 3:
        preferred = "cloudy.png";
        fallback = "cloudy.png";
        break;
    case 45:
    case 48:
        preferred = "fog.png";
        fallback = "cloudy.png";
        break;
    case 51:
    case 53:
    case 55:
        preferred = "drizzle.png";
        fallback = "rain.png";
        break;
    case 56:
    case 57:
        preferred = "freezing-drizzle.png";
        fallback = "rain.png";
        break;
    case 61:
    case 63:
    case 65:
        preferred = "rain.png";
        fallback = "rain.png";
        break;
    case 66:
    case 67:
        preferred = "freezing-rain.png";
        fallback = "rain.png";
        break;
    case 71:
    case 73:
    case 75:
        preferred = "snow.png";
        fallback = "snow.png";
        break;
    case 77:
        preferred = "snow-grains.png";
        fallback = "snow.png";
        break;
    case 80:
    case 81:
    case 82:
        preferred = "rain-showers.png";
        fallback = "rain.png";
        break;
    case 85:
    case 86:
        preferred = "snow-showers.png";
        fallback = "snow.png";
        break;
    case 95:
        preferred = "thunderstorm.png";
        fallback = "thunderstorm.png";
        break;
    case 96:
    case 99:
        preferred = "thunderstorm-hail.png";
        fallback = "thunderstorm.png";
        break;
    default:
        preferred = "cloudy.png";
        fallback = "cloudy.png";
        break;
    }

    if (LittleFS.exists(String("/") + preferred))
        return preferred;
    if (LittleFS.exists(String("/") + fallback))
        return fallback;
    return nullptr;
}

void drawWeatherIcon(lv_obj_t *parent, int code, float scale)
{
    lv_obj_clean(parent);
    lv_obj_set_style_bg_opa(parent, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(parent, 0, 0);

    if (hasLittleFsIcons)
    {
        const char *fname = getAvailableWmoIcon(code);
        if (fname)
        {
            lv_obj_t *img = lv_image_create(parent);
            String lvPath = String("L:/") + String(fname);
            lv_image_set_src(img, lvPath.c_str());
            lv_image_set_scale(img, (uint32_t)(256 * scale * 1.25f));

            uint8_t tIdx = (appCfg.theme_idx < 5) ? appCfg.theme_idx : 0;
            uint32_t iconTint = 0x7DD3FC;
            lv_opa_t tintOpa = LV_OPA_70;

            switch (tIdx)
            {
            case 0:
                iconTint = 0x7DD3FC;
                tintOpa = LV_OPA_70;
                break;
            case 1:
                iconTint = 0x6EE7B7;
                tintOpa = LV_OPA_80;
                break;
            case 2:
                iconTint = 0xFDE68A;
                tintOpa = LV_OPA_80;
                break;
            case 3:
                iconTint = 0x0369A1;
                tintOpa = LV_OPA_80;
                break;
            case 4:
                iconTint = 0xEA580C;
                tintOpa = LV_OPA_80;
                break;
            }

            lv_obj_set_style_image_recolor(img, lv_color_hex(iconTint), 0);
            lv_obj_set_style_image_recolor_opa(img, tintOpa, 0);
            lv_obj_center(img);
            return;
        }
    }

    auto s = [scale](int v) -> int
    { return (int)round(v * scale); };
    bool hasSun = (code == 0 || code == 1 || code == 2);
    bool hasCloud = (code >= 1 && code != 0);
    bool hasRain = ((code >= 51 && code <= 67) || (code >= 80 && code <= 82) || code >= 95);
    bool hasSnow = (code >= 71 && code <= 77);
    bool hasBolt = (code >= 95);
    bool isFog = (code == 45 || code == 48);

    if (hasSun)
    {
        lv_obj_t *sun = lv_obj_create(parent);
        int sunSize = hasCloud ? s(44) : s(62);
        lv_obj_set_size(sun, sunSize, sunSize);
        lv_obj_set_style_radius(sun, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(sun, lv_color_hex(0xFEF08A), 0);
        lv_obj_set_style_bg_grad_color(sun, lv_color_hex(0xEA580C), 0);
        lv_obj_set_style_bg_grad_dir(sun, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_border_color(sun, lv_color_hex(0xFDE047), 0);
        lv_obj_set_style_border_width(sun, s(2), 0);
        lv_obj_set_style_shadow_width(sun, s(20), 0);
        lv_obj_set_style_shadow_color(sun, lv_color_hex(0xF59E0B), 0);
        lv_obj_set_scrollable(sun, false);
        if (hasCloud)
            lv_obj_align(sun, LV_ALIGN_TOP_RIGHT, -s(8), s(4));
        else
            lv_obj_center(sun);
    }

    if (isFog)
    {
        for (int i = 0; i < 3; i++)
        {
            lv_obj_t *bar = lv_obj_create(parent);
            lv_obj_set_size(bar, s(72), s(9));
            lv_obj_set_style_radius(bar, 4, 0);
            lv_obj_set_style_bg_color(bar, lv_color_hex(0xE2E8F0), 0);
            lv_obj_set_style_bg_grad_color(bar, lv_color_hex(0x64748B), 0);
            lv_obj_set_style_bg_grad_dir(bar, LV_GRAD_DIR_VER, 0);
            lv_obj_set_style_border_width(bar, 0, 0);
            lv_obj_align(bar, LV_ALIGN_CENTER, 0, s(-14 + i * 14));
        }
        return;
    }

    if (hasCloud)
    {
        uint32_t topCol = (hasRain || hasBolt) ? 0xCBD5E1 : 0xFFFFFF;
        uint32_t botCol = (hasRain || hasBolt) ? 0x475569 : 0x94A3B8;

        auto styleCloudPart = [&](lv_obj_t *obj, int w, int h, int r, int ox, int oy, bool shadow)
        {
            lv_obj_set_size(obj, s(w), s(h));
            lv_obj_set_style_radius(obj, r == -1 ? LV_RADIUS_CIRCLE : s(r), 0);
            lv_obj_set_style_bg_color(obj, lv_color_hex(topCol), 0);
            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(botCol), 0);
            lv_obj_set_style_bg_grad_dir(obj, LV_GRAD_DIR_VER, 0);
            lv_obj_set_style_border_width(obj, 0, 0);
            lv_obj_set_scrollable(obj, false);
            if (shadow)
            {
                lv_obj_set_style_shadow_width(obj, s(14), 0);
                lv_obj_set_style_shadow_color(obj, lv_color_hex(0x090D16), 0);
                lv_obj_set_style_shadow_ofs_y(obj, s(5), 0);
            }
            lv_obj_align(obj, LV_ALIGN_CENTER, s(ox), s(oy));
        };
        lv_obj_t *cLeft = lv_obj_create(parent);
        styleCloudPart(cLeft, 40, 40, -1, -16, 4, false);
        lv_obj_t *cTop = lv_obj_create(parent);
        styleCloudPart(cTop, 48, 48, -1, 4, -5, false);
        lv_obj_t *cBase = lv_obj_create(parent);
        styleCloudPart(cBase, 78, 32, 16, 0, 10, true);
    }
    if (hasRain)
    {
        for (int i = 0; i < 3; i++)
        {
            lv_obj_t *drop = lv_obj_create(parent);
            lv_obj_set_size(drop, s(7), s(16));
            lv_obj_set_style_radius(drop, s(3), 0);
            lv_obj_set_style_bg_color(drop, lv_color_hex(0x7DD3FC), 0);
            lv_obj_set_style_bg_grad_color(drop, lv_color_hex(0x0284C7), 0);
            lv_obj_set_style_bg_grad_dir(drop, LV_GRAD_DIR_VER, 0);
            lv_obj_set_style_border_width(drop, 0, 0);
            lv_obj_align(drop, LV_ALIGN_CENTER, s(-20 + i * 20), s(32));
        }
    }
    if (hasSnow)
    {
        for (int i = 0; i < 3; i++)
        {
            lv_obj_t *flake = lv_obj_create(parent);
            lv_obj_set_size(flake, s(10), s(10));
            lv_obj_set_style_radius(flake, LV_RADIUS_CIRCLE, 0);
            lv_obj_set_style_bg_color(flake, lv_color_hex(0xFFFFFF), 0);
            lv_obj_set_style_border_width(flake, 0, 0);
            lv_obj_align(flake, LV_ALIGN_CENTER, s(-20 + i * 20), s(32));
        }
    }
    if (hasBolt)
    {
        lv_obj_t *bolt = lv_obj_create(parent);
        lv_obj_set_size(bolt, s(12), s(22));
        lv_obj_set_style_radius(bolt, 2, 0);
        lv_obj_set_style_bg_color(bolt, lv_color_hex(0xFEF08A), 0);
        lv_obj_set_style_bg_grad_color(bolt, lv_color_hex(0xCA8A04), 0);
        lv_obj_set_style_bg_grad_dir(bolt, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_border_width(bolt, 0, 0);
        lv_obj_align(bolt, LV_ALIGN_CENTER, 0, s(26));
    }
}
// ==========================================
// 5. INTERAKTIVES 24H-CHART, SPRACHE & THEME-ENGINE
// ==========================================
// Berechnet fuer die normale und kompakte Ansicht die Position der roten
// "jetzt"-Linie aus der lokalen Uhrzeit. Fuer andere Tage als heute wird
// die Linie ausgeblendet.
static void updateNowMarkerLine()
{
    if (!line_now && !compact_line_now)
        return;

    if (selectedChartDay != 0)
    {
        if (line_now)
            lv_obj_set_hidden(line_now, true);
        if (compact_line_now)
            lv_obj_set_hidden(compact_line_now, true);
        return;
    }

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 5))
    {
        if (line_now)
            lv_obj_set_hidden(line_now, true);
        if (compact_line_now)
            lv_obj_set_hidden(compact_line_now, true);
        return;
    }

    int curMinutes = timeinfo.tm_hour * 60 + timeinfo.tm_min;
    if (curMinutes > 1380)
        curMinutes = 1380;

    int xPos = 65 + (int)round((curMinutes / 1380.0f) * 645.0f);
    if (line_now)
    {
        lv_obj_set_pos(line_now, xPos, 42);
        lv_obj_set_hidden(line_now, false);
    }
    if (compact_line_now)
    {
        int compactX = 45 + (int)round((curMinutes / 1380.0f) * 430.0f);
        lv_obj_set_pos(compact_line_now, compactX, 38);
        lv_obj_set_hidden(compact_line_now, false);
    }
}

void selectChartDay(int dayIdx)
{
    if (dayIdx < 0 || dayIdx > 4)
        dayIdx = 0;
    selectedChartDay = dayIdx;

    uint8_t tIdx = (appCfg.theme_idx < 5) ? appCfg.theme_idx : 0;
    const ThemePalette &t = THEMES[tIdx];

    for (int i = 0; i < 5; i++)
    {
        if (!day_cards[i])
            continue;
        if (i == selectedChartDay)
        {
            lv_obj_set_style_border_color(day_cards[i], lv_color_hex(t.accent1), 0);
            lv_obj_set_style_border_width(day_cards[i], 3, 0);
        }
        else
        {
            lv_obj_set_style_border_color(day_cards[i], lv_color_hex(t.border_card), 0);
            lv_obj_set_style_border_width(day_cards[i], 2, 0);
        }
    }

    int offset = selectedChartDay * 24;
    float minChart = 100.0f, maxChart = -100.0f;
    int maxRain = 0;

    for (int h = 0; h < 24; h++)
    {
        float tVal = hourlyTemps5d[offset + h];
        int rVal = hourlyRain5d[offset + h];
        if (tVal < minChart)
            minChart = tVal;
        if (tVal > maxChart)
            maxChart = tVal;
        if (rVal > maxRain)
            maxRain = rVal;
    }

    int yMin = (int)floor(minChart) - 2;
    int yMax = (int)ceil(maxChart) + 2;
    int yMid = (yMin + yMax) / 2;

    lv_chart_set_range(chart_hourly, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax);
    lv_chart_set_range(chart_hourly, LV_CHART_AXIS_SECONDARY_Y, 0, 100);
    if (compact_chart_hourly)
    {
        lv_chart_set_range(compact_chart_hourly, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax);
        lv_chart_set_range(compact_chart_hourly, LV_CHART_AXIS_SECONDARY_Y, 0, 100);
    }

    lv_label_set_text_fmt(lbl_y_max, "%d C", yMax);
    lv_label_set_text_fmt(lbl_y_mid, "%d C", yMid);
    lv_label_set_text_fmt(lbl_y_min, "%d C", yMin);
    if (compact_lbl_y_max)
        lv_label_set_text_fmt(compact_lbl_y_max, "%d C", yMax);
    if (compact_lbl_y_mid)
        lv_label_set_text_fmt(compact_lbl_y_mid, "%d C", yMid);
    if (compact_lbl_y_min)
        lv_label_set_text_fmt(compact_lbl_y_min, "%d C", yMin);

    for (int h = 0; h < 24; h++)
    {
        lv_chart_set_value_by_id(chart_hourly, ser_temp, h, (int32_t)round(hourlyTemps5d[offset + h]));
        lv_chart_set_value_by_id(chart_hourly, ser_rain, h, hourlyRain5d[offset + h]);
        if (compact_chart_hourly)
        {
            lv_chart_set_value_by_id(compact_chart_hourly, compact_ser_temp, h, (int32_t)round(hourlyTemps5d[offset + h]));
            lv_chart_set_value_by_id(compact_chart_hourly, compact_ser_rain, h, hourlyRain5d[offset + h]);
        }
    }
    lv_chart_refresh(chart_hourly);
    if (compact_chart_hourly)
        lv_chart_refresh(compact_chart_hourly);

    lv_label_set_text_fmt(lbl_chart_range, "24h %s", dayLabels5d[selectedChartDay]);
    if (compact_lbl_chart_range)
        lv_label_set_text_fmt(compact_lbl_chart_range, "24h %s", dayLabels5d[selectedChartDay]);
    if (compact_lbl_temp_legend)
        lv_label_set_text_fmt(compact_lbl_temp_legend, LV_SYMBOL_MINUS " %s: %.1f - %.1f C",
                              tr(appCfg.lang_idx, STR_CHART_TEMPERATURE), minChart, maxChart);
    if (compact_lbl_rain_legend)
        lv_label_set_text_fmt(compact_lbl_rain_legend, LV_SYMBOL_MINUS " %s: %d%%",
                              tr(appCfg.lang_idx, STR_CHART_RAIN), maxRain);
    lv_label_set_text_fmt(lbl_chart_temp_legend, LV_SYMBOL_MINUS " %s: %.1f - %.1f C",
                          tr(appCfg.lang_idx, STR_CHART_TEMPERATURE), minChart, maxChart);
    lv_label_set_text_fmt(lbl_chart_rain_legend, LV_SYMBOL_MINUS " %s: %d%%",
                          tr(appCfg.lang_idx, STR_CHART_RAIN), maxRain);

    updateNowMarkerLine();
}

void updateScreenshotButtonVisibility()
{
    if (!btn_cam || !lbl_battery || !lbl_status)
        return;
    if (appCfg.enable_screenshot)
    {
        lv_obj_set_hidden(btn_cam, false);
        if (lbl_btn_cam)
            lv_label_set_text(lbl_btn_cam, "Cam");
        lv_obj_set_pos(lbl_battery, 485, STATUS_BAR_Y);
        lv_obj_set_pos(lbl_status, 585, STATUS_BAR_Y);
    }
    else
    {
        lv_obj_set_hidden(btn_cam, true);
        lv_obj_set_pos(lbl_battery, 565, STATUS_BAR_Y);
        lv_obj_set_pos(lbl_status, 665, STATUS_BAR_Y);
    }
}

// Aktualisiert alle lokalisierten, bereits erzeugten Beschriftungen.
// Neue Texte werden nach Spracheinstellung erneut aus Lang.h bezogen.
void applyActiveLanguage()
{
    uint8_t l = appCfg.lang_idx;
    if (lbl_btn_night)
        lv_label_set_text(lbl_btn_night, tr(l, STR_NIGHT_BTN));
    if (lbl_btn_refresh)
        lv_label_set_text(lbl_btn_refresh, tr(l, STR_UPDATE_BTN));
    if (lbl_btn_setup)
        lv_label_set_text(lbl_btn_setup, tr(l, STR_SETUP_BTN));
    if (lbl_f_title)
        lv_label_set_text(lbl_f_title, tr(l, STR_FUEL_TITLE));
    if (lbl_day_name[0])
    {
        snprintf(dayLabels5d[0], sizeof(dayLabels5d[0]), "%s", tr(l, STR_TODAY));
        lv_label_set_text(lbl_day_name[0], tr(l, STR_TODAY));
    }

    if (hasEnv3Sensor && lbl_indoor_env)
    {
        char inBuf[48];
        snprintf(inBuf, sizeof(inBuf), tr(l, STR_INDOOR_FMT), env3Temp, env3Hum);
        lv_label_set_text(lbl_indoor_env, inBuf);
        if (compact_indoor_env)
            lv_label_set_text(compact_indoor_env, inBuf);
    }

    if (lbl_setup_title)
        lv_label_set_text(lbl_setup_title, tr(l, STR_SETUP_TITLE));
    if (lbl_setup_cancel)
        lv_label_set_text(lbl_setup_cancel, tr(l, STR_CANCEL));
    if (lbl_setup_save)
        lv_label_set_text(lbl_setup_save, tr(l, STR_SAVE));
    if (lbl_chart_temp_legend)
        lv_label_set_text_fmt(lbl_chart_temp_legend, LV_SYMBOL_MINUS " %s", tr(l, STR_CHART_TEMPERATURE));
    if (lbl_chart_rain_legend)
        lv_label_set_text_fmt(lbl_chart_rain_legend, LV_SYMBOL_MINUS " %s", tr(l, STR_CHART_RAIN));
    if (lbl_brightness_active)
        lv_label_set_text(lbl_brightness_active, tr(l, STR_BRIGHTNESS_ACTIVE));
    if (lbl_brightness_dim)
        lv_label_set_text(lbl_brightness_dim, tr(l, STR_BRIGHTNESS_DIM));
    if (lbl_idle_dim_delay)
        lv_label_set_text(lbl_idle_dim_delay, tr(l, STR_IDLE_DIM_DELAY));
    if (lbl_night_start)
        lv_label_set_text(lbl_night_start, tr(l, STR_NIGHT_START));
    if (lbl_night_end)
        lv_label_set_text(lbl_night_end, tr(l, STR_NIGHT_END));
    if (tv_setup)
    {
        lv_obj_t *tab_bar = lv_tabview_get_tab_bar(tv_setup);
        if (tab_bar)
        {
            StringId tabIds[3] = {STR_TAB_WIFI, STR_TAB_FUEL, STR_TAB_SYS};
            for (uint32_t i = 0; i < 3; i++)
            {
                lv_obj_t *btn = lv_obj_get_child(tab_bar, i);
                if (btn)
                {
                    lv_obj_t *lbl = lv_obj_get_child(btn, 0);
                    if (lbl)
                        lv_label_set_text(lbl, tr(l, tabIds[i]));
                }
            }
        }
    }
    if (lbl_tab_ssid)
        lv_label_set_text(lbl_tab_ssid, tr(l, STR_LBL_SSID));
    if (lbl_btn_wifi_scan)
        lv_label_set_text(lbl_btn_wifi_scan, tr(l, STR_BTN_WIFI_SCAN));
    if (lbl_tab_pass)
        lv_label_set_text(lbl_tab_pass, tr(l, STR_LBL_PASS));
    if (lbl_tab_city)
        lv_label_set_text(lbl_tab_city, tr(l, STR_LBL_CITY));
    if (lbl_btn_search_city)
        lv_label_set_text(lbl_btn_search_city, tr(l, STR_BTN_SEARCH_CITY));
    if (lbl_tab_theme)
        lv_label_set_text(lbl_tab_theme, tr(l, STR_LBL_THEME));
    if (lbl_tab_lang)
        lv_label_set_text(lbl_tab_lang, tr(l, STR_LBL_LANG));
    if (lbl_tab_screenshot)
        lv_label_set_text(lbl_tab_screenshot, tr(l, STR_LBL_SCREENSHOT));

    if (lbl_fuel1_hdr)
        lv_label_set_text(lbl_fuel1_hdr, tr(l, STR_FUEL1_LBL));
    if (lbl_fuel2_hdr)
        lv_label_set_text(lbl_fuel2_hdr, tr(l, STR_FUEL2_LBL));
    if (lbl_btn_tk_search)
        lv_label_set_text(lbl_btn_tk_search, tr(l, STR_BTN_SEARCH_10KM));
    if (lbl_btn_tk_clear)
        lv_label_set_text(lbl_btn_tk_clear, tr(l, STR_BTN_CLEAR_LIST));
    if (lbl_tk_status)
        lv_label_set_text(lbl_tk_status, tr(l, STR_TK_PROMPT));
    updateSelectedStationsLabel();
    updateScreenshotButtonVisibility();
}

// Wendet Palette und Objektfarben auf normale, kompakte und Setup-Flächen
// sowie deren Karten, Diagramme und Statusobjekte an.
void applyActiveTheme()
{
    uint8_t idx = (appCfg.theme_idx < 5) ? appCfg.theme_idx : 0;
    const ThemePalette &t = THEMES[idx];

    lv_obj_set_style_bg_color(scr_main, lv_color_hex(t.bg_main), 0);
    lv_obj_set_style_bg_color(scr_setup, lv_color_hex(t.bg_main), 0);
    lv_obj_set_style_bg_color(scr_compact, lv_color_hex(t.bg_main), 0);

    lv_obj_set_style_text_color(lbl_city_header, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(lbl_clock, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(lbl_status, lv_color_hex(t.text_muted), 0);
    lv_obj_set_style_text_color(compact_city, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(compact_clock, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(compact_status, lv_color_hex(t.text_muted), 0);
    lv_obj_set_style_text_color(compact_battery, lv_color_hex(t.text_muted), 0);

    auto styleCard = [&](lv_obj_t *c)
    {
        if (!c)
            return;
        lv_obj_set_style_bg_color(c, lv_color_hex(t.bg_card), 0);
        lv_obj_set_style_border_color(c, lv_color_hex(t.border_card), 0);
    };

    styleCard(card_current);
    styleCard(card_fuel);
    styleCard(card_chart);
    if (compact_weather_temp)
        styleCard(lv_obj_get_parent(compact_weather_temp));
    if (compact_fuel_title)
        styleCard(lv_obj_get_parent(compact_fuel_title));
    if (compact_alert_card)
    {
        lv_obj_set_style_bg_color(compact_alert_card, lv_color_hex(t.bg_card), 0);
        lv_obj_set_style_border_color(compact_alert_card, lv_color_hex(t.border_card), 0);
        lv_obj_set_style_border_width(compact_alert_card, 2, 0);
    }
    if (compact_trash_card)
    {
        lv_obj_set_style_bg_color(compact_trash_card, lv_color_hex(t.bg_card), 0);
        lv_obj_set_style_border_color(compact_trash_card, lv_color_hex(t.border_card), 0);
        lv_obj_set_style_border_width(compact_trash_card, 2, 0);
    }
    lv_obj_set_style_text_color(compact_alert, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(compact_trash, lv_color_hex(t.text_main), 0);
    for (int i = 0; i < 5; i++)
    {
        styleCard(day_cards[i]);
        lv_obj_set_style_text_color(lbl_day_name[i], lv_color_hex(t.text_main), 0);
        lv_obj_set_style_text_color(lbl_day_temp[i], lv_color_hex(t.text_muted), 0);
    }

    auto clearIconBadge = [&](lv_obj_t *ic)
    {
        if (!ic)
            return;
        lv_obj_set_style_bg_opa(ic, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(ic, 0, 0);
    };
    clearIconBadge(icon_cur_container);
    for (int i = 0; i < 5; i++)
    {
        clearIconBadge(icon_day_container[i]);
    }

    lv_obj_set_style_text_color(lbl_cur_desc, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(compact_weather_temp, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(compact_weather_desc, lv_color_hex(t.text_main), 0);
    lv_obj_set_style_text_color(compact_weather_details, lv_color_hex(t.text_muted), 0);
    if (compact_indoor_env)
        lv_obj_set_style_text_color(compact_indoor_env, lv_color_hex(t.accent1), 0);
    if (lbl_indoor_env)
        lv_obj_set_style_text_color(lbl_indoor_env, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(lbl_cur_details, lv_color_hex(t.text_muted), 0);
    lv_obj_set_style_text_color(lbl_f_title, lv_color_hex(t.text_muted), 0);

    for (int i = 0; i < 2; i++)
    {
        lv_obj_set_style_text_color(lbl_st_name[i], lv_color_hex(t.accent1), 0);
        lv_obj_set_style_text_color(lbl_st_price1[i], lv_color_hex(t.text_main), 0);
        lv_obj_set_style_text_color(lbl_st_price2[i], lv_color_hex(t.accent2), 0);
        lv_obj_set_style_text_color(compact_fuel_name[i], lv_color_hex(t.accent1), 0);
        lv_obj_set_style_text_color(compact_fuel_price1[i], lv_color_hex(t.text_main), 0);
        lv_obj_set_style_text_color(compact_fuel_price2[i], lv_color_hex(t.accent2), 0);
    }

    lv_obj_set_style_bg_color(chart_hourly, lv_color_hex(t.bg_main), 0);
    lv_obj_set_style_border_color(chart_hourly, lv_color_hex(t.border_card), 0);
    lv_obj_set_style_text_color(lbl_chart_range, lv_color_hex(t.text_muted), 0);
    lv_chart_set_series_color(chart_hourly, ser_temp, lv_color_hex(t.accent1));
    lv_obj_set_style_text_color(lbl_chart_temp_legend, lv_color_hex(t.accent1), 0);
    if (compact_chart_hourly)
    {
        lv_obj_set_style_bg_color(compact_chart_hourly, lv_color_hex(t.bg_main), 0);
        lv_obj_set_style_border_color(compact_chart_hourly, lv_color_hex(t.border_card), 0);
        lv_chart_set_series_color(compact_chart_hourly, compact_ser_temp, lv_color_hex(t.accent1));
    }
    if (compact_lbl_chart_range)
        lv_obj_set_style_text_color(compact_lbl_chart_range, lv_color_hex(t.text_muted), 0);
    if (compact_lbl_temp_legend)
        lv_obj_set_style_text_color(compact_lbl_temp_legend, lv_color_hex(t.accent1), 0);
    if (compact_lbl_rain_legend)
        lv_obj_set_style_text_color(compact_lbl_rain_legend, lv_color_hex(0xA855F7), 0);
    if (compact_lbl_y_max)
        lv_obj_set_style_text_color(compact_lbl_y_max, lv_color_hex(t.accent1), 0);
    if (compact_lbl_y_mid)
        lv_obj_set_style_text_color(compact_lbl_y_mid, lv_color_hex(t.accent1), 0);
    if (compact_lbl_y_min)
        lv_obj_set_style_text_color(compact_lbl_y_min, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(lbl_y_max, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(lbl_y_mid, lv_color_hex(t.accent1), 0);
    lv_obj_set_style_text_color(lbl_y_min, lv_color_hex(t.accent1), 0);

    selectChartDay(selectedChartDay);
}

// ==========================================
// 6. UHR, AKKU & SYSTEM-TAB AKTUALISIEREN
// ==========================================
// Aktualisiert Uhr/Datum und prueft die konfigurierten Nachtmoduszeiten.
// Die kompakte Uhr bekommt denselben formatierten Text wie die Hauptansicht.
void updateClockAndNightMode()
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 10))
    {
        lv_label_set_text(lbl_clock, "--:--:--  |  --.--.----");
        return;
    }

    char clockBuf[48];
    snprintf(clockBuf, sizeof(clockBuf), "%02d:%02d:%02d   %s, %02d.%02d.%04d",
             timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec,
             trWday(appCfg.lang_idx, timeinfo.tm_wday),
             timeinfo.tm_mday, timeinfo.tm_mon + 1, timeinfo.tm_year + 1900);
    lv_label_set_text(lbl_clock, clockBuf);
    if (compact_clock)
        lv_label_set_text(compact_clock, clockBuf);

    updateNowMarkerLine();

    int totalMinutes = timeinfo.tm_hour * 60 + timeinfo.tm_min;
    bool shouldBeNight;
    if (appCfg.night_start_minute <= appCfg.night_end_minute)
        shouldBeNight = (totalMinutes >= (int)appCfg.night_start_minute && totalMinutes < (int)appCfg.night_end_minute);
    else
        shouldBeNight = (totalMinutes >= (int)appCfg.night_start_minute || totalMinutes < (int)appCfg.night_end_minute);
    if (shouldBeNight != isNightMode)
    {
        isNightMode = shouldBeNight;
        isIdleDimmed = false;
        M5.Display.setBrightness(isNightMode ? BRIGHTNESS_NIGHT : appCfg.brightness_active);
    }
}

// Aktualisiert Batterie-/Netzteilstatus in Haupt- und Kompaktansicht.
void updateBatteryLabel()
{
    int batLevel = M5.Power.getBatteryLevel();
    bool charging = M5.Power.isCharging();
    uint8_t idx = (appCfg.theme_idx < 5) ? appCfg.theme_idx : 0;

    if (batLevel < 0)
    {
        lv_label_set_text(lbl_battery, "AC");
        lv_obj_set_style_text_color(lbl_battery, lv_color_hex(THEMES[idx].text_muted), 0);
        if (compact_battery)
            lv_label_set_text(compact_battery, "AC");
        return;
    }
    char batBuf[32];
    if (charging)
    {
        snprintf(batBuf, sizeof(batBuf), "Bat: %d%%+", batLevel);
        lv_obj_set_style_text_color(lbl_battery, lv_color_hex(0x22C55E), 0);
    }
    else if (batLevel <= 20)
    {
        snprintf(batBuf, sizeof(batBuf), "Bat: %d%%", batLevel);
        lv_obj_set_style_text_color(lbl_battery, lv_color_hex(0xEF4444), 0);
    }
    else
    {
        snprintf(batBuf, sizeof(batBuf), "Bat: %d%%", batLevel);
        lv_obj_set_style_text_color(lbl_battery, lv_color_hex(THEMES[idx].text_muted), 0);
    }
    lv_label_set_text(lbl_battery, batBuf);
    if (compact_battery)
        lv_label_set_text(compact_battery, batBuf);
}
void refreshSystemTab()
{
    uint8_t l = appCfg.lang_idx;
    float totalHeapKB = ESP.getHeapSize() / 1024.0;
    float freeHeapKB = ESP.getFreeHeap() / 1024.0;
    float usedHeapKB = totalHeapKB - freeHeapKB;
    float totalPsramMB = ESP.getPsramSize() / (1024.0 * 1024.0);
    float freePsramMB = ESP.getFreePsram() / (1024.0 * 1024.0);
    float usedPsramMB = totalPsramMB - freePsramMB;
    float flashMB = ESP.getFlashChipSize() / (1024.0 * 1024.0);
    float sketchMB = ESP.getSketchSize() / (1024.0 * 1024.0);
    unsigned long upSec = millis() / 1000;
    unsigned long upH = upSec / 3600;
    unsigned long upM = (upSec % 3600) / 60;
    char hwBuf[512];
    snprintf(hwBuf, sizeof(hwBuf),
             tr(l, STR_SYS_HW_FMT),
             ESP.getChipModel(), ESP.getChipRevision(),
             ESP.getCpuFreqMHz(),
             upH, upM,
             flashMB, sketchMB,
             usedHeapKB, totalHeapKB, freeHeapKB,
             usedPsramMB, totalPsramMB, freePsramMB);
    lv_label_set_text(lbl_sys_left, hwBuf);
    char netBuf[512];
    String ipStr = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : String("---");
    String macStr = WiFi.macAddress();
    char sensorIconInfo[48];
    snprintf(sensorIconInfo, sizeof(sensorIconInfo), "%s | %s",
             hasEnv3Sensor ? "ENV.III OK" : "No ENV.III",
             hasLittleFsIcons ? "PNG" : "3D");
    char c6Ver[48] = "Active (SDIO Slave)";
#ifdef HAS_ESP_HOSTED
    esp_hosted_coprocessor_fwver_t fwver;
    if (esp_hosted_get_coprocessor_fwversion(&fwver) == ESP_OK)
    {
        snprintf(c6Ver, sizeof(c6Ver), "v%lu.%lu.%lu (ESP32-C6)",
                 (unsigned long)fwver.major1, (unsigned long)fwver.minor1, (unsigned long)fwver.patch1);
    }
#endif
    snprintf(netBuf, sizeof(netBuf),
             tr(l, STR_SYS_NET_FMT),
             (WiFi.status() == WL_CONNECTED) ? tr(l, STR_SYS_CONN) : tr(l, STR_SYS_DISC),
             (WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0,
             (WiFi.status() == WL_CONNECTED) ? WiFi.channel() : 0L,
             ipStr.c_str(),
             localNtpServer.length() > 0 ? localNtpServer.c_str() : "---",
             sensorIconInfo,
             macStr.c_str(),
             c6Ver);
    lv_label_set_text(lbl_sys_right, netBuf);
}
// ==========================================
// 7. SETUP-CALLBACKS
// ==========================================
static void createCardStyle(lv_obj_t *obj)
{
    uint8_t idx = (appCfg.theme_idx < 5) ? appCfg.theme_idx : 0;
    lv_obj_set_style_bg_color(obj, lv_color_hex(THEMES[idx].bg_card), 0);
    lv_obj_set_style_border_color(obj, lv_color_hex(THEMES[idx].border_card), 0);
    lv_obj_set_style_border_width(obj, 2, 0);
    lv_obj_set_style_radius(obj, 20, 0);
    lv_obj_set_scrollable(obj, false);
}
void updateSelectedStationsLabel()
{
    uint8_t l = appCfg.lang_idx;
    String txt = String(tr(l, STR_SELECTED_ST_HDR)) + "\n";
    for (int i = 0; i < 2; i++)
    {
        txt += String(i + 1) + ". ";
        txt += (appCfg.stations[i].id.length() > 5) ? appCfg.stations[i].name : tr(l, STR_SLOT_FREE);
        txt += "\n";
    }
    lv_label_set_text(lbl_selected_list, txt.c_str());
}
static int fuelToDropdownIdx(const String &f)
{
    if (f == "e5")
        return 0;
    if (f == "e10")
        return 1;
    return 2;
}
static String dropdownIdxToFuel(uint32_t idx)
{
    if (idx == 0)
        return "e5";
    if (idx == 1)
        return "e10";
    return "diesel";
}
static void day_card_click_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        int dayIdx = (int)(intptr_t)lv_event_get_user_data(e);
        M5.Speaker.tone(1150, 30);
        selectChartDay(dayIdx);
    }
}
static void night_btn_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(850, 40);
        manualNightOverride = true;
        isIdleDimmed = false;
        lastTouchActivityMs = millis() - (TOUCH_WAKE_MS + 5000);
        M5.Display.setBrightness(BRIGHTNESS_NIGHT);
    }
}
static uint16_t idleDimDelayFromDropdown(lv_obj_t *dropdown);
static uint16_t idleDimDelayDropdownIndex(uint16_t minutes);
static void applyTextModeToObject(lv_obj_t *obj, bool large);
static void applyTextModeRecursive(lv_obj_t *obj, bool large);
static void open_setup_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1100, 40);
        applyActiveLanguage();
        lv_textarea_set_text(ta_ssid, appCfg.ssid.c_str());
        lv_textarea_set_text(ta_pass, appCfg.pass.c_str());
        lv_textarea_set_text(ta_city, appCfg.city.c_str());
        lv_label_set_text_fmt(lbl_coords_preview, "Lat %s | Lon %s", appCfg.lat.c_str(), appCfg.lon.c_str());
        lv_label_set_text(lbl_setup_msg, "");
        for (int i = 0; i < 6; i++)
        {
            lv_obj_set_hidden(btn_wifi_found[i], true);
        }
        lv_dropdown_set_selected(dd_theme, appCfg.theme_idx);
        lv_dropdown_set_selected(dd_lang, appCfg.lang_idx);
        uint8_t displayMode = appCfg.dashboard_mode == 2 ? 2 : (appCfg.large_text_mode ? 1 : 0);
        lv_dropdown_set_selected(dd_dashboard, displayMode);
        lv_dropdown_set_selected(dd_fuel1, fuelToDropdownIdx(appCfg.fuel1));
        lv_dropdown_set_selected(dd_fuel2, fuelToDropdownIdx(appCfg.fuel2));
        lv_slider_set_value(sl_brightness_active, appCfg.brightness_active, LV_ANIM_OFF);
        lv_slider_set_value(sl_brightness_dim, appCfg.brightness_dim, LV_ANIM_OFF);
        lv_dropdown_set_selected(dd_idle_dim_delay, idleDimDelayDropdownIndex(appCfg.idle_dim_minutes));
        lv_label_set_text_fmt(lbl_brightness_active, "%s: %d", tr(appCfg.lang_idx, STR_BRIGHTNESS_ACTIVE), appCfg.brightness_active);
        lv_label_set_text_fmt(lbl_brightness_dim, "%s: %d", tr(appCfg.lang_idx, STR_BRIGHTNESS_DIM), appCfg.brightness_dim);
        char nightStart[8], nightEnd[8];
        snprintf(nightStart, sizeof(nightStart), "%02u:%02u", appCfg.night_start_minute / 60, appCfg.night_start_minute % 60);
        snprintf(nightEnd, sizeof(nightEnd), "%02u:%02u", appCfg.night_end_minute / 60, appCfg.night_end_minute % 60);
        lv_textarea_set_text(ta_night_start, nightStart);
        lv_textarea_set_text(ta_night_end, nightEnd);
        if (sw_screenshot)
        {
            if (appCfg.enable_screenshot)
                lv_obj_add_state(sw_screenshot, LV_STATE_CHECKED);
            else
                lv_obj_remove_state(sw_screenshot, LV_STATE_CHECKED);
        }
        updateSelectedStationsLabel();
        lv_obj_set_hidden(kb_setup, true);
        refreshSystemTab();
        lv_screen_load(scr_setup);
    }
}
static void brightness_active_changed_cb(lv_event_t *e)
{
    int32_t value = lv_slider_get_value(sl_brightness_active);
    lv_label_set_text_fmt(lbl_brightness_active, "%s: %ld", tr(appCfg.lang_idx, STR_BRIGHTNESS_ACTIVE), (long)value);
    M5.Display.setBrightness((uint8_t)value);
}
static void brightness_dim_changed_cb(lv_event_t *e)
{
    int32_t value = lv_slider_get_value(sl_brightness_dim);
    lv_label_set_text_fmt(lbl_brightness_dim, "%s: %ld", tr(appCfg.lang_idx, STR_BRIGHTNESS_DIM), (long)value);
}
static uint16_t idleDimDelayFromDropdown(lv_obj_t *dropdown)
{
    static const uint16_t values[] = {0, 1, 2, 5, 10, 15, 30, 60, 120, 240};
    uint16_t selected = (uint16_t)lv_dropdown_get_selected(dropdown);
    return selected < 10 ? values[selected] : 2;
}
static uint16_t idleDimDelayDropdownIndex(uint16_t minutes)
{
    static const uint16_t values[] = {0, 1, 2, 5, 10, 15, 30, 60, 120, 240};
    for (uint16_t i = 0; i < 10; i++)
    {
        if (values[i] == minutes)
            return i;
    }
    return 2;
}
static void applyTextModeToObject(lv_obj_t *obj, bool large)
{
    if (!obj)
        return;
    const lv_font_t *font = lv_obj_get_style_text_font(obj, LV_PART_MAIN);
    const lv_font_t *target = font;
    if (large)
    {
        if (font == &lv_font_montserrat_14)
            target = &lv_font_montserrat_16;
        else if (font == &lv_font_montserrat_16)
            target = &lv_font_montserrat_20;
        else if (font == &lv_font_montserrat_20)
            target = &lv_font_montserrat_28;
        else if (font == &lv_font_montserrat_28)
            target = &lv_font_montserrat_48;
    }
    else
    {
        if (font == &lv_font_montserrat_16)
            target = &lv_font_montserrat_14;
        else if (font == &lv_font_montserrat_20)
            target = &lv_font_montserrat_16;
        else if (font == &lv_font_montserrat_28)
            target = &lv_font_montserrat_20;
        else if (font == &lv_font_montserrat_48)
            target = &lv_font_montserrat_28;
    }
    lv_obj_set_style_text_font(obj, target, LV_PART_MAIN);
}
static void applyTextModeRecursive(lv_obj_t *obj, bool large)
{
    if (!obj)
        return;
    applyTextModeToObject(obj, large);
    uint32_t count = lv_obj_get_child_count(obj);
    for (uint32_t i = 0; i < count; i++)
        applyTextModeRecursive(lv_obj_get_child(obj, i), large);
}
void applyLargeTextMode()
{
    static bool mainLargeApplied = false;
    if (!appCfg.large_text_mode)
    {
        if (mainLargeApplied && scr_main)
            applyTextModeRecursive(scr_main, false);
        mainLargeApplied = false;
        if (lbl_city_header)
        {
            lv_obj_set_style_text_font(lbl_city_header, &lv_font_montserrat_28, LV_PART_MAIN);
            lv_obj_set_width(lbl_city_header, 250);
            lv_obj_set_height(lbl_city_header, STATUS_BAR_HEIGHT);
            lv_obj_set_pos(lbl_city_header, 30, STATUS_BAR_Y);
            updateCityMarquee(lbl_city_header, lv_obj_get_x(lbl_clock));
        }
        if (lbl_clock)
        {
            lv_obj_set_style_text_font(lbl_clock, &lv_font_montserrat_20, LV_PART_MAIN);
            lv_obj_set_height(lbl_clock, STATUS_BAR_HEIGHT);
            lv_obj_set_pos(lbl_clock, 250, STATUS_BAR_Y);
            lv_obj_set_width(lbl_clock, 360);
        }
        if (lbl_battery)
            styleStatusLabel(lbl_battery);
        if (lbl_status)
            styleStatusLabel(lbl_status);
        if (lbl_btn_night)
            lv_obj_set_style_text_font(lbl_btn_night, &lv_font_montserrat_20, LV_PART_MAIN);
        if (lbl_btn_refresh)
            lv_obj_set_style_text_font(lbl_btn_refresh, &lv_font_montserrat_20, LV_PART_MAIN);
        if (lbl_btn_setup)
            lv_obj_set_style_text_font(lbl_btn_setup, &lv_font_montserrat_20, LV_PART_MAIN);
        for (int i = 0; i < 2; i++)
        {
            if (lbl_st_price1[i])
                lv_obj_set_style_text_font(lbl_st_price1[i], &lv_font_montserrat_20, LV_PART_MAIN);
            if (lbl_st_price2[i])
                lv_obj_set_style_text_font(lbl_st_price2[i], &lv_font_montserrat_20, LV_PART_MAIN);
        }
        return;
    }

    if (scr_main && !mainLargeApplied)
        applyTextModeRecursive(scr_main, appCfg.large_text_mode);
    mainLargeApplied = true;
    if (lbl_cur_temp)
        lv_obj_set_style_text_font(lbl_cur_temp, appCfg.large_text_mode ? &lv_font_montserrat_48 : &lv_font_montserrat_48, LV_PART_MAIN);

    if (lbl_city_header)
    {
        lv_obj_set_style_text_font(lbl_city_header, &lv_font_montserrat_28, LV_PART_MAIN);
        lv_obj_set_width(lbl_city_header, 250);
        lv_obj_set_height(lbl_city_header, STATUS_BAR_HEIGHT);
        lv_obj_set_pos(lbl_city_header, 30, STATUS_BAR_Y);
        updateCityMarquee(lbl_city_header, lv_obj_get_x(lbl_clock));
    }
    if (lbl_clock)
    {
        lv_obj_set_style_text_font(lbl_clock, &lv_font_montserrat_20, LV_PART_MAIN);
        lv_obj_set_height(lbl_clock, STATUS_BAR_HEIGHT);
        lv_obj_set_pos(lbl_clock, 250, STATUS_BAR_Y);
        lv_obj_set_width(lbl_clock, 360);
        lv_label_set_long_mode(lbl_clock, LV_LABEL_LONG_CLIP);
    }
    // Diese Labels gehören zur Statusleiste und dürfen durch den
    // rekursiven Grossmodus nicht auf eine grössere Schrift hochskaliert werden.
    if (lbl_battery)
        styleStatusLabel(lbl_battery);
    if (lbl_status)
        styleStatusLabel(lbl_status);
    if (lbl_btn_night)
        lv_obj_set_style_text_font(lbl_btn_night, &lv_font_montserrat_20, LV_PART_MAIN);
    if (lbl_btn_refresh)
        lv_obj_set_style_text_font(lbl_btn_refresh, &lv_font_montserrat_20, LV_PART_MAIN);
    if (lbl_btn_setup)
        lv_obj_set_style_text_font(lbl_btn_setup, &lv_font_montserrat_20, LV_PART_MAIN);

    for (int i = 0; i < 2; i++)
    {
        if (lbl_st_price1[i])
            lv_obj_set_style_text_font(lbl_st_price1[i], &lv_font_montserrat_28, LV_PART_MAIN);
        if (lbl_st_price2[i])
            lv_obj_set_style_text_font(lbl_st_price2[i], &lv_font_montserrat_28, LV_PART_MAIN);
    }
}
static bool parseTimeMinutes(const char *text, uint16_t &minutes)
{
    unsigned hour = 0, minute = 0;
    char extra = 0;
    if (sscanf(text, "%2u:%2u%c", &hour, &minute, &extra) < 2)
        return false;
    if (hour > 23 || minute > 59)
        return false;
    minutes = (uint16_t)(hour * 60 + minute);
    return true;
}
static void close_setup_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(900, 40);
        lv_screen_load(appCfg.dashboard_mode == 2 ? scr_compact : scr_main);
    }
}
static void scan_wifi_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1200, 40);
        lv_obj_set_hidden(kb_setup, true);
        scanWifiNetworks();
    }
}
static void select_wifi_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        int idx = (int)(intptr_t)lv_event_get_user_data(e);
        if (idx >= 0 && idx < 6 && foundWifiSsids[idx].length() > 0)
        {
            M5.Speaker.tone(1350, 40);
            lv_textarea_set_text(ta_ssid, foundWifiSsids[idx].c_str());
            for (int i = 0; i < 6; i++)
                lv_obj_set_hidden(btn_wifi_found[i], true);
            lv_keyboard_set_textarea(kb_setup, ta_pass);
            lv_obj_set_hidden(kb_setup, false);
        }
    }
}
static void search_city_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1200, 40);
        lv_obj_set_hidden(kb_setup, true);
        String cityInput = String(lv_textarea_get_text(ta_city));
        cityInput.trim();
        if (cityInput.length() > 1)
        {
            String msg;
            if (lookupCityCoordinates(cityInput, msg))
            {
                lv_textarea_set_text(ta_city, appCfg.city.c_str());
                lv_label_set_text(lbl_coords_preview, msg.c_str());
                lv_label_set_text(lbl_setup_msg, tr(appCfg.lang_idx, STR_CITY_SAVED_HINT));
            }
            else
            {
                lv_label_set_text(lbl_setup_msg, msg.c_str());
            }
        }
    }
}
static void search_stations_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1200, 40);
        searchNearbyStations();
    }
}
static void select_found_station_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        int idx = (int)(intptr_t)lv_event_get_user_data(e);
        if (idx >= 0 && idx < searchResultCount && idx < 10)
        {
            M5.Speaker.tone(1300, 40);
            String stTitle = searchResults[idx].brand;
            if (stTitle.length() == 0)
                stTitle = searchResults[idx].name;
            if (searchResults[idx].place.length() > 0)
            {
                stTitle += " " + searchResults[idx].place;
            }
            if (stTitle.length() > 28)
            {
                stTitle = stTitle.substring(0, 28);
            }
            int slot = -1;
            for (int i = 0; i < 2; i++)
            {
                if (appCfg.stations[i].id == searchResults[idx].id)
                    return;
                if (appCfg.stations[i].id.length() < 5 && slot == -1)
                    slot = i;
            }
            if (slot == -1)
            {
                appCfg.stations[0] = appCfg.stations[1];
                slot = 1;
            }
            appCfg.stations[slot].id = searchResults[idx].id;
            appCfg.stations[slot].name = stTitle;
            updateSelectedStationsLabel();
        }
    }
}
static void clear_stations_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(800, 40);
        for (int i = 0; i < 2; i++)
        {
            appCfg.stations[i].id = "";
            appCfg.stations[i].name = "";
        }
        updateSelectedStationsLabel();
    }
}
static void save_setup_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1400, 60);
        String newSsid = String(lv_textarea_get_text(ta_ssid));
        String newPass = String(lv_textarea_get_text(ta_pass));
        String newCity = String(lv_textarea_get_text(ta_city));
        bool wifiChanged = (newSsid != appCfg.ssid || newPass != appCfg.pass);
        appCfg.ssid = newSsid;
        appCfg.pass = newPass;
        appCfg.city = newCity;
        appCfg.theme_idx = (uint8_t)lv_dropdown_get_selected(dd_theme);
        appCfg.lang_idx = (uint8_t)lv_dropdown_get_selected(dd_lang);
        uint8_t displayMode = (uint8_t)lv_dropdown_get_selected(dd_dashboard);
        appCfg.large_text_mode = (displayMode == 1);
        appCfg.dashboard_mode = (displayMode == 2) ? 2 : 0;
        appCfg.fuel1 = dropdownIdxToFuel(lv_dropdown_get_selected(dd_fuel1));
        appCfg.fuel2 = dropdownIdxToFuel(lv_dropdown_get_selected(dd_fuel2));
        appCfg.brightness_active = (uint8_t)lv_slider_get_value(sl_brightness_active);
        appCfg.brightness_dim = (uint8_t)lv_slider_get_value(sl_brightness_dim);
        appCfg.idle_dim_minutes = idleDimDelayFromDropdown(dd_idle_dim_delay);
        uint16_t startMinute, endMinute;
        if (parseTimeMinutes(lv_textarea_get_text(ta_night_start), startMinute))
            appCfg.night_start_minute = startMinute;
        if (parseTimeMinutes(lv_textarea_get_text(ta_night_end), endMinute))
            appCfg.night_end_minute = endMinute;
        if (appCfg.brightness_dim > appCfg.brightness_active)
            appCfg.brightness_dim = appCfg.brightness_active;
        if (sw_screenshot)
        {
            appCfg.enable_screenshot = lv_obj_has_state(sw_screenshot, LV_STATE_CHECKED);
        }
        saveSettings();
        M5.Display.setBrightness(appCfg.brightness_active);
        applyActiveTheme();
        applyActiveLanguage();
        applyLargeTextMode();
        updateBatteryLabel();
        lv_screen_load(appCfg.dashboard_mode == 2 ? scr_compact : scr_main);
        if (wifiChanged)
        {
            resetWifiFastConnect();
            WiFi.disconnect();
            delay(100);
            initWifiNonBlocking();
            initialFetchDone = false;
            lv_label_set_text(lbl_status, "WiFi...");
        }
        else
        {
            fetchAllData();
        }
    }
}
static void setup_ta_focus_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_FOCUSED)
    {
        lv_keyboard_set_textarea(kb_setup, (lv_obj_t *)lv_event_get_target(e));
        lv_obj_set_hidden(kb_setup, false);
    }
}
static void kb_setup_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_READY || code == LV_EVENT_CANCEL)
    {
        lv_obj_set_hidden((lv_obj_t *)lv_event_get_target(e), true);
    }
}
static void refresh_btn_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        M5.Speaker.tone(1000, 40);
        fetchAllData();
    }
}

// Baut den Einstellungsbildschirm mit WLAN-, Tankstellen- und System-Tabs.
// Die Kopfzeile und die Tab-Inhalte werden separat positioniert; Eingaben
// werden ueber die vorhandenen LVGL-Callback-Funktionen verarbeitet.
void buildSetupScreen()
{
    uint8_t l = appCfg.lang_idx;
    scr_setup = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(scr_setup, lv_color_hex(0x0F131C), 0);

    lbl_setup_title = lv_label_create(scr_setup);
    lv_label_set_text(lbl_setup_title, tr(l, STR_SETUP_TITLE));
    lv_obj_set_style_text_font(lbl_setup_title, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(lbl_setup_title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(lbl_setup_title, 30, SETUP_HEADER_Y);
    lv_obj_set_height(lbl_setup_title, SETUP_HEADER_HEIGHT);

    lv_obj_t *btn_back = lv_button_create(scr_setup);
    lv_obj_set_size(btn_back, 150, SETUP_HEADER_HEIGHT);
    lv_obj_align(btn_back, LV_ALIGN_TOP_RIGHT, -200, SETUP_HEADER_Y);
    lv_obj_set_style_bg_color(btn_back, lv_color_hex(0x334155), 0);
    lv_obj_add_event_cb(btn_back, close_setup_cb, LV_EVENT_CLICKED, NULL);
    lbl_setup_cancel = lv_label_create(btn_back);
    lv_label_set_text(lbl_setup_cancel, tr(l, STR_CANCEL));
    lv_obj_center(lbl_setup_cancel);

    lv_obj_t *btn_save = lv_button_create(scr_setup);
    lv_obj_set_size(btn_save, 150, SETUP_HEADER_HEIGHT);
    lv_obj_align(btn_save, LV_ALIGN_TOP_RIGHT, -30, SETUP_HEADER_Y);
    lv_obj_set_style_bg_color(btn_save, lv_color_hex(0x16A34A), 0);
    lv_obj_add_event_cb(btn_save, save_setup_cb, LV_EVENT_CLICKED, NULL);
    lbl_setup_save = lv_label_create(btn_save);
    lv_label_set_text(lbl_setup_save, tr(l, STR_SAVE));
    lv_obj_center(lbl_setup_save);

    tv_setup = lv_tabview_create(scr_setup);
    lv_tabview_set_tab_bar_position(tv_setup, LV_DIR_TOP);
    lv_tabview_set_tab_bar_size(tv_setup, 55);
    lv_obj_set_size(tv_setup, 1220, 625);
    lv_obj_set_pos(tv_setup, 30, 72);
    lv_obj_set_style_bg_color(tv_setup, lv_color_hex(0x1B2232), 0);

    lv_obj_t *tab_wifi = lv_tabview_add_tab(tv_setup, tr(l, STR_TAB_WIFI));
    lv_obj_t *tab_fuel = lv_tabview_add_tab(tv_setup, tr(l, STR_TAB_FUEL));
    lv_obj_t *tab_sys = lv_tabview_add_tab(tv_setup, tr(l, STR_TAB_SYS));

    // TAB 1: WLAN (MIT SCAN-BUTTON), STANDORT, THEME & SPRACHE
    lbl_tab_ssid = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_tab_ssid, tr(l, STR_LBL_SSID));
    lv_obj_set_style_text_color(lbl_tab_ssid, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_tab_ssid, 15, 8);

    ta_ssid = lv_textarea_create(tab_wifi);
    lv_obj_set_size(ta_ssid, 415, 48);
    lv_obj_set_pos(ta_ssid, 15, 34);
    lv_textarea_set_one_line(ta_ssid, true);
    lv_obj_add_event_cb(ta_ssid, setup_ta_focus_cb, LV_EVENT_FOCUSED, NULL);

    lv_obj_t *btn_wscan = lv_button_create(tab_wifi);
    lv_obj_set_size(btn_wscan, 115, 48);
    lv_obj_set_pos(btn_wscan, 440, 34);
    lv_obj_set_style_bg_color(btn_wscan, lv_color_hex(0x0284C7), 0);
    lv_obj_add_event_cb(btn_wscan, scan_wifi_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_wifi_scan = lv_label_create(btn_wscan);
    lv_label_set_text(lbl_btn_wifi_scan, tr(l, STR_BTN_WIFI_SCAN));
    lv_obj_center(lbl_btn_wifi_scan);

    lbl_tab_pass = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_tab_pass, tr(l, STR_LBL_PASS));
    lv_obj_set_style_text_color(lbl_tab_pass, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_tab_pass, 600, 8);

    ta_pass = lv_textarea_create(tab_wifi);
    lv_obj_set_size(ta_pass, 560, 48);
    lv_obj_set_pos(ta_pass, 600, 34);
    lv_textarea_set_one_line(ta_pass, true);
    lv_textarea_set_password_mode(ta_pass, true);
    lv_obj_add_event_cb(ta_pass, setup_ta_focus_cb, LV_EVENT_FOCUSED, NULL);

    lbl_tab_city = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_tab_city, tr(l, STR_LBL_CITY));
    lv_obj_set_style_text_color(lbl_tab_city, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_tab_city, 15, 98);

    ta_city = lv_textarea_create(tab_wifi);
    lv_obj_set_size(ta_city, 360, 48);
    lv_obj_set_pos(ta_city, 15, 124);
    lv_textarea_set_one_line(ta_city, true);
    lv_obj_add_event_cb(ta_city, setup_ta_focus_cb, LV_EVENT_FOCUSED, NULL);

    lv_obj_t *btn_search = lv_button_create(tab_wifi);
    lv_obj_set_size(btn_search, 165, 48);
    lv_obj_set_pos(btn_search, 390, 124);
    lv_obj_set_style_bg_color(btn_search, lv_color_hex(0x0284C7), 0);
    lv_obj_add_event_cb(btn_search, search_city_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_search_city = lv_label_create(btn_search);
    lv_label_set_text(lbl_btn_search_city, tr(l, STR_BTN_SEARCH_CITY));
    lv_obj_center(lbl_btn_search_city);

    lbl_tab_theme = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_tab_theme, tr(l, STR_LBL_THEME));
    lv_obj_set_style_text_color(lbl_tab_theme, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_tab_theme, 600, 98);

    dd_theme = lv_dropdown_create(tab_wifi);
    lv_dropdown_set_options(dd_theme, "Midnight Slate\nAMOLED Black\nWarm Espresso\nNordic Frost\nSummer Breeze");
    lv_obj_set_size(dd_theme, 260, 48);
    lv_obj_set_pos(dd_theme, 600, 124);

    lbl_tab_lang = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_tab_lang, tr(l, STR_LBL_LANG));
    lv_obj_set_style_text_color(lbl_tab_lang, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_tab_lang, 880, 98);

    dd_lang = lv_dropdown_create(tab_wifi);
    lv_dropdown_set_options(dd_lang, "Deutsch\nEnglish\nEspanol");
    lv_obj_set_size(dd_lang, 280, 48);
    lv_obj_set_pos(dd_lang, 880, 124);

    lv_obj_t *lbl_dashboard_mode = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_dashboard_mode, tr(l, STR_SCREEN_MODE));
    lv_obj_set_style_text_color(lbl_dashboard_mode, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_dashboard_mode, 300, 190);
    dd_dashboard = lv_dropdown_create(tab_wifi);
    switch (l)
    {
    case 1:
        lv_dropdown_set_options(dd_dashboard, "Normal\nLarge\nCompact Overview");
        break;
    case 2:
        lv_dropdown_set_options(dd_dashboard, "Normal\nGrande\nVista compacta");
        break;
    default:
        lv_dropdown_set_options(dd_dashboard, "Normal\nGross\nKompakte Uebersicht");
        break;
    }
    lv_obj_set_size(dd_dashboard, 280, 48);
    lv_obj_set_pos(dd_dashboard, 300, 220);

    lbl_brightness_active = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_brightness_active, tr(l, STR_BRIGHTNESS_ACTIVE));
    lv_obj_set_style_text_color(lbl_brightness_active, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_brightness_active, 600, 190);
    sl_brightness_active = lv_slider_create(tab_wifi);
    lv_slider_set_range(sl_brightness_active, 5, 255);
    lv_obj_set_size(sl_brightness_active, 260, 24);
    lv_obj_set_pos(sl_brightness_active, 600, 220);
    lv_obj_add_event_cb(sl_brightness_active, brightness_active_changed_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lbl_brightness_dim = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_brightness_dim, tr(l, STR_BRIGHTNESS_DIM));
    lv_obj_set_style_text_color(lbl_brightness_dim, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_brightness_dim, 900, 190);
    sl_brightness_dim = lv_slider_create(tab_wifi);
    lv_slider_set_range(sl_brightness_dim, 0, 255);
    lv_obj_set_size(sl_brightness_dim, 260, 24);
    lv_obj_set_pos(sl_brightness_dim, 900, 220);
    lv_obj_add_event_cb(sl_brightness_dim, brightness_dim_changed_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lbl_idle_dim_delay = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_idle_dim_delay, tr(l, STR_IDLE_DIM_DELAY));
    lv_obj_set_style_text_color(lbl_idle_dim_delay, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_idle_dim_delay, 600, 270);
    dd_idle_dim_delay = lv_dropdown_create(tab_wifi);
    lv_dropdown_set_options(dd_idle_dim_delay, "0 min\n1 min\n2 min\n5 min\n10 min\n15 min\n30 min\n60 min\n120 min\n240 min");
    lv_obj_set_size(dd_idle_dim_delay, 260, 48);
    lv_obj_set_pos(dd_idle_dim_delay, 600, 300);

    lbl_night_start = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_night_start, tr(l, STR_NIGHT_START));
    lv_obj_set_style_text_color(lbl_night_start, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_night_start, 600, 370);
    ta_night_start = lv_textarea_create(tab_wifi);
    lv_obj_set_size(ta_night_start, 260, 48);
    lv_obj_set_pos(ta_night_start, 600, 400);
    lv_textarea_set_one_line(ta_night_start, true);
    lv_textarea_set_max_length(ta_night_start, 5);
    lv_obj_add_event_cb(ta_night_start, setup_ta_focus_cb, LV_EVENT_FOCUSED, NULL);

    lbl_night_end = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_night_end, tr(l, STR_NIGHT_END));
    lv_obj_set_style_text_color(lbl_night_end, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_night_end, 900, 370);
    ta_night_end = lv_textarea_create(tab_wifi);
    lv_obj_set_size(ta_night_end, 260, 48);
    lv_obj_set_pos(ta_night_end, 900, 400);
    lv_textarea_set_one_line(ta_night_end, true);
    lv_textarea_set_max_length(ta_night_end, 5);
    lv_obj_add_event_cb(ta_night_end, setup_ta_focus_cb, LV_EVENT_FOCUSED, NULL);

    lbl_coords_preview = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_coords_preview, "Lat 50.3350 | Lon 8.5360");
    lv_obj_set_style_text_color(lbl_coords_preview, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_coords_preview, 15, 190);

    lbl_setup_msg = lv_label_create(tab_wifi);
    lv_label_set_text(lbl_setup_msg, "");
    lv_obj_set_style_text_color(lbl_setup_msg, lv_color_hex(0xFBBF24), 0);
    lv_obj_set_pos(lbl_setup_msg, 15, 224);

    for (int i = 0; i < 6; i++)
    {
        int col = i % 2;
        int row = i / 2;
        btn_wifi_found[i] = lv_button_create(tab_wifi);
        lv_obj_set_size(btn_wifi_found[i], 560, 46);
        lv_obj_set_pos(btn_wifi_found[i], 15 + col * 585, 262 + row * 56);
        lv_obj_set_style_bg_color(btn_wifi_found[i], lv_color_hex(0x334155), 0);
        lv_obj_set_hidden(btn_wifi_found[i], true);
        lv_obj_add_event_cb(btn_wifi_found[i], select_wifi_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);

        lbl_wifi_found[i] = lv_label_create(btn_wifi_found[i]);
        lv_label_set_text(lbl_wifi_found[i], "");
        lv_obj_set_style_text_font(lbl_wifi_found[i], &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_wifi_found[i], LV_ALIGN_LEFT_MID, 10, 0);
    }

    // TAB 2: TANKSTELLEN (MAX. 2)
    lbl_fuel1_hdr = lv_label_create(tab_fuel);
    lv_label_set_text(lbl_fuel1_hdr, tr(l, STR_FUEL1_LBL));
    lv_obj_set_style_text_color(lbl_fuel1_hdr, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_fuel1_hdr, 15, 12);

    dd_fuel1 = lv_dropdown_create(tab_fuel);
    lv_dropdown_set_options(dd_fuel1, "Super E5\nSuper E10\nDiesel");
    lv_obj_set_size(dd_fuel1, 180, 46);
    lv_obj_set_pos(dd_fuel1, 15, 40);

    lbl_fuel2_hdr = lv_label_create(tab_fuel);
    lv_label_set_text(lbl_fuel2_hdr, tr(l, STR_FUEL2_LBL));
    lv_obj_set_style_text_color(lbl_fuel2_hdr, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_fuel2_hdr, 220, 12);

    dd_fuel2 = lv_dropdown_create(tab_fuel);
    lv_dropdown_set_options(dd_fuel2, "Super E5\nSuper E10\nDiesel");
    lv_obj_set_size(dd_fuel2, 180, 46);
    lv_obj_set_pos(dd_fuel2, 220, 40);

    lv_obj_t *btn_tk_search = lv_button_create(tab_fuel);
    lv_obj_set_size(btn_tk_search, 260, 46);
    lv_obj_set_pos(btn_tk_search, 430, 40);
    lv_obj_set_style_bg_color(btn_tk_search, lv_color_hex(0x0284C7), 0);
    lv_obj_add_event_cb(btn_tk_search, search_stations_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_tk_search = lv_label_create(btn_tk_search);
    lv_label_set_text(lbl_btn_tk_search, tr(l, STR_BTN_SEARCH_10KM));
    lv_obj_center(lbl_btn_tk_search);

    lv_obj_t *btn_tk_clear = lv_button_create(tab_fuel);
    lv_obj_set_size(btn_tk_clear, 160, 46);
    lv_obj_set_pos(btn_tk_clear, 710, 40);
    lv_obj_set_style_bg_color(btn_tk_clear, lv_color_hex(0xDC2626), 0);
    lv_obj_add_event_cb(btn_tk_clear, clear_stations_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_tk_clear = lv_label_create(btn_tk_clear);
    lv_label_set_text(lbl_btn_tk_clear, tr(l, STR_BTN_CLEAR_LIST));
    lv_obj_center(lbl_btn_tk_clear);

    lbl_tk_status = lv_label_create(tab_fuel);
    lv_label_set_text(lbl_tk_status, tr(l, STR_TK_PROMPT));
    lv_obj_set_style_text_font(lbl_tk_status, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lbl_tk_status, lv_color_hex(0xFBBF24), 0);
    lv_obj_set_pos(lbl_tk_status, 15, 102);

    for (int i = 0; i < 6; i++)
    {
        btn_found[i] = lv_button_create(tab_fuel);
        lv_obj_set_size(btn_found[i], 620, 52);
        lv_obj_set_pos(btn_found[i], 15, 135 + i * 62);
        lv_obj_set_style_bg_color(btn_found[i], lv_color_hex(0x334155), 0);
        lv_obj_set_hidden(btn_found[i], true);
        lv_obj_add_event_cb(btn_found[i], select_found_station_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);

        lbl_found[i] = lv_label_create(btn_found[i]);
        lv_label_set_text(lbl_found[i], "");
        lv_obj_set_style_text_font(lbl_found[i], &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_found[i], LV_ALIGN_LEFT_MID, 10, 0);
    }

    lbl_selected_list = lv_label_create(tab_fuel);
    lv_label_set_text(lbl_selected_list, tr(l, STR_SELECTED_ST_HDR));
    lv_obj_set_style_text_font(lbl_selected_list, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(lbl_selected_list, lv_color_hex(0x4ADE80), 0);
    lv_obj_set_style_text_line_space(lbl_selected_list, 16, 0);
    lv_obj_set_pos(lbl_selected_list, 665, 140);

    // TAB 3: SYSTEM
    lbl_sys_left = lv_label_create(tab_sys);
    lv_label_set_text(lbl_sys_left, "Loading hardware...");
    lv_obj_set_style_text_font(lbl_sys_left, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(lbl_sys_left, lv_color_hex(0xE2E8F0), 0);
    lv_obj_set_style_text_line_space(lbl_sys_left, 18, 0);
    lv_obj_set_pos(lbl_sys_left, 20, 20);

    lbl_sys_right = lv_label_create(tab_sys);
    lv_label_set_text(lbl_sys_right, "Loading network...");
    lv_obj_set_style_text_font(lbl_sys_right, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(lbl_sys_right, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_style_text_line_space(lbl_sys_right, 18, 0);
    lv_obj_set_pos(lbl_sys_right, 620, 20);

    kb_setup = lv_keyboard_create(scr_setup);
    lv_obj_set_size(kb_setup, 1240, 310);
    lv_obj_align(kb_setup, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_set_hidden(kb_setup, true);
    lv_obj_add_event_cb(kb_setup, kb_setup_event_cb, LV_EVENT_ALL, NULL);
}

// Synchronisiert Datenobjekte der Hauptansicht in die kompakte Übersicht.
// Die kompakten Objekte sind eigenstaendige LVGL-Objekte; sie erhalten daher
// Textwerte, Farben oder Zustände aus der Hauptansicht bzw. den Datenmodulen.
void syncCompactDashboard()
{
    if (!scr_compact)
        return;
    if (lbl_city_header)
    {
        lv_label_set_text(compact_city, lv_label_get_text(lbl_city_header));
        updateCityMarquee(compact_city, lv_obj_get_x(compact_clock));
    }
    if (lbl_clock)
    {
        lv_label_set_text(compact_clock, lv_label_get_text(lbl_clock));
        lv_obj_set_pos(compact_clock, 250, STATUS_BAR_Y);
        lv_obj_set_width(compact_clock, 360);
        lv_obj_set_height(compact_clock, STATUS_BAR_HEIGHT);
        lv_obj_set_style_text_align(compact_clock, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_long_mode(compact_clock, LV_LABEL_LONG_CLIP);
    }
    if (lbl_status)
        lv_label_set_text(compact_status, lv_label_get_text(lbl_status));
    if (lbl_battery)
        lv_label_set_text(compact_battery, lv_label_get_text(lbl_battery));
    if (lbl_cur_temp)
        lv_label_set_text(compact_weather_temp, lv_label_get_text(lbl_cur_temp));
    if (lbl_cur_desc)
        lv_label_set_text(compact_weather_desc, lv_label_get_text(lbl_cur_desc));
    if (lbl_cur_details)
        lv_label_set_text(compact_weather_details, lv_label_get_text(lbl_cur_details));
    if (lbl_alert)
    {
        lv_label_set_text(compact_alert, lv_label_get_text(lbl_alert));
        enableDwdMarquee(compact_alert);
    }
    if (lbl_trash)
        lv_label_set_text(compact_trash, lv_label_get_text(lbl_trash));
    if (card_alert && compact_alert_card)
    {
        lv_color_t alertBg = lv_obj_get_style_bg_color(card_alert, LV_PART_MAIN);
        lv_color_t alertText = lv_obj_get_style_text_color(lbl_alert, LV_PART_MAIN);
        lv_obj_set_style_bg_color(compact_alert_card, alertBg, 0);
        lv_obj_set_style_text_color(compact_alert, alertText, 0);
    }
    if (card_trash && compact_trash_card)
    {
        lv_color_t trashBg = lv_obj_get_style_bg_color(card_trash, LV_PART_MAIN);
        lv_color_t trashText = lv_obj_get_style_text_color(lbl_trash, LV_PART_MAIN);
        lv_obj_set_style_bg_color(compact_trash_card, trashBg, 0);
        lv_obj_set_style_text_color(compact_trash, trashText, 0);
    }
    if (lbl_st_name[0])
        lv_label_set_text(compact_fuel_name[0], lv_label_get_text(lbl_st_name[0]));
    if (lbl_st_name[1])
        lv_label_set_text(compact_fuel_name[1], lv_label_get_text(lbl_st_name[1]));
    if (lbl_st_price1[0])
        lv_label_set_text(compact_fuel_price1[0], lv_label_get_text(lbl_st_price1[0]));
    if (lbl_st_price1[1])
        lv_label_set_text(compact_fuel_price1[1], lv_label_get_text(lbl_st_price1[1]));
    for (int i = 0; i < 2; i++)
    {
        const char *p2 = lbl_st_price2[i] ? lv_label_get_text(lbl_st_price2[i]) : "";
        const char *closedText = tr(appCfg.lang_idx, STR_CLOSED);
        bool hasP2 = appCfg.fuel1 != appCfg.fuel2 &&
                     p2 && p2[0] && strcmp(p2, "---") != 0 &&
                     strcmp(p2, closedText) != 0;
        if (lbl_st_price2[i])
            lv_label_set_text(compact_fuel_price2[i], p2);
        if (!hasP2)
        {
            lv_obj_set_hidden(compact_fuel_price2[i], true);
            lv_obj_set_width(compact_fuel_price1[i], 620);
        }
        else
        {
            lv_obj_set_hidden(compact_fuel_price2[i], false);
            lv_obj_set_width(compact_fuel_price1[i], 300);
            lv_obj_set_width(compact_fuel_price2[i], 300);
        }
    }
}

// Baut die komplette kompakte Übersicht einschliesslich Statuszeile,
// Wetterkarte, 24h-Forecast, DWD-/Müllkarten und Tankstellenbereich.
void buildCompactDashboard()
{
    scr_compact = lv_obj_create(NULL);
    lv_obj_set_size(scr_compact, 1280, 720);
    lv_obj_set_style_bg_color(scr_compact, lv_color_hex(0x0F131C), 0);

    compact_city = lv_label_create(scr_compact);
    lv_label_set_text(compact_city, appCfg.city.c_str());
    styleCityLabel(compact_city);
    lv_obj_set_pos(compact_city, 30, STATUS_BAR_Y);
    lv_obj_set_height(compact_city, STATUS_BAR_HEIGHT);
    lv_obj_set_width(compact_city, 250);

    compact_clock = lv_label_create(scr_compact);
    lv_label_set_text(compact_clock, "--:--:--");
    styleStatusLabel(compact_clock);
    lv_obj_set_style_text_color(compact_clock, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(compact_clock, 250, STATUS_BAR_Y);
    lv_obj_set_height(compact_clock, STATUS_BAR_HEIGHT);
    lv_obj_set_width(compact_clock, 360);
    lv_obj_set_style_text_align(compact_clock, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(compact_clock, LV_LABEL_LONG_CLIP);
    updateCityMarquee(compact_city, lv_obj_get_x(compact_clock));

    compact_battery = lv_label_create(scr_compact);
    lv_label_set_text(compact_battery, "Bat: --%");
    styleStatusLabel(compact_battery);
    lv_obj_set_pos(compact_battery, 565, STATUS_BAR_Y);
    lv_obj_set_width(compact_battery, 110);
    lv_obj_set_height(compact_battery, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_align(compact_battery, LV_TEXT_ALIGN_CENTER, 0);

    compact_status = lv_label_create(scr_compact);
    lv_label_set_text(compact_status, "");
    styleStatusLabel(compact_status);
    lv_obj_set_style_text_color(compact_status, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(compact_status, 665, STATUS_BAR_Y);
    lv_obj_set_width(compact_status, 200);
    lv_obj_set_height(compact_status, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_align(compact_status, LV_TEXT_ALIGN_CENTER, 0);

    lv_obj_t *btn_night_compact = lv_button_create(scr_compact);
    lv_obj_set_size(btn_night_compact, 95, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_night_compact, LV_ALIGN_TOP_RIGHT, -295, STATUS_BAR_Y);
    lv_obj_add_event_cb(btn_night_compact, night_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lbl_night_compact = lv_label_create(btn_night_compact);
    lv_label_set_text(lbl_night_compact, tr(appCfg.lang_idx, STR_NIGHT_BTN));
    lv_obj_set_style_text_font(lbl_night_compact, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_night_compact);

    lv_obj_t *btn_refresh_compact = lv_button_create(scr_compact);
    lv_obj_set_size(btn_refresh_compact, 115, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_refresh_compact, LV_ALIGN_TOP_RIGHT, -165, STATUS_BAR_Y);
    lv_obj_add_event_cb(btn_refresh_compact, refresh_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lbl_refresh_compact = lv_label_create(btn_refresh_compact);
    lv_label_set_text(lbl_refresh_compact, tr(appCfg.lang_idx, STR_UPDATE_BTN));
    lv_obj_set_style_text_font(lbl_refresh_compact, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_refresh_compact);

    lv_obj_t *btn_setup_compact = lv_button_create(scr_compact);
    lv_obj_set_size(btn_setup_compact, 115, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_setup_compact, LV_ALIGN_TOP_RIGHT, -30, STATUS_BAR_Y);
    lv_obj_add_event_cb(btn_setup_compact, open_setup_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *lbl_setup_compact = lv_label_create(btn_setup_compact);
    lv_label_set_text(lbl_setup_compact, tr(appCfg.lang_idx, STR_SETUP_BTN));
    lv_obj_set_style_text_font(lbl_setup_compact, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_setup_compact);

    lv_obj_t *weather_card = lv_obj_create(scr_compact);
    lv_obj_set_size(weather_card, 520, 296);
    lv_obj_set_pos(weather_card, 30, 76);
    createCardStyle(weather_card);
    // Kompakte Wetterkarte: Links Icon und Temperatur, mittig ENV.III,
    // darunter Wetterbeschreibung und vorhandene Detailinformationen.
    compact_weather_icon = lv_obj_create(weather_card);
    lv_obj_set_size(compact_weather_icon, 160, 120);
    lv_obj_set_pos(compact_weather_icon, 10, 10);
    lv_obj_set_style_bg_opa(compact_weather_icon, LV_OPA_TRANSP, 0);
    compact_weather_temp = lv_label_create(weather_card);
    lv_label_set_text(compact_weather_temp, "--.- C");
    lv_obj_set_style_text_font(compact_weather_temp, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(compact_weather_temp, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(compact_weather_temp, 280, 35);
    lv_obj_set_width(compact_weather_temp, 220);
    lv_obj_set_style_text_align(compact_weather_temp, LV_TEXT_ALIGN_CENTER, 0);
    compact_weather_desc = lv_label_create(weather_card);
    lv_obj_set_style_text_font(compact_weather_desc, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(compact_weather_desc, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_width(compact_weather_desc, 480);
    lv_label_set_long_mode(compact_weather_desc, LV_LABEL_LONG_CLIP);
    lv_obj_set_pos(compact_weather_desc, 20, 160);
    lv_obj_set_style_text_align(compact_weather_desc, LV_TEXT_ALIGN_CENTER, 0);
    compact_weather_details = lv_label_create(weather_card);
    lv_label_set_long_mode(compact_weather_details, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(compact_weather_details, 480);
    lv_obj_set_style_text_font(compact_weather_details, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_weather_details, lv_color_hex(0xCBD5E1), 0);
    lv_obj_set_pos(compact_weather_details, 20, 195);
    lv_obj_set_style_text_align(compact_weather_details, LV_TEXT_ALIGN_LEFT, 0);
    compact_indoor_env = lv_label_create(weather_card);
    lv_label_set_text(compact_indoor_env, "");
    lv_obj_set_style_text_font(compact_indoor_env, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(compact_indoor_env, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_width(compact_indoor_env, 480);
    lv_obj_set_style_text_align(compact_indoor_env, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(compact_indoor_env, 20, 125);
    lv_obj_set_hidden(compact_indoor_env, true);

    compact_card_forecast = lv_obj_create(scr_compact);
    lv_obj_set_size(compact_card_forecast, 520, 296);
    lv_obj_set_pos(compact_card_forecast, 30, 384);
    createCardStyle(compact_card_forecast);
    // 24h-Forecast der kompakten Ansicht:
    // Temperaturreihe links/blau, Regenwahrscheinlichkeit rechts/lila,
    // Temperatur- und Prozent-Skalen sowie Uhrmarken analog zur Hauptansicht.
    compact_lbl_chart_range = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_chart_range, "24h");
    lv_obj_set_style_text_font(compact_lbl_chart_range, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(compact_lbl_chart_range, lv_color_hex(0x8E9BB0), 0);
    lv_obj_set_pos(compact_lbl_chart_range, 12, 8);
    lv_obj_set_width(compact_lbl_chart_range, 90);
    lv_label_set_long_mode(compact_lbl_chart_range, LV_LABEL_LONG_CLIP);
    compact_lbl_temp_legend = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_temp_legend, LV_SYMBOL_MINUS " Temperatur");
    lv_obj_set_style_text_font(compact_lbl_temp_legend, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_lbl_temp_legend, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(compact_lbl_temp_legend, 105, 8);
    lv_obj_set_width(compact_lbl_temp_legend, 205);
    lv_label_set_long_mode(compact_lbl_temp_legend, LV_LABEL_LONG_CLIP);
    compact_lbl_rain_legend = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_rain_legend, LV_SYMBOL_MINUS " Regenrisiko");
    lv_obj_set_style_text_font(compact_lbl_rain_legend, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_lbl_rain_legend, lv_color_hex(0xA855F7), 0);
    lv_obj_set_pos(compact_lbl_rain_legend, 320, 8);
    lv_obj_set_width(compact_lbl_rain_legend, 190);
    lv_label_set_long_mode(compact_lbl_rain_legend, LV_LABEL_LONG_CLIP);
    compact_chart_hourly = lv_chart_create(compact_card_forecast);
    lv_obj_set_size(compact_chart_hourly, 430, 226);
    lv_obj_set_pos(compact_chart_hourly, 45, 38);
    lv_chart_set_type(compact_chart_hourly, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(compact_chart_hourly, 24);
    lv_chart_set_div_line_count(compact_chart_hourly, 3, 6);
    lv_obj_set_style_bg_color(compact_chart_hourly, lv_color_hex(0x151B28), 0);
    lv_obj_set_style_border_color(compact_chart_hourly, lv_color_hex(0x2D384E), 0);
    compact_ser_temp = lv_chart_add_series(compact_chart_hourly, lv_color_hex(0x38BDF8), LV_CHART_AXIS_PRIMARY_Y);
    compact_ser_rain = lv_chart_add_series(compact_chart_hourly, lv_color_hex(0xA855F7), LV_CHART_AXIS_SECONDARY_Y);
    compact_line_now = lv_obj_create(compact_card_forecast);
    lv_obj_set_size(compact_line_now, 2, 226);
    lv_obj_set_pos(compact_line_now, 45, 38);
    lv_obj_set_style_bg_color(compact_line_now, lv_color_hex(0xEF4444), 0);
    lv_obj_set_style_bg_opa(compact_line_now, LV_OPA_90, 0);
    lv_obj_set_style_border_width(compact_line_now, 0, 0);
    lv_obj_set_style_radius(compact_line_now, 0, 0);
    lv_obj_set_scrollable(compact_line_now, false);
    lv_obj_set_clickable(compact_line_now, false);
    lv_obj_set_hidden(compact_line_now, true);
    compact_lbl_y_max = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_y_max, "-- C");
    lv_obj_set_style_text_font(compact_lbl_y_max, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_lbl_y_max, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(compact_lbl_y_max, 2, 38);
    compact_lbl_y_mid = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_y_mid, "-- C");
    lv_obj_set_style_text_font(compact_lbl_y_mid, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_lbl_y_mid, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(compact_lbl_y_mid, 2, 154);
    compact_lbl_y_min = lv_label_create(compact_card_forecast);
    lv_label_set_text(compact_lbl_y_min, "-- C");
    lv_obj_set_style_text_font(compact_lbl_y_min, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(compact_lbl_y_min, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(compact_lbl_y_min, 2, 244);
    const char *compactRainLabels[3] = {"100%", "50%", "0%"};
    int compactRainOffsets[3] = {38, 154, 244};
    for (int i = 0; i < 3; i++)
    {
        lv_obj_t *lbl_rain_scale = lv_label_create(compact_card_forecast);
        lv_label_set_text(lbl_rain_scale, compactRainLabels[i]);
        lv_obj_set_style_text_font(lbl_rain_scale, &lv_font_montserrat_14, 0);
        lv_obj_set_style_text_color(lbl_rain_scale, lv_color_hex(0xA855F7), 0);
        lv_obj_set_pos(lbl_rain_scale, 478, compactRainOffsets[i]);
    }
    const char *compactTimeLabels[5] = {"00:00", "06:00", "12:00", "18:00", "23:00"};
    int compactTimeOffsets[5] = {15, 122, 230, 338, 445};
    for (int i = 0; i < 5; i++)
    {
        lv_obj_t *lbl_time = lv_label_create(compact_card_forecast);
        lv_label_set_text(lbl_time, compactTimeLabels[i]);
        lv_obj_set_style_text_font(lbl_time, &lv_font_montserrat_14, 0);
        lv_obj_set_style_text_color(lbl_time, lv_color_hex(0x94A3B8), 0);
        lv_obj_set_pos(lbl_time, compactTimeOffsets[i], 279);
        lv_obj_set_width(lbl_time, 60);
        lv_obj_set_height(lbl_time, 17);
        lv_obj_set_style_text_align(lbl_time, LV_TEXT_ALIGN_CENTER, 0);
    }

    compact_alert_card = lv_obj_create(scr_compact);
    lv_obj_set_size(compact_alert_card, 680, 120);
    lv_obj_set_pos(compact_alert_card, 570, 76);
    lv_obj_set_style_bg_color(compact_alert_card, lv_color_hex(0x166534), 0);
    lv_obj_set_style_radius(compact_alert_card, 12, 0);
    lv_obj_set_style_border_width(compact_alert_card, 0, 0);
    compact_alert = lv_label_create(compact_alert_card);
    lv_obj_set_width(compact_alert, 640);
    lv_obj_set_style_text_font(compact_alert, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(compact_alert, lv_color_hex(0xDCFCE7), 0);
    lv_obj_align(compact_alert, LV_ALIGN_LEFT_MID, 20, 0);
    lv_obj_set_style_text_align(compact_alert, LV_TEXT_ALIGN_LEFT, 0);
    setDwdMarqueeText(compact_alert, "");

    compact_trash_card = lv_obj_create(scr_compact);
    lv_obj_set_size(compact_trash_card, 680, 100);
    lv_obj_set_pos(compact_trash_card, 570, 210);
    lv_obj_set_style_bg_color(compact_trash_card, lv_color_hex(0x7DD3FC), 0);
    lv_obj_set_style_radius(compact_trash_card, 12, 0);
    lv_obj_set_style_border_width(compact_trash_card, 0, 0);
    compact_trash = lv_label_create(compact_trash_card);
    lv_label_set_long_mode(compact_trash, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(compact_trash, 640);
    lv_obj_set_style_text_font(compact_trash, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(compact_trash, lv_color_hex(0x0F172A), 0);
    lv_obj_align(compact_trash, LV_ALIGN_LEFT_MID, 20, 0);
    lv_obj_set_style_text_align(compact_trash, LV_TEXT_ALIGN_LEFT, 0);

    lv_obj_t *fuel_card = lv_obj_create(scr_compact);
    lv_obj_set_size(fuel_card, 680, 350);
    lv_obj_set_pos(fuel_card, 570, 330);
    createCardStyle(fuel_card);
    compact_fuel_title = lv_label_create(fuel_card);
    lv_label_set_text(compact_fuel_title, tr(appCfg.lang_idx, STR_FUEL_TITLE));
    lv_obj_set_style_text_font(compact_fuel_title, &lv_font_montserrat_28, 0);
    lv_obj_set_pos(compact_fuel_title, 20, 10);
    for (int i = 0; i < 2; i++)
    {
        int y = 55 + i * 145;
        compact_fuel_name[i] = lv_label_create(fuel_card);
        lv_obj_set_style_text_font(compact_fuel_name[i], &lv_font_montserrat_28, 0);
        lv_obj_set_style_text_color(compact_fuel_name[i], lv_color_hex(0x38BDF8), 0);
        lv_obj_set_pos(compact_fuel_name[i], 20, y);
        lv_obj_set_width(compact_fuel_name[i], 640);
        lv_label_set_long_mode(compact_fuel_name[i], LV_LABEL_LONG_CLIP);
        lv_obj_set_style_text_align(compact_fuel_name[i], LV_TEXT_ALIGN_CENTER, 0);
        compact_fuel_price1[i] = lv_label_create(fuel_card);
        lv_obj_set_style_text_font(compact_fuel_price1[i], &lv_font_montserrat_48, 0);
        lv_obj_set_style_text_color(compact_fuel_price1[i], lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_pos(compact_fuel_price1[i], 20, y + 40);
        lv_obj_set_width(compact_fuel_price1[i], 300);
        lv_obj_set_style_text_align(compact_fuel_price1[i], LV_TEXT_ALIGN_CENTER, 0);
        compact_fuel_price2[i] = lv_label_create(fuel_card);
        lv_obj_set_style_text_font(compact_fuel_price2[i], &lv_font_montserrat_48, 0);
        lv_obj_set_style_text_color(compact_fuel_price2[i], lv_color_hex(0xFBBF24), 0);
        lv_obj_set_pos(compact_fuel_price2[i], 350, y + 40);
        lv_obj_set_width(compact_fuel_price2[i], 300);
        lv_obj_set_style_text_align(compact_fuel_price2[i], LV_TEXT_ALIGN_CENTER, 0);
    }
    syncCompactDashboard();
}

// Baut die normale bzw. grosse Hauptansicht. Gross und Normal verwenden
// weitgehend dieselben Objektinstanzen und unterscheiden sich ueber
// Textmodus und wenige Breiten-/Positionswerte.
void buildDashboard()
{
    uint8_t l = appCfg.lang_idx;
    scr_main = lv_screen_active();
    lv_obj_set_style_bg_color(scr_main, lv_color_hex(0x0F131C), 0);
    lbl_city_header = lv_label_create(scr_main);
    lv_label_set_text(lbl_city_header, appCfg.city.c_str());
    styleCityLabel(lbl_city_header);
    lv_obj_set_style_text_color(lbl_city_header, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(lbl_city_header, 30, STATUS_BAR_Y);
    lv_obj_set_height(lbl_city_header, STATUS_BAR_HEIGHT);
    lv_obj_set_width(lbl_city_header, 250);
    lbl_clock = lv_label_create(scr_main);
    lv_label_set_text(lbl_clock, "--:--:--   --, --.--.----");
    styleStatusLabel(lbl_clock);
    lv_obj_set_style_text_color(lbl_clock, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_clock, 250, STATUS_BAR_Y);
    lv_obj_set_height(lbl_clock, STATUS_BAR_HEIGHT);
    lv_obj_set_width(lbl_clock, 360);
    lv_label_set_long_mode(lbl_clock, LV_LABEL_LONG_CLIP);
    updateCityMarquee(lbl_city_header, lv_obj_get_x(lbl_clock));
    lbl_battery = lv_label_create(scr_main);
    lv_label_set_text(lbl_battery, "Bat: --%");
    styleStatusLabel(lbl_battery);
    lv_obj_set_style_text_color(lbl_battery, lv_color_hex(0xCBD5E1), 0);
    lv_obj_set_width(lbl_battery, 110);
    lv_obj_set_height(lbl_battery, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_align(lbl_battery, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(lbl_battery, 565, STATUS_BAR_Y);
    lbl_status = lv_label_create(scr_main);
    lv_label_set_text(lbl_status, tr(l, STR_STARTING));
    styleStatusLabel(lbl_status);
    lv_obj_set_style_text_color(lbl_status, lv_color_hex(0x8E9BB0), 0);
    lv_obj_set_width(lbl_status, 200);
    lv_obj_set_height(lbl_status, STATUS_BAR_HEIGHT);
    lv_obj_set_style_text_align(lbl_status, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(lbl_status, 665, STATUS_BAR_Y);
    lv_obj_t *btn_night = lv_button_create(scr_main);
    lv_obj_set_size(btn_night, 95, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_night, LV_ALIGN_TOP_RIGHT, -295, STATUS_BAR_Y);
    lv_obj_set_style_bg_color(btn_night, lv_color_hex(0x1E293B), 0);
    lv_obj_set_style_radius(btn_night, 12, 0);
    lv_obj_add_event_cb(btn_night, night_btn_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_night = lv_label_create(btn_night);
    lv_label_set_text(lbl_btn_night, tr(l, STR_NIGHT_BTN));
    lv_obj_set_style_text_font(lbl_btn_night, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_btn_night);
    lv_obj_t *btn_refresh = lv_button_create(scr_main);
    lv_obj_set_size(btn_refresh, 115, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_refresh, LV_ALIGN_TOP_RIGHT, -165, STATUS_BAR_Y);
    lv_obj_set_style_radius(btn_refresh, 12, 0);
    lv_obj_add_event_cb(btn_refresh, refresh_btn_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_refresh = lv_label_create(btn_refresh);
    lv_label_set_text(lbl_btn_refresh, tr(l, STR_UPDATE_BTN));
    lv_obj_set_style_text_font(lbl_btn_refresh, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_btn_refresh);
    lv_obj_t *btn_setup = lv_button_create(scr_main);
    lv_obj_set_size(btn_setup, 115, STATUS_BAR_HEIGHT);
    lv_obj_align(btn_setup, LV_ALIGN_TOP_RIGHT, -30, STATUS_BAR_Y);
    lv_obj_set_style_bg_color(btn_setup, lv_color_hex(0x334155), 0);
    lv_obj_set_style_radius(btn_setup, 12, 0);
    lv_obj_add_event_cb(btn_setup, open_setup_cb, LV_EVENT_CLICKED, NULL);
    lbl_btn_setup = lv_label_create(btn_setup);
    lv_label_set_text(lbl_btn_setup, tr(l, STR_SETUP_BTN));
    lv_obj_set_style_text_font(lbl_btn_setup, &lv_font_montserrat_20, 0);
    lv_obj_center(lbl_btn_setup);
    // Linke Spalte oben: Aktuelles Wetter + ENV.III Innenklima (400 x 248 px)
    card_current = lv_obj_create(scr_main);
    lv_obj_set_size(card_current, 400, 248);
    lv_obj_set_pos(card_current, 30, 76);
    createCardStyle(card_current);
    icon_cur_container = lv_obj_create(card_current);
    lv_obj_set_size(icon_cur_container, 130, 110);
    lv_obj_set_style_bg_opa(icon_cur_container, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(icon_cur_container, 0, 0);
    lv_obj_set_scrollable(icon_cur_container, false);
    lv_obj_set_pos(icon_cur_container, 0, 0);
    lbl_cur_temp = lv_label_create(card_current);
    lv_label_set_text(lbl_cur_temp, "--.- C");
    lv_obj_set_style_text_font(lbl_cur_temp, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(lbl_cur_temp, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_pos(lbl_cur_temp, 145, 24);
    lbl_cur_desc = lv_label_create(card_current);
    lv_label_set_text(lbl_cur_desc, tr(l, STR_WEATHER_LOADING));
    lv_obj_set_style_text_font(lbl_cur_desc, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(lbl_cur_desc, lv_color_hex(0xE2E8F0), 0);
    lv_obj_set_pos(lbl_cur_desc, 10, 112);
    lbl_indoor_env = lv_label_create(card_current);
    lv_label_set_text(lbl_indoor_env, "");
    lv_obj_set_style_text_font(lbl_indoor_env, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(lbl_indoor_env, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_indoor_env, 10, 140);
    lv_obj_set_hidden(lbl_indoor_env, true);
    lbl_cur_details = lv_label_create(card_current);
    lv_label_set_text(lbl_cur_details, "---");
    lv_label_set_long_mode(lbl_cur_details, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(lbl_cur_details, 372);
    lv_obj_set_style_text_font(lbl_cur_details, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_cur_details, lv_color_hex(0x94A3B8), 0);
    lv_obj_set_pos(lbl_cur_details, 10, 146);
    // Linke Spalte Mitte 1: DWD Wetterwarnungen Banner (400 x 44 px)
    card_alert = lv_obj_create(scr_main);
    lv_obj_set_size(card_alert, 400, 44);
    lv_obj_set_pos(card_alert, 30, 332);
    lv_obj_set_style_bg_color(card_alert, lv_color_hex(0x166534), 0);
    lv_obj_set_style_border_width(card_alert, 0, 0);
    lv_obj_set_style_radius(card_alert, 12, 0);
    lv_obj_set_scrollable(card_alert, false);
    lbl_alert = lv_label_create(card_alert);
    lv_obj_set_width(lbl_alert, 372);
    lv_obj_set_style_text_font(lbl_alert, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_alert, lv_color_hex(0xDCFCE7), 0);
    lv_obj_align(lbl_alert, LV_ALIGN_LEFT_MID, 4, 0);
    setDwdMarqueeText(lbl_alert, tr(l, STR_DWD_CHECKING));
    // Linke Spalte Mitte 2: Eigenes Müllkalender-Banner (400 x 44 px, Hellblau / Sonnengelb)
    card_trash = lv_obj_create(scr_main);
    lv_obj_set_size(card_trash, 400, 44);
    lv_obj_set_pos(card_trash, 30, 384);
    lv_obj_set_style_bg_color(card_trash, lv_color_hex(0x7DD3FC), 0);
    lv_obj_set_style_border_width(card_trash, 0, 0);
    lv_obj_set_style_radius(card_trash, 12, 0);
    lv_obj_set_scrollable(card_trash, false);
    lbl_trash = lv_label_create(card_trash);
    lv_label_set_text(lbl_trash, tr(l, STR_TRASH_LOADING));
    lv_label_set_long_mode(lbl_trash, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(lbl_trash, 372);
    lv_obj_set_style_text_font(lbl_trash, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_trash, lv_color_hex(0x0F172A), 0);
    lv_obj_align(lbl_trash, LV_ALIGN_LEFT_MID, 4, 0);
    // Linke Spalte unten: 2 Tankstellen (400 x 254 px)
    card_fuel = lv_obj_create(scr_main);
    lv_obj_set_size(card_fuel, 400, 254);
    lv_obj_set_pos(card_fuel, 30, 436);
    createCardStyle(card_fuel);
    lbl_f_title = lv_label_create(card_fuel);
    lv_label_set_text(lbl_f_title, tr(l, STR_FUEL_TITLE));
    lv_obj_set_style_text_font(lbl_f_title, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_f_title, lv_color_hex(0x8E9BB0), 0);
    lv_obj_set_pos(lbl_f_title, 8, 2);
    for (int i = 0; i < 2; i++)
    {
        int yBase = 34 + i * 102;
        lbl_st_name[i] = lv_label_create(card_fuel);
        lv_label_set_text(lbl_st_name[i], tr(l, STR_UNASSIGNED));
        lv_obj_set_style_text_font(lbl_st_name[i], &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(lbl_st_name[i], lv_color_hex(0x38BDF8), 0);
        lv_obj_set_pos(lbl_st_name[i], 8, yBase);
        lbl_st_price1[i] = lv_label_create(card_fuel);
        lv_label_set_text(lbl_st_price1[i], "");
        lv_obj_set_style_text_font(lbl_st_price1[i], &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(lbl_st_price1[i], lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_pos(lbl_st_price1[i], 8, yBase + 28);
        lv_obj_set_width(lbl_st_price1[i], 175);
        lv_label_set_long_mode(lbl_st_price1[i], LV_LABEL_LONG_CLIP);
        lbl_st_price2[i] = lv_label_create(card_fuel);
        lv_label_set_text(lbl_st_price2[i], "");
        lv_obj_set_style_text_font(lbl_st_price2[i], &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(lbl_st_price2[i], lv_color_hex(0xFBBF24), 0);
        lv_obj_set_pos(lbl_st_price2[i], 195, yBase + 28);
        lv_obj_set_width(lbl_st_price2[i], 175);
        lv_label_set_long_mode(lbl_st_price2[i], LV_LABEL_LONG_CLIP);
        if (i == 0)
        {
            lv_obj_t *sep = lv_obj_create(card_fuel);
            lv_obj_set_size(sep, 355, 1);
            lv_obj_set_style_bg_color(sep, lv_color_hex(0x2D384E), 0);
            lv_obj_set_style_border_width(sep, 0, 0);
            lv_obj_set_pos(sep, 8, yBase + 74);
        }
    }
    // Rechte Spalte oben: 5-Tage-Karten (klickbar für 24h-Chart!)
    int cardW = 148, cardGap = 15, startX = 450;
    for (int i = 0; i < 5; i++)
    {
        day_cards[i] = lv_obj_create(scr_main);
        lv_obj_set_size(day_cards[i], cardW, 230);
        lv_obj_set_pos(day_cards[i], startX + i * (cardW + cardGap), 80);
        createCardStyle(day_cards[i]);
        lv_obj_set_clickable(day_cards[i], true);
        lv_obj_add_event_cb(day_cards[i], day_card_click_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        lbl_day_name[i] = lv_label_create(day_cards[i]);
        lv_label_set_text(lbl_day_name[i], "---");
        lv_obj_set_style_text_font(lbl_day_name[i], &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(lbl_day_name[i], lv_color_hex(0xFFFFFF), 0);
        lv_obj_align(lbl_day_name[i], LV_ALIGN_TOP_MID, 0, 4);
        icon_day_container[i] = lv_obj_create(day_cards[i]);
        lv_obj_set_size(icon_day_container[i], 110, 95);
        lv_obj_set_style_bg_opa(icon_day_container[i], LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(icon_day_container[i], 0, 0);
        lv_obj_set_scrollable(icon_day_container[i], false);
        lv_obj_set_clickable(icon_day_container[i], false);
        lv_obj_align(icon_day_container[i], LV_ALIGN_CENTER, 0, -2);
        lbl_day_temp[i] = lv_label_create(day_cards[i]);
        lv_label_set_text(lbl_day_temp[i], "-- / --");
        lv_obj_set_style_text_font(lbl_day_temp[i], &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(lbl_day_temp[i], lv_color_hex(0xE2E8F0), 0);
        lv_obj_align(lbl_day_temp[i], LV_ALIGN_BOTTOM_MID, 0, -6);
    }
    // Rechte Spalte unten: 24h-Chart
    card_chart = lv_obj_create(scr_main);
    lv_obj_set_size(card_chart, 800, 360);
    lv_obj_set_pos(card_chart, 450, 330);
    createCardStyle(card_chart);
    lbl_chart_range = lv_label_create(card_chart);
    lv_label_set_text(lbl_chart_range, "24h");
    lv_obj_set_style_text_font(lbl_chart_range, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lbl_chart_range, lv_color_hex(0x8E9BB0), 0);
    lv_obj_align(lbl_chart_range, LV_ALIGN_TOP_LEFT, 10, 4);
    lv_obj_set_width(lbl_chart_range, 170);
    lv_label_set_long_mode(lbl_chart_range, LV_LABEL_LONG_CLIP);
    lbl_chart_temp_legend = lv_label_create(card_chart);
    lv_label_set_text(lbl_chart_temp_legend, LV_SYMBOL_MINUS " Temperatur");
    lv_obj_set_style_text_font(lbl_chart_temp_legend, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lbl_chart_temp_legend, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_chart_temp_legend, 190, 4);
    lv_obj_set_width(lbl_chart_temp_legend, 300);
    lv_label_set_long_mode(lbl_chart_temp_legend, LV_LABEL_LONG_CLIP);
    lbl_chart_rain_legend = lv_label_create(card_chart);
    lv_label_set_text(lbl_chart_rain_legend, LV_SYMBOL_MINUS " Regenrisiko");
    lv_obj_set_style_text_font(lbl_chart_rain_legend, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(lbl_chart_rain_legend, lv_color_hex(0xA855F7), 0);
    lv_obj_set_pos(lbl_chart_rain_legend, 500, 4);
    lv_obj_set_width(lbl_chart_rain_legend, 290);
    lv_label_set_long_mode(lbl_chart_rain_legend, LV_LABEL_LONG_CLIP);
    chart_hourly = lv_chart_create(card_chart);
    lv_obj_set_size(chart_hourly, 645, 245);
    lv_obj_set_pos(chart_hourly, 65, 42);
    lv_chart_set_type(chart_hourly, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(chart_hourly, 24);
    lv_chart_set_div_line_count(chart_hourly, 4, 8);
    lv_obj_set_style_bg_color(chart_hourly, lv_color_hex(0x151B28), 0);
    lv_obj_set_style_border_color(chart_hourly, lv_color_hex(0x2D384E), 0);
    ser_temp = lv_chart_add_series(chart_hourly, lv_color_hex(0x38BDF8), LV_CHART_AXIS_PRIMARY_Y);
    ser_rain = lv_chart_add_series(chart_hourly, lv_color_hex(0xA855F7), LV_CHART_AXIS_SECONDARY_Y);
    line_now = lv_obj_create(card_chart);
    lv_obj_set_size(line_now, 2, 245);
    lv_obj_set_pos(line_now, 65, 42);
    lv_obj_set_style_bg_color(line_now, lv_color_hex(0xEF4444), 0);
    lv_obj_set_style_bg_opa(line_now, LV_OPA_90, 0);
    lv_obj_set_style_border_width(line_now, 0, 0);
    lv_obj_set_style_radius(line_now, 0, 0);
    lv_obj_set_scrollable(line_now, false);
    lv_obj_set_clickable(line_now, false);
    lv_obj_set_hidden(line_now, true);
    lbl_y_max = lv_label_create(card_chart);
    lv_label_set_text(lbl_y_max, "-- C");
    lv_obj_set_style_text_font(lbl_y_max, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_y_max, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_y_max, 8, 42);
    lbl_y_mid = lv_label_create(card_chart);
    lv_label_set_text(lbl_y_mid, "-- C");
    lv_obj_set_style_text_font(lbl_y_mid, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_y_mid, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_y_mid, 8, 156);
    lbl_y_min = lv_label_create(card_chart);
    lv_label_set_text(lbl_y_min, "-- C");
    lv_obj_set_style_text_font(lbl_y_min, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(lbl_y_min, lv_color_hex(0x38BDF8), 0);
    lv_obj_set_pos(lbl_y_min, 8, 270);
    const char *rLabels[3] = {"100%", "50%", "0%"};
    int rOffsets[3] = {42, 156, 270};
    for (int i = 0; i < 3; i++)
    {
        lv_obj_t *lbl_r = lv_label_create(card_chart);
        lv_label_set_text(lbl_r, rLabels[i]);
        lv_obj_set_style_text_font(lbl_r, &lv_font_montserrat_14, 0);
        lv_obj_set_style_text_color(lbl_r, lv_color_hex(0xA855F7), 0);
        lv_obj_set_pos(lbl_r, 720, rOffsets[i]);
    }
    const char *xLabels[5] = {"00:00", "06:00", "12:00", "18:00", "23:00"};
    int xOffsets[5] = {65, 218, 372, 526, 665};
    for (int i = 0; i < 5; i++)
    {
        lv_obj_t *lbl_x = lv_label_create(card_chart);
        lv_label_set_text(lbl_x, xLabels[i]);
        lv_obj_set_style_text_font(lbl_x, &lv_font_montserrat_14, 0);
        lv_obj_set_style_text_color(lbl_x, lv_color_hex(0x94A3B8), 0);
        lv_obj_set_pos(lbl_x, xOffsets[i], 296);
    }
}
