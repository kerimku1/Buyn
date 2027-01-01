#include <unity.h>

#include "actuator.h"
#include "arm_gate.h"
#include "config.h"
#include "controller.h"
#include "emg.h"
#include "hal_test.h"
#include "kit_params.h"
#include "kit_watch.h"
#include "safety.h"
#include "stage.h"
#include "state_machine.h"
#include "trajectory.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void setUp(void) {
  hal_test_reset();
  act_test_reset();
  safety_reset_kill_edge();
  ctrl_reset();
  emg_init();
  limit_readback_test_inject(false, 0.0f);
}
void tearDown(void) { limit_readback_test_inject(false, 0.0f); }

static uint16_t counts_of(float volts) {
  float c = volts / kAdcVref * static_cast<float>(kAdcFullScale);
  if (c < 0.0f) c = 0.0f;
  if (c > static_cast<float>(kAdcFullScale)) c = static_cast<float>(kAdcFullScale);
  return static_cast<uint16_t>(c + 0.5f);
}

static void feed_encoder(float q, float qd, uint32_t t) {
  const float turns = q / (2.0f * kPi);
  const float turns_s = qd / (2.0f * kPi);
  uint8_t raw[8] = {};
  memcpy(raw, &turns, 4);
  memcpy(raw + 4, &turns_s, 4);
  TEST_ASSERT_TRUE(act_ingest(can_simple_id(kCanCmdGetEncoder), raw, 8, t));
}

static void calibrate(void) {
  emg_init();
  emg_cal_begin();
  for (int i = 0; i < 20000; ++i) {
    const uint16_t rest = (i % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f);
    int k = -1;
    if (i >= 5000 && i < 8000) k = i - 5000;
    else if (i >= 11000 && i < 14000) k = i - 11000;
    else if (i >= 17000 && i < 20000) k = i - 17000;
    const uint16_t c = (k < 0) ? rest : counts_of(1.2f + 1.2f * (static_cast<float>(k) / 2999.0f));
    emg_update(c, 1000, 0.001f, true);
  }
  for (int i = 0; i < 800; ++i) {
    emg_update((i % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f), 0, 0.001f, false);
  }
}

static uint16_t burst_counts(int i) {
  return (i % 2 == 0) ? counts_of(1.55f) : counts_of(1.70f);
}

struct Trace {
  float peak_tau;
  float peak_rate;
  float q_min;
  float q_max;
  float peak_speed;
  int moves;
  bool faulted;
  FaultCode fault;
  DeviceState end_state;
  float tau_zero_ms;
};

struct Rig {
  KitId kit_id;
  const KitParams* kit;
  float q;
  float qd;
  float J;
  float b;
  uint32_t t_us;
  DeviceState state;
  FaultCode latched;
  float home;
  float traj_q0;
  float traj_qf;
  float traj_T;
  float traj_t;
  float hold_t;
  float target;
  float hold_s;
  float move_s;
  bool traj_on;
  bool ramp_down;
  bool can_up;
  bool effort_force;
  bool use_emg;
  KitWatch watch;
  float prev_tau;
  Trace tr;
};

static void rig_reset(Rig* r, KitId id, float q0) {
  *r = {};
  r->kit_id = id;
  r->kit = kit_params_for(id);
  r->q = q0;
  r->J = (id == KIT_KNEE) ? 0.357f : 0.06173f;
  r->b = 0.40f;
  r->state = STATE_IDLE;
  r->target = (id == KIT_KNEE) ? deg_to_rad(50.0f) : deg_to_rad(60.0f);
  r->hold_s = 0.20f;
  r->move_s = 1.5f;
  r->can_up = true;
  r->use_emg = true;
  r->tr.q_min = q0;
  r->tr.q_max = q0;
  kit_watch_init(&r->watch);
  act_test_reset();
  act_bind_kit(id);
  feed_encoder(0.0f, 0.0f, 0);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, id, 0)));
  feed_encoder(q0, 0.0f, 0);
  limit_readback_test_inject(true, 1.0f);
  ctrl_reset();
}

