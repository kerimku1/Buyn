#pragma once
// Device state machine (S-A3 / D-039). Full table: ARCHITECTURE.md.
//
//   * any latched fault, from every state, → FAULT
//   * FAULT is held after the cause clears
//   * accepted RESET → IDLE, never ARMED
//   * ARM from IDLE with a valid kit and accepted calibration → ARMED
//   * EMG onset while ARMED → ASSIST
//   * target or stop reached → HOLD
//   * effort release or hold timeout → RETURN
//   * return complete → IDLE
//   * CAL START from IDLE enters CALIBRATE

#include "types.h"

struct SmInput {
  bool self_test_ok;
  FaultCode fault;
  bool reset_accepted;
  bool arm_request;
  bool kit_valid;
  bool calibrated;
  bool cal_request;
  bool cal_done;
  bool effort;
  bool power_cut;
  bool at_target;    // ASSIST reached the target or the assisted stop
  bool hold_done;    // HOLD: effort released or SET HOLD elapsed
  bool return_done;  // RETURN reached the start pose
};

DeviceState sm_step(DeviceState current, const SmInput& in);

const char* state_name(DeviceState state);
