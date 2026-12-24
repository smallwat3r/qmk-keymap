#pragma once

#include "quantum.h"

// Whether a keycode is a combo tap-hold (MK_RTS, MK_RS), as opposed to QMK's
// own tap-hold keys.
bool is_combo_tap_hold(uint16_t keycode);

// Call it on every key press, before anything else handles the key.
void combo_tap_hold_track_interrupt(uint16_t keycode, keyrecord_t *record);

// Returns false when it handled the key.
bool process_combo_tap_hold(uint16_t keycode, keyrecord_t *record);
