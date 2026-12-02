// OS-aware keycodes
// Automatically uses correct modifier (Cmd on macOS, Ctrl on Linux/Windows)

#include QMK_KEYBOARD_H
#include "os_keys.h"
#include "os_detection.h"

typedef struct {
    uint16_t mac;    // sent on macOS
    uint16_t other;  // sent on Linux and Windows
    bool     repeat; // held while the key is held, instead of tapped on press
} os_key_t;

#define OS_KEYS_COUNT (OS_KEYS_SAFE_RANGE - OS_KEYS_FIRST)
#define AT(keycode) [(keycode) - OS_KEYS_FIRST]
#define TAP(mac, other) {(mac), (other), false}
#define HOLD(mac, other) {(mac), (other), true}

// One entry per keycode of os_keys.h, in the same order.
// clang-format off
static const os_key_t os_keys[OS_KEYS_COUNT] = {
    // clipboard
    AT(OS_COPY)     = TAP(G(KC_C), C(KC_C)),
    AT(OS_CUT)      = TAP(G(KC_X), C(KC_X)),
    AT(OS_PASTE)    = TAP(G(KC_V), C(KC_V)),
    AT(OS_UNDO)     = TAP(G(KC_Z), C(KC_Z)),
    AT(OS_REDO)     = TAP(SGUI(KC_Z), C(S(KC_Z))),
    AT(OS_ALL)      = TAP(G(KC_A), C(KC_A)),
    // file operations
    AT(OS_SAVE)     = TAP(G(KC_S), C(KC_S)),
    AT(OS_NEW)      = TAP(G(KC_N), C(KC_N)),
    AT(OS_OPEN)     = TAP(G(KC_O), C(KC_O)),
    AT(OS_CLOSE)    = TAP(G(KC_W), C(KC_W)),
    AT(OS_PRINT)    = TAP(G(KC_P), C(KC_P)),
    // search
    AT(OS_FIND)     = TAP(G(KC_F), C(KC_F)),
    AT(OS_F_NEXT)   = TAP(G(KC_G), C(KC_G)),
    AT(OS_F_PREV)   = TAP(SGUI(KC_G), C(S(KC_G))),
    // text formatting
    AT(OS_BOLD)     = TAP(G(KC_B), C(KC_B)),
    AT(OS_ITALIC)   = TAP(G(KC_I), C(KC_I)),
    // cursor navigation
    AT(OS_L_W)      = HOLD(A(KC_LEFT), C(KC_LEFT)),
    AT(OS_R_W)      = HOLD(A(KC_RIGHT), C(KC_RIGHT)),
    AT(OS_HOME)     = HOLD(G(KC_LEFT), KC_HOME),
    AT(OS_END)      = HOLD(G(KC_RIGHT), KC_END),
    AT(OS_TOP)      = HOLD(G(KC_UP), C(KC_HOME)),
    AT(OS_BOTTOM)   = HOLD(G(KC_DOWN), C(KC_END)),
    // word delete
    AT(OS_BSPC_W)   = HOLD(A(KC_BSPC), C(KC_BSPC)),
    AT(OS_DEL_W)    = HOLD(A(KC_DEL), C(KC_DEL)),
    // browser/tabs
    AT(OS_RELOAD)   = TAP(G(KC_R), C(KC_R)),
    AT(OS_TAB_N)    = TAP(SGUI(KC_RBRC), C(KC_TAB)),
    AT(OS_TAB_P)    = TAP(SGUI(KC_LBRC), C(S(KC_TAB))),
    AT(OS_ZOOM_IN)  = HOLD(G(KC_EQUAL), C(KC_EQUAL)),
    AT(OS_ZOOM_OUT) = HOLD(G(KC_MINUS), C(KC_MINUS)),
    // system
    AT(OS_SCRN)     = TAP(SGUI(KC_4), KC_PSCR),
    AT(OS_LOCK)     = TAP(C(G(KC_Q)), G(KC_L)),
};
// clang-format on

// Keycode registered by each held repeatable key. The release unregisters it
// as is, since OS detection can finish between press and release, and looking
// the key up again would release a different one and leave this one stuck.
static uint16_t held_keys[OS_KEYS_COUNT];

// Not cached: detected_host_os() only returns QMK's stored result, and QMK
// detects the OS again when USB reconnects, for example after a KVM switch.
static uint16_t for_host(const os_key_t *key) {
    return detected_host_os() == OS_MACOS ? key->mac : key->other;
}

bool process_os_keys(uint16_t keycode, keyrecord_t *record) {
    if (keycode < OS_KEYS_FIRST || keycode >= OS_KEYS_SAFE_RANGE) {
        return true;
    }
    const uint16_t  index = keycode - OS_KEYS_FIRST;
    const os_key_t *key   = &os_keys[index];

    if (!key->repeat) {
        // Tapped on press, the release carries on to the other handlers.
        if (record->event.pressed) {
            tap_code16(for_host(key));
            return false;
        }
        return true;
    }

    if (record->event.pressed) {
        held_keys[index] = for_host(key);
        register_code16(held_keys[index]);
    } else if (held_keys[index] != KC_NO) {
        unregister_code16(held_keys[index]);
        held_keys[index] = KC_NO;
    }
    return false;
}
