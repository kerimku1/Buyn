#pragma once
// Safety supervisor (S4). The only module that may command the actuator.
//
// Live in this skeleton:
//   * Torque request is forced to 0 and the motor is disabled every tick.
//   * ESTOP latch from the sense pin (REQ-12, QA-T-H01, D-007 final).
//     ESTOP is the reported fault when the e-stop also knocks out CAN.
//   * TODO(REQ-14, no D-number yet): QA S1 — a CAN zero-torque command
//     cannot be the stop when the bus is already lost. Intended fix is
//     the driver CAN watchdog or Duration field, plus a hardware
//     motor-enable / contactor cut. Do not add a pin until that decision.
//   * Any latched fault is held after its cause clears (QA-T-S08).
//   * RESET clears the latch only when no cause is active (QA-T-S09)
//     and asks the caller to re-initialise the actuator without enabling.
// Checks 2–14 in ARCHITECTURE.md are specified there. other_fault is the
// hook they will use; the skeleton passes FAULT_NONE for it.
//
// safety_evaluate() is pure. safety_command() is the only caller of
// act_cmd_torque() / act_init() on the fault path.

#include "types.h"

struct SafetyInput {
  bool estop_fault;       // D-007: pin 2 HIGH (pressed or wire open).
  bool can_timeout;       // no fresh feedback for 20 ms (REQ-14). Not the
                          // stub driver, which reports link-lost = false.
  FaultCode other_fault;  // a non-ESTOP cause from a later check. NONE here.
  bool reset_request;     // one-shot from RESET (IF-08)
  bool loop_overrun;      // gap > 2 periods. Latched as LOOP_OVERRUN so
                          // the S1 heartbeat stays frozen after one miss.
  FaultCode latched_fault;
  float tau_request_nm;    // controller request. Ignored until safety W6.
  float overspeed_rad_s;  // 1.3x effective omega (stage cap). Check 8, W6.
};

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
