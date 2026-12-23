#include <unity.h>

#include "actuator.h"
#include "arm_gate.h"
#include "comms.h"
#include "config.h"
#include "controller.h"
#include "hal_test.h"
#include "kit_params.h"
#include "safety.h"
#include "stage.h"
#include "state_machine.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

struct Step {
  DeviceState state;
  FaultCode latched;
  bool reset_accepted;
  bool reinit;
};

static Step step_of(DeviceState state, FaultCode latched, bool estop, bool can_down, bool reset,
                    bool arm, bool kit_ok, bool calibrated) {
  const FaultCode active = fault_cause(estop, can_down, FAULT_NONE);
  const FaultLatch latch = fault_latch(active, latched, reset);
  SmInput in = {};
  in.self_test_ok = true;
  in.fault = latch.latched;
  in.reset_accepted = latch.reset_accepted;
  in.arm_request = arm;
  in.kit_valid = kit_ok;
  in.calibrated = calibrated;
  Step out;
  out.state = sm_step(state, in);
  out.latched = latch.latched;
  out.reset_accepted = latch.reset_accepted;
  out.reinit = latch.reinit_actuator;
  return out;
}

void test_nc_sense_open_wire_is_estop(void) {
  // QA-T-H01 "sense wire open". Polarity is final per D-007.
  TEST_ASSERT_TRUE(kEstopNcSense);
  TEST_ASSERT_FALSE(estop_sense_is_fault(false));  // LOW = released, contact closed
  TEST_ASSERT_TRUE(estop_sense_is_fault(true));    // HIGH = pressed or wire open
}

void test_estop_is_primary_over_can_timeout(void) {
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(fault_cause(true, true, FAULT_NONE)));
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(fault_cause(false, true, FAULT_NONE)));
  const FaultLatch upgraded = fault_latch(FAULT_ESTOP, FAULT_CAN_TIMEOUT, false);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(upgraded.latched));
}

void test_estop_enters_fault(void) {
  const Step s = step_of(STATE_ARMED, FAULT_NONE, true, true, false, false, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(s.state));
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(s.latched));

  const DeviceState from[] = {STATE_BOOT, STATE_IDLE, STATE_CALIBRATE, STATE_ARMED,
                              STATE_ASSIST, STATE_HOLD, STATE_RETURN};
  for (unsigned i = 0; i < sizeof from / sizeof from[0]; ++i) {
    SmInput in = {};
    in.fault = FAULT_ESTOP;
    TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(from[i], in)));
  }
}

void test_release_and_can_back_stays_fault(void) {
  const Step s = step_of(STATE_FAULT, FAULT_ESTOP, false, false, false, true, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(s.state));
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(s.latched));
  TEST_ASSERT_FALSE(s.reset_accepted);
  TEST_ASSERT_FALSE(s.reinit);
}

void test_reset_while_cause_active_stays_fault(void) {
  const Step held = step_of(STATE_FAULT, FAULT_ESTOP, true, false, true, false, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(held.state));
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(held.latched));
  TEST_ASSERT_FALSE(held.reset_accepted);
  TEST_ASSERT_FALSE(held.reinit);

  // E-stop released, but the CAN drop it caused is still active.
  const Step can = step_of(STATE_FAULT, FAULT_ESTOP, false, true, true, false, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(can.state));
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(can.latched));
  TEST_ASSERT_FALSE(can.reset_accepted);
}

void test_reset_after_cause_gone_is_idle_not_armed(void) {
  // ARM is also asserted. The reset tick must stop at IDLE.
  const Step s = step_of(STATE_FAULT, FAULT_ESTOP, false, false, true, true, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(s.state));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(s.latched));
  TEST_ASSERT_TRUE(s.reset_accepted);
  TEST_ASSERT_TRUE(s.reinit);
}

void test_arm_required_to_reach_armed(void) {
  Step s = step_of(STATE_IDLE, FAULT_NONE, false, false, false, false, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(s.state));

  s = step_of(STATE_IDLE, FAULT_NONE, false, false, false, true, false, true);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(s.state));

  s = step_of(STATE_IDLE, FAULT_NONE, false, false, false, true, true, false);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(s.state));

  s = step_of(STATE_IDLE, FAULT_NONE, false, false, false, true, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(s.state));

  s = step_of(STATE_FAULT, FAULT_ESTOP, true, false, false, true, true, true);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(s.state));
}

void test_reinit_does_not_enable_motor(void) {
  act_enable();
  TEST_ASSERT_TRUE(act_is_enabled());
  SafetyOutput out = {};
  out.tau_final_nm = 0.0f;
  out.motor_disable = true;
  out.reinit_actuator = true;
  out.fault = FAULT_NONE;
  safety_command(out);
  TEST_ASSERT_FALSE(act_is_enabled());
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_last_tau_cmd());
}

void test_other_fault_latches_until_reset(void) {
  FaultLatch latched = fault_latch(FAULT_ANGLE_LIMIT, FAULT_NONE, false);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(latched.latched));
  latched = fault_latch(FAULT_NONE, latched.latched, false);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(latched.latched));
  TEST_ASSERT_FALSE(latched.reset_accepted);
  latched = fault_latch(FAULT_NONE, latched.latched, true);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(latched.latched));
  TEST_ASSERT_TRUE(latched.reinit_actuator);
}

