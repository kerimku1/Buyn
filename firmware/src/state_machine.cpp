#include "state_machine.h"

DeviceState sm_step(DeviceState current, const SmInput& in) {
  if (in.fault != FAULT_NONE) return STATE_FAULT;

  if (current == STATE_FAULT) {
    if (in.reset_accepted) return STATE_IDLE;
    return STATE_FAULT;
  }

  if (current == STATE_BOOT) {
    return in.self_test_ok ? STATE_IDLE : STATE_FAULT;
  }

  if (current == STATE_IDLE && in.cal_request) return STATE_CALIBRATE;

  if (current == STATE_CALIBRATE) {
    if (in.cal_done && !in.cal_request) return STATE_IDLE;
    return STATE_CALIBRATE;
  }

  if (current == STATE_IDLE && in.arm_request && in.kit_valid && in.calibrated &&
      !in.power_cut) {
    return STATE_ARMED;
  }

  if (current == STATE_ARMED) {
    if (in.effort && in.kit_valid) return STATE_ASSIST;
    return STATE_ARMED;
  }

  if (current == STATE_ASSIST) {
    if (in.at_target) return STATE_HOLD;
    return STATE_ASSIST;
  }

  if (current == STATE_HOLD) {
    if (in.hold_done) return STATE_RETURN;
    return STATE_HOLD;
  }

  if (current == STATE_RETURN) {
    if (in.return_done) return STATE_IDLE;
    return STATE_RETURN;
  }

  return current;
}

const char* state_name(DeviceState state) {
  switch (state) {
    case STATE_BOOT: return "BOOT";
    case STATE_IDLE: return "IDLE";
    case STATE_CALIBRATE: return "CALIBRATE";
    case STATE_ARMED: return "ARMED";
    case STATE_ASSIST: return "ASSIST";
    case STATE_HOLD: return "HOLD";
    case STATE_RETURN: return "RETURN";
    case STATE_FAULT: return "FAULT";
  }
  return "FAULT";
}
