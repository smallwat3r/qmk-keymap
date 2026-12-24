#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "keycodes.h"

// Stands in for the community_modules.h that QMK generates for keyboards.
#define ASSERT_COMMUNITY_MODULES_MIN_API_VERSION(major, minor, patch)

enum community_module_keycodes {
    SELECT_WORD = QK_COMMUNITY_MODULE,
    SELECT_WORD_BACK,
    SELECT_LINE,
    SELECT_LINE_UP,
    SENTENCE_CASE_ON,
    SENTENCE_CASE_OFF,
    SENTENCE_CASE_TOGGLE,
    SELWORD = SELECT_WORD,
    SELWBAK = SELECT_WORD_BACK,
    SELLINE = SELECT_LINE,
};

typedef struct keyrecord_t keyrecord_t;

bool process_record_select_word_kb(uint16_t keycode, keyrecord_t *record);
bool process_record_sentence_case_kb(uint16_t keycode, keyrecord_t *record);
