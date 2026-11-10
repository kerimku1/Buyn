#pragma once
// Accessors for the native HAL stub. Not part of the device build.

#include <stdbool.h>

void hal_test_reset(void);
bool hal_test_led_on(void);
int hal_test_led_rising_edges(void);
