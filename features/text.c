// Text combos and accented letters, cased and corrected like typed letters

#include QMK_KEYBOARD_H
#include "text.h"
#include "smallwat3r_keycodes.h"
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
#    include "sentence_case.h"
#endif

static char to_upper(char c) {
    return (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
}

// Runs a letter through Autocorrect as if it had been typed. Returns false when
// it completed a typo: the correction is sent already, and includes the letter.
static bool autocorrect_letter(char letter) {
#ifdef AUTOCORRECT_ENABLE
    keyrecord_t record = {.event = MAKE_KEYEVENT(0, 0, true)};
    return process_autocorrect(KC_A + (letter - 'a'), &record);
#else
    return true;
#endif
}

// Types text, in lowercase letters only, as if each letter had been typed: all
// uppercase while Caps Word is on, first letter capitalised at the start of a
// sentence, typos corrected. Text sent from a macro bypasses these features, so
// they are applied here.
void send_text(const char *text) {
    bool upper_all   = false;
    bool upper_first = false;
#ifdef CAPS_WORD_ENABLE
    upper_all = is_caps_word_on();
#endif
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
    if (is_sentence_case_primed()) {
        upper_first = true;
        // The text opens the sentence, so the next letter typed must not be
        // capitalised as well.
        sentence_case_clear();
    }
#endif
    for (const char *c = text; *c != '\0'; ++c) {
        if (!autocorrect_letter(*c)) {
            continue;
        }
        const bool upper = upper_all || (upper_first && c == text);
        send_char(upper ? to_upper(*c) : *c);
    }
}

// Text typed by combos. These are custom keycodes rather than gboards SUBS,
// which sends its string straight to the host, so that they reach
// process_record_user and go through send_text.
static const char *text_macro(uint16_t keycode) {
    switch (keycode) {
        case MK_TH:
            return "th";
        case MK_WH:
            return "wh";
        case MK_BR:
            return "br";
        case MK_YOU:
            return "you";
        case MK_ION:
            return "ion";
        case MK_ING:
            return "ing";
        case MK_USER:
            return "smallwat3r";
    }
    return NULL;
}

bool is_text_macro(uint16_t keycode) {
    return text_macro(keycode) != NULL;
}

bool process_text_macro(uint16_t keycode, keyrecord_t *record) {
    const char *text = text_macro(keycode);
    if (text == NULL) {
        return true;
    }
    if (record->event.pressed) {
        if (keycode == MK_USER) {
            send_string(text); // a name, sent as is
        } else {
            send_text(text);
        }
    }
    return false;
}

// Accented letters of the UNI layer, capitalised as a plain letter would be: by
// Shift, held or one-shot, by Caps Word and by Sentence Case, which arms a
// one-shot Shift.
bool process_accent(uint16_t keycode, keyrecord_t *record) {
    if (!IS_QK_UNICODEMAP_PAIR(keycode)) {
        return true;
    }
    if (record->event.pressed) {
#ifdef CAPS_WORD_ENABLE
        if (is_caps_word_on()) {
            add_weak_mods(MOD_BIT(KC_LSFT));
        }
#endif
        const uint8_t index = unicodemap_index(keycode);
        // Used up here, or it would shift the first digit of the Unicode input.
        del_oneshot_mods(MOD_MASK_SHIFT);
#ifdef AUTOCORRECT_ENABLE
        // Not a letter it knows, this makes it forget the word typed so far.
        process_autocorrect(keycode, record);
#endif
        register_unicodemap(index);
    }
    // Handled here in full: Caps Word would turn itself off on this keycode.
    return false;
}
