#pragma once
// Small hardware seam (S8). Logic includes this header, never Arduino.h or
// FlexCAN, so the same sources compile in the native test environment.
// Teensy bodies: hal_teensy.cpp. Host bodies: hal_native.cpp.

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void hal_init(void);

// REQ-12 / QA-T-H01 / D-007 (final). True when the sense reading is the
// fault level. With kEstopNcSense, pin 2 HIGH means pressed or wire open.
bool hal_estop_fault(void);

// IF-04 pin 4, START/ARM, active LOW.
bool hal_arm_pressed(void);

void hal_led_set(bool on);
void hal_buzzer_set(bool on);

// 12-bit counts after hal_init().
uint16_t hal_adc_read(uint8_t pin);

uint32_t hal_millis(void);
uint32_t hal_micros(void);

void hal_serial_print(const char* text);
int hal_serial_available(void);
int hal_serial_read(void);

// IF-05. The FlexCAN_T4 driver is not written yet (needs the seller manual).
// hal_can_begin returns false on this skeleton. No frame is sent.
bool hal_can_begin(uint32_t bitrate);
bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len);
int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap);

#ifdef __cplusplus
}
#endif
