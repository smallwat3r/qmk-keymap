#pragma once

#include <stdbool.h>
#include "os_detection.h"

// Whether the host gets the macOS shortcuts (Cmd, Option) or the Linux and
// Windows ones (Ctrl). By default QMK's OS detection decides: macOS and iOS
// get the macOS ones. Its guess can be wrong, recent macOS on ChibiOS boards
// is taken for Windows until QMK #26303 reaches master, and a hub or KVM can
// hide the host, so the choice can be swapped for the OS currently detected.
// Swaps are kept in the user EEPROM config, one per detected OS: swapping on
// a Mac taken for Windows lasts across replugs and leaves a computer detected
// as Linux alone.

// Loads the swaps from EEPROM, once EEPROM is ready.
void host_os_init(void);

bool host_os_is_mac(void);
bool host_os_is_mac_for(os_variant_t os);

// Swaps the choice for the OS currently detected and returns the new one.
bool host_os_toggle_mac(void);
