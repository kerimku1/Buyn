#include <unity.h>

#include "actuator.h"
#include "config.h"
#include "kit_params.h"
#include "safety.h"
#include "stage.h"
#include "state_machine.h"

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
  in.feedback_valid = false;
  in.q_rad = deg_to_rad(180.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(in).fault));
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
  in.tau_limit_nm = 2.0f;
  in.tau_request_nm = 5.0f;
  const SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 2.0f, out.tau_final_nm);
  act_enable();
  safety_command(out);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_last_tau_cmd());
  TEST_ASSERT_FALSE(act_is_enabled());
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
  return UNITY_END();
}
