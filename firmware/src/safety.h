#pragma once
// Safety supervisor. The only module that may command the actuator.
//
// Checks (role v1 §8 subset for this PR): torque clamp, overspeed,
// ANGLE_LIMIT at 3 deg past the soft stop, CAN timeout, loop overrun,
// kit change, EMG_BAD, and the D-007 e-stop. Faults latch. RESET is
// accepted only in FAULT, with the e-stop released and no active cause.
// Torque is 0 in FAULT and in every state except ASSIST/HOLD/RETURN.
// safety_command() is the only torque path. motor_disable is false only
// in ARMED / ASSIST / HOLD / RETURN with no latch. A disabled, disarmed,
// or faulted output sends 0.0 N·m and a disable frame in that same call.
// The evaluated tau_final may still show the clamp; the wire command does not.
//
// TODO(REQ-14, no D-number yet): a CAN zero-torque frame cannot stop the
// motor once the bus is lost. Driver watchdog or Duration, plus a
// hardware cut. No new pin until that decision.

#include "config.h"
#include "types.h"

struct SafetyInput {
  bool estop_fault;       // D-007: pin 2 HIGH (pressed or wire open).
  bool can_timeout;       // link already declared lost (REQ-14).
  bool can_expecting;     // driver is waiting on frames. Stub stays false.
  float feedback_age_ms;  // age of the last good frame. Trip at 20 ms.
  FaultCode other_fault;  // power-cut and any cause this module does not own.
  bool reset_request;     // one-shot from RESET (IF-08). Honored only in FAULT.
  bool loop_overrun;      // gap > 2 periods.
  FaultCode latched_fault;
  float tau_request_nm;
  float tau_limit_nm;     // effective cap: min(kit, stage, SET LIMIT).
  float overspeed_rad_s;  // trip. Knee is 0.65 rad/s at every stage (D-024).
  float q_rad;
  float qd_rad_s;
  float q_soft_min;       // D-016 soft stop, rad, before mount play
  float q_soft_max;
  float mount_play_deg;   // pulled in full on each side. 0 is no pull-in.
  bool feedback_valid;    // invalid while armed/active latches; not a speed/angle trip.
  bool kit_changed;       // debounced change while armed, or still uncleared.
  bool emg_bad;
  DeviceState state;
  TestStage stage;        // rig hold applies on RIG_BRINGUP and RIG_FULL
};

// True when `expecting` and the last good frame is at least kCanTimeoutMs
// old (20 ms). That is inside the 50 ms REQ-14 budget. A driver that is
// not written reports expecting = false and is not a timeout.
bool safety_can_timed_out(bool expecting, float age_ms);

struct SafetyOutput {
  float tau_final_nm;
  float tau_cap_nm;       // min(ceiling, kit/stage/SET LIMIT, rig hold)
  bool motor_disable;
  bool rig_stage;
  FaultCode fault;        // code to log and to feed the state machine
  bool reset_accepted;    // latch cleared this tick
  bool reinit_actuator;   // power-cycle the driver; do not enable
};

// Highest active cause. ESTOP wins over CAN_TIMEOUT and over other_fault,
// because cutting motor power is what drops the bus.
FaultCode fault_cause(bool estop_fault, bool can_timeout, FaultCode other);

struct FaultLatch {
  FaultCode latched;
  bool reset_accepted;
  bool reinit_actuator;
};

// Sticky latch. The code is held after the cause clears. A later ESTOP
// replaces whatever was showing. RESET is refused while `active` is not
// NONE, and on success the actuator must be re-initialised, not enabled.
FaultLatch fault_latch(FaultCode active, FaultCode latched, bool reset_request);

SafetyOutput safety_evaluate(const SafetyInput& in);

// Torque path. On reinit_actuator, disables and calls act_init(). Never
// calls act_enable(). Disabled or faulted: the torque frame is 0.0f,
// then the disable frame, in this call.
void safety_command(const SafetyOutput& out);

// Soft wall. The position spring starts at emin/emax (the pulled-in
// stops). Inside that window, braking is a velocity-gated stopping
// curve: torque opposes motion only when the joint is moving outward
// faster than it can stop in the remaining distance. Stationary, inward,
// and slow (|qd| <= kZeroMaxSpeedRadS) motion inside the window gets
// no braking torque, so the D-030 assisted range is not pulled in.
// Restoring torque never points further outward and never exceeds
// kMountTorqueCeilingNm. A latched fault does not use this torque.
float soft_wall_tau(float q, float qd, float emin, float emax, float tau_request);

// Clears the kill-edge so the next disabled command aborts TX once.
void safety_reset_kill_edge(void);
