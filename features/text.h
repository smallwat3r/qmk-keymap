#pragma once

#include "quantum.h"

// Types text, in lowercase letters only, with the casing and the corrections it
// would get if typed by hand.
void send_text(const char *text);

// Whether a keycode types text (MK_TH, MK_USER...).
bool is_text_macro(uint16_t keycode);

// Both return false when they handled the key.
bool process_text_macro(uint16_t keycode, keyrecord_t *record);
bool process_accent(uint16_t keycode, keyrecord_t *record);