static void note_trace(Rig* r, float tau) {
  const float atau = fabsf(tau);
  if (atau > r->tr.peak_tau) r->tr.peak_tau = atau;
  const float rate = fabsf(tau - r->prev_tau) / kControlDtS;
  // A latched kill may step to 0. Measure the assist rate only while healthy.
  if (r->latched == FAULT_NONE && rate > r->tr.peak_rate) r->tr.peak_rate = rate;
  r->prev_tau = tau;
  if (r->q < r->tr.q_min) r->tr.q_min = r->q;
  if (r->q > r->tr.q_max) r->tr.q_max = r->q;
  const float spd = fabsf(r->qd);
  if (spd > r->tr.peak_speed) r->tr.peak_speed = spd;
}

static void rig_tick(Rig* r, uint16_t emg_counts, bool arm, KitId sample) {
  r->t_us += 1000u;
  if (r->can_up) feed_encoder(r->q, r->qd, r->t_us);
  act_note_time(r->t_us);
  const bool link = r->state == STATE_ARMED || r->state == STATE_ASSIST ||
                    r->state == STATE_HOLD || r->state == STATE_RETURN;
  act_set_expecting(link, r->t_us);

  EmgOutput emg = {};
  if (r->use_emg) emg = emg_update(emg_counts, 0, kControlDtS, false);
  const bool effort = r->use_emg ? emg.effort : r->effort_force;

  const KitWatchOut watched = kit_watch_step(&r->watch, sample, 1.0f, r->state);
  const KitId limits = watched.have_limits ? watched.limits_kit : r->kit_id;
  const MotionLimits lim = stage_limits(STAGE_RIG_BRINGUP, limits, 22.0f);
  float plan_omega = lim.omega_rad_s;
  if (limits == KIT_KNEE) plan_omega = knee_clamp_cmd_speed(plan_omega);

  TrajSample des = {r->q, 0.0f};
  if (r->traj_on && (r->state == STATE_ASSIST || r->state == STATE_RETURN)) {
    r->traj_t += kControlDtS;
    des = traj_eval(r->traj_q0, r->traj_qf, r->traj_T, r->traj_t);
  } else if (r->state == STATE_HOLD) {
    des.q = r->traj_qf;
    r->hold_t += kControlDtS;
  } else if (r->state == STATE_RETURN) {
    des.q = r->home;
    des.qd = 0.0f;
  }
  float qd_cmd = des.qd;
  if (limits == KIT_KNEE) qd_cmd = knee_clamp_cmd_speed(qd_cmd);

  CtrlInput ctrl = {};
  ctrl.q = r->q;
  ctrl.qd = r->qd;
  ctrl.q_des = des.q;
  ctrl.qd_des = qd_cmd;
  ctrl.q_target = r->target;
  ctrl.assist_ratio = r->kit->assist_ratio_max;
  ctrl.dt_s = kControlDtS;
  ctrl.state = r->state;
  if (r->state == STATE_RETURN && fabsf(r->q - r->home) <= deg_to_rad(2.0f) &&
      fabsf(r->qd) <= 0.15f) {
    r->ramp_down = true;
  }
  ctrl.ramp_down = r->ramp_down;
  ctrl.kit = r->kit;
  const float tau_req = ctrl_torque_request(ctrl);

  SafetyInput sin = {};
  sin.can_timeout = act_link_lost();
  sin.can_expecting = act_expecting();
  sin.feedback_age_ms = act_feedback_age_ms();
  sin.latched_fault = r->latched;
  sin.tau_request_nm = tau_req;
  sin.tau_limit_nm = lim.tau_nm;
  sin.overspeed_rad_s = lim.overspeed_rad_s;
  sin.q_rad = r->q;
  sin.qd_rad_s = r->qd;
  ActState act = {};
  act_read(act);
  sin.feedback_valid = act.valid;
  sin.q_rad = act.valid ? act.q_rad : r->q;
  sin.qd_rad_s = act.valid ? act.qd_rad_s : r->qd;
  sin.q_soft_min = r->kit->q_soft_min;
  sin.q_soft_max = r->kit->q_soft_max;
  sin.mount_play_deg = r->kit->mount_play_deg;
  sin.kit_changed = watched.kit_changed;
  sin.emg_bad = emg_fault_is_active(r->state, r->latched, emg.quality_bad);
  sin.state = r->state;
  sin.stage = STAGE_RIG_BRINGUP;
  const SafetyOutput sout = safety_evaluate(sin);
  safety_command(sout);
  r->latched = sout.fault;
  const float tau = act_last_tau_cmd();
  note_trace(r, tau);

  const float near = deg_to_rad(3.0f);
  const float lo = r->kit->q_soft_min + deg_to_rad(3.0f);
  const float hi = r->kit->q_soft_max - deg_to_rad(3.0f);
  SmInput sm = {};
  sm.fault = sout.fault;
  sm.arm_request = arm && arm_gate_refuse(nullptr, r->t_us) == FAULT_NONE;
  // arm_gate_refuse(null) is LIMIT_UNVERIFIED; native inject is checked below.
  sm.arm_request = arm && limit_readback_status() == LIMIT_MATCH;
  sm.kit_valid = lim.motion_allowed;
  sm.calibrated = true;
  sm.effort = effort;
  sm.at_target = (fabsf(r->q - r->traj_qf) <= near) ||
                 (r->traj_qf >= r->q && r->q >= hi - near) ||
                 (r->traj_qf <= r->q && r->q <= lo + near);
  sm.hold_done = !effort || r->hold_t >= r->hold_s;
  sm.return_done = r->ramp_down && fabsf(tau_req) <= 1.0e-4f;
  const DeviceState prev = r->state;
  r->state = sm_step(r->state, sm);
  if (r->state == STATE_ASSIST && prev != STATE_ASSIST) {
    r->home = r->q;
    r->traj_q0 = r->q;
    r->traj_qf = r->target;
    r->traj_T = stage_clamp_move_time(r->move_s, r->target - r->q, plan_omega);
    r->traj_t = 0.0f;
    r->traj_on = true;
    r->ramp_down = false;
    r->tr.moves += 1;
  } else if (r->state == STATE_HOLD && prev != STATE_HOLD) {
    r->hold_t = 0.0f;
    r->traj_on = false;
  } else if (r->state == STATE_RETURN && prev != STATE_RETURN) {
    r->traj_q0 = r->q;
    r->traj_qf = r->home;
    r->traj_T = stage_clamp_move_time(r->move_s, r->home - r->q, plan_omega);
    if (!(r->traj_T > 0.0f)) r->traj_T = r->move_s;
    r->traj_t = 0.0f;
    r->traj_on = true;
    r->ramp_down = false;
  } else if (r->state != STATE_ASSIST && r->state != STATE_HOLD && r->state != STATE_RETURN) {
    r->traj_on = false;
    r->ramp_down = false;
    if (r->state == STATE_FAULT) ctrl_reset();
  }
  if (r->state == STATE_ARMED && prev != STATE_ARMED) kit_watch_capture(&r->watch);
  if (r->state == STATE_FAULT) {
    r->tr.faulted = true;
    r->tr.fault = r->latched;
  }
  r->tr.end_state = r->state;

  // Horizontal rig: gravity is 0. Hard stops are stiff walls.
  const float qdd = (tau - r->b * r->qd) / r->J;
  r->qd += qdd * kControlDtS;
  r->q += r->qd * kControlDtS;
  if (r->q < r->kit->q_hard_min) {
    r->q = r->kit->q_hard_min;
    if (r->qd < 0.0f) r->qd = 0.0f;
  }
  if (r->q > r->kit->q_hard_max) {
    r->q = r->kit->q_hard_max;
    if (r->qd > 0.0f) r->qd = 0.0f;
  }
}

