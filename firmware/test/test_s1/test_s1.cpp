#include <unity.h>

#include "comms.h"
#include "config.h"
#include "s1.h"
#include "safety.h"
#include "state_machine.h"

void setUp(void) {}
void tearDown(void) {}

static S1Step step_healthy(bool level) {
  S1Input in = {};
  in.level = level;
  return s1_heartbeat_step(in);
}

void test_heartbeat_toggles_when_healthy(void) {
  const S1Step rise = step_healthy(false);
  TEST_ASSERT_TRUE(rise.toggled);
  TEST_ASSERT_TRUE(rise.level);
  const S1Step fall = step_healthy(true);
  TEST_ASSERT_TRUE(fall.toggled);
  TEST_ASSERT_FALSE(fall.level);
}

void test_heartbeat_stops_on_fault_and_estop(void) {
  S1Input in = {};
  in.level = true;
  in.estop_fault = true;
  S1Step out = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(out.toggled);
  TEST_ASSERT_TRUE(out.level);

  in.estop_fault = false;
  in.latched = FAULT_ESTOP;
  out = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(out.toggled);
  TEST_ASSERT_TRUE(out.level);

  in.latched = FAULT_POWER_CUT;
  out = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(out.toggled);

  in.latched = FAULT_NONE;
  in.loop_overrun = true;
  out = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(out.toggled);
  TEST_ASSERT_TRUE(out.level);

  in.loop_overrun = false;
  in.hb_hold = true;
  out = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(out.toggled);
}

void test_pin6_cut_faults_active_states_and_refuses_arm(void) {
  TEST_ASSERT_TRUE(kCutStateHighIsCut);
  TEST_ASSERT_TRUE(cut_readback_is_cut(true));
  TEST_ASSERT_FALSE(cut_readback_is_cut(false));

  const DeviceState active[] = {STATE_ARMED, STATE_ASSIST, STATE_HOLD, STATE_RETURN};
  for (unsigned i = 0; i < 4; ++i) {
    TEST_ASSERT_TRUE(s1_cut_latches(active[i], true));
    SafetyInput sin = {};
    sin.other_fault = FAULT_POWER_CUT;
    sin.latched_fault = FAULT_NONE;
    const SafetyOutput sout = safety_evaluate(sin);
    TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT, static_cast<int>(sout.fault));
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);

    SmInput sm = {};
    sm.fault = sout.fault;
    TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(active[i], sm)));
  }

  TEST_ASSERT_FALSE(s1_cut_latches(STATE_IDLE, true));
  TEST_ASSERT_FALSE(s1_cut_latches(STATE_ARMED, false));

  SmInput arm = {};
  arm.self_test_ok = true;
  arm.arm_request = true;
  arm.kit_valid = true;
  arm.calibrated = true;
  arm.power_cut = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, arm)));
  arm.power_cut = false;
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(sm_step(STATE_IDLE, arm)));
}

void test_pin2_high_faults_and_refuses_arm(void) {
  // D-007, restated by D-012: HIGH = pressed or open wire.
  TEST_ASSERT_TRUE(kEstopNcSense);
  TEST_ASSERT_TRUE(estop_sense_is_fault(true));
  TEST_ASSERT_FALSE(estop_sense_is_fault(false));

  SafetyInput sin = {};
  sin.estop_fault = true;
  const SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(sout.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);
  TEST_ASSERT_TRUE(sout.motor_disable);

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.fault = sout.fault;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = true;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_IDLE, sm)));
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_ARMED, sm)));
}

void test_fault_inject_hb_stop_parses(void) {
  const ParsedCmd cmd = comms_parse("FAULT_INJECT HB_STOP");
  TEST_ASSERT_EQUAL_INT(CMD_FAULT_INJECT, static_cast<int>(cmd.id));
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(INJECT_HB_STOP, static_cast<int>(cmd.inject));
  TEST_ASSERT_EQUAL_STRING("POWER_CUT", fault_name(FAULT_POWER_CUT));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_heartbeat_toggles_when_healthy);
  RUN_TEST(test_heartbeat_stops_on_fault_and_estop);
  RUN_TEST(test_pin6_cut_faults_active_states_and_refuses_arm);
  RUN_TEST(test_pin2_high_faults_and_refuses_arm);
  RUN_TEST(test_fault_inject_hb_stop_parses);
  return UNITY_END();
}
