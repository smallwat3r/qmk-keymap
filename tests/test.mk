# QMK unit test of the whole keymap, make test copies it to qmk_firmware/tests.
# It builds with the features of the firmware, apart from the community modules,
# which QMK only wires in for keyboards (see modules.c), and the indicator, which
# indicator_led and indicator_rgb test in builds of their own.
INDICATOR ?= none
include $(QMK_USERSPACE)/rules.mk

# Link time optimisation only slows the test build down.
LTO_ENABLE = no

VPATH += $(QMK_USERSPACE) $(QMK_USERSPACE)/tests
VPATH += $(QMK_USERSPACE)/modules/getreuer/sentence_case
VPATH += $(QMK_USERSPACE)/modules/getreuer/select_word

SRC += modules.c sentence_case.c select_word.c
OPT_DEFS += -DCOMMUNITY_MODULE_SENTENCE_CASE_ENABLE
OPT_DEFS += -DQMK_KEYBOARD_H=\"test_keyboard.h\"
OPT_DEFS += -DAUTOCORRECT_DICTIONARY=\"$(QMK_USERSPACE)/autocorrection_dict.txt\"
