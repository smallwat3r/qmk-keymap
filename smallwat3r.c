// smallwat3r's QMK keymap: the combos, the tap-hold timings and every QMK hook.
// The layers are in smallwat3r_layers.h.

#include QMK_KEYBOARD_H
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
#    include "sentence_case.h"
#    include "features/external/sentence_case_default.h"
#endif
#include "features/combo_tap_hold.h"
#include "features/indicator.h"
#include "features/text.h"
#ifdef OS_DETECTION_ENABLE
#    include "features/host_os.h"
#endif
#include "smallwat3r_keycodes.h"
#include "smallwat3r_layers.h"
#ifdef COMBO_ENABLE
#    include "g/keymap_combo.h" // must follow the K_* keys used in combos.def
#endif

#ifdef OS_DETECTION_ENABLE
// The OS keys, Select Word and the Unicode input all follow host_os.h, so a
// swap with MK_MAC changes them together.
static void set_host_unicode_mode(bool mac) {
    set_unicode_input_mode(mac ? UNICODE_MODE_MACOS : UNICODE_MODE_LINUX);
}

bool process_detected_host_os_user(os_variant_t detected_os) {
    set_host_unicode_mode(host_os_is_mac_for(detected_os));
    return true;
}

#    ifdef COMMUNITY_MODULE_SELECT_WORD_ENABLE
bool select_word_host_is_mac(void) {
    return host_os_is_mac();
}
#    endif
#endif

#ifdef COMBO_TERM_PER_COMBO
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case C_BL_RS:
        case C_BL_WH:
        case C_BR_UNDS:
        case C_BR_DASH:
        case C_BL_B:
            return COMBO_TERM_RELAXED;
        case C_BL_LBRC:
        case C_BR_RBRC:
        case C_BL_LPRN:
        case C_BR_RPRN:
            return COMBO_TERM_TIGHT;
    }
    return COMBO_TERM;
}
#endif

// Tap-hold keys that are held while typing, so they have to work as holds
// straight after any letter, their own included.
static bool is_held_while_typing(uint16_t keycode) {
    switch (keycode) {
        case K_LH1: // Shift
        case K_RH5: // Shift
        case K_LH2: // SYM2, quick symbols
        case K_RH4: // SYM2, quick symbols
        case K_LT3: // UNI, accents
        case K_LH4: // NAV, arrows
        case K_LH3: // NUM, numbers
            return true;
    }
    return false;
}

#ifdef FLOW_TAP_TERM
// Flow Tap: a tap-hold key pressed right after a letter types its own letter at
// once, without waiting to see whether it is held.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (is_held_while_typing(keycode)) {
        return 0;
    }
    return is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode) ? FLOW_TAP_TERM : 0;
}
#endif

#ifdef QUICK_TAP_TERM_PER_KEY
// Quick tap: a tap-hold key tapped then held repeats its letter. With no term
// the hold counts instead, as in "opé", where P is tapped then held for UNI.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return is_held_while_typing(keycode) ? 0 : QUICK_TAP_TERM;
}
#endif

static bool is_gam_combo(uint16_t combo_index) {
    switch (combo_index) {
        case C_GAM_ESC:
        case C_GAM_GRV:
        case C_GAM_F3:
            return true;
    }
    return false;
}

