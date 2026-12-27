#include "ControlTheme.h"

// In lv_conf.h einschalten: LV_FONT_MONTSERRAT_14, _16, _20, _24
// Umlaute: Datei mit umlaut_schriften.py erzeugen, mitkompilieren und CT_UMLAUTS definieren
#ifdef CT_UMLAUTS
extern "C" { extern const lv_font_t font_umlaut_14, font_umlaut_16, font_umlaut_20, font_umlaut_24; }
#define CT_FALLBACK(size) &font_umlaut_##size
#else
#define CT_FALLBACK(size) nullptr
#endif

lv_font_t ct_font_s, ct_font_m, ct_font_l, ct_font_xl;

static void make_font(lv_font_t& dst, const lv_font_t& base, const lv_font_t* fallback) {
    dst = base;
    dst.fallback = fallback;
}

void ct_theme_init(lv_display_t* disp) {
    make_font(ct_font_s,  lv_font_montserrat_14, CT_FALLBACK(14));
    make_font(ct_font_m,  lv_font_montserrat_16, CT_FALLBACK(16));
    make_font(ct_font_l,  lv_font_montserrat_20, CT_FALLBACK(20));
    make_font(ct_font_xl, lv_font_montserrat_24, CT_FALLBACK(24));
    // Dunkles Grundthema, damit auch Tastatur, Auswahlliste und Slider passen
    lv_display_set_theme(disp, lv_theme_default_init(disp, CT_ACCENT, CT_OK, true, &ct_font_m));
    lv_obj_t* screen = lv_display_get_screen_active(disp);
    lv_obj_set_style_bg_color(screen, CT_HOUSING, 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
}

lv_obj_t* ct_box(lv_obj_t* parent, int x, int y, int w, int h, lv_color_t bg) {
    lv_obj_t* o = lv_obj_create(parent);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_style_bg_color(o, bg, 0);
    lv_obj_set_style_border_width(o, 0, 0);
    lv_obj_set_style_pad_all(o, 0, 0);
    lv_obj_set_style_radius(o, 0, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    return o;
}

lv_obj_t* ct_label(lv_obj_t* parent, const char* text, const lv_font_t* font, lv_color_t color) {
    lv_obj_t* l = lv_label_create(parent);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    return l;
}

// ── Taste ────────────────────────────────────────────────────

lv_obj_t* ct_key(lv_obj_t* parent, const char* text, int w, int h, lv_event_cb_t cb, void* user_data, CtKey kind) {
    lv_obj_t* k = lv_button_create(parent);
    lv_obj_set_size(k, w, h);
    lv_obj_set_style_radius(k, CT_RADIUS, 0);
    lv_obj_set_style_shadow_width(k, 0, 0);
    lv_obj_set_style_pad_all(k, 0, 0);
    if (w == LV_SIZE_CONTENT) lv_obj_set_style_pad_hor(k, 14, 0);
    if (cb) lv_obj_add_event_cb(k, cb, LV_EVENT_CLICKED, user_data);
    lv_obj_center(ct_label(k, text, &ct_font_m, CT_TEXT));
    ct_key_lit(k, false, kind);
    return k;
}

void ct_key_lit(lv_obj_t* key, bool on, CtKey kind) {
    lv_color_t bg = kind == CT_KEY_ALERT ? (on ? CT_ALERT : CT_ALERT_DIM)
                  : on || kind == CT_KEY_PRIMARY ? CT_ACCENT
                  : kind == CT_KEY_GO ? CT_GO : CT_KEY;
    bool dark_ink = on || kind == CT_KEY_PRIMARY;
    lv_obj_set_style_bg_color(key, bg, 0);
    lv_obj_set_style_text_color(lv_obj_get_child(key, 0), dark_ink ? CT_ON_ACCENT : CT_TEXT, 0);
}

// ── Wertkachel ───────────────────────────────────────────────

CtTile ct_tile(lv_obj_t* parent, int x, int y, int w, int h, int number, const char* name,
               lv_event_cb_t cb, void* user_data) {
    CtTile t = {};
    t.last_value = -1;
    t.inner = h - 4;   // ohne Rand. Nicht lv_obj_get_height(): vor dem ersten Layout ist das 0
    t.root = ct_box(parent, x, y, w, h, CT_SURFACE);
    lv_obj_set_style_border_width(t.root, 2, 0);
    lv_obj_set_style_border_color(t.root, CT_LINE, 0);
    lv_obj_set_style_radius(t.root, CT_RADIUS, 0);
    lv_obj_add_flag(t.root, LV_OBJ_FLAG_CLICKABLE);
    if (cb) lv_obj_add_event_cb(t.root, cb, LV_EVENT_CLICKED, user_data);

    t.fill = ct_box(t.root, 0, 0, w - 4, 3, CT_SURFACE);
    lv_obj_align(t.fill, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_border_side(t.fill, LV_BORDER_SIDE_TOP, 0);
    lv_obj_set_style_border_width(t.fill, 3, 0);
    lv_obj_remove_flag(t.fill, LV_OBJ_FLAG_CLICKABLE);

    bool large = h >= 76;   // darunter ist für den Namen kein Platz
    t.number = ct_label(t.root, "", large ? &ct_font_xl : &ct_font_m, CT_TEXT);
    lv_label_set_text_fmt(t.number, "%d", number);
    lv_obj_align(t.number, LV_ALIGN_TOP_LEFT, 6, large ? 4 : 2);
    if (large && name && name[0]) {
        t.name = ct_label(t.root, name, &ct_font_s, CT_TEXT_DIM);
        lv_obj_set_size(t.name, w - 14, 17);
        lv_label_set_long_mode(t.name, LV_LABEL_LONG_DOT);
        lv_obj_align(t.name, LV_ALIGN_TOP_LEFT, 6, 32);
    }
    t.value = ct_label(t.root, "", large ? &ct_font_l : &ct_font_s, CT_MUTED);
    lv_obj_align(t.value, LV_ALIGN_BOTTOM_RIGHT, -6, large ? -4 : -1);
    ct_tile_set(t, 0, CT_ACCENT, false);
    return t;
}

void ct_tile_set(CtTile& t, int value, lv_color_t color, bool selected) {
    value = LV_CLAMP(0, value, 100);
    if (value == t.last_value && selected == t.last_selected && lv_color_eq(color, t.last_color)) return;
    t.last_value = value;
    t.last_selected = selected;
    t.last_color = color;

    if (value > 0) {
        lv_obj_remove_flag(t.fill, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_height(t.fill, LV_MAX(3, value * t.inner / 100));
        lv_obj_set_style_border_color(t.fill, color, 0);
        // Gedämpft, damit Schrift lesbar bleibt: 43 %, helle Farben 30 %
        lv_obj_set_style_bg_color(t.fill, lv_color_mix(color, CT_SURFACE, lv_color_luminance(color) > 140 ? 77 : 110), 0);
    } else lv_obj_add_flag(t.fill, LV_OBJ_FLAG_HIDDEN);

    lv_label_set_text_fmt(t.value, "%d", value);
    lv_obj_set_style_text_color(t.value, value > 0 ? CT_TEXT : CT_MUTED, 0);
    if (t.name) lv_obj_set_style_text_color(t.name, value > 0 ? CT_TEXT : CT_TEXT_DIM, 0);
    lv_obj_set_style_border_color(t.root, selected ? CT_ACCENT : CT_LINE, 0);
    lv_obj_set_style_bg_color(t.root, selected ? CT_ACCENT_DIM : CT_SURFACE, 0);
    // Auf hoher Füllung wäre Akzent auf heller Farbe schlecht lesbar
    lv_obj_set_style_text_color(t.number, selected && value < 55 ? CT_ACCENT : CT_TEXT, 0);
}

// ── Navigation ───────────────────────────────────────────────

lv_obj_t* ct_nav_item(lv_obj_t* parent, int x, int w, const char* symbol, const char* text,
                      lv_event_cb_t cb, void* user_data) {
    lv_obj_t* b = lv_button_create(parent);
    lv_obj_set_pos(b, x, 0);
    lv_obj_set_size(b, w, CT_NAV_H);
    lv_obj_set_style_radius(b, 0, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_set_style_border_side(b, LV_BORDER_SIDE_TOP, 0);
    lv_obj_set_style_border_width(b, 3, 0);
    if (cb) lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, user_data);
    lv_obj_align(ct_label(b, symbol, &ct_font_xl, CT_TEXT_DIM), LV_ALIGN_TOP_MID, 0, 6);
    lv_obj_align(ct_label(b, text, &ct_font_s, CT_TEXT_DIM), LV_ALIGN_BOTTOM_MID, 0, -6);
    ct_nav_active(b, false);
    return b;
}

void ct_nav_active(lv_obj_t* item, bool active) {
    lv_obj_set_style_bg_color(item, active ? CT_KEY : CT_SURFACE, 0);
    lv_obj_set_style_border_color(item, active ? CT_ACCENT : CT_SURFACE, 0);
    lv_obj_set_style_text_color(lv_obj_get_child(item, 0), active ? CT_ACCENT : CT_TEXT_DIM, 0);
    lv_obj_set_style_text_color(lv_obj_get_child(item, 1), active ? CT_TEXT : CT_TEXT_DIM, 0);
}

bool ct_accept_tap(uint32_t pause_ms) {
    static uint32_t last = 0;
    static bool first = true;
    uint32_t now = lv_tick_get();
    if (!first && now - last < pause_ms) return false;
    first = false;
    last = now;
    return true;
}
