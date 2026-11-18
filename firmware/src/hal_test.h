#pragma once
// Accessors for the native HAL stub. Not part of the device build.

#include <stdbool.h>

void hal_test_reset(void);
bool hal_test_led_on(void);
int hal_test_led_rising_edges(void);
bool hal_test_heartbeat_level(void);
int hal_test_heartbeat_toggles(void);
void hal_test_set_cut_pin_high(bool high);
