#pragma once
// Actuator driver interface (S3, IF-05). The CAN frames are not written:
// they wait on the seller manual. REQ-14: once frames exist, 20 ms without
// valid feedback becomes CAN_TIMEOUT and torque is 0 (budget 50 ms).
//
// act_cmd_torque() is the only torque path to the hardware, and only
// safety.cpp may call it. Every other module produces a request.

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

// False until the CAN driver is expecting frames. A driver that is not
// written yet must not look like REQ-14 CAN_TIMEOUT.
bool act_link_lost(void);

// True only after act_enable(). Fault recovery must leave this false.
bool act_is_enabled(void);
