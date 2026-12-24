// Calls the community modules in the order of keymap.json, as the code QMK
// generates for keyboards does.

#include "quantum.h"

bool process_record_select_word(uint16_t keycode, keyrecord_t *record);
bool process_record_sentence_case(uint16_t keycode, keyrecord_t *record);

bool process_record_select_word_kb(uint16_t keycode, keyrecord_t *record) {
    return true;
}

bool process_record_sentence_case_kb(uint16_t keycode, keyrecord_t *record) {
    return true;
}

bool process_record_modules(uint16_t keycode, keyrecord_t *record) {
    return process_record_select_word(keycode, record) &&
           process_record_sentence_case(keycode, record);
}
