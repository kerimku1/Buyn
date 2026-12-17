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

void test_can_timeout_holds_heartbeat(void) {
  S1Input in = {};
  in.level = false;
  in.can_timeout = true;
  const S1Step held = s1_heartbeat_step(in);
  TEST_ASSERT_FALSE(held.toggled);
  TEST_ASSERT_FALSE(held.level);
  in.can_timeout = false;
  TEST_ASSERT_TRUE(s1_heartbeat_step(in).toggled);
}

void test_loop_overrun_latches_and_holds_heartbeat(void) {
  SafetyInput sin = {};
  sin.loop_overrun = true;
  SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_EQUAL_INT(FAULT_LOOP_OVERRUN, static_cast<int>(sout.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);

  // The late gap is over. The latch still holds, so pin 5 stays put.
  sin.loop_overrun = false;
  sin.latched_fault = FAULT_LOOP_OVERRUN;
  sout = safety_evaluate(sin);
  TEST_ASSERT_EQUAL_INT(FAULT_LOOP_OVERRUN, static_cast<int>(sout.fault));
  TEST_ASSERT_FALSE(sout.reset_accepted);

  S1Input hb = {};
  hb.level = true;
  hb.latched = sout.fault;
  const S1Step frozen = s1_heartbeat_step(hb);
  TEST_ASSERT_FALSE(frozen.toggled);
  TEST_ASSERT_TRUE(frozen.level);
}

void test_power_cut_latches_in_motion_but_does_not_block_reset(void) {
  const DeviceState motion[] = {STATE_ARMED, STATE_ASSIST, STATE_HOLD, STATE_RETURN};
  for (unsigned i = 0; i < 4; ++i) {
    TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT,
                          static_cast<int>(s1_reported_fault(motion[i], true, false, true)));
  }
  // In FAULT the cut readback is not an active cause.
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(s1_reported_fault(STATE_FAULT, true, false, true)));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(s1_reported_fault(STATE_IDLE, true, false, true)));

  SafetyInput sin = {};
  sin.state = STATE_FAULT;
  sin.latched_fault = FAULT_POWER_CUT;
  sin.reset_request = true;
  sin.other_fault = s1_reported_fault(STATE_FAULT, true, false, true);
  sin.estop_fault = false;
  const SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_TRUE(sout.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(sout.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);

  // E-stop still blocks RESET.
  sin.estop_fault = true;
  const SafetyOutput blocked = safety_evaluate(sin);
  TEST_ASSERT_FALSE(blocked.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(blocked.fault));
}

void test_hb_stop_then_reset_restarts_heartbeat_before_arm(void) {
  // ASSIST, FAULT_INJECT HB_STOP: pin 5 frozen, no fault yet.
  bool hb_hold = true;
  bool level = true;
  S1Input hb = {};
  hb.level = level;
  hb.hb_hold = hb_hold;
  S1Step step = s1_heartbeat_step(hb);
  TEST_ASSERT_FALSE(step.toggled);
  TEST_ASSERT_TRUE(step.level);
  level = step.level;

  // Watchdog opens the bus. Pin 6 reads cut. That latches POWER_CUT.
  const bool power_cut = true;
  TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT,
                        static_cast<int>(s1_reported_fault(STATE_ASSIST, power_cut, false, true)));
  SafetyInput sin = {};
  sin.other_fault = FAULT_POWER_CUT;
  SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT, static_cast<int>(sout.fault));
  SmInput sm = {};
  sm.fault = sout.fault;
  DeviceState state = sm_step(STATE_ASSIST, sm);
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(state));

  hb.level = level;
  hb.latched = sout.fault;
  hb.hb_hold = hb_hold;
  step = s1_heartbeat_step(hb);
  TEST_ASSERT_FALSE(step.toggled);
  level = step.level;

  // E-stop is released. Pin 6 still reads cut. RESET is accepted.
  sin = {};
  sin.state = STATE_FAULT;
  sin.latched_fault = FAULT_POWER_CUT;
  sin.reset_request = true;
  sin.estop_fault = false;
  sin.other_fault = s1_reported_fault(STATE_FAULT, power_cut, false, true);
  sout = safety_evaluate(sin);
  TEST_ASSERT_TRUE(sout.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(sout.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);
  sm = {};
  sm.fault = FAULT_NONE;
  sm.reset_accepted = true;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = true;
  sm.power_cut = power_cut;
  state = sm_step(STATE_FAULT, sm);
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(state));
  if (sout.reset_accepted) hb_hold = false;
  TEST_ASSERT_FALSE(hb_hold);

  hb = {};
  hb.level = level;
  hb.hb_hold = hb_hold;
  hb.latched = FAULT_NONE;
  step = s1_heartbeat_step(hb);
  TEST_ASSERT_TRUE(step.toggled);

  // ARM waits until the person closes the latch (pin 6 LOW).
  sm.arm_request = true;
  sm.reset_accepted = false;
  sm.power_cut = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, sm)));
  sm.power_cut = false;
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(sm_step(STATE_IDLE, sm)));
}

