#include "hal.h"

#include "config.h"

#include <Arduino.h>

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
  (void)bitrate;
  // FlexCAN_T4 is linked for the W5 driver. Nothing is put on the bus yet.
  return false;
}

bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len) {
  (void)data;
  (void)len;
  // D-019: refuse Set_Limits (0x00F) before any driver write.
  if (can_id_is_set_limits(id)) return false;
  return false;
}

bool hal_can_send_rtr(uint32_t id) {
  if (can_id_is_set_limits(id)) return false;
  (void)id;
  // FlexCAN_T4 is linked. The bus write waits with the rest of the driver.
  return false;
}

int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap) {
  (void)id;
  (void)data;
  (void)cap;
  return 0;
}
