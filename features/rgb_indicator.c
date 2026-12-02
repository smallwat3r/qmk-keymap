// RGB indicator, rgblight layers
// Base: white
// Caps Word/Caps Lock: red
// OSM Shift: green
// Toggle ON: single blue flash
// Toggle OFF and autocorrect applied: double blue flash

#include QMK_KEYBOARD_H
#include "indicator.h"

#if !defined(RGBLIGHT_LAYERS) || !defined(RGBLIGHT_LAYER_BLINK)
#    error "rgb_indicator needs RGBLIGHT_LAYERS and RGBLIGHT_LAYER_BLINK in config.h"
#endif

// Index of each rgblight layer, rgb_layers lists them in this order.
enum rgb_indicator_layer {
    RGB_LAYER_BASE,
    RGB_LAYER_CAPS,
    RGB_LAYER_OSM_SHIFT,
    RGB_LAYER_FLASH,
};

static const rgblight_segment_t PROGMEM default_layer[]   = RGBLIGHT_LAYER_SEGMENTS({0, 1, HSV_WHITE});
static const rgblight_segment_t PROGMEM capslock_layer[]  = RGBLIGHT_LAYER_SEGMENTS({0, 1, HSV_RED});
static const rgblight_segment_t PROGMEM osm_shift_layer[] = RGBLIGHT_LAYER_SEGMENTS({0, 1, HSV_GREEN});
static const rgblight_segment_t PROGMEM flash_layer[]     = RGBLIGHT_LAYER_SEGMENTS({0, 1, HSV_BLUE});

static const rgblight_segment_t *const PROGMEM rgb_layers[] = RGBLIGHT_LAYERS_LIST(default_layer, capslock_layer, osm_shift_layer, flash_layer);

#define RGB_FLASH_INTERVAL_MS 250

// Caps Lock and Caps Word share the red layer, which stays on while either is
// active. Both are tracked so that one turning off cannot clear the other.
static bool caps_lock_active = false;
static bool caps_word_active = false;

static void update_caps_layer(void) {
    rgblight_set_layer_state(RGB_LAYER_CAPS, caps_lock_active || caps_word_active);
}

// The keymap never changes its default layer, so the base colour is set once.
void indicator_init(void) {
    rgblight_layers = rgb_layers;
    rgblight_set_layer_state(RGB_LAYER_BASE, true);
}

void indicator_caps_lock(bool active) {
    caps_lock_active = active;
    update_caps_layer();
}

void indicator_caps_word(bool active) {
    caps_word_active = active;
    update_caps_layer();
}

void indicator_oneshot_mods(uint8_t mods) {
    rgblight_set_layer_state(RGB_LAYER_OSM_SHIFT, (mods & MOD_MASK_SHIFT) != 0);
}

void indicator_flash(uint8_t count) {
    if (count == 0) return;
    rgblight_blink_layer_repeat(RGB_LAYER_FLASH, RGB_FLASH_INTERVAL_MS, count);
}

void indicator_autocorrected(void) {
    indicator_flash(2);
}
