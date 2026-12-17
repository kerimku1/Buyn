#include <unity.h>

#include "actuator.h"
#include "comms.h"
#include "config.h"
#include "hal_test.h"
#include "kit_params.h"
#include "safety.h"

#include <math.h>
#include <string.h>

void setUp(void) {
  hal_test_reset();
  act_test_reset();
  safety_tx_reset();
}
void tearDown(void) {}

static void feed(float turns, float turns_s, uint32_t t) {
  uint8_t raw[8] = {};
  memcpy(raw, &turns, 4);
  memcpy(raw + 4, &turns_s, 4);
  TEST_ASSERT_TRUE(act_ingest(can_simple_id(kCanCmdGetEncoder), raw, 8, t));
}

static SafetyInput assist_in(void) {
  SafetyInput in = {};
  in.state = STATE_ASSIST;
  in.feedback_valid = true;
  in.tau_limit_nm = kMountTorqueCeilingNm;
  in.tau_request_nm = 1.0f;
  in.q_rad = deg_to_rad(40.0f);
  in.q_soft_min = kKitElbow.q_soft_min;
  in.q_soft_max = kKitElbow.q_soft_max;
  in.mount_play_deg = kKitElbow.mount_play_deg;
  return in;
}

void test_link_classify_registers(void) {
  // write() > 0 is not enough: bus-off still reports 1.
  TEST_ASSERT_EQUAL_INT(3, can_link_classify(0x20u, 0u, 1, 0, 16));
  TEST_ASSERT_EQUAL_INT(3, can_link_classify(0x04u, 0u, 1, 0, 16));
  TEST_ASSERT_EQUAL_INT(3, can_link_classify(0x10u, 255u, 1, 0, 16));
  TEST_ASSERT_EQUAL_INT(2, can_link_classify(0u, 0u, 0, 16, 16));
  TEST_ASSERT_EQUAL_INT(1, can_link_classify(0u, 0u, 0, 3, 16));
  TEST_ASSERT_EQUAL_INT(0, can_link_classify(0u, 0u, 1, 4, 16));
  TEST_ASSERT_EQUAL_INT(0, can_link_classify(0u, 0u, 1, 0, 16));
  // Mailbox accepted the frame; the queue is still full of older frames.
  TEST_ASSERT_EQUAL_INT(0, can_link_classify(0u, 0u, 1, 16, 16));
  // Error-passive (FLTCONF = 01) with a mailbox still pending.
  TEST_ASSERT_EQUAL_INT(4, can_link_classify(0x10u, 40u, 1, 0, 16, 2));
  TEST_ASSERT_EQUAL_INT(0, can_link_classify(0x10u, 40u, 1, 0, 16, 0));
}

void test_tx_write_fail_latches(void) {
  hal_test_set_tx_fail(true);
  TEST_ASSERT_FALSE(act_cmd_torque(1.0f));
  TEST_ASSERT_EQUAL_INT(1, act_tx_reason());
  const SafetyOutput out = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
  TEST_ASSERT_TRUE(out.motor_disable);
  TEST_ASSERT_EQUAL_STRING("CAN_TX", fault_name(FAULT_CAN_TX));
}

void test_tx_overflow_latches(void) {
  uint8_t raw[8] = {};
  for (int i = 0; i < 24; ++i) {
    TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  }
  TEST_ASSERT_FALSE(act_cmd_torque(0.5f));
  TEST_ASSERT_EQUAL_INT(2, act_tx_reason());
  const SafetyOutput out = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
}

void test_bus_off_latches(void) {
  hal_test_set_bus_off(true);
  TEST_ASSERT_FALSE(act_cmd_torque(0.4f));
  TEST_ASSERT_FALSE(act_disable());
  TEST_ASSERT_EQUAL_INT(3, act_tx_reason());
  const SafetyOutput out = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
}

