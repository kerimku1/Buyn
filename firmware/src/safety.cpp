#include "safety.h"

#include "actuator.h"
#include "config.h"

bool safety_can_timed_out(bool expecting, float age_ms) {
  return expecting && age_ms >= kCanTimeoutMs;
}

FaultCode fault_cause(bool estop_fault, bool can_timeout, FaultCode other) {
  // D-007: ESTOP outranks the CAN_TIMEOUT it causes. The isolated
  // transceiver's bus side is powered after the e-stop, so the timeout
  // is expected and must not become the reported code.
  //
  // TODO(REQ-14, no D-number yet): QA S1 — sending a zero-torque CAN
  // frame cannot stop the motor once the bus is lost. The intended fix
  // is the driver-side CAN watchdog or Duration field, plus a hardware
  // motor-enable / contactor cut. No new pin until a decision number.
  if (estop_fault) return FAULT_ESTOP;
  if (can_timeout) return FAULT_CAN_TIMEOUT;
  return other;
}

FaultLatch fault_latch(FaultCode active, FaultCode latched, bool reset_request) {
  FaultLatch out;
  out.reset_accepted = false;
  out.reinit_actuator = false;

  if (latched == FAULT_NONE) {
    out.latched = active;
  } else if (active == FAULT_ESTOP) {
    // Do not let the CAN_TIMEOUT that follows an e-stop become the
    // reported code (QA: ESTOP is primary).
    out.latched = FAULT_ESTOP;
  } else {
    // Hold the original code while the cause is gone, and also while a
    // lesser cause (the CAN drop) is still active.
    out.latched = latched;
  }

  // QA-T-S09: RESET clears only when no cause is active.
  // QA-T-S08: clearing re-initialises the driver and does not enable it.
  // The caller (safety_evaluate) also requires state == FAULT.
  if (reset_request && active == FAULT_NONE && out.latched != FAULT_NONE) {
    out.latched = FAULT_NONE;
    out.reset_accepted = true;
    out.reinit_actuator = true;
  }
  return out;
}

namespace {

float absf(float v) { return (v < 0.0f) ? -v : v; }

bool motion_state(DeviceState state) {
  return state == STATE_ASSIST || state == STATE_HOLD || state == STATE_RETURN;
}

bool speed_tripped(const SafetyInput& in) {
  if (!in.feedback_valid || !(in.overspeed_rad_s > 0.0f)) return false;
  return absf(in.qd_rad_s) > in.overspeed_rad_s;
}

bool angle_tripped(const SafetyInput& in) {
  if (!in.feedback_valid || !(in.q_soft_max > in.q_soft_min)) return false;
  const float extra = deg_to_rad(kAngleFaultExtraDeg);
  return in.q_rad >= in.q_soft_max + extra || in.q_rad <= in.q_soft_min - extra;
}

float clamp_sym(float value, float limit) {
  // NaN torque is 0. A NaN limit fails closed to 0 as well.
  if (!(value == value) || !(limit == limit)) return 0.0f;
  if (limit < 0.0f) limit = 0.0f;
  if (value > limit) return limit;
  if (value < -limit) return -limit;
  return value;
}

}  // namespace

SafetyOutput safety_evaluate(const SafetyInput& in) {
  SafetyOutput out = {};
  out.motor_disable = true;

  FaultCode derived = in.other_fault;
  if (derived == FAULT_NONE && speed_tripped(in)) derived = FAULT_OVERSPEED;
  if (derived == FAULT_NONE && angle_tripped(in)) derived = FAULT_ANGLE_LIMIT;
  if (derived == FAULT_NONE && in.kit_changed) derived = FAULT_KIT_CHANGED;
  if (derived == FAULT_NONE && in.emg_bad) derived = FAULT_EMG_BAD;
  if (derived == FAULT_NONE && in.loop_overrun) derived = FAULT_LOOP_OVERRUN;

  const bool can_down =
      in.can_timeout || safety_can_timed_out(in.can_expecting, in.feedback_age_ms);
  const FaultCode active = fault_cause(in.estop_fault, can_down, derived);
  // RESET only in FAULT. E-stop and any other active cause still refuse it,
  // because fault_cause leaves `active` non-NONE while they are present.
  const bool reset = in.reset_request && in.state == STATE_FAULT;
  const FaultLatch latch = fault_latch(active, in.latched_fault, reset);
  out.fault = latch.latched;
  out.reset_accepted = latch.reset_accepted;
  out.reinit_actuator = latch.reinit_actuator;

  // Check 14 and the FAULT rule: torque is 0 unless a motion state is
  // healthy. The controller request is 0 today, so this is 0 at runtime.
  if (latch.latched == FAULT_NONE && motion_state(in.state)) {
    out.tau_final_nm = clamp_sym(in.tau_request_nm, in.tau_limit_nm);
  }
  return out;
}

void safety_command(const SafetyOutput& out) {
  act_cmd_torque(out.tau_final_nm);
  if (out.motor_disable) {
    // Disable zeros the stored command (stub driver, free joint).
    act_disable();
  }
  if (out.reinit_actuator) {
    // act_init() leaves the motor disabled. Nothing here calls act_enable().
    act_init();
  }
}
