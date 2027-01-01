#pragma once
// Impedance + gravity + assist-as-needed request (S-A4, REQ-07).
// Returns a torque request in N·m. It must not command the actuator.
// safety_command() is the only path that applies the request.
//
//   tau_g   = m_distal * g * l_com * sin(q)
//   tunnel  = mount_play_deg (3.03). Inside it the impedance assist is 0.
//   outside = error pulled back to the tunnel edge, then K, B
//   tau     = alpha * (tau_g + tau_imp), alpha <= kit assist_ratio_max
//   then |d tau / dt| <= 50 N·m/s. The safety clamp runs after this.
//
// Assist is 0 outside the D-030 range (elbow 3.0-117.0 deg, knee 8.0-87.0).
// Gravity is inside the slewed sum. The slew state is kept across ASSIST,
// HOLD, and RETURN. ramp_down slews the request to 0 before leaving RETURN.
// A fault is the only path that may step the command to 0.
// theta_seg uses flexion q; the horizontal rig keeps gravity near 0.
// Non-finite inputs slew toward 0.

#include "kit_params.h"
#include "types.h"

struct CtrlInput {
  float q;
  float qd;
  float q_des;
  float qd_des;
  float q_target;
  float move_time_s;
  float hold_s;
  float assist_ratio;
  float dt_s;
  DeviceState state;
  bool ramp_down;
  const KitParams* kit;
};

void ctrl_reset(void);
float ctrl_torque_request(const CtrlInput& in);