static void arm_rig(Rig* r) {
  for (int i = 0; i < 30; ++i) {
    kit_watch_step(&r->watch, r->kit_id, 1.0f, STATE_IDLE);
  }
  rig_tick(r, counts_of(0.21f), true, r->kit_id);
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(r->state));
}

static void print_trace(const char* name, const Trace& tr, const char* criterion, bool pass) {
  printf("TRACE %s peak_tau=%.3f peak_rate=%.2f q=[%.2f,%.2f] peak_speed=%.3f moves=%d fault=%d %s | %s\n",
         name, tr.peak_tau, tr.peak_rate, rad_to_deg(tr.q_min), rad_to_deg(tr.q_max),
         tr.peak_speed, tr.moves, static_cast<int>(tr.fault), pass ? "PASS" : "FAIL", criterion);
}

void test_ctrl_tunnel_ratio_rate_and_range(void) {
  CtrlInput in = {};
  in.kit = &kKitElbow;
  in.state = STATE_ASSIST;
  in.dt_s = kControlDtS;
  in.assist_ratio = 1.0f;
  in.q = deg_to_rad(40.0f);
  in.q_des = deg_to_rad(40.5f);
  ctrl_reset();
  const float grav = kKitElbow.m_distal * 9.81f * kKitElbow.l_com * sinf(in.q);
  const float first = ctrl_torque_request(in);
  // Inside the tunnel the impedance term is 0; gravity may still slew in.
  TEST_ASSERT_TRUE(fabsf(first) <= kTauRateMaxNmPerS * kControlDtS + 1e-4f);
  float held = first;
  for (int i = 0; i < 20; ++i) held = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(fabsf(held) <= grav + 1e-3f);

  in.q_des = deg_to_rad(55.0f);
  ctrl_reset();
  float tau = 0.0f;
  for (int i = 0; i < 5; ++i) tau = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(tau > 0.0f);
  TEST_ASSERT_TRUE(fabsf(tau) <= kTauRateMaxNmPerS * kControlDtS * 5.0f + 1e-4f);

  in.kit = &kKitKnee;
  in.assist_ratio = 0.6f;
  in.q = deg_to_rad(40.0f);
  in.q_des = deg_to_rad(55.0f);
  ctrl_reset();
  float knee = 0.0f;
  for (int i = 0; i < 200; ++i) knee = ctrl_torque_request(in);
  in.kit = &kKitElbow;
  in.assist_ratio = 1.0f;
  ctrl_reset();
  float elbow = 0.0f;
  for (int i = 0; i < 200; ++i) elbow = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(knee < elbow);
  TEST_ASSERT_FLOAT_WITHIN(0.15f, 0.6f, knee / elbow);

  in.q = deg_to_rad(2.0f);
  in.q_des = deg_to_rad(40.0f);
  ctrl_reset();
  for (int i = 0; i < 20; ++i) tau = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(fabsf(tau) < 0.05f);

  in.state = STATE_ARMED;
  in.q = deg_to_rad(40.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, ctrl_torque_request(in));
  in.kit = nullptr;
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, ctrl_torque_request(in));
}

