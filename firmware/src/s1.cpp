#include "s1.h"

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
