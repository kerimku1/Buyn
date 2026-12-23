#include "hal.h"

#include "config.h"
#include "hal_test.h"

// Host stubs so logic objects link under `pio test -e native`.
// TX mailboxes follow the Teensy path: 8 hardware mailboxes, no software
// queue. ACK retires a mailbox to TX_INACTIVE (code 8). No-ACK leaves it
// pending (code 12). Abort writes TX_INACTIVE and clears IFLAG. Code 9
// (TX_ABORT) is never stored.

namespace {
bool g_led_on = false;
int g_led_rising = 0;
bool g_hb_level = false;
int g_hb_toggles = 0;
bool g_cut_pin_high = false;
int g_can_tx = 0;
int g_can_rtr = 0;
uint32_t g_last_rtr = 0;

constexpr int kTxStore = 8;
constexpr int kTxMb = 8;
constexpr uint8_t kMbInactive = 8;  // 0b1000 TX_INACTIVE
constexpr uint8_t kMbData = 12;     // 0b1100 TX_DATA, pending
struct TxFrame {
  uint32_t id;
  bool extended;
  uint8_t len;
  uint8_t data[8];
};
struct Mailbox {
  uint8_t code;
  bool iflag;
  TxFrame frame;
};
TxFrame g_tx[kTxStore] = {};
int g_tx_n = 0;
Mailbox g_mb[kTxMb] = {};
bool g_tx_fail = false;
bool g_bus_off = false;
bool g_ack = true;
bool g_hold = false;
bool g_err_passive = false;
int g_link = 0;
int g_aborts = 0;
bool g_rx_pending = false;
bool g_rx_extended = false;
bool g_rx_remote = false;
uint32_t g_rx_id = 0;
uint8_t g_rx_len = 0;
uint8_t g_rx_data[8] = {};

void clear_mailboxes(void) {
  for (int i = 0; i < kTxMb; ++i) {
    g_mb[i].code = kMbInactive;
    g_mb[i].iflag = false;
    g_mb[i].frame = {};
  }
}

int pending_tx(void) {
  int n = 0;
  for (int i = 0; i < kTxMb; ++i) {
    if (g_mb[i].code != kMbInactive) ++n;
  }
  return n;
}

int free_mailbox(void) {
  for (int i = 0; i < kTxMb; ++i) {
    if (g_mb[i].code == kMbInactive) return i;
  }
  return -1;
}

void log_frame(const TxFrame& frame) {
  if (g_tx_n >= kTxStore) return;
  g_tx[g_tx_n] = frame;
  ++g_tx_n;
}

bool can_accept(uint32_t id, const uint8_t* data, uint8_t len, bool rtr) {
  const bool extended = id > 0x7FFu;
  // One predicate, both IDE values. 0x00F never enters g_tx.
  if (hal_can_id_blocked(id, extended) || hal_can_id_blocked(id, !extended)) return false;
  if (!rtr && len > 0 && !data) return false;
  if (len > 8) len = 8;
  if (g_bus_off) {
    g_link = 3;
    return false;
  }
  if (g_tx_fail) {
    g_link = 1;
    return false;
  }
  const int slot = free_mailbox();
  if (slot < 0) {
    g_link = 2;
    return false;
  }
  TxFrame frame = {};
  frame.id = id & 0x1FFFFFFFu;
  frame.extended = extended;
  frame.len = rtr ? 8 : len;
  if (!rtr && data) {
    for (uint8_t i = 0; i < len; ++i) frame.data[i] = data[i];
  }
  g_mb[slot].code = kMbData;
  g_mb[slot].iflag = false;
  g_mb[slot].frame = frame;
  const bool pending_now = !g_ack || g_hold || g_err_passive;
  if (!pending_now) {
    g_mb[slot].code = kMbInactive;
    g_mb[slot].iflag = false;
    log_frame(frame);
    g_link = 0;
    return true;
  }
  uint32_t esr1 = 0;
  uint32_t tec = 0;
  if (!g_ack) {
    esr1 |= 0x2000u;     // ACKERR
    esr1 |= (1u << 4);   // FLTCONF = 01
    tec = 128u;
  }
  if (g_err_passive) esr1 |= (1u << 4);
  g_link = can_link_classify(esr1, tec, 1, 0, static_cast<uint16_t>(kTxMb),
                             static_cast<uint16_t>(pending_tx()));
  if (g_link == 0) return true;
  return false;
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
  clear_mailboxes();
  g_tx_fail = false;
  g_bus_off = false;
  g_ack = true;
  g_hold = false;
  g_err_passive = false;
  g_link = 0;
  g_aborts = 0;
  g_rx_pending = false;
  g_rx_extended = false;
  g_rx_remote = false;
  g_rx_id = 0;
  g_rx_len = 0;
}

int hal_test_can_tx_count(void) { return g_can_tx; }

int hal_test_can_rtr_count(void) { return g_can_rtr; }

uint32_t hal_test_last_rtr_id(void) { return g_last_rtr; }

int hal_test_tx_count(void) { return g_tx_n; }

uint32_t hal_test_tx_id(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxStore) return 0;
  return g_tx[index].id;
}

