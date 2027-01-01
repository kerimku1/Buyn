#include "controller.h"

#include "config.h"

#include <cmath>

namespace {

constexpr float kGravity = 9.81f;
float g_tau_prev = 0.0f;

bool motion_state(DeviceState state) {
  return state == STATE_ASSIST || state == STATE_HOLD || state == STATE_RETURN;
}

bool in_assist_range(const KitParams& kit, float q) {
  // D-030 assisted range: 3 deg inside each D-016 soft limit.
  const float lo = kit.q_soft_min + deg_to_rad(3.0f);
  const float hi = kit.q_soft_max - deg_to_rad(3.0f);
  return std::isfinite(q) && q >= lo && q <= hi;
}

float slew(float tau, float dt_s) {
  if (!std::isfinite(tau) || !std::isfinite(dt_s) || !(dt_s > 0.0f)) {
    g_tau_prev = 0.0f;
    return 0.0f;
  }
  const float step = kTauRateMaxNmPerS * dt_s;
  float next = tau;
  if (next > g_tau_prev + step) next = g_tau_prev + step;
  if (next < g_tau_prev - step) next = g_tau_prev - step;
  g_tau_prev = next;
  return next;
}

}  // namespace

void ctrl_reset(void) { g_tau_prev = 0.0f; }

float ctrl_torque_request(const CtrlInput& in) {
  const float dt = (in.dt_s > 0.0f) ? in.dt_s : kControlDtS;
  // Keep the slew state across mode changes. Snap only in ctrl_reset(),
  // which a fault uses after safety has already stepped the command to 0.
  if (!in.kit || !motion_state(in.state) || in.ramp_down) {
    return slew(0.0f, dt);
  }
  if (!std::isfinite(in.q) || !std::isfinite(in.qd) || !std::isfinite(in.q_des) ||
      !std::isfinite(in.qd_des) || !std::isfinite(in.assist_ratio) ||
      !std::isfinite(in.kit->m_distal) || !std::isfinite(in.kit->l_com) ||
      !std::isfinite(in.kit->kp) || !std::isfinite(in.kit->kd) ||
      !std::isfinite(in.kit->mount_play_deg) || !in_assist_range(*in.kit, in.q)) {
    return slew(0.0f, dt);
  }

  float alpha = in.assist_ratio;
  if (alpha < 0.0f) alpha = 0.0f;
  if (alpha > in.kit->assist_ratio_max) alpha = in.kit->assist_ratio_max;

  const float tau_g = in.kit->m_distal * kGravity * in.kit->l_com * std::sin(in.q);
  const float err = in.q_des - in.q;
  const float band = deg_to_rad(in.kit->mount_play_deg);
  float tau_imp = 0.0f;
  // HOLD and RETURN track a fixed pose. ASSIST assists only outside the tunnel.
  const bool hold = in.state == STATE_HOLD || in.state == STATE_RETURN;
  if (hold || std::fabs(err) > band) {
    float outside = err;
    if (!hold) outside = err - ((err > 0.0f) ? band : -band);
    tau_imp = in.kit->kp * outside + in.kit->kd * (in.qd_des - in.qd);
  }

  // Gravity is part of the sum, so it cannot bypass the slew limiter.
  const float tau = alpha * (tau_g + tau_imp);
  return slew(tau, dt);
}