void test_torque_limit_uses_stage_cap(void) {
  const TestStage stages[] = {STAGE_RIG_BRINGUP, STAGE_RIG_FULL, STAGE_HUMAN_FIRST,
                              STAGE_HUMAN_VOLUNTEER};
  for (unsigned i = 0; i < 4; ++i) {
    const MotionLimits lim = stage_limits(stages[i], KIT_ELBOW, kTauHardwarePeakNm);
    SafetyInput in = {};
    in.state = STATE_ASSIST;
    in.stage = stages[i];
    in.feedback_valid = true;
    in.tau_limit_nm = lim.tau_nm;
    in.tau_request_nm = 100.0f;
    const SafetyOutput hi = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(hi.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, lim.tau_nm, hi.tau_final_nm);
    in.tau_request_nm = -100.0f;
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, -lim.tau_nm, safety_evaluate(in).tau_final_nm);
  }
  SafetyInput idle = {};
  idle.tau_limit_nm = 8.0f;
  idle.tau_request_nm = 4.0f;
  idle.state = STATE_IDLE;
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, safety_evaluate(idle).tau_final_nm);
  idle.state = STATE_FAULT;
  idle.latched_fault = FAULT_ESTOP;
  const SafetyOutput faulted = safety_evaluate(idle);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, faulted.tau_final_nm);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(faulted.fault));
}

void test_overspeed_trip_per_stage(void) {
  const TestStage stages[] = {STAGE_RIG_BRINGUP, STAGE_RIG_FULL, STAGE_HUMAN_FIRST,
                              STAGE_HUMAN_VOLUNTEER};
  const float expect[] = {2.0f, 2.0f, 0.65f, 1.3f};
  for (unsigned i = 0; i < 4; ++i) {
    const MotionLimits lim = stage_limits(stages[i], KIT_ELBOW, 22.0f);
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, expect[i], lim.overspeed_rad_s);
    SafetyInput in = {};
    in.state = STATE_ASSIST;
    in.feedback_valid = true;
    in.tau_limit_nm = lim.tau_nm;
    in.tau_request_nm = 1.0f;
    in.overspeed_rad_s = lim.overspeed_rad_s;
    in.qd_rad_s = lim.overspeed_rad_s;
    const SafetyOutput under = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(under.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, 1.0f, under.tau_final_nm);
    in.qd_rad_s = lim.overspeed_rad_s + 0.05f;
    const SafetyOutput over_pos = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(over_pos.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, over_pos.tau_final_nm);
    in.qd_rad_s = -(lim.overspeed_rad_s + 0.05f);
    const SafetyOutput over = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(over.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, over.tau_final_nm);
    in.qd_rad_s = 0.0f;
    in.latched_fault = over.fault;
    const SafetyOutput held = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(held.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, held.tau_final_nm);
  }
}

void test_angle_limit_three_deg_past_soft(void) {
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.0f;
  in.q_soft_min = kKitElbow.q_soft_min;
  in.q_soft_max = kKitElbow.q_soft_max;
  in.q_rad = kKitElbow.q_soft_max;
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
  in.q_rad = kKitElbow.q_soft_max + deg_to_rad(2.9f);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
  in.q_rad = kKitElbow.q_soft_max + deg_to_rad(kAngleFaultExtraDeg);
  const SafetyOutput trip = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(trip.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, trip.tau_final_nm);
  in.q_rad = kKitElbow.q_soft_min - deg_to_rad(kAngleFaultExtraDeg);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(safety_evaluate(in).fault));

  in.q_soft_min = kKitKnee.q_soft_min;
  in.q_soft_max = kKitKnee.q_soft_max;
  in.q_rad = deg_to_rad(90.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
  in.q_rad = kKitKnee.q_soft_max + deg_to_rad(3.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(safety_evaluate(in).fault));
  in.q_rad = kKitKnee.q_soft_min - deg_to_rad(3.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(safety_evaluate(in).fault));
}

void test_can_timeout_zeros_within_50ms(void) {
  TEST_ASSERT_TRUE(kCanTimeoutMs <= 50.0f);
  TEST_ASSERT_FALSE(safety_can_timed_out(false, 1000.0f));
  TEST_ASSERT_FALSE(safety_can_timed_out(true, kCanTimeoutMs - 1.0f));
  TEST_ASSERT_TRUE(safety_can_timed_out(true, kCanTimeoutMs));
  TEST_ASSERT_TRUE(safety_can_timed_out(true, 50.0f));

  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.5f;
  in.can_expecting = true;
  in.feedback_age_ms = 50.0f;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
  in.can_expecting = false;
  in.feedback_age_ms = 50.0f;
  in.can_timeout = true;
  out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(out.fault));
  in.estop_fault = true;
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(safety_evaluate(in).fault));
}

void test_loop_overrun_zeros_torque(void) {
  TEST_ASSERT_EQUAL_UINT32(kControlPeriodUs * 2u, kLoopOverrunUs);
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.0f;
  in.loop_overrun = true;
  const SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_LOOP_OVERRUN, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
}

void test_kit_change_while_armed(void) {
  SafetyInput in = {};
  in.state = STATE_ARMED;
  in.feedback_valid = true;
  in.kit_changed = true;
  in.tau_request_nm = 1.0f;
  in.tau_limit_nm = 2.0f;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_KIT_CHANGED, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
  in.kit_changed = false;
  in.latched_fault = FAULT_KIT_CHANGED;
  in.state = STATE_FAULT;
  TEST_ASSERT_EQUAL_INT(FAULT_KIT_CHANGED, static_cast<int>(safety_evaluate(in).fault));
  in.reset_request = true;
  out = safety_evaluate(in);
  TEST_ASSERT_TRUE(out.reset_accepted);
  in.kit_changed = true;
  in.latched_fault = FAULT_KIT_CHANGED;
  out = safety_evaluate(in);
  TEST_ASSERT_FALSE(out.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_KIT_CHANGED, static_cast<int>(out.fault));
}

