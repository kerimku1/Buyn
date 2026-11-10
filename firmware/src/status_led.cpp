#include "status_led.h"

#include "hal.h"

void status_led_init(StatusLed* led) {
  if (!led) return;
  led->on = false;
  hal_led_set(false);
}

bool status_led_step(StatusLed* led, bool inject_enabled, bool inject_event, bool heartbeat_on) {
  if (!led) return false;
  if (inject_enabled) {
    // No heartbeat. One rising edge, and only at the injection instant.
    if (inject_event && !led->on) led->on = true;
  } else {
    led->on = heartbeat_on;
  }
  hal_led_set(led->on);
  return led->on;
}
