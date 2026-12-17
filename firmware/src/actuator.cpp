#include "actuator.h"

#include "config.h"

#include <string.h>

namespace {

constexpr int kTauLogCap = 16;

ActState g_state = {};
float g_tau_cmd = 0.0f;
bool g_enabled = false;
bool g_ready = false;
bool g_expecting = false;
bool g_have_rx = false;
uint32_t g_now_us = 0;
uint32_t g_expect_since_us = 0;
float g_tau_log[kTauLogCap] = {};
int g_tau_log_count = 0;
int g_tau_nonzero = 0;

void remember_tau(float tau) {
  if (g_tau_log_count < kTauLogCap) g_tau_log[g_tau_log_count] = tau;
  ++g_tau_log_count;
  if (tau != 0.0f) ++g_tau_nonzero;
}

float sanitize_tau(float tau) {
  if (!(tau == tau)) return 0.0f;
  if (tau > kMountTorqueCeilingNm) return kMountTorqueCeilingNm;
  if (tau < -kMountTorqueCeilingNm) return -kMountTorqueCeilingNm;
  return tau;
}

bool send_torque_frame(float tau) {
  uint8_t raw[8] = {};
  memcpy(raw, &tau, sizeof tau);
  return hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8);
}

bool send_axis_idle(void) {
  uint8_t raw[8] = {};
  const uint32_t idle = kAxisStateIdle;
  memcpy(raw, &idle, sizeof idle);
  return hal_can_send(can_simple_id(kCanCmdSetAxisState), raw, 8);
}

bool for_us(uint32_t id) { return (id >> 5) == kActuatorNodeId; }

}  // namespace

bool act_init(void) {
  // Treated as a power cycle (QA-T-S08). Never enables the motor.
  g_state = {};
  g_tau_cmd = 0.0f;
  g_enabled = false;
  g_expecting = false;
  g_have_rx = false;
  g_tau_log_count = 0;
  g_tau_nonzero = 0;
  // Expected bit rate 1 Mbps (IF-05).
  g_ready = hal_can_begin(1000000u);
  return g_ready;
}

bool act_enable(void) {
  // Flag only. Closed-loop on the wire is not this call: a fault path
  // must not be able to enable the motor by touching the driver.
  g_enabled = true;
  (void)kAxisStateClosedLoop;
  return g_ready;
}

bool act_disable(void) {
  // Disable means zero torque and a free joint (REQ-15, backdrivable).
  g_enabled = false;
  if (g_tau_cmd != 0.0f) {
    g_tau_cmd = 0.0f;
    remember_tau(0.0f);
    send_torque_frame(0.0f);
  }
  g_tau_cmd = 0.0f;
  send_axis_idle();
  return true;
}

bool act_cmd_torque(float tau_nm) {
  const float tau = sanitize_tau(tau_nm);
  g_tau_cmd = tau;
  remember_tau(tau);
  return send_torque_frame(tau);
}

bool act_cmd_position(float q_rad, float kp, float kd) {
  (void)q_rad;
  (void)kp;
  (void)kd;
  return false;
}

bool act_ingest(uint32_t id, const uint8_t* data, uint8_t len, uint32_t now_us) {
  if (!for_us(id) || (id & 0x1Fu) != kCanCmdGetEncoder || !data || len < 8) return false;
  float turns = 0.0f;
  float turns_s = 0.0f;
  memcpy(&turns, data, sizeof turns);
  memcpy(&turns_s, data + 4, sizeof turns_s);
  g_now_us = now_us;
  if (!(turns == turns) || !(turns_s == turns_s)) {
    g_state.valid = false;
    return false;
  }
  // CANSimple 0x009 is revolutions and revolutions/s. Provisional until
  // the seller manual confirms the same scaling.
  constexpr float kTurn = 6.28318530717958647692f;
  g_state.q_rad = turns * kTurn;
  g_state.qd_rad_s = turns_s * kTurn;
  g_state.t_last_rx_us = now_us;
  g_state.valid = true;
  g_have_rx = true;
  return true;
}

bool act_read(ActState& state) {
  state = g_state;
  return state.valid;
}

float act_last_tau_cmd(void) { return g_tau_cmd; }

void act_note_time(uint32_t now_us) { g_now_us = now_us; }

void act_set_expecting(bool expecting, uint32_t now_us) {
  g_now_us = now_us;
  if (expecting && !g_expecting) {
    g_expecting = true;
    g_expect_since_us = now_us;
    if (!g_have_rx) g_state.t_last_rx_us = now_us;
  } else if (!expecting) {
    g_expecting = false;
  }
}

bool act_expecting(void) { return g_expecting; }

float act_feedback_age_ms(void) {
  if (!g_have_rx && !g_expecting) return 0.0f;
  const uint32_t stamp = g_have_rx ? g_state.t_last_rx_us : g_expect_since_us;
  return static_cast<float>(g_now_us - stamp) / 1000.0f;
}

bool act_link_lost(void) {
  return g_expecting && act_feedback_age_ms() >= kCanTimeoutMs;
}

bool act_can_ready(void) { return g_ready; }

bool act_is_enabled(void) { return g_enabled; }

int act_torque_cmd_count(void) { return g_tau_log_count; }

float act_torque_cmd_at(int index) {
  if (index < 0 || index >= g_tau_log_count || index >= kTauLogCap) return 0.0f;
  return g_tau_log[index];
}

int act_nonzero_torque_cmd_count(void) { return g_tau_nonzero; }

void act_test_reset(void) {
  g_state = {};
  g_tau_cmd = 0.0f;
  g_enabled = false;
  g_expecting = false;
  g_have_rx = false;
  g_now_us = 0;
  g_expect_since_us = 0;
  g_tau_log_count = 0;
  g_tau_nonzero = 0;
}
