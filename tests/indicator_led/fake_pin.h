#pragma once

#include <stdbool.h>
#include <stdint.h>

// Stands in for the pins of the RP2040, the simulator has none.
#define GP17 17

#ifdef __cplusplus
extern "C" {
#endif

void gpio_set_pin_output(uint8_t pin);
void gpio_write_pin(uint8_t pin, bool level);

#ifdef __cplusplus
}
#endif
