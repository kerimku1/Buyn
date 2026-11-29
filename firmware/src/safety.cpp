#include "safety.h"

#include "actuator.h"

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
  if (reset_request && active == FAULT_NONE && out.latched != FAULT_NONE) {
    out.latched = FAULT_NONE;
    out.reset_accepted = true;
    out.reinit_actuator = true;
  }
  return out;
}

SafetyOutput safety_evaluate(const SafetyInput& in) {
  SafetyOutput out;
  out.tau_final_nm = 0.0f;
  out.motor_disable = true;
  (void)in.tau_request_nm;
  // One missed loop latches. The flag is only true on the late tick;
  // the latch is what keeps pin 5 static afterwards.
  FaultCode other = in.other_fault;
  if (in.loop_overrun && other == FAULT_NONE) other = FAULT_LOOP_OVERRUN;
  // Check 8 (W6) trips above this. It is 1.3x the stage effective omega,
  // not 1.3x the kit's 2 rad/s cap. Not enforced in the skeleton.
  (void)in.overspeed_rad_s;

  const FaultCode active = fault_cause(in.estop_fault, in.can_timeout, other);
  const FaultLatch latch = fault_latch(active, in.latched_fault, in.reset_request);
  out.fault = latch.latched;
  out.reset_accepted = latch.reset_accepted;
  out.reinit_actuator = latch.reinit_actuator;
  return out;
}

void safety_command(const SafetyOutput& out) {
  act_cmd_torque(out.tau_final_nm);
  if (out.motor_disable) act_disable();
  if (out.reinit_actuator) {
    // act_init() leaves the motor disabled. Nothing in this function
    // calls act_enable() (QA-T-S08).
    act_init();
  }
}
