#include "hal.h"

#include "config.h"
#include "hal_test.h"

// Host stubs so logic objects link under `pio test -e native`.
// They do not pretend to be a device.

namespace {
bool g_led_on = false;
int g_led_rising = 0;
bool g_hb_level = false;
int g_hb_toggles = 0;
bool g_cut_pin_high = false;
int g_can_tx = 0;
int g_can_rtr = 0;
uint32_t g_last_rtr = 0;
}  // namespace

void hal_test_reset(void) {
  g_led_on = false;
  g_led_rising = 0;
  g_hb_level = false;
  g_hb_toggles = 0;
  g_cut_pin_high = false;
  g_can_tx = 0;
  g_can_rtr = 0;
  g_last_rtr = 0;
}

int hal_test_can_tx_count(void) { return g_can_tx; }

int hal_test_can_rtr_count(void) { return g_can_rtr; }

uint32_t hal_test_last_rtr_id(void) { return g_last_rtr; }

bool hal_test_led_on(void) { return g_led_on; }

int hal_test_led_rising_edges(void) { return g_led_rising; }

bool hal_test_heartbeat_level(void) { return g_hb_level; }

int hal_test_heartbeat_toggles(void) { return g_hb_toggles; }

void hal_test_set_cut_pin_high(bool high) { g_cut_pin_high = high; }

void hal_init(void) {}

bool hal_estop_fault(void) { return false; }

bool hal_arm_pressed(void) { return false; }

void hal_heartbeat_set(bool level) {
  if (level != g_hb_level) ++g_hb_toggles;
  g_hb_level = level;
}

bool hal_cut_pin_high(void) { return g_cut_pin_high; }

void hal_safe_scope_set(bool high) { (void)high; }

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
  (void)data;
  (void)len;
  // D-019: Set_Limits (0x00F) never goes out, even from a stray caller.
  if (can_id_is_set_limits(id)) return false;
  ++g_can_tx;
  return false;
}

bool hal_can_send_rtr(uint32_t id) {
  if (can_id_is_set_limits(id)) return false;
  ++g_can_rtr;
  g_last_rtr = id;
  return false;
}

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  (void)id;
  (void)data;
  (void)cap;
  return 0;
}
