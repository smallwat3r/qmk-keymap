// LED indicator, a single LED on LED_INDICATOR_PIN
// Power-up: 3 slow blinks
// Caps Word: solid on (Caps Lock is not shown)
// OSM Shift: slow blink
// Autocorrect applied: double flash
// Toggle ON: single flash
// Toggle OFF: double flash

#include QMK_KEYBOARD_H
#include "indicator.h"

#if !defined(LED_INDICATOR_PIN) || !defined(LED_INDICATOR_ON_STATE)
#    error "indicator_led needs LED_INDICATOR_PIN and LED_INDICATOR_ON_STATE in config.h"
#endif

#define LED_BLINK_INTERVAL_MS 150
#define LED_FLASH_INTERVAL_MS 60

static bool           osm_active       = false;
static bool           caps_word_active = false;
static bool           blink_state      = false;
static uint8_t        flash_count      = 0;
static uint8_t        flash_target     = 0;
static uint32_t       flash_interval   = LED_FLASH_INTERVAL_MS; // set by each start_flash()
static deferred_token blink_token      = INVALID_DEFERRED_TOKEN;
static deferred_token flash_token      = INVALID_DEFERRED_TOKEN;

static uint32_t blink_callback(uint32_t trigger_time, void *cb_arg);

static void cancel_blink(void) {
    if (blink_token != INVALID_DEFERRED_TOKEN) {
        cancel_deferred_exec(blink_token);
        blink_token = INVALID_DEFERRED_TOKEN;
    }
}

static void cancel_flash(void) {
    if (flash_token != INVALID_DEFERRED_TOKEN) {
        cancel_deferred_exec(flash_token);
        flash_token  = INVALID_DEFERRED_TOKEN;
        flash_count  = 0;
        flash_target = 0;
    }
}

static void led_pin_set(bool on) {
    gpio_write_pin(LED_INDICATOR_PIN, on ? LED_INDICATOR_ON_STATE : !LED_INDICATOR_ON_STATE);
}

static void restore_indicator_state(void) {
    if (caps_word_active) {
        led_pin_set(true);
    } else if (osm_active) {
        blink_state = false;
        if (blink_token == INVALID_DEFERRED_TOKEN) {
            deferred_token t = defer_exec(1, blink_callback, NULL);
            if (t != INVALID_DEFERRED_TOKEN) {
                blink_token = t;
            }
        }
    } else {
        led_pin_set(false);
    }
}

static uint32_t blink_callback(uint32_t trigger_time, void *cb_arg) {
    if (osm_active && !caps_word_active && flash_token == INVALID_DEFERRED_TOKEN) {
        blink_state = !blink_state;
        led_pin_set(blink_state);
        return LED_BLINK_INTERVAL_MS;
    }
    blink_token = INVALID_DEFERRED_TOKEN;
    return 0;
}

static uint32_t flash_callback(uint32_t trigger_time, void *cb_arg) {
    flash_count++;
    if (flash_count <= flash_target) {
        led_pin_set(flash_count % 2 == 1);
        return flash_interval;
    }
    flash_count  = 0;
    flash_target = 0;
    flash_token  = INVALID_DEFERRED_TOKEN;
    restore_indicator_state();
    return 0;
}

// The interval is passed on every call, so a flash that interrupts another one
// does not inherit its speed.
static void start_flash(uint8_t count, uint32_t interval) {
    if (count == 0 || count > 127) return; // guard against uint8_t overflow
    cancel_blink();
    cancel_flash();
    flash_interval   = interval;
    flash_target     = count * 2; // each flash = on + off
    deferred_token t = defer_exec(1, flash_callback, NULL);
    if (t != INVALID_DEFERRED_TOKEN) {
        flash_token = t;
    }
}

void indicator_init(void) {
    gpio_set_pin_output(LED_INDICATOR_PIN);
    led_pin_set(false);
    start_flash(3, LED_BLINK_INTERVAL_MS); // shows the keyboard is up
}

void indicator_caps_lock(bool active) {}

void indicator_caps_word(bool active) {
    caps_word_active = active;
    if (active) {
        cancel_blink();
        cancel_flash();
        led_pin_set(true);
    } else {
        restore_indicator_state();
    }
}

// Follows Shift alone: another one-shot mod left without Shift stops the blink.
void indicator_oneshot_mods(uint8_t mods) {
    osm_active = (mods & MOD_MASK_SHIFT) != 0;
    if (osm_active) {
        if (!caps_word_active && blink_token == INVALID_DEFERRED_TOKEN &&
            flash_token == INVALID_DEFERRED_TOKEN) {
            deferred_token t = defer_exec(1, blink_callback, NULL);
            if (t != INVALID_DEFERRED_TOKEN) {
                blink_token = t;
            }
        }
    } else {
        cancel_blink();
        if (!caps_word_active && flash_token == INVALID_DEFERRED_TOKEN) {
            led_pin_set(false);
        }
    }
}

void indicator_flash(uint8_t count) {
    start_flash(count, LED_FLASH_INTERVAL_MS);
}

void indicator_autocorrected(void) {
    start_flash(2, LED_FLASH_INTERVAL_MS);
}
