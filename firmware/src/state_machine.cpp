#include "state_machine.h"

DeviceState sm_step(DeviceState current, const SmInput& in) {
  // A latched fault wins from every state, including over RESET and ARM.
  // The cause may already be gone; the code stays until RESET is accepted.
  if (in.fault != FAULT_NONE) return STATE_FAULT;

  if (current == STATE_FAULT) {
    // QA-T-S08/S09. Leave only when the latch said the cause is gone.
    // Stop at IDLE. ARM in this same step must not skip straight to ARMED,
    // and the actuator is not re-enabled here.
    if (in.reset_accepted) return STATE_IDLE;
    return STATE_FAULT;
  }

  if (current == STATE_BOOT) {
    return in.self_test_ok ? STATE_IDLE : STATE_FAULT;
  }

  // CAL START wins over ARM on the same tick.
  if (current == STATE_IDLE && in.cal_request) return STATE_CALIBRATE;

  // Role spec §9: the routine ends in IDLE, accepted or rejected.
  // ARM on that same tick does not continue into ARMED (QA-T-S08 shape).
  if (current == STATE_CALIBRATE) {
    if (in.cal_done && !in.cal_request) return STATE_IDLE;
    return STATE_CALIBRATE;
  }

  // Only from IDLE, with a valid kit and an accepted calibration.
  // Pin 6 cut, or a missing readback, refuses ARM. Motion states are
  // left by the latched POWER_CUT fault, not by this line.
  if (current == STATE_IDLE && in.arm_request && in.kit_valid && in.calibrated &&
      !in.power_cut) {
    return STATE_ARMED;
  }

  if (current == STATE_ARMED) {
    // Onset is consumed here. Week 7 turns it into ASSIST. Torque stays 0.
    (void)in.effort;
    return STATE_ARMED;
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
