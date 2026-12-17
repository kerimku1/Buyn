#include "hal.h"

#include "config.h"

#include <Arduino.h>
#include <FlexCAN_T4.h>

// CAN1 on Teensy 4.1 is pins 22 (TX) and 23 (RX), matching IF-04.
// FlexCAN_T4 TX queue stays private. This file does not reach into it.
// A send is refused when every TX mailbox is already busy, so write()
// is not asked to queue a frame it would then report as success.
static FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> g_can;
static bool g_can_up = false;
static int g_link = 0;

static uint8_t tx_mailbox_count(void) {
  return static_cast<uint8_t>(FLEXCANb_MAXMB_SIZE(FLEXCAN1_BASE));
}

static uint16_t tx_pending_count(void) {
  uint16_t npend = 0;
  const uint8_t n = tx_mailbox_count();
  for (uint8_t i = 0; i < n; ++i) {
    const uint32_t code = FLEXCAN_get_code(FLEXCAN1_MBn_CS(i));
    if ((code >> 3) != 0u && code != FLEXCAN_MB_CODE_TX_INACTIVE) ++npend;
  }
  return npend;
}

// CODE=TX_ABORT (0b1001) sticks and the FlexCAN_T4 ISR never returns the
// mailbox to INACTIVE. Inactivate directly and clear IFLAG with the
// CAN1 IRQ masked so the flag cannot storm.
static void inactivate_tx(void) {
  NVIC_DISABLE_IRQ(IRQ_CAN1);
  const uint8_t n = tx_mailbox_count();
  for (uint8_t i = 0; i < n; ++i) {
    const uint32_t code = FLEXCAN_get_code(FLEXCAN1_MBn_CS(i));
    if ((code >> 3) == 0u) continue;
    FLEXCAN1_MBn_CS(i) = FLEXCAN_MB_CS_CODE(FLEXCAN_MB_CODE_TX_INACTIVE);
    if (i < 32u) {
      FLEXCANb_IFLAG1(FLEXCAN1_BASE) = (1u << i);
    } else {
      FLEXCANb_IFLAG2(FLEXCAN1_BASE) = (1u << (i - 32u));
    }
  }
  NVIC_ENABLE_IRQ(IRQ_CAN1);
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
  const uint32_t esr1_now = FLEXCANb_ESR1(FLEXCAN1_BASE);
  const uint16_t queued = static_cast<uint16_t>(g_can.getTXQueueCount());
  const uint16_t pending = tx_pending_count();
  const uint32_t flt = (esr1_now >> 4) & 0x3u;
  if (flt >= 2u || (esr1_now & 0x4u) != 0u) {
    g_link = 3;
    return false;
  }
  if (flt == 1u && (pending > 0u || queued > 0u)) {
    g_link = 4;
    return false;
  }
  // 8 TX mailboxes in the library's default layout (getFirstTxBoxSize).
  // A full set means the next write() would only queue, and with no ACK
  // that queue is where the fault frame gets stuck.
  if (pending >= g_can.getFirstTxBoxSize() || queued >= static_cast<uint16_t>(TX_SIZE_16)) {
    g_link = 2;
    return false;
  }
  CAN_message_t msg = {};
  msg.id = id & 0x1FFFFFFFu;
  msg.len = rtr ? static_cast<uint8_t>(8) : len;
  msg.flags.extended = extended ? 1 : 0;
  msg.flags.remote = rtr ? 1 : 0;
  for (uint8_t i = 0; i < 8; ++i) msg.buf[i] = 0;
  if (!rtr && data) {
    for (uint8_t i = 0; i < len; ++i) msg.buf[i] = data[i];
  }
  const int reported = g_can.write(msg);
  const uint32_t esr1 = FLEXCANb_ESR1(FLEXCAN1_BASE);
  const uint32_t ecr = FLEXCANb_ECR(FLEXCAN1_BASE);
  const uint16_t queued_after = static_cast<uint16_t>(g_can.getTXQueueCount());
  g_link = can_link_classify(esr1, ecr, reported, queued_after,
                             static_cast<uint16_t>(TX_SIZE_16), tx_pending_count());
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
  inactivate_tx();
  // events() moves one queued frame into an inactive mailbox. Put that
  // mailbox straight back to INACTIVE so the frame does not stay pending.
  // The public queue count is the only view of the software queue.
  for (int pass = 0; pass < 20; ++pass) {
    if (g_can.getTXQueueCount() == 0) break;
    g_can.events();
    inactivate_tx();
  }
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
