#pragma once
// Impedance + gravity + assist-as-needed request (S5, REQ-07).
// Returns a torque request in N·m. It must not command the actuator.
// The law (week 7–8), with the kit's assist_ratio_max (REQ-04, knee 0.6):
//   tau_g   = m_distal * g * l_com * sin(theta_seg(q))
//   tau_imp = Kp * (q_d - q) + Kd * (qd_d - qd)   inside a position tunnel
//   tau     = alpha * tau_g + tau_imp
// theta_seg(q) needs the ME geometry (0 deg = fully extended, not "vertical").
// This stub returns 0. m_distal and l_com are 0 until docs/kit_params.md.

#include "kit_params.h"

struct CtrlInput {
  float q;
  float qd;
  float q_des;
  float qd_des;
  float q_target;     // SET TARGET, rad. Clamped to q_min/q_max, not the soft stop.
  float move_time_s;  // SET TIME
  float hold_s;       // SET HOLD
  float assist_ratio;
  const KitParams* kit;
};

float ctrl_torque_request(const CtrlInput& in);
