#include <unity.h>

#include "actuator.h"
#include "config.h"
#include "safety.h"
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
  return UNITY_END();
}
