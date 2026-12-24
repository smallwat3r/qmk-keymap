# The keymap with the RGB indicator of smallcat/26, on a fake LED.
INDICATOR = rgb
RGBLIGHT_DRIVER = custom
# The default EEPROM of the simulator is too small for the RGB settings.
EEPROM_DRIVER = transient
include $(QMK_USERSPACE)/tests/test.mk