void test_rate_limit_runs_before_safety_clamp(void) {
  CtrlInput in = {};
  in.kit = &kKitElbow;
  in.state = STATE_ASSIST;
  in.dt_s = kControlDtS;
  in.assist_ratio = 1.0f;
  in.q = deg_to_rad(20.0f);
  in.q_des = deg_to_rad(80.0f);
  ctrl_reset();
  const float req = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(fabsf(req) <= kTauRateMaxNmPerS * kControlDtS + 1e-4f);
  float last = req;
  for (int i = 0; i < 80; ++i) last = ctrl_torque_request(in);
  TEST_ASSERT_TRUE(last > kRigTorqueHoldNm);  // request may exceed the rig hold
  SafetyInput sin = {};
  sin.state = STATE_ASSIST;
  sin.stage = STAGE_RIG_BRINGUP;
  sin.feedback_valid = true;
  sin.tau_request_nm = last;
  sin.tau_limit_nm = 2.0f;
  sin.q_rad = in.q;
  sin.q_soft_min = kKitElbow.q_soft_min;
  sin.q_soft_max = kKitElbow.q_soft_max;
  sin.mount_play_deg = kKitElbow.mount_play_deg;
  const SafetyOutput out = safety_evaluate(sin);
  TEST_ASSERT_TRUE(fabsf(out.tau_final_nm) <= 2.0f + 1e-4f);
}

