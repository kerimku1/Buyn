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
#include "types.h"

#include <stdint.h>

// GIM8108-8 gearbox is 8:1 (mech_calcs.md §5.4, assumption A2). The
// manual also describes a 16-bit single-turn encoder, so a stored zero
// is not absolute at the output (ambiguous by 45° through the 8:1).
// 0x009 is treated as output-shaft revolutions. That ratio is provisional
// until P1-08: a known 90° move must read 90°. Dividing by 8 would
// under-report the angle and fail open on REQ-10.
// Sign +1: increasing turns is flexion. P1-07 checks that +1 N·m flexes.
// The zero lives in RAM for this boot only. A logic power-up is unzeroed.
constexpr float kEncoderGearRatio = 1.0f;
constexpr float kGearboxRatio = 8.0f;
constexpr float kEncoderSign = 1.0f;
static_assert(kEncoderGearRatio == 1.0f, "0x009 is output-shaft revolutions");
static_assert(kGearboxRatio == 8.0f, "GIM8108-8 gearbox is 8:1");
static_assert(kEncoderSign == 1.0f || kEncoderSign == -1.0f, "encoder sign");

enum ZeroStatus : uint8_t {
  ZERO_OK = 0,
  ZERO_ARMED,        // not disarmed (IF-08: IDLE only)
  ZERO_STALE,        // last good frame is older than kCanTimeoutMs
  ZERO_NO_FEEDBACK,  // no finite sample yet
  ZERO_MOVING,       // |qd| above kZeroStillRadS
  ZERO_NO_KIT        // not an elbow or a knee
};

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

// Encoder frame (0x009). False when the id or the payload is not ours,
// or the sample is not finite. Joint angle is
//   q  = sign * (turns - zero_turns) * (2π / gear_ratio)
//   dq = sign * turns_per_s * (2π / gear_ratio)
// Unzeroed still applies the formula with zero_turns = 0. ARM is refused
// until CMD_ZERO captures a zero for this kit.
bool act_ingest(uint32_t id, const uint8_t* data, uint8_t len, uint32_t now_us);

// gear_ratio must be finite and > 0. sign must be exactly +1 or -1.
void act_set_encoder_map(float gear_ratio, float sign);
float act_encoder_gear_ratio(void);
float act_encoder_sign(void);
bool act_encoder_zeroed(void);

// A kit change drops the zero. Nothing is loaded from EEPROM.
void act_bind_kit(KitId kit);

// IF-08 ZERO. IDLE, elbow or knee, joint still, fresh finite sample.
// Captures raw turns as 0° in RAM for this boot. Not written to EEPROM.
ZeroStatus act_cmd_zero(bool disarmed, KitId kit, uint32_t now_us);

// FAULT_NOT_ZEROED until a zero is stored for the bound kit.
FaultCode act_arm_fault(void);

// One-shot. FAULT_CAN_TX if the last torque or disable send failed.
FaultCode act_consume_tx_fault(void);
// HalCanLink value from that failed send. 0 if the last send was accepted.
int act_tx_reason(void);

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
