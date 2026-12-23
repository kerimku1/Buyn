#pragma once
// Accessors for the native HAL stub. Not part of the device build.

#include <stdbool.h>
#include <stdint.h>

void hal_test_reset(void);
bool hal_test_led_on(void);
int hal_test_led_rising_edges(void);
bool hal_test_heartbeat_level(void);
int hal_test_heartbeat_toggles(void);
void hal_test_set_cut_pin_high(bool high);
int hal_test_can_tx_count(void);
int hal_test_can_rtr_count(void);
uint32_t hal_test_last_rtr_id(void);
// Data frames accepted by the send path, in order. Rejected ids are absent.
int hal_test_tx_count(void);
uint32_t hal_test_tx_id(int index);
bool hal_test_tx_extended(int index);
uint8_t hal_test_tx_len(int index);
uint8_t hal_test_tx_byte(int index, int byte_index);
// 8 TX mailboxes. Abort sets each to TX_INACTIVE (code 8) and clears
// IFLAG. Code 9 (TX_ABORT) is not used. Hold keeps a frame pending on
// an error-active bus so the mailbox cap can be filled. No-ACK and
// error-passive leave the frame pending and classify as CAN_TX.
void hal_test_set_tx_fail(bool fail);
void hal_test_set_bus_off(bool bus_off);
void hal_test_set_ack(bool ack);
void hal_test_set_tx_hold(bool hold);
void hal_test_set_error_passive(bool on);
int hal_test_tx_mailbox_n(void);
int hal_test_tx_mailbox_code(int index);
bool hal_test_tx_mailbox_iflag(int index);
uint32_t hal_test_tx_mailbox_id(int index);
uint8_t hal_test_tx_mailbox_byte(int index, int byte_index);
int hal_test_pending_tx(void);
int hal_test_abort_count(void);
void hal_test_push_rx(uint32_t id, const uint8_t* data, uint8_t len, bool extended,
                      bool remote);