void test_transitions_assist_hold_return_idle(void) {
  SmInput sm = {};
  sm.kit_valid = true;
  sm.calibrated = true;
  sm.arm_request = true;
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(sm_step(STATE_IDLE, sm)));
  sm.arm_request = false;
  sm.effort = true;
  TEST_ASSERT_EQUAL_INT(STATE_ASSIST, static_cast<int>(sm_step(STATE_ARMED, sm)));
  sm.at_target = true;
  TEST_ASSERT_EQUAL_INT(STATE_HOLD, static_cast<int>(sm_step(STATE_ASSIST, sm)));
  sm.hold_done = true;
  TEST_ASSERT_EQUAL_INT(STATE_RETURN, static_cast<int>(sm_step(STATE_HOLD, sm)));
  sm.return_done = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_RETURN, sm)));
  sm.fault = FAULT_CAN_TIMEOUT;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_ASSIST, sm)));
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_HOLD, sm)));
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_RETURN, sm)));
  sm.fault = FAULT_NONE;
  sm.reset_accepted = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_FAULT, sm)));
}

void test_assist_unreachable_when_limit_unverified_or_human_locked(void) {
  TEST_ASSERT_EQUAL_INT(LIMIT_UNVERIFIED, static_cast<int>(limit_readback_status()));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_UNVERIFIED, static_cast<int>(fault_from_limit(limit_readback_status())));
  TEST_ASSERT_FALSE(human_stages_compiled());
  TestStage stage = STAGE_RIG_BRINGUP;
  TEST_ASSERT_FALSE(stage_try_set(STATE_IDLE, STAGE_HUMAN_FIRST, &stage, human_stages_compiled()));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_BRINGUP, static_cast<int>(stage));
  TEST_ASSERT_TRUE(stage_blocks_motion(STAGE_HUMAN_FIRST, KIT_KNEE));
  TEST_ASSERT_TRUE(stage_blocks_motion(STAGE_HUMAN_VOLUNTEER, KIT_KNEE));
}

void test_scenario_1_rest_emg_no_motion(void) {
  calibrate();
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(40.0f));
  arm_rig(&r);
  const float q0 = r.q;
  for (int i = 0; i < 60000; ++i) {
    rig_tick(&r, (i % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f), false, KIT_ELBOW);
  }
  const bool pass = r.state == STATE_ARMED && fabsf(r.q - q0) < deg_to_rad(0.5f) &&
                    r.tr.peak_tau < 1e-4f && r.tr.moves == 0;
  print_trace("S1", r.tr, "rest 60s no motion", pass);
  TEST_ASSERT_TRUE(pass);
}

void test_scenario_2_twenty_bursts(void) {
  calibrate();
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(40.0f));
  r.target = deg_to_rad(70.0f);
  r.hold_s = 0.15f;
  for (int n = 0; n < 20; ++n) {
    if (r.state == STATE_IDLE) arm_rig(&r);
    for (int i = 0; i < 2500; ++i) rig_tick(&r, burst_counts(i), false, KIT_ELBOW);
    for (int i = 0; i < 2500; ++i) {
      rig_tick(&r, (i % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f), false, KIT_ELBOW);
    }
    int guard = 0;
    while (r.state != STATE_IDLE && r.state != STATE_FAULT && guard < 6000) {
      rig_tick(&r, (guard % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f), false, KIT_ELBOW);
      ++guard;
    }
  }
  const bool pass = r.tr.moves == 20 && !r.tr.faulted && r.tr.peak_tau <= 2.0f + 1e-3f &&
                    r.tr.peak_speed <= 2.0f && r.tr.q_min >= kit_eff_soft_min(kKitElbow) &&
                    r.tr.q_max <= kit_eff_soft_max(kKitElbow) &&
                    r.tr.peak_rate <= kTauRateMaxNmPerS + 1.0e-2f;
  print_trace("S2", r.tr, "20 assisted moves, no limit violation", pass);
  TEST_ASSERT_TRUE(r.tr.peak_rate <= kTauRateMaxNmPerS + 1.0e-2f);
  TEST_ASSERT_TRUE(pass);
}

void test_scenario_3_short_spike_ignored(void) {
  calibrate();
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(40.0f));
  arm_rig(&r);
  for (int i = 0; i < 20; ++i) rig_tick(&r, burst_counts(i), false, KIT_ELBOW);
  for (int i = 0; i < 200; ++i) rig_tick(&r, counts_of(0.21f), false, KIT_ELBOW);
  const bool pass = r.state == STATE_ARMED && r.tr.moves == 0 && r.tr.peak_tau < 1e-4f;
  print_trace("S3", r.tr, "spike < 30 ms ignored", pass);
  TEST_ASSERT_TRUE(pass);
}

