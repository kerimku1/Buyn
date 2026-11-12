#include "hal.h"

#include "hal_test.h"

// Host stubs so logic objects link under `pio test -e native`.
// They do not pretend to be a device.

namespace {
bool g_led_on = false;
int g_led_rising = 0;
}  // namespace

void hal_test_reset(void) {
  g_led_on = false;
  g_led_rising = 0;
}

bool hal_test_led_on(void) { return g_led_on; }

int hal_test_led_rising_edges(void) { return g_led_rising; }

void hal_init(void) {}

bool hal_estop_fault(void) { return false; }

bool hal_arm_pressed(void) { return false; }

void hal_led_set(bool on) {
  if (on && !g_led_on) ++g_led_rising;
  g_led_on = on;
}

void hal_buzzer_set(bool on) { (void)on; }

uint16_t hal_adc_read(uint8_t pin) {
  (void)pin;
  return 0;
}

uint32_t hal_millis(void) { return 0; }

uint32_t hal_micros(void) { return 0; }

void hal_serial_print(const char* text) { (void)text; }

int hal_serial_available(void) { return 0; }

int hal_serial_read(void) { return -1; }

bool hal_can_begin(uint32_t bitrate) {
  (void)bitrate;
  return false;
}

bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len) {
  (void)id;
  (void)data;
  (void)len;
  return false;
}

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  (void)id;
  (void)data;
  (void)cap;
  return 0;
}
