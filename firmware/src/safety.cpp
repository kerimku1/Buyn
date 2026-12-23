#include "safety.h"

#include "actuator.h"
#include "config.h"

#include <cmath>

bool safety_can_timed_out(bool expecting, float age_ms) {
  return expecting && age_ms >= kCanTimeoutMs;
}

FaultCode fault_cause(bool estop_fault, bool can_timeout, FaultCode other) {
  // D-007: ESTOP outranks the CAN_TIMEOUT it causes. The isolated
  // transceiver's bus side is powered after the e-stop, so the timeout
  // is expected and must not become the reported code.
  //
  // TODO(REQ-14, no D-number yet): QA S1 — sending a zero-torque CAN
  // frame cannot stop the motor once the bus is lost. The intended fix
  // is the driver-side CAN watchdog or Duration field, plus a hardware
  // motor-enable / contactor cut. No new pin until a decision number.
  if (estop_fault) return FAULT_ESTOP;
  if (can_timeout) return FAULT_CAN_TIMEOUT;
  return other;
}

FaultLatch fault_latch(FaultCode active, FaultCode latched, bool reset_request) {
  FaultLatch out;
  out.reset_accepted = false;
  out.reinit_actuator = false;

  if (latched == FAULT_NONE) {
    out.latched = active;
  } else if (active == FAULT_ESTOP) {
    // Do not let the CAN_TIMEOUT that follows an e-stop become the
    // reported code (QA: ESTOP is primary).
    out.latched = FAULT_ESTOP;
  } else {
    // Hold the original code while the cause is gone, and also while a
    // lesser cause (the CAN drop) is still active.
    out.latched = latched;
  }

  // QA-T-S09: RESET clears only when no cause is active.
  // QA-T-S08: clearing re-initialises the driver and does not enable it.
  // The caller (safety_evaluate) also requires state == FAULT.
  if (reset_request && active == FAULT_NONE && out.latched != FAULT_NONE) {
    out.latched = FAULT_NONE;
    out.reset_accepted = true;
    out.reinit_actuator = true;
  }
  return out;
}

namespace {

float absf(float v) { return (v < 0.0f) ? -v : v; }

bool motion_state(DeviceState state) {
  return state == STATE_ASSIST || state == STATE_HOLD || state == STATE_RETURN;
}

bool armed_active(DeviceState state) {
  return state == STATE_ARMED || motion_state(state);
}

bool soft_window(const SafetyInput& in, float* emin, float* emax) {
  if (!std::isfinite(in.mount_play_deg) || in.mount_play_deg < 0.0f) return false;
  const float play = deg_to_rad(in.mount_play_deg);
  *emin = in.q_soft_min + play;
  *emax = in.q_soft_max - play;
  return std::isfinite(*emin) && std::isfinite(*emax) && *emax > *emin;
}

bool speed_tripped(const SafetyInput& in) {
  // Invalid feedback is not a speed trip. The caller latches that itself.
  if (!in.feedback_valid || !(in.overspeed_rad_s > 0.0f)) return false;
  return absf(in.qd_rad_s) > in.overspeed_rad_s;
}

bool angle_tripped(const SafetyInput& in) {
  if (!in.feedback_valid) return false;
  float emin = 0.0f;
  float emax = 0.0f;
  if (!soft_window(in, &emin, &emax)) return false;
  const float extra = deg_to_rad(kAngleFaultExtraDeg);
  return in.q_rad >= emax + extra || in.q_rad <= emin - extra;
}

float clamp_sym(float value, float limit) {
  // Non-finite torque is 0. A non-finite limit fails closed to 0 as well.
  // The mount ceiling binds even if the caller passed a higher limit.
  if (!std::isfinite(value) || !std::isfinite(limit)) return 0.0f;
  if (limit < 0.0f) limit = 0.0f;
  if (limit > kMountTorqueCeilingNm) limit = kMountTorqueCeilingNm;
  if (value > limit) return limit;
  if (value < -limit) return -limit;
  return value;
}

float clamp_ceiling(float tau) {
  if (!std::isfinite(tau)) return 0.0f;
  if (tau > kMountTorqueCeilingNm) return kMountTorqueCeilingNm;
  if (tau < -kMountTorqueCeilingNm) return -kMountTorqueCeilingNm;
  return tau;
}

float v_safe_stop(float distance, float accel) {
  if (!(distance > 0.0f) || !(accel > 0.0f)) return 0.0f;
  return std::sqrt(2.0f * accel * distance);
}

}  // namespace