void test_emg_bad_zeros_and_latches(void) {
  SafetyInput in = {};
  in.state = STATE_ARMED;
  in.feedback_valid = true;
  in.emg_bad = true;
  in.tau_request_nm = 1.0f;
  in.tau_limit_nm = 2.0f;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_EMG_BAD, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
  in.emg_bad = false;
  in.latched_fault = FAULT_EMG_BAD;
  in.state = STATE_FAULT;
  out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_EMG_BAD, static_cast<int>(out.fault));
  TEST_ASSERT_FALSE(out.reset_accepted);
  in.reset_request = true;
  out = safety_evaluate(in);
  TEST_ASSERT_TRUE(out.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(out.fault));
}

void test_reset_only_in_fault_when_clear(void) {
  SafetyInput in = {};
  in.latched_fault = FAULT_OVERSPEED;
  in.reset_request = true;
  in.state = STATE_IDLE;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_FALSE(out.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(out.fault));

  in.state = STATE_ASSIST;
  TEST_ASSERT_FALSE(safety_evaluate(in).reset_accepted);

  in.state = STATE_FAULT;
  in.estop_fault = true;
  out = safety_evaluate(in);
  TEST_ASSERT_FALSE(out.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);

  in.estop_fault = false;
  in.can_timeout = true;
  TEST_ASSERT_FALSE(safety_evaluate(in).reset_accepted);

  in.can_timeout = false;
  out = safety_evaluate(in);
  TEST_ASSERT_TRUE(out.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(out.fault));
  TEST_ASSERT_TRUE(out.reinit_actuator);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
}

void test_command_stays_zero_on_the_stub(void) {
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 5.0f;
  const SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 2.0f, out.tau_final_nm);
  TEST_ASSERT_FALSE(out.motor_disable);
  act_test_reset();
  hal_test_reset();
  safety_reset_kill_edge();
  safety_command(out);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 2.0f, act_last_tau_cmd());

  SafetyInput idle = in;
  idle.state = STATE_IDLE;
  const SafetyOutput off = safety_evaluate(idle);
  TEST_ASSERT_TRUE(off.motor_disable);
  TEST_ASSERT_TRUE(off.tau_final_nm == 0.0f);
  safety_command(off);
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);
}

void test_invalid_feedback_latches_when_armed(void) {
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = false;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.0f;
  in.overspeed_rad_s = 2.0f;
  in.qd_rad_s = 10.0f;
  in.q_soft_min = kKitElbow.q_soft_min;
  in.q_soft_max = kKitElbow.q_soft_max;
  in.mount_play_deg = kKitElbow.mount_play_deg;
  in.q_rad = deg_to_rad(180.0f);
  const SafetyOutput armed = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(armed.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, armed.tau_final_nm);

  in.state = STATE_ARMED;
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(safety_evaluate(in).fault));

  in.state = STATE_IDLE;
  in.q_rad = deg_to_rad(180.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
}

void test_angle_2_9_both_sides_both_kits(void) {
  const KitParams* kits[] = {&kKitElbow, &kKitKnee};
  for (unsigned i = 0; i < 2; ++i) {
    const KitParams& kit = *kits[i];
    SafetyInput in = {};
    in.state = STATE_ASSIST;
    in.feedback_valid = true;
    in.tau_limit_nm = 2.0f;
    in.tau_request_nm = 1.0f;
    in.q_soft_min = kit.q_soft_min;
    in.q_soft_max = kit.q_soft_max;
    in.mount_play_deg = kit.mount_play_deg;
    const float emin = kit_eff_soft_min(kit);
    const float emax = kit_eff_soft_max(kit);
    in.q_rad = emax + deg_to_rad(2.9f);
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
    in.q_rad = emin - deg_to_rad(2.9f);
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
    in.q_rad = emax + deg_to_rad(3.0f);
    TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(safety_evaluate(in).fault));
    in.q_rad = emin - deg_to_rad(3.0f);
    TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(safety_evaluate(in).fault));
  }
}

void test_knee_human_stage_065_trip(void) {
  const MotionLimits lim = stage_limits(STAGE_HUMAN_FIRST, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, lim.overspeed_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kKneeHumanStageCeilingRadS, lim.overspeed_rad_s);
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 0.5f;
  in.overspeed_rad_s = 0.65f;
  in.q_soft_min = kKitKnee.q_soft_min;
  in.q_soft_max = kKitKnee.q_soft_max;
  in.mount_play_deg = kKitKnee.mount_play_deg;
  in.q_rad = deg_to_rad(45.0f);
  in.qd_rad_s = 0.65f;
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
  in.qd_rad_s = 0.65f + 0.05f;
  TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(safety_evaluate(in).fault));
  in.qd_rad_s = -(0.65f + 0.05f);
  const SafetyOutput neg = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(neg.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, neg.tau_final_nm);
}