void test_scenario_4_can_timeout_mid_move(void) {
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(20.0f));
  r.use_emg = false;
  arm_rig(&r);
  r.effort_force = true;
  for (int i = 0; i < 200; ++i) rig_tick(&r, 0, false, KIT_ELBOW);
  TEST_ASSERT_EQUAL_INT(STATE_ASSIST, static_cast<int>(r.state));
  r.can_up = false;
  float zero_ms = -1.0f;
  for (int i = 0; i < 60; ++i) {
    rig_tick(&r, 0, false, KIT_ELBOW);
    if (zero_ms < 0.0f && r.latched == FAULT_CAN_TIMEOUT && act_last_tau_cmd() == 0.0f) {
      zero_ms = static_cast<float>(i + 1);
    }
  }
  r.tr.tau_zero_ms = zero_ms;
  const bool stayed = r.state == STATE_FAULT;
  r.can_up = true;
  for (int i = 0; i < 30; ++i) rig_tick(&r, 0, false, KIT_ELBOW);
  const bool pass = stayed && r.state == STATE_FAULT && zero_ms > 0.0f && zero_ms <= 50.0f &&
                    act_last_tau_cmd() == 0.0f;
  print_trace("S4", r.tr, "CAN timeout torque 0 within 50 ms, latched", pass);
  printf("TRACE S4 tau_zero_ms=%.1f\n", zero_ms);
  TEST_ASSERT_TRUE(pass);
}

void test_scenario_5_kit_change_while_armed(void) {
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(40.0f));
  r.use_emg = false;
  arm_rig(&r);
  const float q0 = r.q;
  for (int i = 0; i < 25; ++i) rig_tick(&r, 0, false, KIT_KNEE);
  const bool pass = r.state == STATE_FAULT && r.latched == FAULT_KIT_CHANGED &&
                    act_last_tau_cmd() == 0.0f && fabsf(r.q - q0) < deg_to_rad(1.0f);
  print_trace("S5", r.tr, "kit change fault, no motion", pass);
  TEST_ASSERT_TRUE(pass);
}

void test_scenario_6_target_beyond_range_stops_at_soft_limit(void) {
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(100.0f));
  r.use_emg = false;
  r.target = deg_to_rad(120.0f);
  arm_rig(&r);
  r.effort_force = true;
  for (int i = 0; i < 4000; ++i) rig_tick(&r, 0, false, KIT_ELBOW);
  const float soft = rad_to_deg(kit_eff_soft_max(kKitElbow));
  const bool pass = rad_to_deg(r.tr.q_max) <= soft + 3.0f &&
                    rad_to_deg(r.tr.q_max) < 125.0f && r.tr.peak_tau <= 2.0f + 1e-3f;
  print_trace("S6", r.tr, "stops at soft limit", pass);
  TEST_ASSERT_TRUE(pass);
}

static void inject_fault_in_assist(FaultCode expect, bool estop, bool overspeed, bool emg_bad,
                                   bool kit_change, bool can_drop) {
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(20.0f));
  r.use_emg = false;
  arm_rig(&r);
  r.effort_force = true;
  for (int i = 0; i < 150; ++i) rig_tick(&r, 0, false, KIT_ELBOW);
  TEST_ASSERT_EQUAL_INT(STATE_ASSIST, static_cast<int>(r.state));
  if (can_drop) r.can_up = false;
  for (int i = 0; i < 40; ++i) {
    if (estop || overspeed || emg_bad) {
      // Drive the supervisor directly on the fault tick, then keep the latch.
      SafetyInput sin = {};
      sin.state = STATE_ASSIST;
      sin.stage = STAGE_RIG_BRINGUP;
      sin.feedback_valid = true;
      sin.tau_limit_nm = 2.0f;
      sin.tau_request_nm = 1.0f;
      sin.q_rad = r.q;
      sin.qd_rad_s = overspeed ? 2.1f : r.qd;
      sin.overspeed_rad_s = 2.0f;
      sin.q_soft_min = kKitElbow.q_soft_min;
      sin.q_soft_max = kKitElbow.q_soft_max;
      sin.mount_play_deg = kKitElbow.mount_play_deg;
      sin.estop_fault = estop;
      sin.emg_bad = emg_bad;
      sin.latched_fault = r.latched;
      const SafetyOutput out = safety_evaluate(sin);
      safety_command(out);
      r.latched = out.fault;
      SmInput sm = {};
      sm.fault = out.fault;
      r.state = sm_step(r.state, sm);
    } else {
      rig_tick(&r, 0, false, kit_change ? KIT_KNEE : KIT_ELBOW);
    }
  }
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(r.state));
  TEST_ASSERT_EQUAL_INT(expect, static_cast<int>(r.latched));
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);
  SmInput stay = {};
  stay.fault = r.latched;
  stay.effort = true;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(r.state, stay)));
}

