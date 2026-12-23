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

// D-012 pin 5. The caller decides the level; this only drives the pin.
void hal_heartbeat_set(bool level);

// D-012 pin 6, raw level. cut_readback_is_cut() is the polarity.
bool hal_cut_pin_high(void);

void hal_led_set(bool on);
// Pin 9. HIGH while a fault is latched. Rising edge is SAFE entry.
void hal_safe_scope_set(bool high);
void hal_buzzer_set(bool on);

// 12-bit counts after hal_init().
uint16_t hal_adc_read(uint8_t pin);

uint32_t hal_millis(void);
uint32_t hal_micros(void);

void hal_serial_print(const char* text);
int hal_serial_available(void);
int hal_serial_read(void);

// IF-05. Teensy uses FlexCAN_T4 on CAN1. Both sends go through one filter:
// Set_Limits (0x00F) is dropped for standard and extended ids.
// hal_can_begin returns false when the controller did not start.
bool hal_can_begin(uint32_t bitrate);
bool hal_can_send(uint32_t id, const uint8_t* data, uint8_t len);
// Remote frame. DLC 8. Used to poll Get_Bus_Voltage_Current (0x017).
bool hal_can_send_rtr(uint32_t id);
// Inactivate pending TX mailboxes (CODE 0b1000) and clear their IFLAG.
// Called on the transition into kill, not on every disabled tick.
void hal_can_abort_tx(void);
// IF-08 TX_HOLD. Native tests keep frames pending on an otherwise ACKing
// bus. The Teensy path stores the flag; the bench hold is driver-off.
void hal_can_set_tx_hold(bool hold);
// Test-build mailbox read-back for P1-11 row 13. CODE 8 is TX_INACTIVE.
int hal_can_mailbox_n(void);
int hal_can_mailbox_code(int index);
bool hal_can_mailbox_iflag(int index);
// Abort, then send. One shot. A second call aborts the frame just queued.
bool hal_can_send_urgent(uint32_t id, const uint8_t* data, uint8_t len);
// Last send: 0 ok, 1 write failure, 2 TX overflow, 3 bus-off,
// 4 no-ACK or error-passive with a frame still pending.
int hal_can_link_fault(void);
// Drops extended and RTR frames. Returns 0 when the next queued frame
// is one of those, or when the RX queue is empty.
int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t cap);

#ifdef __cplusplus
}
#endif