void test_mount_ceiling_clamps_supervisor(void) {
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 8.0f;
  in.tau_request_nm = 5.0f;
  in.q_soft_min = kKitElbow.q_soft_min;
  in.q_soft_max = kKitElbow.q_soft_max;
  in.mount_play_deg = 0.0f;
  in.q_rad = deg_to_rad(40.0f);
  in.stage = STAGE_HUMAN_VOLUNTEER;  // ceiling 3.0 applies off the rig hold
  const SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, kMountTorqueCeilingNm, out.tau_final_nm);

  SafetyOutput live = out;
  live.motor_disable = false;
  live.fault = FAULT_NONE;
  act_test_reset();
  hal_test_reset();
  safety_command(live);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, kMountTorqueCeilingNm, act_last_tau_cmd());
  TEST_ASSERT_TRUE(act_nonzero_torque_cmd_count() >= 1);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, kMountTorqueCeilingNm, act_torque_cmd_at(0));
}

void test_disabled_sends_only_zero_torque(void) {
  act_test_reset();
  hal_test_reset();
  SafetyOutput out = {};
  out.tau_final_nm = 4.0f;
  out.motor_disable = true;
  out.fault = FAULT_ESTOP;
  safety_command(out);
  TEST_ASSERT_EQUAL_INT(0, act_nonzero_torque_cmd_count());
  TEST_ASSERT_TRUE(act_torque_cmd_count() >= 1);
  for (int i = 0; i < act_torque_cmd_count() && i < 16; ++i) {
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_torque_cmd_at(i));
  }
  TEST_ASSERT_FALSE(act_is_enabled());
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_last_tau_cmd());

  bool saw_torque = false;
  bool saw_idle = false;
  const int n = hal_test_tx_count();
  TEST_ASSERT_TRUE(n >= 2);
  for (int i = 0; i < n && i < 8; ++i) {
    if (hal_test_tx_id(i) == can_simple_id(kCanCmdSetTorque)) {
      float tau = 0.0f;
      uint8_t raw[4];
      for (int b = 0; b < 4; ++b) raw[b] = hal_test_tx_byte(i, b);
      memcpy(&tau, raw, sizeof tau);
      TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, tau);
      saw_torque = true;
    }
    if (hal_test_tx_id(i) == can_simple_id(kCanCmdSetAxisState)) {
      uint32_t state = 0;
      uint8_t raw[4];
      for (int b = 0; b < 4; ++b) raw[b] = hal_test_tx_byte(i, b);
      memcpy(&state, raw, sizeof state);
      TEST_ASSERT_EQUAL_UINT32(kAxisStateIdle, state);
      saw_idle = true;
    }
    TEST_ASSERT_FALSE(can_id_is_set_limits(hal_test_tx_id(i)));
  }
  TEST_ASSERT_TRUE(saw_torque);
  TEST_ASSERT_TRUE(saw_idle);
}

void test_p1_11_cable_pull_20ms(void) {
  act_test_reset();
  act_set_expecting(true, 0);
  act_note_time(19000u);
  TEST_ASSERT_FALSE(act_link_lost());
  TEST_ASSERT_TRUE(act_feedback_age_ms() < kCanTimeoutMs);

  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.0f;
  in.q_rad = deg_to_rad(40.0f);
  in.can_expecting = act_expecting();
  in.feedback_age_ms = act_feedback_age_ms();
  in.can_timeout = act_link_lost();
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));

  act_note_time(20000u);
  TEST_ASSERT_TRUE(act_link_lost());
  in.can_expecting = act_expecting();
  in.feedback_age_ms = act_feedback_age_ms();
  in.can_timeout = act_link_lost();
  const SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TIMEOUT, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
  act_test_reset();
  safety_command(out);
  TEST_ASSERT_EQUAL_INT(0, act_nonzero_torque_cmd_count());
}

void test_zero_limits_and_null_kit(void) {
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(nullptr)));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, kit_clamp_session_tau(5.0f, nullptr));
  CtrlInput ctrl = {};
  ctrl.kit = nullptr;
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, ctrl_torque_request(ctrl));

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.arm_request = true;
  sm.kit_valid = false;
  sm.calibrated = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, sm)));

  const MotionLimits blocked = stage_limits(STAGE_RIG_FULL, KIT_UNKNOWN, 22.0f);
  TEST_ASSERT_FALSE(blocked.motion_allowed);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, blocked.tau_nm);

  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_request_nm = 5.0f;
  in.tau_limit_nm = 0.0f;
  in.q_rad = deg_to_rad(40.0f);
  const SafetyOutput refused = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(refused.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, refused.tau_final_nm);
  TEST_ASSERT_TRUE(refused.motor_disable);

  in.tau_limit_nm = nanf("");
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(safety_evaluate(in).fault));
}

void test_mount_play_pull_in(void) {
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 3.03f, kKitElbow.mount_play_deg);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 3.03f, kKitKnee.mount_play_deg);
  const float emin = kit_eff_soft_min(kKitElbow);
  const float emax = kit_eff_soft_max(kKitElbow);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kKitElbow.q_soft_min + deg_to_rad(3.03f), emin);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kKitElbow.q_soft_max - deg_to_rad(3.03f), emax);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(kit_arm_fault(&kKitElbow)));

  KitParams play0 = kKitElbow;
  play0.mount_play_deg = 0.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(kit_arm_fault(&play0)));
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, play0.q_soft_min, kit_eff_soft_min(play0));

  KitParams neg = kKitElbow;
  neg.mount_play_deg = -0.1f;
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&neg)));

  KitParams bad = kKitElbow;
  bad.mount_play_deg = nanf("");
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&bad)));
  bad.mount_play_deg = INFINITY;
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&bad)));
  bad.mount_play_deg = -INFINITY;
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&bad)));

  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 1.0f;
  in.q_soft_min = kKitElbow.q_soft_min;
  in.q_soft_max = kKitElbow.q_soft_max;
  in.mount_play_deg = 3.03f;
  in.q_rad = kit_eff_soft_max(kKitElbow) + deg_to_rad(0.2f);
  const SafetyOutput wall = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(wall.fault));
  TEST_ASSERT_TRUE(wall.tau_final_nm <= 0.0f);
  TEST_ASSERT_TRUE(wall.tau_final_nm >= -kMountTorqueCeilingNm - 1e-4f);
}