void test_error_passive_with_pending_latches(void) {
  uint8_t raw[8] = {};
  TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  hal_test_set_error_passive(true);
  TEST_ASSERT_FALSE(act_cmd_torque(0.2f));
  TEST_ASSERT_EQUAL_INT(4, act_tx_reason());
  const SafetyOutput out = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(out.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.tau_final_nm);
}

void test_urgent_zero_aborts_stale_tx(void) {
  uint8_t raw[8] = {};
  const float stale = 1.5f;
  memcpy(raw, &stale, 4);
  TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  TEST_ASSERT_EQUAL_INT(2, hal_test_tx_count());

  SafetyOutput kill = {};
  kill.fault = FAULT_ANGLE_LIMIT;
  kill.motor_disable = true;
  kill.tau_final_nm = stale;
  safety_command(kill);

  TEST_ASSERT_TRUE(hal_test_abort_count() >= 1);
  TEST_ASSERT_EQUAL_INT(2, hal_test_tx_count());
  TEST_ASSERT_EQUAL_UINT32(can_simple_id(kCanCmdSetTorque), hal_test_tx_id(0));
  float tau = 1.0f;
  uint8_t got[4];
  for (int b = 0; b < 4; ++b) got[b] = hal_test_tx_byte(0, b);
  memcpy(&tau, got, 4);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, tau);
  TEST_ASSERT_EQUAL_UINT32(can_simple_id(kCanCmdSetAxisState), hal_test_tx_id(1));
  uint32_t idle = 0;
  for (int b = 0; b < 4; ++b) got[b] = hal_test_tx_byte(1, b);
  memcpy(&idle, got, 4);
  TEST_ASSERT_EQUAL_UINT32(kAxisStateIdle, idle);
  TEST_ASSERT_EQUAL_INT(0, act_nonzero_torque_cmd_count());

  // A second kill tick must not abort again. The mailboxes stay usable.
  const int aborts = hal_test_abort_count();
  safety_command(kill);
  TEST_ASSERT_EQUAL_INT(aborts, hal_test_abort_count());
  TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
}

void test_rx_rejects_extended_and_rtr(void) {
  uint8_t raw[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  uint32_t id = 99;
  uint8_t out[8] = {};
  hal_test_push_rx(can_simple_id(kCanCmdGetEncoder), raw, 8, true, false);
  TEST_ASSERT_EQUAL_INT(0, hal_can_recv(&id, out, 8));
  TEST_ASSERT_EQUAL_UINT32(99u, id);

  hal_test_push_rx(can_simple_id(kCanCmdGetEncoder), raw, 8, false, true);
  TEST_ASSERT_EQUAL_INT(0, hal_can_recv(&id, out, 8));

  hal_test_push_rx(can_simple_id(kCanCmdGetEncoder), raw, 8, false, false);
  TEST_ASSERT_EQUAL_INT(8, hal_can_recv(&id, out, 8));
  TEST_ASSERT_EQUAL_UINT32(can_simple_id(kCanCmdGetEncoder), id);
  TEST_ASSERT_EQUAL_UINT8(1, out[0]);
  TEST_ASSERT_EQUAL_UINT8(8, out[7]);
}

void test_gear_ratio_and_sign(void) {
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 1.0f, kEncoderGearRatio);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 8.0f, kGearboxRatio);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 1.0f, act_encoder_sign());
  const float turn = 6.28318530718f;
  feed(1.5f, 0.25f, 1000u);
  ActState st;
  TEST_ASSERT_TRUE(act_read(st));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.5f * turn, st.q_rad);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.25f * turn, st.qd_rad_s);

  act_set_encoder_map(8.0f, 1.0f);
  feed(8.0f, 8.0f, 2000u);
  TEST_ASSERT_TRUE(act_read(st));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, turn, st.q_rad);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, turn, st.qd_rad_s);

  act_set_encoder_map(1.0f, -1.0f);
  feed(0.5f, 0.5f, 3000u);
  TEST_ASSERT_TRUE(act_read(st));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, -0.5f * turn, st.q_rad);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, -0.5f * turn, st.qd_rad_s);

  uint8_t bad[8];
  const float inf = INFINITY;
  memcpy(bad, &inf, 4);
  memcpy(bad + 4, &inf, 4);
  TEST_ASSERT_FALSE(act_ingest(can_simple_id(kCanCmdGetEncoder), bad, 8, 4000u));
  TEST_ASSERT_FALSE(act_read(st));
}

