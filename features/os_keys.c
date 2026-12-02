// OS-aware keycodes
// Automatically uses correct modifier (Cmd on macOS, Ctrl on Linux/Windows)

#include QMK_KEYBOARD_H
#include "os_keys.h"
#include "os_detection.h"

// Not cached: detected_host_os() only returns QMK's stored result, and QMK
// detects the OS again when USB reconnects, for example after a KVM switch.
#define OS_KEY(mac_key, other_key) (detected_host_os() == OS_MACOS ? (mac_key) : (other_key))
#define OS_TAP(mac_key, other_key) tap_code16(OS_KEY(mac_key, other_key))

// Keycode registered by each held repeatable key. The release unregisters it
// as is, since OS detection can finish between press and release, and looking
// the key up again would release a different one and leave this one stuck.
static uint16_t held_keys[OS_KEYS_SAFE_RANGE - OS_COPY];

// For keys that should repeat when held
static void os_repeat(uint16_t keycode, keyrecord_t *record, uint16_t mac_key, uint16_t other_key) {
    uint16_t *held = &held_keys[keycode - OS_COPY];
    if (record->event.pressed) {
        *held = OS_KEY(mac_key, other_key);
        register_code16(*held);
    } else if (*held != KC_NO) {
        unregister_code16(*held);
        *held = KC_NO;
    }
}

bool process_os_keys(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // cursor navigation (repeatable)
        case OS_L_W:
            os_repeat(keycode, record, A(KC_LEFT), C(KC_LEFT));
            return false;
        case OS_R_W:
            os_repeat(keycode, record, A(KC_RIGHT), C(KC_RIGHT));
            return false;
        case OS_HOME:
            os_repeat(keycode, record, G(KC_LEFT), KC_HOME);
            return false;
        case OS_END:
            os_repeat(keycode, record, G(KC_RIGHT), KC_END);
            return false;
        case OS_TOP:
            os_repeat(keycode, record, G(KC_UP), C(KC_HOME));
            return false;
        case OS_BOTTOM:
            os_repeat(keycode, record, G(KC_DOWN), C(KC_END));
            return false;
        // word delete (repeatable)
        case OS_BSPC_W:
            os_repeat(keycode, record, A(KC_BSPC), C(KC_BSPC));
            return false;
        case OS_DEL_W:
            os_repeat(keycode, record, A(KC_DEL), C(KC_DEL));
            return false;
        // zoom (repeatable)
        case OS_ZOOM_IN:
            os_repeat(keycode, record, G(KC_EQUAL), C(KC_EQUAL));
            return false;
        case OS_ZOOM_OUT:
            os_repeat(keycode, record, G(KC_MINUS), C(KC_MINUS));
            return false;
    }

    // Non-repeatable keys only fire on press
    if (!record->event.pressed) {
        return true;
    }

    switch (keycode) {
        // clipboard
        case OS_COPY:
            OS_TAP(G(KC_C), C(KC_C));
            return false;
        case OS_CUT:
            OS_TAP(G(KC_X), C(KC_X));
            return false;
        case OS_PASTE:
            OS_TAP(G(KC_V), C(KC_V));
            return false;
        case OS_UNDO:
            OS_TAP(G(KC_Z), C(KC_Z));
            return false;
        case OS_REDO:
            OS_TAP(SGUI(KC_Z), C(S(KC_Z)));
            return false;
        case OS_ALL:
            OS_TAP(G(KC_A), C(KC_A));
            return false;
        // file operations
        case OS_SAVE:
            OS_TAP(G(KC_S), C(KC_S));
            return false;
        case OS_NEW:
            OS_TAP(G(KC_N), C(KC_N));
            return false;
        case OS_OPEN:
            OS_TAP(G(KC_O), C(KC_O));
            return false;
        case OS_CLOSE:
            OS_TAP(G(KC_W), C(KC_W));
            return false;
        case OS_PRINT:
            OS_TAP(G(KC_P), C(KC_P));
            return false;
        // search
        case OS_FIND:
            OS_TAP(G(KC_F), C(KC_F));
            return false;
        case OS_F_NEXT:
            OS_TAP(G(KC_G), C(KC_G));
            return false;
        case OS_F_PREV:
            OS_TAP(SGUI(KC_G), C(S(KC_G)));
            return false;
        // text formatting
        case OS_BOLD:
            OS_TAP(G(KC_B), C(KC_B));
            return false;
        case OS_ITALIC:
            OS_TAP(G(KC_I), C(KC_I));
            return false;
        // browser/tabs
        case OS_RELOAD:
            OS_TAP(G(KC_R), C(KC_R));
            return false;
        case OS_TAB_N:
            OS_TAP(SGUI(KC_RBRC), C(KC_TAB));
            return false;
        case OS_TAB_P:
            OS_TAP(SGUI(KC_LBRC), C(S(KC_TAB)));
            return false;
        // system
        case OS_SCRN:
            OS_TAP(SGUI(KC_4), KC_PSCR);
            return false;
        case OS_LOCK:
            OS_TAP(C(G(KC_Q)), G(KC_L));
            return false;
    }
    return true;
}