void test_boot_requires_pin6_cut(void) {
  TEST_ASSERT_TRUE(cut_readback_is_cut(true));
  TEST_ASSERT_FALSE(cut_readback_is_cut(false));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(s1_reported_fault(STATE_BOOT, true, false, true)));

  // LOW at boot: readback stuck. Cause stays active across RESET.
  const FaultCode boot = s1_reported_fault(STATE_BOOT, false, true, true);
  TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT_BOOT, static_cast<int>(boot));
  TEST_ASSERT_EQUAL_STRING("POWER_CUT_BOOT", fault_name(FAULT_POWER_CUT_BOOT));

  SafetyInput sin = {};
  sin.other_fault = boot;
  SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT_BOOT, static_cast<int>(sout.fault));

  SmInput sm = {};
  sm.self_test_ok = false;
  sm.fault = sout.fault;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_BOOT, sm)));

  sin.latched_fault = FAULT_POWER_CUT_BOOT;
  sin.reset_request = true;
  sin.other_fault = s1_reported_fault(STATE_FAULT, false, true, true);
  sout = safety_evaluate(sin);
  TEST_ASSERT_FALSE(sout.reset_accepted);
  TEST_ASSERT_EQUAL_INT(FAULT_POWER_CUT_BOOT, static_cast<int>(sout.fault));

  sm.fault = sout.fault;
  sm.reset_accepted = false;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = true;
  sm.power_cut = false;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_FAULT, sm)));
}

void test_phase1_pin6_unfitted_is_never_power_ok(void) {
  TEST_ASSERT_FALSE(kPhase2CutFitted);
  TEST_ASSERT_FALSE(s1_pin6_power_present(false, false));
  TEST_ASSERT_FALSE(s1_pin6_power_present(true, false));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE,
                        static_cast<int>(s1_reported_fault(STATE_BOOT, false, true, false)));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE,
                        static_cast<int>(s1_reported_fault(STATE_ARMED, true, false, false)));
  // Fitted Phase 2 still reports a LOW pin as power present, and a HIGH pin as cut.
  TEST_ASSERT_TRUE(s1_pin6_power_present(false, true));
  TEST_ASSERT_FALSE(s1_pin6_power_present(true, true));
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
  RUN_TEST(test_can_timeout_holds_heartbeat);
  RUN_TEST(test_loop_overrun_latches_and_holds_heartbeat);
  RUN_TEST(test_power_cut_latches_in_motion_but_does_not_block_reset);
  RUN_TEST(test_hb_stop_then_reset_restarts_heartbeat_before_arm);
  RUN_TEST(test_boot_requires_pin6_cut);
  RUN_TEST(test_phase1_pin6_unfitted_is_never_power_ok);
  RUN_TEST(test_fault_inject_hb_stop_parses);
  return UNITY_END();
}