float soft_wall_tau(float q, float qd, float emin, float emax, float tau_request) {
  if (!std::isfinite(q) || !std::isfinite(qd) || !std::isfinite(emin) || !std::isfinite(emax) ||
      !(emax > emin)) {
    return 0.0f;
  }
  float tau = tau_request;
  if (!std::isfinite(tau)) tau = 0.0f;
  // Position spring at the pulled-in stop. It does not start early, so
  // a stationary joint inside [emin, emax] is not pushed back.
  if (q >= emax) {
    if (tau > 0.0f) tau = 0.0f;
    float restore = -kWallKp * (q - emax);
    if (qd > 0.0f) restore -= kWallKd * qd;
    tau += restore;
    if (tau > 0.0f) tau = 0.0f;
    return clamp_ceiling(tau);
  }
  if (q <= emin) {
    if (tau < 0.0f) tau = 0.0f;
    float restore = kWallKp * (emin - q);
    if (qd < 0.0f) restore -= kWallKd * qd;
    tau += restore;
    if (tau < 0.0f) tau = 0.0f;
    return clamp_ceiling(tau);
  }
  // Inside the window. Slow, stopped, and inward motion contribute 0.
  if (std::fabs(qd) <= kZeroMaxSpeedRadS) return clamp_ceiling(tau);
  const float span = emax - emin;
  const float accel = (span > 1.7f) ? kStopCurveAccelElbow : kStopCurveAccelKnee;
  if (qd > 0.0f) {
    float dist = emax - q - qd * kEncoderFbWorstS;
    if (dist < 0.0f) dist = 0.0f;
    if (qd > v_safe_stop(dist, accel)) {
      if (tau > 0.0f) tau = 0.0f;
      tau -= kMountTorqueCeilingNm;
      if (tau > 0.0f) tau = 0.0f;
    }
  } else {
    float dist = q - emin - (-qd) * kEncoderFbWorstS;
    if (dist < 0.0f) dist = 0.0f;
    if (-qd > v_safe_stop(dist, accel)) {
      if (tau < 0.0f) tau = 0.0f;
      tau += kMountTorqueCeilingNm;
      if (tau < 0.0f) tau = 0.0f;
    }
  }
  return clamp_ceiling(tau);
}

