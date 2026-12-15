#include <stdint.h>
#include "host_os.h"
#include "eeconfig.h"

_Static_assert(OS_IOS < 8, "every os_variant_t needs a bit of host_config_t.mac_swapped");

// The user EEPROM config, all zeros after an EEPROM reset, which keeps QMK's
// detection as it is.
typedef union {
    uint32_t raw;
    struct {
        uint8_t mac_swapped; // bit n set: the choice is swapped for os_variant_t n
    };
} host_config_t;

static uint8_t mac_swapped;

static uint8_t os_bit(os_variant_t os) {
    return (uint8_t)(1u << os);
}

void host_os_init(void) {
    const host_config_t config = {.raw = eeconfig_read_user()};
    mac_swapped                = config.mac_swapped;
}

bool host_os_is_mac_for(os_variant_t os) {
    const bool apple   = os == OS_MACOS || os == OS_IOS;
    const bool swapped = (mac_swapped & os_bit(os)) != 0;
    return apple != swapped;
}

// Not cached: detected_host_os() only returns QMK's stored result, and QMK
// detects the OS again when USB reconnects, for example after a KVM switch.
bool host_os_is_mac(void) {
    return host_os_is_mac_for(detected_host_os());
}

bool host_os_toggle_mac(void) {
    const os_variant_t os = detected_host_os();
    mac_swapped ^= os_bit(os);

    host_config_t config = {.raw = eeconfig_read_user()};
    config.mac_swapped   = mac_swapped;
    eeconfig_update_user(config.raw);
    return host_os_is_mac_for(os);
}
