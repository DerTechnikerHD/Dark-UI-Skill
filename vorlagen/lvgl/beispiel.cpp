// Beispielseite für 800×480: Kopfleiste, Kachelraster, Navigation. example_build() nach ct_theme_init() aufrufen.
#include "ControlTheme.h"

static CtTile tiles[12];
static lv_obj_t* nav[4];

static void nav_cb(lv_event_t* e) {
    int n = (int)(intptr_t)lv_event_get_user_data(e);
    for (int i = 0; i < 4; i++) ct_nav_active(nav[i], i == n);
}

static void mute_cb(lv_event_t* e) {
    if (!ct_accept_tap()) return;
    static bool on = false;
    // Im echten Projekt: Befehl senden und die Lampe erst schalten, wenn das Gerät es meldet
    ct_key_lit(lv_event_get_target_obj(e), on = !on);
}

void example_build() {
    lv_obj_t* screen = lv_screen_active();

    lv_obj_t* top = ct_box(screen, 0, 0, 800, CT_TOPBAR_H, CT_SURFACE);
    lv_obj_set_layout(top, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(top, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(top, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_left(top, 14, 0);
    lv_obj_set_style_pad_right(top, 4, 0);
    lv_obj_set_style_pad_gap(top, 6, 0);
    ct_label(top, LV_SYMBOL_OK, &ct_font_l, CT_OK);
    lv_obj_t* title = ct_label(top, "Werkstatt", &ct_font_l, CT_TEXT);
    lv_obj_set_flex_grow(title, 1);
    ct_key_lit(ct_key(top, "Ton aus", LV_SIZE_CONTENT, CT_TOUCH_H, mute_cb), false);
    ct_key_lit(ct_key(top, "Pause", LV_SIZE_CONTENT, CT_TOUCH_H, mute_cb), true);
    ct_box(top, 0, 0, 10, 1, CT_SURFACE);   // Abstand: die Not-Taste soll niemand aus Versehen treffen
    ct_key(top, "Alles aus", LV_SIZE_CONTENT, CT_TOUCH_H, nullptr, nullptr, CT_KEY_ALERT);

    const int cols = 4, rows = 3, h = 480 - CT_TOPBAR_H - CT_NAV_H;
    const int tw = (800 - (cols + 1) * CT_GAP) / cols, th = (h - (rows + 1) * CT_GAP) / rows;
    lv_obj_t* page = ct_box(screen, 0, CT_TOPBAR_H, 800, h, CT_HOUSING);
    static const uint32_t colors[] = { 0xFFE2B0, 0x3A6CFF, 0x22C55E, 0xD946EF, 0xFFFFFF, 0xFFB21A };
    for (int i = 0; i < cols * rows; i++) {
        tiles[i] = ct_tile(page, CT_GAP + i % cols * (tw + CT_GAP), CT_GAP + i / cols * (th + CT_GAP), tw, th,
                           i + 1, i % 3 ? "Leuchte" : "Arbeitsplatzleuchte links", nullptr);
        ct_tile_set(tiles[i], i * 37 % 101, lv_color_hex(colors[i % 6]), i == 1 || i == 2);
    }

    lv_obj_t* bar = ct_box(screen, 0, 480 - CT_NAV_H, 800, CT_NAV_H, CT_SURFACE);
    static const char* const item[4][2] = { { LV_SYMBOL_KEYBOARD, "Kanäle" }, { LV_SYMBOL_PLAY, "Abläufe" },
                                            { LV_SYMBOL_LIST, "Protokoll" }, { LV_SYMBOL_SETTINGS, "Einstellungen" } };
    for (int i = 0; i < 4; i++) nav[i] = ct_nav_item(bar, i * 200, 200, item[i][0], item[i][1], nav_cb, (void*)(intptr_t)i);
    ct_nav_active(nav[0], true);
}