SafetyOutput safety_evaluate(const SafetyInput& in) {
  SafetyOutput out = {};
  out.motor_disable = true;
  out.tau_cap_nm = kMountTorqueCeilingNm;
  FaultCode derived = in.other_fault;
  // Always consume, so a TX failure observed under a higher-priority
  // cause does not stay active and block RESET after that cause clears.
  const FaultCode tx_fault = act_consume_tx_fault();
  // Armed with no usable sample: latch. Do not pretend the angle and
  // speed checks ran.
  if (derived == FAULT_NONE && armed_active(in.state) && !in.feedback_valid) {
    derived = FAULT_CAN_TIMEOUT;
  }
  if (derived == FAULT_NONE && tx_fault != FAULT_NONE) derived = tx_fault;
  if (derived == FAULT_NONE && speed_tripped(in)) derived = FAULT_OVERSPEED;
  if (derived == FAULT_NONE && angle_tripped(in)) derived = FAULT_ANGLE_LIMIT;
  if (derived == FAULT_NONE && in.kit_changed) derived = FAULT_KIT_CHANGED;
  if (derived == FAULT_NONE && in.emg_bad) derived = FAULT_EMG_BAD;
  if (derived == FAULT_NONE && in.loop_overrun) derived = FAULT_LOOP_OVERRUN;
  // A motion state whose torque limit is 0 / NaN is refused, not skipped.
  if (derived == FAULT_NONE && motion_state(in.state) && !(in.tau_limit_nm > 0.0f)) {
    derived = FAULT_LIMIT_KIT;
  }
  float emin = 0.0f;
  float emax = 0.0f;
  const bool window = soft_window(in, &emin, &emax);
  if (derived == FAULT_NONE && motion_state(in.state) &&
      (!std::isfinite(in.mount_play_deg) || in.mount_play_deg < 0.0f)) {
    derived = FAULT_LIMIT_KIT;
  }

  const bool can_down =
      in.can_timeout || safety_can_timed_out(in.can_expecting, in.feedback_age_ms);
  const FaultCode active = fault_cause(in.estop_fault, can_down, derived);
  // RESET only in FAULT. E-stop and any other active cause still refuse it,
  // because fault_cause leaves `active` non-NONE while they are present.
  const bool reset = in.reset_request && in.state == STATE_FAULT;
  const FaultLatch latch = fault_latch(active, in.latched_fault, reset);
  out.fault = latch.latched;
  out.reset_accepted = latch.reset_accepted;
  out.reinit_actuator = latch.reinit_actuator;

  // Motor is live only while armed or in a motion state, with no latch
  // and no accepted RESET. IDLE, CALIBRATE, FAULT, DISARM, and every
  // kill path set motor_disable so the kill edge can fire with frames
  // still pending. Torque on the wire is 0 whenever motor_disable is set.
  const bool motor_live = latch.latched == FAULT_NONE && !latch.reset_accepted &&
                          (in.state == STATE_ARMED || motion_state(in.state));
  out.motor_disable = !motor_live;
  out.rig_stage = in.stage == STAGE_RIG_BRINGUP || in.stage == STAGE_RIG_FULL;
  float cap = in.tau_limit_nm;
  if (!std::isfinite(cap) || cap < 0.0f) cap = 0.0f;
  if (cap > kMountTorqueCeilingNm) cap = kMountTorqueCeilingNm;
  if (kRigTorqueHoldOn && out.rig_stage && cap > kRigTorqueHoldNm) cap = kRigTorqueHoldNm;
  out.tau_cap_nm = cap;

  // Check 14 and the FAULT rule: torque is 0 unless a motion state is
  // healthy. The wall runs at the pulled-in soft limits.
  if (latch.latched == FAULT_NONE && motion_state(in.state)) {
    float tau = clamp_sym(in.tau_request_nm, cap);
    if (window) tau = soft_wall_tau(in.q_rad, in.qd_rad_s, emin, emax, tau);
    out.tau_final_nm = tau;
  }
  return out;
}

namespace {
bool g_was_kill = false;
}  // namespace

void safety_reset_kill_edge(void) { g_was_kill = false; }

void safety_command(const SafetyOutput& out) {
  float tau = out.tau_final_nm;
  if (!std::isfinite(tau)) tau = 0.0f;
  if (tau > kMountTorqueCeilingNm) tau = kMountTorqueCeilingNm;
  if (tau < -kMountTorqueCeilingNm) tau = -kMountTorqueCeilingNm;
  // Rig hold: min(ceiling, kit/stage/SET LIMIT, 2.0 N·m). No runtime lift.
  float cap = out.tau_cap_nm;
  if (!std::isfinite(cap) || !(cap > 0.0f)) cap = kMountTorqueCeilingNm;
  if (cap > kMountTorqueCeilingNm) cap = kMountTorqueCeilingNm;
  if (kRigTorqueHoldOn && out.rig_stage && cap > kRigTorqueHoldNm) cap = kRigTorqueHoldNm;
  if (tau > cap) tau = cap;
  if (tau < -cap) tau = -cap;
  // Disabled or faulted: the frame on the wire is 0, never tau_final.
  // Abort only on the edge into kill. A steady IDLE tick must not drop
  // the arm-gate RTR poll, and must not re-abort mailboxes every tick.
  const bool kill = out.motor_disable || out.fault != FAULT_NONE;
  if (kill && !g_was_kill) {
    hal_can_abort_tx();
    hal_can_set_tx_hold(false);
  }
  g_was_kill = kill;
  if (kill) tau = 0.0f;
  (void)act_cmd_torque(tau);
  if (kill) (void)act_disable();
  if (out.reinit_actuator) {
    // act_init() leaves the motor disabled. Nothing here calls act_enable().
    act_init();
  }
}
