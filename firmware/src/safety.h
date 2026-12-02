#pragma once
// Safety supervisor. The only module that may command the actuator.
//
// Checks (role v1 §8 subset for this PR): torque clamp, overspeed,
// ANGLE_LIMIT at 3 deg past the soft stop, CAN timeout, loop overrun,
// kit change, EMG_BAD, and the D-007 e-stop. Faults latch. RESET is
// accepted only in FAULT, with the e-stop released and no active cause.
// Torque is 0 in FAULT and in every state except ASSIST/HOLD/RETURN.
// The actuator driver is still a stub: safety_command() disables after
// the decision, so the stored command is 0 Nm.
//
// TODO(REQ-14, no D-number yet): a CAN zero-torque frame cannot stop the
// motor once the bus is lost. Driver watchdog or Duration, plus a
// hardware cut. No new pin until that decision.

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
  float overspeed_rad_s;  // trip = min(1.3 * stage cap, 2.0 rad/s).
  float q_rad;
  float qd_rad_s;
  float q_soft_min;
  float q_soft_max;
  bool feedback_valid;    // invalid feedback is not an angle or speed trip.
  bool kit_changed;       // debounced change while armed, or still uncleared.
  bool emg_bad;
  DeviceState state;
};

// True when `expecting` and the last good frame is at least kCanTimeoutMs
// old (20 ms). That is inside the 50 ms REQ-14 budget. A driver that is
// not written reports expecting = false and is not a timeout.
bool safety_can_timed_out(bool expecting, float age_ms);

struct SafetyOutput {
  float tau_final_nm;
  bool motor_disable;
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
// calls act_enable().
void safety_command(const SafetyOutput& out);
