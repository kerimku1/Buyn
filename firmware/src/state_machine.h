#pragma once
// Device state machine (S5). Full table: ARCHITECTURE.md.
//
// Wired now (QA-T-S08 / QA-T-S09):
//   * any latched fault, from every state, → FAULT
//   * FAULT is held after the cause clears
//   * accepted RESET → IDLE, never ARMED, even if ARM is asserted
//     in the same step
//   * a later explicit ARM (pin 4 or the ARM command), with a valid
//     kit and an accepted EMG calibration, is what reaches ARMED
//   * CAL START from IDLE enters CALIBRATE. The routine ending
//     (accepted or rejected) returns to IDLE, including when ARM is
//     asserted on that same tick.
//   * the debounced EMG onset is an input. ASSIST / HOLD / RETURN are
//     not entered; effort while ARMED stays in ARMED (week 7).

#include "types.h"

struct SmInput {
  bool self_test_ok;
  FaultCode fault;       // latched code; NONE only after an accepted RESET
  bool reset_accepted;   // fault_latch cleared the code this tick
  bool arm_request;      // pin 4 LOW, or the ARM command
  bool kit_valid;        // elbow or knee (REQ-13)
  bool calibrated;       // EMG calibration accepted. A rejection stays false.
  bool cal_request;      // CAL START. Honored from IDLE.
  bool cal_done;         // routine ended this tick, accepted or rejected
  bool effort;           // debounced onset. Does not start motion here.
  bool power_cut;        // pin 6 reports the bus is cut. Refuses ARM.
};

DeviceState sm_step(DeviceState current, const SmInput& in);

const char* state_name(DeviceState state);
