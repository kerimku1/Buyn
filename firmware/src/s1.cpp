#include "s1.h"

#include "config.h"

S1Step s1_heartbeat_step(const S1Input& in) {
  S1Step out;
  out.level = in.level;
  out.toggled = false;
  const bool healthy = !in.estop_fault && in.latched == FAULT_NONE && !in.loop_overrun &&
                       !in.can_timeout && !in.hb_hold;
  if (!healthy) return out;
  out.level = !in.level;
  out.toggled = true;
  return out;
}

bool s1_cut_latches(DeviceState state, bool power_cut) {
  if (!power_cut) return false;
  return state == STATE_ARMED || state == STATE_ASSIST || state == STATE_HOLD ||
         state == STATE_RETURN;
}

bool s1_pin6_power_present(bool pin_high, bool phase2_fitted) {
  if (!phase2_fitted) return false;
  return !cut_readback_is_cut(pin_high);
}

FaultCode s1_reported_fault(DeviceState state, bool power_cut, bool boot_cut_missing,
                            bool phase2_fitted) {
  // Phase 1: pin 6 is not on the board. Do not latch, and do not treat
  // either level as power present (s1_pin6_power_present).
  if (!phase2_fitted) return FAULT_NONE;
  if (boot_cut_missing) return FAULT_POWER_CUT_BOOT;
  if (s1_cut_latches(state, power_cut)) return FAULT_POWER_CUT;
  return FAULT_NONE;
}