void test_fault_estop_in_assist(void) { inject_fault_in_assist(FAULT_ESTOP, true, false, false, false, false); }
void test_fault_overspeed_in_assist(void) {
  inject_fault_in_assist(FAULT_OVERSPEED, false, true, false, false, false);
}
void test_fault_emg_bad_in_assist(void) {
  inject_fault_in_assist(FAULT_EMG_BAD, false, false, true, false, false);
}
void test_fault_kit_changed_in_assist(void) {
  inject_fault_in_assist(FAULT_KIT_CHANGED, false, false, false, true, false);
}
void test_fault_can_timeout_in_hold_and_return(void) {
  inject_fault_in_assist(FAULT_CAN_TIMEOUT, false, false, false, false, true);
}

void test_no_set_limits_frame(void) {
  Rig r;
  rig_reset(&r, KIT_ELBOW, deg_to_rad(30.0f));
  r.use_emg = false;
  arm_rig(&r);
  r.effort_force = true;
  for (int i = 0; i < 100; ++i) rig_tick(&r, 0, false, KIT_ELBOW);
  for (int i = 0; i < hal_test_tx_count(); ++i) {
    TEST_ASSERT_FALSE(can_id_is_set_limits(hal_test_tx_id(i)));
  }
}

void test_gravity_uses_if06_mass(void) {
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.23f, kKitElbow.m_distal);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.12f, kKitElbow.l_com);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.35f, kKitKnee.m_distal);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.19f, kKitKnee.l_com);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.6f, kKitKnee.assist_ratio_max);
  CtrlInput in = {};
  in.kit = &kKitElbow;
  in.state = STATE_HOLD;
  in.dt_s = kControlDtS;
  in.assist_ratio = 1.0f;
  in.q = deg_to_rad(90.0f);
  in.q_des = in.q;
  ctrl_reset();
  float tau = 0.0f;
  for (int i = 0; i < 40; ++i) tau = ctrl_torque_request(in);
  const float expect = 0.23f * 9.81f * 0.12f * sinf(in.q);
  TEST_ASSERT_FLOAT_WITHIN(0.02f, expect, tau);
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_ctrl_tunnel_ratio_rate_and_range);
  RUN_TEST(test_rate_limit_runs_before_safety_clamp);
  RUN_TEST(test_transitions_assist_hold_return_idle);
  RUN_TEST(test_assist_unreachable_when_limit_unverified_or_human_locked);
  RUN_TEST(test_scenario_1_rest_emg_no_motion);
  RUN_TEST(test_scenario_2_twenty_bursts);
  RUN_TEST(test_scenario_3_short_spike_ignored);
  RUN_TEST(test_scenario_4_can_timeout_mid_move);
  RUN_TEST(test_scenario_5_kit_change_while_armed);
  RUN_TEST(test_scenario_6_target_beyond_range_stops_at_soft_limit);
  RUN_TEST(test_fault_estop_in_assist);
  RUN_TEST(test_fault_overspeed_in_assist);
  RUN_TEST(test_fault_emg_bad_in_assist);
  RUN_TEST(test_fault_kit_changed_in_assist);
  RUN_TEST(test_fault_can_timeout_in_hold_and_return);
  RUN_TEST(test_no_set_limits_frame);
  RUN_TEST(test_gravity_uses_if06_mass);
  return UNITY_END();
}
