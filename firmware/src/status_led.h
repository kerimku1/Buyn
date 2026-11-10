#pragma once
// Pin 13. QA F5 / QA-T-S06.
//
// With fault injection enabled, the heartbeat is suppressed and the LED
// stays low. The injection moment produces one rising edge and the pin
// then stays high. That is the only edge, so a scope can trigger on it.

#include <stdbool.h>

struct StatusLed {
  bool on;
};

void status_led_init(StatusLed* led);

// inject_enabled: BUYN_ENABLE_FAULT_INJECT, or a test standing in for it.
// inject_event: true on the single tick where a fault is injected.
// heartbeat_on: the blink level that would apply when injection is off.
// Writes the pin through hal_led_set and returns the level.
bool status_led_step(StatusLed* led, bool inject_enabled, bool inject_event, bool heartbeat_on);
