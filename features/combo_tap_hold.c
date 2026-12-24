// Combos that tap one thing and hold modifiers

#include QMK_KEYBOARD_H
#include "combo_tap_hold.h"
#include "text.h"
#include "smallwat3r_keycodes.h"

// Combo tap-hold keys. Their mods are held from the press so that hotkeys work
// straight away. The release decides: a tap if it comes within TAPPING_TERM
// and no other key was pressed meanwhile, a hold otherwise.
typedef struct {
    uint16_t keycode;
    uint16_t time;
    bool     interrupted;
} tap_hold_state_t;

static tap_hold_state_t tap_hold_state = {0};

static uint8_t tap_hold_mods(uint16_t keycode) {
    switch (keycode) {
        case MK_RTS:
            return MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
        case MK_RS:
            return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
    }
    return 0;
}

static void tap_hold_tap(uint16_t keycode) {
    switch (keycode) {
        case MK_RTS:
            set_oneshot_mods(MOD_BIT(KC_LSFT));
            break;
        case MK_RS:
            send_text("sh");
            break;
    }
}

// Any other key pressed while a tap-hold is down means it is being used as a
// modifier, so its release must not tap.
void combo_tap_hold_track_interrupt(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed && tap_hold_state.keycode != KC_NO &&
        keycode != tap_hold_state.keycode) {
        tap_hold_state.interrupted = true;
    }
}

bool is_combo_tap_hold(uint16_t keycode) {
    return tap_hold_mods(keycode) != 0;
}

bool process_combo_tap_hold(uint16_t keycode, keyrecord_t *record) {
    const uint8_t mods = tap_hold_mods(keycode);
    if (mods == 0) {
        return true;
    }

    if (record->event.pressed) {
        tap_hold_state.keycode     = keycode;
        tap_hold_state.time        = record->event.time;
        tap_hold_state.interrupted = false;
        register_mods(mods);
        return false;
    }

    unregister_mods(mods);
    const bool is_tap = tap_hold_state.keycode == keycode && !tap_hold_state.interrupted &&
                        TIMER_DIFF_16(record->event.time, tap_hold_state.time) < TAPPING_TERM;

    tap_hold_state.keycode = KC_NO;
    if (is_tap) {
        tap_hold_tap(keycode);
    }
    return false;
}