// mech_calcs.md §5.4. Elbow is the 1.8 kg dummy plus kit and reflected rotor.
// Knee is the 5 kg dummy (the heavier rig). Outward load is 1.0 N·m.
// Full dummy gravity (elbow ~3 N·m, knee 6–12 N·m) is above the 3.0 N·m
// ceiling. P1-11 / P1-14 keep the rig horizontal (gravity ~ 0).
static float sim12_inertia(KitId kit) { return kit == KIT_KNEE ? 0.357f : 0.06173f; }

// Physics at 0.2 ms. The firmware command is a 1 kHz zero-order hold.
// Encoder (q, qd) updates only every fb_ms. The first sample is already
// one period stale, closer to the stop in truth than in the feedback.
static void sim12_one(KitId id, const KitParams& kit, float speed, float trip, int dir,
                      float fb_ms) {
  const float emin = kit_eff_soft_min(kit);
  const float emax = kit_eff_soft_max(kit);
  const float play = deg_to_rad(kit.mount_play_deg);
  const float extra = deg_to_rad(kAngleFaultExtraDeg);
  const float J = sim12_inertia(id);
  const float dt = 0.0002f;
  const float ctrl = 0.001f;
  const float fb = fb_ms * 0.001f;
  const float grav = 1.0f * static_cast<float>(dir);
  const float a_net = (kMountTorqueCeilingNm - 1.0f) / J;
  const float d_min = (speed * speed) / (2.0f * a_net);
  const float window = emax - emin;
  float d_true = d_min * 2.2f + speed * fb;
  if (d_true > window * 0.45f) d_true = window * 0.45f;
  float d_stale = d_true + speed * fb;
  if (d_stale > window * 0.49f) d_stale = window * 0.49f;
  float q = (dir > 0) ? (emax - d_true) : (emin + d_true);
  float qd = speed * static_cast<float>(dir);
  float q_fb = (dir > 0) ? (emax - d_stale) : (emin + d_stale);
  float qd_fb = qd;
  float tau_zoh = 0.0f;
  float t = 0.0f;
  float t_ctrl = 0.0f;
  float t_fb = fb;
  float extreme = q;
  bool tripped = false;
  bool over_ceiling = false;
  const int steps = static_cast<int>(2.0f / dt);
  for (int i = 0; i < steps && !tripped; ++i) {
    if (t + 1.0e-9f >= t_fb) {
      q_fb = q;
      qd_fb = qd;
      t_fb += fb;
    }
    if (t + 1.0e-9f >= t_ctrl) {
      SafetyInput in = {};
      in.state = STATE_ASSIST;
      in.feedback_valid = true;
      in.tau_limit_nm = kMountTorqueCeilingNm;
      in.tau_request_nm = kMountTorqueCeilingNm * static_cast<float>(dir);
      in.overspeed_rad_s = trip;
      in.q_soft_min = kit.q_soft_min;
      in.q_soft_max = kit.q_soft_max;
      in.mount_play_deg = kit.mount_play_deg;
      in.q_rad = q_fb;
      in.qd_rad_s = qd_fb;
      const SafetyOutput out = safety_evaluate(in);
      if (out.fault != FAULT_NONE) {
        tripped = true;
        break;
      }
      tau_zoh = out.tau_final_nm;
      if (tau_zoh > kMountTorqueCeilingNm + 1.0e-4f ||
          tau_zoh < -kMountTorqueCeilingNm - 1.0e-4f) {
        over_ceiling = true;
      }
      t_ctrl += ctrl;
    }
    qd += ((tau_zoh + grav) / J) * dt;
    q += qd * dt;
    t += dt;
    if (dir > 0) {
      if (q > extreme) extreme = q;
    } else if (q < extreme) {
      extreme = q;
    }
    if (i > 100 && dir * qd < 0.02f) break;
  }
  const float angle_lim = (dir > 0) ? (emax + extra) : (emin - extra);
  const float hard_play = (dir > 0) ? (kit.q_hard_max - play) : (kit.q_hard_min + play);
  TEST_ASSERT_FALSE(tripped);
  TEST_ASSERT_FALSE(over_ceiling);
  TEST_ASSERT_TRUE(dir * qd < 0.05f);
  if (dir > 0) {
    TEST_ASSERT_TRUE(extreme < angle_lim);
    TEST_ASSERT_TRUE(extreme < hard_play);
  } else {
    TEST_ASSERT_TRUE(extreme > angle_lim);
    TEST_ASSERT_TRUE(extreme > hard_play);
  }
}

