LTO_ENABLE = yes

AUTOCORRECT_ENABLE = yes
MOUSEKEY_ENABLE = yes
EXTRAKEY_ENABLE = yes
COMBO_ENABLE = yes
CAPS_WORD_ENABLE = yes
OS_DETECTION_ENABLE = yes
UNICODEMAP_ENABLE = yes

# Sends a key press at once and filters the switch noise after it, where QMK's
# default waits 5 ms first.
DEBOUNCE_TYPE = asym_eager_defer_pk

VPATH += keyboards/gboards/

COMMAND_ENABLE = no
MAGIC_ENABLE = no
CONSOLE_ENABLE = no
GRAVE_ESC_ENABLE = no
SPACE_CADET_ENABLE = no

# Select Word and Sentence Case are community modules (modules/getreuer),
# listed in each keymap's keymap.json. This file is empty without Sentence Case.
SRC += features/external/sentence_case_default.c

# Text combos, accented letters and combo tap-holds
SRC += features/text.c features/combo_tap_hold.c

# Status indicator (features/indicator.h): led for one LED on a pin, rgb for
# rgblight layers, or none
INDICATOR ?= none
ifeq ($(strip $(INDICATOR)), led)
	DEFERRED_EXEC_ENABLE = yes
	OPT_DEFS += -DINDICATOR_ENABLE
	SRC += features/indicator_led.c
else ifeq ($(strip $(INDICATOR)), rgb)
	RGBLIGHT_ENABLE = yes
	OPT_DEFS += -DINDICATOR_ENABLE
	SRC += features/indicator_rgb.c
else ifneq ($(strip $(INDICATOR)), none)
    $(error INDICATOR must be led, rgb or none, not "$(INDICATOR)")
endif

# Host OS for the OS keys, Select Word and Unicode input, with per-OS swaps
# kept in the user EEPROM config (features/host_os.h)
ifeq ($(strip $(OS_DETECTION_ENABLE)), yes)
	SRC += features/host_os.c
endif

OS_KEYS_ENABLE ?= yes
ifeq ($(strip $(OS_KEYS_ENABLE)), yes)
	OPT_DEFS += -DOS_KEYS_ENABLE
	SRC += features/os_keys.c
endif
