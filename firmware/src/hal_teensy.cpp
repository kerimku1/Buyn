#include "hal.h"

#include "config.h"

#include <Arduino.h>
#include <FlexCAN_T4.h>

// CAN1 on Teensy 4.1 is pins 22 (TX) and 23 (RX), matching IF-04.
// TX uses the public write(mailbox) path only. Frames are not pushed
// into FlexCAN_T4's software queue (txBuffer is private; this file does
// not touch it). A full set of TX mailboxes is reported as overflow.
// FlexCAN_T4 (tonton81): default layout is RX in the low mailboxes and
// TX_INACTIVE in the high ones. begin() sets MCR AEN; this abort path
// does not use CODE TX_ABORT (0b1001), which leaves IFLAG set.
static FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> g_can;
static bool g_can_up = false;
static int g_link = 0;
static bool g_tx_hold = false;
static uint64_t g_tx_held = 0;

static uint8_t mailbox_count(void) {
  uint32_t n = FLEXCANb_MAXMB_SIZE(FLEXCAN1_BASE);
  if (n > 64u) n = 64u;
  return static_cast<uint8_t>(n);
}

static bool tx_code(uint32_t code) { return (code & 0x8u) != 0u; }

static uint16_t pending_tx_count(void) {
  const uint8_t n = mailbox_count();
  uint16_t pending = 0;
  for (uint8_t i = 0; i < n; ++i) {
    if ((g_tx_held & (1ull << i)) != 0) {
      ++pending;
      continue;
    }
    const uint32_t code = FLEXCAN_get_code(FLEXCAN1_MBn_CS(i));
    if (tx_code(code) && code != FLEXCAN_MB_CODE_TX_INACTIVE) ++pending;
  }
  return pending;
}

// Inactivate pending TX mailboxes directly. IRQ and FlexCAN IMASK are
// held off so the library ISR cannot observe CODE 0b1001 with IFLAG set.
static void inactivate_pending_tx(void) {
  __disable_irq();
  const uint32_t imask1 = FLEXCANb_IMASK1(FLEXCAN1_BASE);
  const uint32_t imask2 = FLEXCANb_IMASK2(FLEXCAN1_BASE);
  FLEXCANb_IMASK1(FLEXCAN1_BASE) = 0;
  FLEXCANb_IMASK2(FLEXCAN1_BASE) = 0;
  uint32_t clear1 = 0;
  uint32_t clear2 = 0;
  const uint8_t n = mailbox_count();
  for (uint8_t i = 0; i < n; ++i) {
    const uint32_t cs = FLEXCAN1_MBn_CS(i);
    const uint32_t code = FLEXCAN_get_code(cs);
    const bool held = (g_tx_held & (1ull << i)) != 0;
    if (!held && (!tx_code(code) || code == FLEXCAN_MB_CODE_TX_INACTIVE)) continue;
    FLEXCAN1_MBn_CS(i) =
        (cs & ~FLEXCAN_MB_CS_CODE_MASK) | FLEXCAN_MB_CS_CODE(FLEXCAN_MB_CODE_TX_INACTIVE);
    if (i < 32u) clear1 |= (1ul << i);
    else clear2 |= (1ul << (i - 32u));
  }
  g_tx_held = 0;
  if (clear1 != 0u) FLEXCANb_IFLAG1(FLEXCAN1_BASE) = clear1;
  if (clear2 != 0u) FLEXCANb_IFLAG2(FLEXCAN1_BASE) = clear2;
  FLEXCANb_IMASK1(FLEXCAN1_BASE) = imask1;
  FLEXCANb_IMASK2(FLEXCAN1_BASE) = imask2;
  __enable_irq();
}

