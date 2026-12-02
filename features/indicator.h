#pragma once

#include <stdbool.h>
#include <stdint.h>

// Status indicator, implemented by led_indicator.c or rgb_indicator.c and
// picked with INDICATOR = led, rgb or none in rules.mk. The implementations
// only react to these calls, smallwat3r.c owns the QMK hooks that make them.
#ifdef INDICATOR_ENABLE
void indicator_init(void);
void indicator_caps_lock(bool active);
void indicator_caps_word(bool active);
void indicator_oneshot_mods(uint8_t mods);
void indicator_flash(uint8_t count); // feature toggled: 1 = on, 2 = off
void indicator_autocorrected(void);
#else
static inline void indicator_init(void) {}
static inline void indicator_caps_lock(bool active) {}
static inline void indicator_caps_word(bool active) {}
static inline void indicator_oneshot_mods(uint8_t mods) {}
static inline void indicator_flash(uint8_t count) {}
static inline void indicator_autocorrected(void) {}
#endif