void test_assisted_range_is_unopposed_when_slow(void) {
  const KitParams kits[] = {kKitElbow, kKitKnee};
  for (unsigned k = 0; k < 2; ++k) {
    const float emin = kit_eff_soft_min(kits[k]);
    const float emax = kit_eff_soft_max(kits[k]);
    const float lo = emin + deg_to_rad(0.5f);
    const float hi = emax - deg_to_rad(0.5f);
    TEST_ASSERT_TRUE(hi > lo);
    const float step = deg_to_rad(0.5f);
    for (float q = lo; q <= hi + 1.0e-5f; q += step) {
      TEST_ASSERT_FLOAT_WITHIN(1.0e-5f, 0.0f, soft_wall_tau(q, 0.0f, emin, emax, 0.0f));
      TEST_ASSERT_FLOAT_WITHIN(1.0e-5f, 0.0f, soft_wall_tau(q, 0.05f, emin, emax, 0.0f));
      TEST_ASSERT_FLOAT_WITHIN(1.0e-5f, 0.0f, soft_wall_tau(q, -0.05f, emin, emax, 0.0f));
      TEST_ASSERT_FLOAT_WITHIN(1.0e-4f, 1.0f, soft_wall_tau(q, 0.0f, emin, emax, 1.0f));
      TEST_ASSERT_FLOAT_WITHIN(1.0e-4f, 1.0f, soft_wall_tau(q, 0.05f, emin, emax, 1.0f));
    }
  }
}

void test_sim12_wall_stops_before_hard_stop(void) {
  const KitId ids[] = {KIT_ELBOW, KIT_KNEE};
  const KitParams kits[] = {kKitElbow, kKitKnee};
  const TestStage stages[] = {STAGE_RIG_BRINGUP, STAGE_RIG_FULL, STAGE_HUMAN_FIRST,
                              STAGE_HUMAN_VOLUNTEER};
  const float periods[] = {1.0f, 2.0f, 5.0f};
  for (unsigned k = 0; k < 2; ++k) {
    for (unsigned s = 0; s < 4; ++s) {
      const MotionLimits lim = stage_limits(stages[s], ids[k], 22.0f);
      TEST_ASSERT_TRUE(lim.overspeed_rad_s > 0.0f);
      const float speeds[] = {kPlanPeakFraction * lim.overspeed_rad_s, lim.overspeed_rad_s};
      for (unsigned v = 0; v < 2; ++v) {
        for (int dir = -1; dir <= 1; dir += 2) {
          for (unsigned p = 0; p < 3; ++p) {
            sim12_one(ids[k], kits[k], speeds[v], lim.overspeed_rad_s, dir, periods[p]);
          }
        }
      }
    }
  }
  // Knee command clamp sits between the planned peak (0.52) and the trip (0.65).
  for (unsigned p = 0; p < 3; ++p) {
    sim12_one(KIT_KNEE, kKitKnee, kKneeCmdSpeedClampRadS, kKneeHumanStageCeilingRadS, 1,
              periods[p]);
    sim12_one(KIT_KNEE, kKitKnee, kKneeCmdSpeedClampRadS, kKneeHumanStageCeilingRadS, -1,
              periods[p]);
  }

  // A latched fault still commands 0, including inside the braking zone.
  SafetyInput held = {};
  held.state = STATE_FAULT;
  held.feedback_valid = true;
  held.latched_fault = FAULT_ANGLE_LIMIT;
  held.tau_limit_nm = kMountTorqueCeilingNm;
  held.tau_request_nm = kMountTorqueCeilingNm;
  held.q_soft_min = kKitKnee.q_soft_min;
  held.q_soft_max = kKitKnee.q_soft_max;
  held.mount_play_deg = kKitKnee.mount_play_deg;
  held.q_rad = kit_eff_soft_max(kKitKnee);
  held.qd_rad_s = kKneeHumanStageCeilingRadS;
  const SafetyOutput faulted = safety_evaluate(held);
  TEST_ASSERT_EQUAL_INT(FAULT_ANGLE_LIMIT, static_cast<int>(faulted.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, faulted.tau_final_nm);
  TEST_ASSERT_TRUE(faulted.motor_disable);

  // No wall: coasting at the knee trip reaches the hard stop.
  const float emax = kit_eff_soft_max(kKitKnee);
  const float hard = kKitKnee.q_hard_max;
  float q = emax - 0.002f;
  float qd = kKneeHumanStageCeilingRadS;
  bool hit = false;
  for (int i = 0; i < 15000; ++i) {
    q += qd * 0.0002f;
    if (q >= hard) hit = true;
  }
  TEST_ASSERT_TRUE(hit);
}

void test_rig_hold_clamps_rig_full_command(void) {
  TEST_ASSERT_TRUE(kRigTorqueHoldOn);
  const KitId kits[] = {KIT_ELBOW, KIT_KNEE};
  for (unsigned k = 0; k < 2; ++k) {
    const MotionLimits lim = stage_limits(STAGE_RIG_FULL, kits[k], 3.0f);
    TEST_ASSERT_TRUE(lim.tau_nm <= 2.0f + 1e-4f);
    SafetyInput in = {};
    in.state = STATE_ASSIST;
    in.stage = STAGE_RIG_FULL;
    in.feedback_valid = true;
    in.tau_limit_nm = 3.0f;
    in.tau_request_nm = 3.0f;
    in.q_rad = deg_to_rad(40.0f);
    const SafetyOutput out = safety_evaluate(in);
    TEST_ASSERT_TRUE(out.tau_final_nm <= 2.0f + 1e-4f);
    SafetyOutput live = out;
    live.motor_disable = false;
    live.rig_stage = true;
    live.tau_cap_nm = 3.0f;
    live.tau_final_nm = 3.0f;
    act_test_reset();
    hal_test_reset();
    safety_reset_kill_edge();
    safety_command(live);
    TEST_ASSERT_TRUE(act_last_tau_cmd() <= 2.0f + 1e-4f);
  }
  SafetyOutput zero_cap = {};
  zero_cap.motor_disable = false;
  zero_cap.tau_final_nm = 1.5f;
  zero_cap.tau_cap_nm = 0.0f;
  act_test_reset();
  hal_test_reset();
  safety_reset_kill_edge();
  safety_command(zero_cap);
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);

  // Ceiling 3.0 still applies off the rig hold.
  SafetyInput human = {};
  human.state = STATE_ASSIST;
  human.stage = STAGE_HUMAN_VOLUNTEER;
  human.feedback_valid = true;
  human.tau_limit_nm = 8.0f;
  human.tau_request_nm = 5.0f;
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 3.0f, safety_evaluate(human).tau_final_nm);
}