void test_cmd_zero_disarmed_armed_stale(void) {
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));
  TEST_ASSERT_EQUAL_STRING("NOT_ZEROED", fault_name(FAULT_NOT_ZEROED));
  TEST_ASSERT_EQUAL_INT(ZERO_NO_FEEDBACK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 0)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());

  act_set_encoder_map(1.0f, 1.0f);
  feed(1.25f, 0.0f, 1000u);
  TEST_ASSERT_EQUAL_INT(ZERO_ARMED, static_cast<int>(act_cmd_zero(false, KIT_ELBOW, 1000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 1000u)));
  TEST_ASSERT_TRUE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(act_arm_fault()));
  ActState st;
  TEST_ASSERT_TRUE(act_read(st));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, st.q_rad);

  feed(2.25f, 1.0f, 5000u);
  TEST_ASSERT_TRUE(act_read(st));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 6.28318530718f, st.q_rad);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 6.28318530718f, st.qd_rad_s);

  TEST_ASSERT_EQUAL_INT(ZERO_STALE,
                        static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 5000u + 20000u)));
  // The previous zero is kept when the new capture is refused.
  TEST_ASSERT_TRUE(act_encoder_zeroed());
}

void test_zero_is_this_boot_only(void) {
  act_set_encoder_map(1.0f, 1.0f);
  feed(0.75f, 0.0f, 1000u);
  TEST_ASSERT_EQUAL_INT(ZERO_NO_KIT, static_cast<int>(act_cmd_zero(true, KIT_UNKNOWN, 1000u)));
  TEST_ASSERT_EQUAL_INT(ZERO_NO_KIT, static_cast<int>(act_cmd_zero(true, KIT_NO_KIT, 1000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());

  feed(0.75f, 1.0f, 2000u);
  TEST_ASSERT_EQUAL_INT(ZERO_MOVING, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 2000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());

  feed(0.75f, 0.0f, 3000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 3000u)));
  TEST_ASSERT_TRUE(act_encoder_zeroed());

  // Driver reinit keeps the zero taken on this boot.
  act_init();
  TEST_ASSERT_TRUE(act_encoder_zeroed());

  // A kit change drops it. Nothing is reloaded.
  act_bind_kit(KIT_KNEE);
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

  // A logic power-up (test reset) starts unzeroed.
  feed(0.2f, 0.0f, 4000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 4000u)));
  act_test_reset();
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

}

void test_inf_torque_is_zero(void) {
  TEST_ASSERT_TRUE(act_cmd_torque(INFINITY));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_last_tau_cmd());
  TEST_ASSERT_TRUE(act_cmd_torque(-INFINITY));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, act_last_tau_cmd());

  SafetyInput in = assist_in();
  in.tau_request_nm = INFINITY;
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, safety_evaluate(in).tau_final_nm);
  in.tau_request_nm = -INFINITY;
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, safety_evaluate(in).tau_final_nm);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, soft_wall_tau(INFINITY, 0.0f, 0.0f, 1.0f, 1.0f));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_link_classify_registers);
  RUN_TEST(test_tx_write_fail_latches);
  RUN_TEST(test_tx_overflow_latches);
  RUN_TEST(test_bus_off_latches);
  RUN_TEST(test_error_passive_with_pending_latches);
  RUN_TEST(test_urgent_zero_aborts_stale_tx);
  RUN_TEST(test_rx_rejects_extended_and_rtr);
  RUN_TEST(test_gear_ratio_and_sign);
  RUN_TEST(test_cmd_zero_disarmed_armed_stale);
  RUN_TEST(test_zero_is_this_boot_only);
  RUN_TEST(test_inf_torque_is_zero);
  return UNITY_END();
}