static bool can_write(uint32_t id, const uint8_t* data, uint8_t len, bool rtr) {
  const bool extended = id > 0x7FFu;
  // Same predicate for IDE=0 and IDE=1. Set_Limits never reaches write().
  if (hal_can_id_blocked(id, extended) || hal_can_id_blocked(id, !extended)) return false;
  if (!g_can_up) {
    g_link = 1;
    return false;
  }
  if (!rtr && len > 0 && !data) return false;
  if (len > 8) len = 8;
  CAN_message_t msg = {};
  msg.id = id & 0x1FFFFFFFu;
  msg.len = rtr ? static_cast<uint8_t>(8) : len;
  msg.flags.extended = extended ? 1 : 0;
  msg.flags.remote = rtr ? 1 : 0;
  for (uint8_t i = 0; i < 8; ++i) msg.buf[i] = 0;
  if (!rtr && data) {
    for (uint8_t i = 0; i < len; ++i) msg.buf[i] = data[i];
  }
  // Mailbox-only. Do not call the queueing write() when every TX
  // mailbox is busy: that would hide the frame in txBuffer.
  __disable_irq();
  int slot = -1;
  const uint8_t nmb = mailbox_count();
  for (uint8_t i = 0; i < nmb; ++i) {
    if ((g_tx_held & (1ull << i)) != 0) continue;
    if (FLEXCAN_get_code(FLEXCAN1_MBn_CS(i)) == FLEXCAN_MB_CODE_TX_INACTIVE) {
      slot = static_cast<int>(i);
      break;
    }
  }
  // Hold must not overflow into CAN_TX while the operator reaches the e-stop.
  // Reuse a held mailbox so at least one frame stays pending.
  if (slot < 0 && g_tx_hold) {
    for (uint8_t i = 0; i < nmb; ++i) {
      if ((g_tx_held & (1ull << i)) != 0) {
        slot = static_cast<int>(i);
        break;
      }
    }
  }
  int reported = 0;
  if (slot >= 0 && g_tx_hold) {
    // Hold loads the mailbox and leaves CODE TX_INACTIVE so the frame
    // stays pending without transmitting. RX keeps running, so the
    // emulator can keep feeding 0x009, heartbeat, and 0x017.
    uint32_t cs = FLEXCAN1_MBn_CS(slot);
    cs = (cs & ~FLEXCAN_MB_CS_CODE_MASK) | FLEXCAN_MB_CS_CODE(FLEXCAN_MB_CODE_TX_INACTIVE);
    FLEXCAN1_MBn_CS(slot) = cs;
    FLEXCAN1_MBn_ID(slot) = msg.id;
    uint32_t w0 = 0;
    uint32_t w1 = 0;
    for (uint8_t b = 0; b < 4; ++b) w0 = (w0 << 8) | msg.buf[b];
    for (uint8_t b = 4; b < 8; ++b) w1 = (w1 << 8) | msg.buf[b];
    FLEXCAN1_MBn_WORD0(slot) = w0;
    FLEXCAN1_MBn_WORD1(slot) = w1;
    g_tx_held |= (1ull << slot);
    reported = 1;
  } else if (slot >= 0) {
    reported = g_can.write(static_cast<FLEXCAN_MAILBOX>(slot), msg);
  }
  const uint32_t esr1 = FLEXCANb_ESR1(FLEXCAN1_BASE);
  const uint32_t ecr = FLEXCANb_ECR(FLEXCAN1_BASE);
  const uint16_t pending = pending_tx_count();
  const uint16_t queued = static_cast<uint16_t>(g_can.getTXQueueCount());
  __enable_irq();
  if (slot < 0 || queued >= static_cast<uint16_t>(TX_SIZE_16)) {
    g_link = 2;
    return false;
  }
  g_link = can_link_classify(esr1, ecr, reported, queued, static_cast<uint16_t>(TX_SIZE_16), pending);
  return g_link == 0;
}

// Teensy 4.1 bodies for hal.h. No delay() anywhere in the firmware.

void hal_init(void) {
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  pinMode(PIN_ARM_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_SAFE_SCOPE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_S1_HEARTBEAT, OUTPUT);
  pinMode(PIN_CUT_STATE, INPUT_PULLUP);  // HIGH = cut (Electrical, PR #41)
  digitalWrite(PIN_LED, LOW);
  digitalWrite(PIN_SAFE_SCOPE, LOW);
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_S1_HEARTBEAT, LOW);
  analogReadResolution(12);    // EMG and kit ID (IF-03, IF-04)
  analogReadAveraging(4);
  Serial.begin(kSerialBaud);
}

bool hal_estop_fault(void) {
  // D-007 (final): kEstopNcSense, HIGH = pressed or a broken wire.
  const bool pin_high = digitalRead(PIN_ESTOP) == HIGH;
  return estop_sense_is_fault(pin_high);
}