void test_motor_disable_is_conditional(void) {
  const DeviceState live[] = {STATE_ARMED, STATE_ASSIST, STATE_HOLD, STATE_RETURN};
  for (unsigned i = 0; i < 4; ++i) {
    SafetyInput in = {};
    in.state = live[i];
    in.feedback_valid = true;
    in.tau_limit_nm = kMountTorqueCeilingNm;
    in.tau_request_nm = 1.0f;
    in.q_rad = deg_to_rad(40.0f);
    const SafetyOutput out = safety_evaluate(in);
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(out.fault));
    TEST_ASSERT_FALSE(out.motor_disable);
  }
  const DeviceState off[] = {STATE_BOOT, STATE_IDLE, STATE_CALIBRATE, STATE_FAULT};
  for (unsigned i = 0; i < 4; ++i) {
    SafetyInput in = {};
    in.state = off[i];
    in.feedback_valid = true;
    in.tau_limit_nm = kMountTorqueCeilingNm;
    if (off[i] == STATE_FAULT) in.latched_fault = FAULT_ESTOP;
    const SafetyOutput out = safety_evaluate(in);
    TEST_ASSERT_TRUE(out.motor_disable);
    TEST_ASSERT_TRUE(out.tau_final_nm == 0.0f);
  }
  SafetyInput faulted = {};
  faulted.state = STATE_ASSIST;
  faulted.feedback_valid = true;
  faulted.estop_fault = true;
  faulted.tau_limit_nm = kMountTorqueCeilingNm;
  faulted.tau_request_nm = 1.0f;
  const SafetyOutput kill = safety_evaluate(faulted);
  TEST_ASSERT_TRUE(kill.motor_disable);
  TEST_ASSERT_TRUE(kill.tau_final_nm == 0.0f);
}

// Fault-coast: latched fault, torque exactly 0. Start at the far D-030
// assisted-range end at the OVERSPEED trip and coast to the hard stop.
// 1 kHz ZOH, 0x009 every fb_ms. Horizontal gravity is 0 and must stay
// <= 2 rad/s. The 1.0 N·m gravity case is reported and excluded by the
// horizontal-rig rule.
static float sim12_fault_coast(KitId id, const KitParams& kit, float speed, int dir,
                               float grav_nm, float fb_ms) {
  const float J = sim12_inertia(id);
  const float dt = 0.0002f;
  const float ctrl = 0.001f;
  const float fb = fb_ms * 0.001f;
  const float q_start = (dir > 0) ? ((id == KIT_KNEE) ? deg_to_rad(8.0f) : deg_to_rad(3.0f))
                                  : ((id == KIT_KNEE) ? deg_to_rad(87.0f) : deg_to_rad(117.0f));
  const float hard = (dir > 0) ? kit.q_hard_max : kit.q_hard_min;
  float q = q_start;
  float qd = speed * static_cast<float>(dir);
  float q_fb = q;
  float qd_fb = qd;
  float tau_zoh = 0.0f;
  float t = 0.0f;
  float t_ctrl = 0.0f;
  float t_fb = fb;
  const float grav = grav_nm * static_cast<float>(dir);
  const int steps = static_cast<int>(4.0f / dt);
  for (int i = 0; i < steps; ++i) {
    if (t + 1.0e-9f >= t_fb) {
      q_fb = q;
      qd_fb = qd;
      t_fb += fb;
    }
    if (t + 1.0e-9f >= t_ctrl) {
      SafetyInput in = {};
      in.state = STATE_FAULT;
      in.feedback_valid = true;
      in.latched_fault = FAULT_OVERSPEED;
      in.tau_limit_nm = kMountTorqueCeilingNm;
      in.tau_request_nm = kMountTorqueCeilingNm * static_cast<float>(dir);
      in.q_soft_min = kit.q_soft_min;
      in.q_soft_max = kit.q_soft_max;
      in.mount_play_deg = kit.mount_play_deg;
      in.q_rad = q_fb;
      in.qd_rad_s = qd_fb;
      const SafetyOutput out = safety_evaluate(in);
      TEST_ASSERT_EQUAL_INT(FAULT_OVERSPEED, static_cast<int>(out.fault));
      TEST_ASSERT_TRUE(out.tau_final_nm == 0.0f);
      TEST_ASSERT_TRUE(out.motor_disable);
      tau_zoh = out.tau_final_nm;
      TEST_ASSERT_TRUE(tau_zoh == 0.0f);
      t_ctrl += ctrl;
    }
    qd += ((tau_zoh + grav) / J) * dt;
    q += qd * dt;
    t += dt;
    if ((dir > 0 && q >= hard) || (dir < 0 && q <= hard)) {
      return (qd < 0.0f) ? -qd : qd;
    }
  }
  TEST_FAIL_MESSAGE("fault-coast did not reach the hard stop");
  return 0.0f;
}

