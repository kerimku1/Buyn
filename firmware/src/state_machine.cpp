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

  // Explicit START/ARM. Role spec §9: only from IDLE, with a valid kit
  // and a completed calibration. Motion states are not entered yet.
  if (current == STATE_IDLE && in.arm_request && in.kit_valid && in.calibrated) {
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