bool hal_test_tx_extended(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxStore) return false;
  return g_tx[index].extended;
}

uint8_t hal_test_tx_len(int index) {
  if (index < 0 || index >= g_tx_n || index >= kTxStore) return 0;
  return g_tx[index].len;
}

uint8_t hal_test_tx_byte(int index, int byte_index) {
  if (index < 0 || index >= g_tx_n || index >= kTxStore) return 0;
  if (byte_index < 0 || byte_index >= 8) return 0;
  return g_tx[index].data[byte_index];
}

void hal_test_set_tx_fail(bool fail) { g_tx_fail = fail; }

void hal_test_set_bus_off(bool bus_off) { g_bus_off = bus_off; }

void hal_test_set_ack(bool ack) { g_ack = ack; }

void hal_test_set_tx_hold(bool hold) { g_hold = hold; }

void hal_can_set_tx_hold(bool hold) { g_hold = hold; }

void hal_test_set_error_passive(bool on) { g_err_passive = on; }

int hal_test_tx_mailbox_n(void) { return kTxMb; }

int hal_test_tx_mailbox_code(int index) {
  if (index < 0 || index >= kTxMb) return 0;
  return g_mb[index].code;
}

bool hal_test_tx_mailbox_iflag(int index) {
  if (index < 0 || index >= kTxMb) return false;
  return g_mb[index].iflag;
}

uint32_t hal_test_tx_mailbox_id(int index) {
  if (index < 0 || index >= kTxMb) return 0;
  return g_mb[index].frame.id;
}

uint8_t hal_test_tx_mailbox_byte(int index, int byte_index) {
  if (index < 0 || index >= kTxMb) return 0;
  if (byte_index < 0 || byte_index >= 8) return 0;
  return g_mb[index].frame.data[byte_index];
}

int hal_test_pending_tx(void) { return pending_tx(); }

int hal_can_mailbox_n(void) { return kTxMb; }
int hal_can_mailbox_code(int index) { return hal_test_tx_mailbox_code(index); }
bool hal_can_mailbox_iflag(int index) { return hal_test_tx_mailbox_iflag(index); }

int hal_test_abort_count(void) { return g_aborts; }

void hal_test_push_rx(uint32_t id, const uint8_t* data, uint8_t len, bool extended, bool remote) {
  g_rx_pending = true;
  g_rx_extended = extended;
  g_rx_remote = remote;
  g_rx_id = id;
  g_rx_len = len > 8 ? 8 : len;
  for (int i = 0; i < 8; ++i) g_rx_data[i] = 0;
  if (data) {
    for (uint8_t i = 0; i < g_rx_len; ++i) g_rx_data[i] = data[i];
  }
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

void hal_can_abort_tx(void) {
  ++g_aborts;
  // Drop unACKed frames. Already-logged frames were ACKed before the
  // abort; the kill edge clears that log so a stale torque command is
  // not what the test (or the next reader) still sees as queued.
  clear_mailboxes();
  g_tx_n = 0;
}

bool hal_can_send_urgent(uint32_t id, const uint8_t* data, uint8_t len) {
  hal_can_abort_tx();
  return hal_can_send(id, data, len);
}

int hal_can_link_fault(void) { return g_link; }

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  if (!g_rx_pending || !id || !data || cap == 0) return 0;
  g_rx_pending = false;
  if (g_rx_extended || g_rx_remote) return 0;
  *id = g_rx_id;
  uint8_t n = g_rx_len;
  if (n > cap) n = cap;
  for (uint8_t i = 0; i < n; ++i) data[i] = g_rx_data[i];
  return static_cast<int>(n);
}