void test_sim12_fault_coast(void) {
  const KitId ids[] = {KIT_ELBOW, KIT_KNEE};
  const KitParams kits[] = {kKitElbow, kKitKnee};
  const float trips[] = {2.0f, kKneeHumanStageCeilingRadS};
  const float periods[] = {1.0f, 2.0f, 5.0f};
  float grav_peak_elbow = 0.0f;
  float grav_peak_knee = 0.0f;
  for (unsigned k = 0; k < 2; ++k) {
    for (int dir = -1; dir <= 1; dir += 2) {
      for (unsigned p = 0; p < 3; ++p) {
        const float horiz =
            sim12_fault_coast(ids[k], kits[k], trips[k], dir, 0.0f, periods[p]);
        TEST_ASSERT_TRUE(horiz <= 2.0f + 1.0e-3f);
        const float loaded =
            sim12_fault_coast(ids[k], kits[k], trips[k], dir, 1.0f, periods[p]);
        if (k == 0 && loaded > grav_peak_elbow) grav_peak_elbow = loaded;
        if (k == 1 && loaded > grav_peak_knee) grav_peak_knee = loaded;
      }
    }
  }
  // Gravity-coast impact is above the 2 rad/s stop sizing. P1-11 / P1-14
  // exclude it: the rig stays horizontal (gravity ~ 0).
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 8.545f, grav_peak_elbow);
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 2.989f, grav_peak_knee);
  char msg[96];
  snprintf(msg, sizeof msg, "SIM-12 gravity coast elbow %.3f knee %.3f rad/s",
           static_cast<double>(grav_peak_elbow), static_cast<double>(grav_peak_knee));
  TEST_MESSAGE(msg);
}

void test_arm_refusal_held_until_logged(void) {
  ArmRefusalHold serial = {};
  arm_refusal_set(&serial, FAULT_LIMIT_UNVERIFIED);
  TEST_ASSERT_TRUE(arm_refusal_pending(&serial));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_UNVERIFIED,
                        static_cast<int>(arm_refusal_for_frame(&serial, FAULT_NONE)));
  LogFrame frame = {};
  frame.fault = arm_refusal_for_frame(&serial, FAULT_NONE);
  char line[192];
  TEST_ASSERT_TRUE(comms_format_log(frame, line, 192));
  TEST_ASSERT_NOT_NULL(strstr(line, "LIMIT_UNVERIFIED"));
  arm_refusal_mark_logged(&serial);
  TEST_ASSERT_FALSE(arm_refusal_pending(&serial));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_refusal_for_frame(&serial, FAULT_NONE)));

  ArmRefusalHold button = {};
  arm_refusal_set(&button, FAULT_LIMIT_KIT);
  arm_refusal_clear(&button);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_refusal_for_frame(&button, FAULT_NONE)));
  TEST_ASSERT_FALSE(arm_refusal_pending(&button));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_nc_sense_open_wire_is_estop);
  RUN_TEST(test_estop_is_primary_over_can_timeout);
  RUN_TEST(test_estop_enters_fault);
  RUN_TEST(test_release_and_can_back_stays_fault);
  RUN_TEST(test_reset_while_cause_active_stays_fault);
  RUN_TEST(test_reset_after_cause_gone_is_idle_not_armed);
  RUN_TEST(test_arm_required_to_reach_armed);
  RUN_TEST(test_reinit_does_not_enable_motor);
  RUN_TEST(test_other_fault_latches_until_reset);
  RUN_TEST(test_torque_limit_uses_stage_cap);
  RUN_TEST(test_overspeed_trip_per_stage);
  RUN_TEST(test_angle_limit_three_deg_past_soft);
  RUN_TEST(test_can_timeout_zeros_within_50ms);
  RUN_TEST(test_loop_overrun_zeros_torque);
  RUN_TEST(test_kit_change_while_armed);
  RUN_TEST(test_emg_bad_zeros_and_latches);
  RUN_TEST(test_reset_only_in_fault_when_clear);
  RUN_TEST(test_command_stays_zero_on_the_stub);
  RUN_TEST(test_invalid_feedback_latches_when_armed);
  RUN_TEST(test_angle_2_9_both_sides_both_kits);
  RUN_TEST(test_knee_human_stage_065_trip);
  RUN_TEST(test_mount_ceiling_clamps_supervisor);
  RUN_TEST(test_disabled_sends_only_zero_torque);
  RUN_TEST(test_p1_11_cable_pull_20ms);
  RUN_TEST(test_zero_limits_and_null_kit);
  RUN_TEST(test_mount_play_pull_in);
  RUN_TEST(test_assisted_range_is_unopposed_when_slow);
  RUN_TEST(test_sim12_wall_stops_before_hard_stop);
  RUN_TEST(test_rig_hold_clamps_rig_full_command);
  RUN_TEST(test_motor_disable_is_conditional);
  RUN_TEST(test_sim12_fault_coast);
  RUN_TEST(test_arm_refusal_held_until_logged);
  return UNITY_END();
}
