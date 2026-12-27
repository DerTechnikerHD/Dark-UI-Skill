#pragma once
#include <lvgl.h>

// ControlTheme – dunkle Bedienoberfläche für LVGL 9
//
// Accent = ausgewählt oder eingeschaltet, Go = auslösen, Alert = Fehler oder Not-Aus.
// Sonst keine Farbe: Bunt sind nur die Daten.

#define CT_HOUSING      lv_color_hex(0x15171B)
#define CT_SURFACE      lv_color_hex(0x20242A)
#define CT_KEY          lv_color_hex(0x2F343C)
#define CT_LINE         lv_color_hex(0x363C45)
#define CT_LINE_STRONG  lv_color_hex(0x4C5460)
#define CT_ACCENT       lv_color_hex(0xFFB21A)
#define CT_ACCENT_DIM   lv_color_hex(0x43330F)
#define CT_ON_ACCENT    lv_color_hex(0x1A1203)
#define CT_GO           lv_color_hex(0x1B6B3A)
#define CT_OK           lv_color_hex(0x46CF78)
#define CT_ALERT        lv_color_hex(0xF25546)
#define CT_ALERT_DIM    lv_color_hex(0x5E211C)
#define CT_TEXT         lv_color_hex(0xF1F2F4)
#define CT_TEXT_DIM     lv_color_hex(0xAAB1BC)
#define CT_MUTED        lv_color_hex(0x757D89)

#define CT_TOUCH_H   48    // Mindesthöhe jeder Schaltfläche
#define CT_TOPBAR_H  56
#define CT_NAV_H     64
#define CT_RADIUS    6
#define CT_GAP       4

extern lv_font_t ct_font_s, ct_font_m, ct_font_l, ct_font_xl;   // 14, 16, 20, 24 px

// Nach lv_init() und lv_display_create() einmal aufrufen
void ct_theme_init(lv_display_t* disp);

// Fläche ohne Rand, Innenabstand, Rundung und Scrollen
lv_obj_t* ct_box(lv_obj_t* parent, int x, int y, int w, int h, lv_color_t bg);
lv_obj_t* ct_label(lv_obj_t* parent, const char* text, const lv_font_t* font, lv_color_t color);

enum CtKey { CT_KEY_NORMAL, CT_KEY_PRIMARY, CT_KEY_GO, CT_KEY_ALERT };
// Breite darf LV_SIZE_CONTENT sein. Beschriftung = lv_obj_get_child(key, 0)
lv_obj_t* ct_key(lv_obj_t* parent, const char* text, int w, int h, lv_event_cb_t cb,
                 void* user_data = nullptr, CtKey kind = CT_KEY_NORMAL);
// Lampe an oder aus. Für eine Alert-Taste kind = CT_KEY_ALERT angeben
void ct_key_lit(lv_obj_t* key, bool on, CtKey kind = CT_KEY_NORMAL);

// Wertkachel: Füllhöhe = Wert, Füllfarbe = echte Farbe des Geräts
struct CtTile {
    lv_obj_t *root, *fill, *number, *name, *value;
    int inner;
    int last_value;
    bool last_selected;
    lv_color_t last_color;
};
CtTile ct_tile(lv_obj_t* parent, int x, int y, int w, int h, int number, const char* name,
               lv_event_cb_t cb, void* user_data = nullptr);
// value 0..100. Zeichnet nur, wenn sich etwas geändert hat
void ct_tile_set(CtTile& t, int value, lv_color_t color, bool selected);

// Navigationstaste: Symbol über Wort, eckig
lv_obj_t* ct_nav_item(lv_obj_t* parent, int x, int w, const char* symbol, const char* text,
                      lv_event_cb_t cb, void* user_data = nullptr);
void ct_nav_active(lv_obj_t* item, bool active);

// Gegen Doppeltippen: im Callback einer Umschalttaste "if (!ct_accept_tap()) return;"
bool ct_accept_tap(uint32_t pause_ms = 250);