bool hal_arm_pressed(void) {
  return digitalRead(PIN_ARM_BUTTON) == LOW;
}

void hal_heartbeat_set(bool level) { digitalWrite(PIN_S1_HEARTBEAT, level ? HIGH : LOW); }

bool hal_cut_pin_high(void) { return digitalRead(PIN_CUT_STATE) == HIGH; }

void hal_led_set(bool on) { digitalWrite(PIN_LED, on ? HIGH : LOW); }

void hal_safe_scope_set(bool high) { digitalWrite(PIN_SAFE_SCOPE, high ? HIGH : LOW); }

void hal_buzzer_set(bool on) { digitalWrite(PIN_BUZZER, on ? HIGH : LOW); }

uint16_t hal_adc_read(uint8_t pin) {
  int raw = analogRead(pin);
  if (raw < 0) raw = 0;
  if (raw > static_cast<int>(kAdcFullScale)) raw = static_cast<int>(kAdcFullScale);
  return static_cast<uint16_t>(raw);
}

uint32_t hal_millis(void) { return millis(); }

uint32_t hal_micros(void) { return micros(); }

void hal_serial_print(const char* text) {
  if (text) Serial.print(text);
}

int hal_serial_available(void) { return Serial.available(); }

int hal_serial_read(void) { return Serial.read(); }

bool hal_can_begin(uint32_t bitrate) {
  g_can.begin();
  g_can.setBaudRate(bitrate);
  // MDIS set means the controller did not leave disable.
  const bool disabled = (FLEXCANb_MCR(FLEXCAN1_BASE) & FLEXCAN_MCR_MDIS) != 0;
  g_can_up = !disabled;
  if (!g_can_up) g_link = 1;
  return g_can_up;
}

bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len) {
  return can_write(id, data, len, false);
}

bool hal_can_send_rtr(uint32_t id) { return can_write(id, nullptr, 8, true); }

void hal_can_abort_tx(void) {
  if (!g_can_up) return;
  inactivate_pending_tx();
}

void hal_can_set_tx_hold(bool hold) {
  // Test builds only. Production compiles FAULT_INJECT out, so this is a no-op.
  // Hold does not freeze the controller: RX stays up so 0x009 and the
  // heartbeat keep arriving while TX mailboxes stay pending.
#ifdef BUYN_ENABLE_FAULT_INJECT
  g_tx_hold = hold;
  if (!hold) g_tx_held = 0;
#else
  (void)hold;
  g_tx_hold = false;
  g_tx_held = 0;
#endif
}

int hal_can_mailbox_n(void) { return static_cast<int>(mailbox_count()); }

int hal_can_mailbox_code(int index) {
  if (index < 0 || index >= hal_can_mailbox_n()) return 0;
  if ((g_tx_held & (1ull << index)) != 0) return 12;  // held, reported as TX_DATA
  return static_cast<int>(FLEXCAN_get_code(FLEXCAN1_MBn_CS(index)));
}

bool hal_can_mailbox_iflag(int index) {
  if (index < 0 || index >= hal_can_mailbox_n()) return false;
  if (index < 32) return (FLEXCANb_IFLAG1(FLEXCAN1_BASE) & (1ul << index)) != 0;
  return (FLEXCANb_IFLAG2(FLEXCAN1_BASE) & (1ul << (index - 32))) != 0;
}

bool hal_can_send_urgent(uint32_t id, const uint8_t* data, uint8_t len) {
  hal_can_abort_tx();
  return hal_can_send(id, data, len);
}

int hal_can_link_fault(void) { return g_link; }

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  if (!g_can_up || !id || !data || cap == 0) return 0;
  g_can.events();
  for (int ntry = 0; ntry < 8; ++ntry) {
    CAN_message_t msg;
    if (!g_can.read(msg)) return 0;
    // A 29-bit or remote frame whose low bits match an ODrive id is not
    // feedback. Drop it and keep looking in this call.
    if (msg.flags.extended || msg.flags.remote) continue;
    *id = msg.id;
    uint8_t n = msg.len;
    if (n > 8) n = 8;
    if (n > cap) n = cap;
    for (uint8_t i = 0; i < n; ++i) data[i] = msg.buf[i];
    return static_cast<int>(n);
  }
  return 0;
}