// GAM has its own combos and no others. A key waits for the combos its keycode
// is in, so those of other layers would delay A, D and Space on GAM, and a fast
// roll on other layers, NUM for example, could fire those of GAM.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode,
                          keyrecord_t *record) {
    return is_gam_combo(combo_index) == IS_LAYER_ON(GAM);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // First, so that every key press interrupts a held combo tap-hold,
    // including the ones consumed by the handlers below.
    combo_tap_hold_track_interrupt(keycode, record);
#ifdef OS_KEYS_ENABLE
    if (!process_os_keys(keycode, record)) {
#    ifdef AUTOCORRECT_ENABLE
        // Not a letter it knows, this makes it forget the word typed so far,
        // which the key may have deleted or moved away from.
        process_autocorrect(keycode, record);
#    endif
        return false;
    }
#endif
    // Their casing follows Caps Word and Sentence Case through send_text.
    if (!process_combo_tap_hold(keycode, record)) {
        return false;
    }
    if (!process_text_macro(keycode, record)) {
        return false;
    }
    if (!process_accent(keycode, record)) {
        return false;
    }

    if (!record->event.pressed) {
        return true;
    }

    switch (keycode) {
        case MK_ARROW:
            SEND_STRING("->");
            return false;
        case MK_000:
            SEND_STRING("000");
            return false;
        // Use unicode to ensure these symbols are always printed
        // correctly regardless of host keyboard layout
        case MK_EURO:
            register_unicodemap(UN_EURO);
            return false;
        case MK_POUND:
            register_unicodemap(UN_POUND);
            return false;
        case MK_HASH:
            register_unicodemap(UN_HASH);
            return false;
#ifdef AUTOCORRECT_ENABLE
        case AC_TOGG:
            // Autocorrect toggles after this: flash 1 = turning ON, 2 = OFF
            indicator_flash(autocorrect_is_enabled() ? 2 : 1);
            return true;
#endif
#ifdef OS_DETECTION_ENABLE
        case MK_MAC: {
            // flash 1 = macOS shortcuts now, 2 = Linux ones
            const bool mac = host_os_toggle_mac();
            set_host_unicode_mode(mac);
            indicator_flash(mac ? 1 : 2);
            return false;
        }
#endif
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
        case SENTENCE_CASE_TOGGLE:
            // The module has toggled it already: flash 1 = now ON, 2 = OFF
            indicator_flash(is_sentence_case_on() ? 1 : 2);
            return false;
#endif
    }
    return true;
}

// Autocorrect and Sentence Case are paused on GAM by skipping them, not by
// switching them off: their on/off state is left alone, so there is nothing
// to restore afterwards, and autocorrect_enable/disable would write EEPROM on
// every GAM toggle.
#ifdef AUTOCORRECT_ENABLE
bool process_autocorrect_user(uint16_t *keycode, keyrecord_t *record, uint8_t *typo_buffer_size,
                              uint8_t *mods) {
    if (IS_LAYER_ON(GAM)) {
        *typo_buffer_size = 0; // nothing typed before GAM carries over
        return false;
    }
    return process_autocorrect_default_handler(keycode, record, typo_buffer_size, mods);
}
#endif

#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
// The Sentence Case module sees every key before process_record_user. Left to
// its default it resets itself on keycodes it does not know, so these are
// ignored instead:
// - the R+S tap, cased by send_text on release, which needs the state from
//   before the key
// - R+T+S, a modifier
// - everything on GAM, where Sentence Case is paused (see layer_state_set_user)
// The other text combos and the accented letters count as a letter, so that a
// sentence can start or end with one.
char sentence_case_press_user(uint16_t keycode, keyrecord_t *record, uint8_t mods) {
    if (IS_LAYER_ON(GAM) || is_combo_tap_hold(keycode)) {
        return '\0';
    }
    if (keycode == MK_USER) {
        // Opens the sentence without a capital, nor one for the next word.
        sentence_case_clear();
    }
    if (is_text_macro(keycode) || IS_QK_UNICODEMAP_PAIR(keycode)) {
        keycode = KC_A;
    }
    return sentence_case_press_default(keycode, record, mods);
}

// Abbreviations that do not end a sentence. This replaces the module's own
// list, which is vs. and etc. only.
bool sentence_case_check_ending(const uint16_t *buffer) {
    return !(SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_V, KC_S, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_E, KC_T, KC_C, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_C, KC_F, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_A, KC_P, KC_P, KC_R, KC_O, KC_X, KC_DOT));
}
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
    // Sentence Case ignores every key on GAM (see sentence_case_press_user),
    // clearing it on the way in means it starts afresh when GAM is toggled
    // off.
    if (IS_LAYER_ON_STATE(state, GAM)) {
        sentence_case_clear();
    }
#endif
    return state;
}

// Indicator hooks. The indicator modules only expose functions (see
// features/indicator.h), every QMK hook lives here.
bool led_update_user(led_t led_state) {
    indicator_caps_lock(led_state.caps_lock);
    return true;
}

#ifdef CAPS_WORD_ENABLE
void caps_word_set_user(bool active) {
    indicator_caps_word(active);
}
#endif

#ifdef AUTOCORRECT_ENABLE
bool apply_autocorrect(uint8_t backspaces, const char *str, char *typo, char *correct) {
    indicator_autocorrected();
    return true;
}
#endif

void oneshot_mods_changed_user(uint8_t mods) {
    indicator_oneshot_mods(mods);
}

void keyboard_post_init_user(void) {
    indicator_init();
#ifdef OS_DETECTION_ENABLE
    host_os_init();
#endif
#ifdef AUTOCORRECT_ENABLE
    if (!autocorrect_is_enabled()) autocorrect_enable();
#endif
}
