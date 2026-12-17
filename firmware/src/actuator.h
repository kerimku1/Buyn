#pragma once
// Actuator driver (S3, IF-05). Torque and disable frames go out through
// hal_can_send. Set_Limits is never built here. REQ-14: 20 ms without
// feedback while expecting becomes CAN_TIMEOUT (budget 50 ms).
//
// act_cmd_torque() is the only torque path to the hardware, and only
// safety.cpp may call it. Every other module produces a request.
// CANSimple 0x009 scaling (revolutions) is provisional until the seller
// manual confirms it. D-019 read-back stays fail-closed.

#include "hal.h"

#include <stdint.h>

struct ActState {
  float q_rad;
  float qd_rad_s;
  float tau_est_nm;
  float temp_c;
  uint16_t err_flags;
  uint32_t t_last_rx_us;
  bool valid;
};

bool act_init(void);
bool act_enable(void);
bool act_disable(void);

// Only safety.cpp may call this.
bool act_cmd_torque(float tau_nm);

// Bring-up only. Not used by the 1 kHz path.
bool act_cmd_position(float q_rad, float kp, float kd);

bool act_read(ActState& state);

// Last torque value passed to act_cmd_torque, for the logger.
float act_last_tau_cmd(void);

// Encoder frame (0x009). False when the id or the payload is not ours.
bool act_ingest(uint32_t id, const uint8_t* data, uint8_t len, uint32_t now_us);

// Clock for feedback age. Call once per control tick.
void act_note_time(uint32_t now_us);

// Expect feedback while armed and the CAN driver came up. Age starts at
// 0 when expecting turns on with no sample yet.
void act_set_expecting(bool expecting, uint32_t now_us);
bool act_expecting(void);
float act_feedback_age_ms(void);

// True when expecting and the last good frame is at least kCanTimeoutMs old.
bool act_link_lost(void);

// True after hal_can_begin succeeded.
bool act_can_ready(void);

// True only after act_enable(). Fault recovery must leave this false.
// act_enable does not put the axis in closed loop.
bool act_is_enabled(void);

// Torque commands since the last act_test_reset / act_init. The cap is
// the number of values act_torque_cmd_at can return.
int act_torque_cmd_count(void);
float act_torque_cmd_at(int index);
int act_nonzero_torque_cmd_count(void);
void act_test_reset(void);
