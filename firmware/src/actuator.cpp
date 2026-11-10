#include "actuator.h"

namespace {

ActState g_state = {};
float g_tau_cmd = 0.0f;
bool g_enabled = false;
bool g_ready = false;

}  // namespace

bool act_init(void) {
  // Treated as a power cycle (QA-T-S08). Never enables the motor.
  g_state = {};
  g_tau_cmd = 0.0f;
  g_enabled = false;
  // Expected bit rate 1 Mbps (IF-05). Confirm with the seller manual.
  g_ready = hal_can_begin(1000000u);
  return g_ready;
}

bool act_enable(void) {
  g_enabled = true;
  return g_ready;
}

bool act_disable(void) {
  // Disable means zero torque and a free joint (REQ-15, backdrivable).
  g_enabled = false;
  g_tau_cmd = 0.0f;
  return true;
}

bool act_cmd_torque(float tau_nm) {
  g_tau_cmd = tau_nm;
  // No frame is transmitted until the protocol driver lands (W5).
  (void)g_enabled;
  return false;
}

bool act_cmd_position(float q_rad, float kp, float kd) {
  (void)q_rad;
  (void)kp;
  (void)kd;
  return false;
}

bool act_read(ActState& state) {
  state = g_state;
  state.valid = false;
  return false;
}

float act_last_tau_cmd(void) { return g_tau_cmd; }

bool act_link_lost(void) { return false; }

bool act_is_enabled(void) { return g_enabled; }
