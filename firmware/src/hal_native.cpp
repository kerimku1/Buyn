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

constexpr int kTxCap = 8;
struct TxFrame {
  uint32_t id;
  bool extended;
  uint8_t len;
  uint8_t data[8];
};
TxFrame g_tx[kTxCap] = {};
int g_tx_n = 0;

bool can_accept(uint32_t id, const uint8_t* data, uint8_t len, bool rtr) {
  const bool extended = id > 0x7FFu;
  // One predicate, both IDE values. 0x00F never enters g_tx.
  if (hal_can_id_blocked(id, extended) || hal_can_id_blocked(id, !extended)) return false;
  if (!rtr && len > 0 && !data) return false;
  if (len > 8) len = 8;
  if (g_tx_n < kTxCap) {
    TxFrame& f = g_tx[g_tx_n];
    f.id = id & 0x1FFFFFFFu;
    f.extended = extended;
    f.len = rtr ? 8 : len;
    for (int i = 0; i < 8; ++i) f.data[i] = 0;
    if (!rtr && data) {
      for (uint8_t i = 0; i < len; ++i) f.data[i] = data[i];
    }
  }
  ++g_tx_n;
  return true;
}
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
  g_tx_n = 0;
}

int hal_test_can_tx_count(void) { return g_can_tx; }

int hal_test_can_rtr_count(void) { return g_can_rtr; }

uint32_t hal_test_last_rtr_id(void) { return g_last_rtr; }

int hal_test_tx_count(void) { return g_tx_n; }

uint32_t hal_test_tx_id(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxCap) return 0;
  return g_tx[index].id;
}

bool hal_test_tx_extended(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxCap) return false;
  return g_tx[index].extended;
}

uint8_t hal_test_tx_len(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxCap) return 0;
  return g_tx[index].len;
}

uint8_t hal_test_tx_byte(int index, int byte_index) {
  if (index < 0 || index >= g_tx_n || index >= kTxCap) return 0;
  if (byte_index < 0 || byte_index >= 8) return 0;
  return g_tx[index].data[byte_index];
}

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
  // Host tests are not a controller. The board begin() is hal_teensy.cpp.
  return false;
}

bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len) {
  if (!can_accept(id, data, len, false)) return false;
  ++g_can_tx;
  return true;
}

bool hal_can_send_rtr(uint32_t id) {
  if (!can_accept(id, nullptr, 8, true)) return false;
  ++g_can_rtr;
  g_last_rtr = id;
  return true;
}

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  (void)id;
  (void)data;
  (void)cap;
  return 0;
}
