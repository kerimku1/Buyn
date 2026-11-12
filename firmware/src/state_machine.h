#pragma once
// Device state machine (S5). Full table: ARCHITECTURE.md.
//
// Wired now (QA-T-S08 / QA-T-S09):
//   * any latched fault, from every state, → FAULT
//   * FAULT is held after the cause clears
//   * accepted RESET → IDLE, never ARMED, even if ARM is asserted
//     in the same step
//   * a later explicit ARM (pin 4 or the ARM command), with a valid
//     kit and a finished calibration, is what reaches ARMED
// CALIBRATE / ASSIST / HOLD / RETURN are not entered yet.

#include "types.h"

struct SmInput {
  bool self_test_ok;
  FaultCode fault;       // latched code; NONE only after an accepted RESET
  bool reset_accepted;   // fault_latch cleared the code this tick
  bool arm_request;      // pin 4 LOW, or the ARM command
  bool kit_valid;        // elbow or knee (REQ-13)
  bool calibrated;       // EMG calibration finished
};

DeviceState sm_step(DeviceState current, const SmInput& in);

const char* state_name(DeviceState state);
