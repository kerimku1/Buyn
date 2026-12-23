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
  safety_reset_kill_edge();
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
  // Error-passive (FLTCONF 01), ACKERR, or TEC >= 128, and a frame still out.
  TEST_ASSERT_EQUAL_INT(4, can_link_classify(0x10u, 0u, 1, 0, 16, 1));
  TEST_ASSERT_EQUAL_INT(4, can_link_classify(0x2000u, 0u, 1, 0, 16, 1));
  TEST_ASSERT_EQUAL_INT(4, can_link_classify(0u, 128u, 1, 0, 16, 1));
  // Error-passive with nothing pending is not a TX fault.
  TEST_ASSERT_EQUAL_INT(0, can_link_classify(0x10u, 128u, 1, 0, 16, 0));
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
  hal_test_set_tx_hold(true);
  uint8_t raw[8] = {};
  const int n = hal_test_tx_mailbox_n();
  for (int i = 0; i < n; ++i) {
    TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  }
  TEST_ASSERT_EQUAL_INT(n, hal_test_pending_tx());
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

void test_zero_boot_kit_stillness(void) {
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

  act_set_encoder_map(1.0f, 1.0f);
  feed(0.75f, 0.0f, 1000u);
  TEST_ASSERT_EQUAL_INT(ZERO_BAD_KIT, static_cast<int>(act_cmd_zero(true, KIT_NO_KIT, 1000u)));
  TEST_ASSERT_EQUAL_INT(ZERO_BAD_KIT, static_cast<int>(act_cmd_zero(true, KIT_UNKNOWN, 1000u)));
  TEST_ASSERT_EQUAL_INT(ZERO_BAD_KIT, static_cast<int>(act_cmd_zero(true, KIT_SHORT, 1000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

  // 0.02 rev/s is about 0.126 rad/s, above the 0.05 rad/s stillness gate.
  feed(0.75f, 0.02f, 2000u);
  TEST_ASSERT_EQUAL_INT(ZERO_MOVING, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 2000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());

  feed(0.75f, 0.0f, 3000u);
  TEST_ASSERT_EQUAL_INT(ZERO_ARMED, static_cast<int>(act_cmd_zero(false, KIT_ELBOW, 3000u)));
  TEST_ASSERT_EQUAL_INT(ZERO_STALE,
                        static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 3000u + 20000u)));
  TEST_ASSERT_FALSE(act_encoder_zeroed());

  feed(0.75f, 0.0f, 4000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 4000u)));
  TEST_ASSERT_TRUE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(act_arm_fault()));

  act_bind_kit(KIT_KNEE);
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));

  feed(0.2f, 0.0f, 5000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_KNEE, 5000u)));
  TEST_ASSERT_TRUE(act_encoder_zeroed());
  act_init();
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  act_bind_kit(KIT_KNEE);
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));
  act_bind_kit(KIT_ELBOW);
  TEST_ASSERT_FALSE(act_encoder_zeroed());
  TEST_ASSERT_EQUAL_INT(FAULT_NOT_ZEROED, static_cast<int>(act_arm_fault()));
}

static bool saw_id(uint32_t id) {
  for (int i = 0; i < hal_test_tx_count(); ++i) {
    if (hal_test_tx_id(i) == id) return true;
  }
  return false;
}

static void expect_inactive_mailboxes(void) {
  TEST_ASSERT_EQUAL_INT(0, hal_test_pending_tx());
  for (int i = 0; i < hal_test_tx_mailbox_n(); ++i) {
    TEST_ASSERT_EQUAL_INT(8, hal_test_tx_mailbox_code(i));
    TEST_ASSERT_FALSE(hal_test_tx_mailbox_iflag(i));
  }
}

void test_abort_only_on_kill_edge(void) {
  SafetyOutput kill = {};
  kill.motor_disable = true;
  kill.fault = FAULT_NONE;
  kill.tau_final_nm = 1.0f;
  safety_command(kill);
  TEST_ASSERT_EQUAL_INT(1, hal_test_abort_count());

  TEST_ASSERT_TRUE(hal_can_send_rtr(can_simple_id(kCanCmdBusVi)));
  const int rtr = hal_test_can_rtr_count();
  TEST_ASSERT_TRUE(saw_id(can_simple_id(kCanCmdBusVi)));

  safety_command(kill);
  safety_command(kill);
  TEST_ASSERT_EQUAL_INT(1, hal_test_abort_count());
  TEST_ASSERT_EQUAL_INT(rtr, hal_test_can_rtr_count());
  TEST_ASSERT_TRUE(saw_id(can_simple_id(kCanCmdBusVi)));
}

void test_noack_restore_sends_idle(void) {
  hal_test_set_ack(false);
  uint8_t raw[8] = {};
  const float stale = 1.25f;
  memcpy(raw, &stale, 4);
  TEST_ASSERT_FALSE(hal_can_send(can_simple_id(kCanCmdSetTorque), raw, 8));
  TEST_ASSERT_TRUE(hal_test_pending_tx() >= 1);
  for (int i = 0; i < hal_test_tx_mailbox_n(); ++i) {
    const int code = hal_test_tx_mailbox_code(i);
    TEST_ASSERT_TRUE(code == 8 || code == 12);
    TEST_ASSERT_FALSE(hal_test_tx_mailbox_iflag(i));
  }
  hal_can_abort_tx();
  expect_inactive_mailboxes();

  hal_test_set_ack(true);
  SafetyOutput kill = {};
  kill.motor_disable = true;
  kill.fault = FAULT_ESTOP;
  kill.tau_final_nm = stale;
  safety_command(kill);
  expect_inactive_mailboxes();
  TEST_ASSERT_EQUAL_INT(0, hal_can_link_fault());
  TEST_ASSERT_TRUE(saw_id(can_simple_id(kCanCmdSetTorque)));
  TEST_ASSERT_TRUE(saw_id(can_simple_id(kCanCmdSetAxisState)));
  bool saw_zero = false;
  for (int i = 0; i < hal_test_tx_count(); ++i) {
    if (hal_test_tx_id(i) != can_simple_id(kCanCmdSetTorque)) continue;
    float tau = 1.0f;
    uint8_t got[4];
    for (int b = 0; b < 4; ++b) got[b] = hal_test_tx_byte(i, b);
    memcpy(&tau, got, 4);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, tau);
    saw_zero = true;
  }
  TEST_ASSERT_TRUE(saw_zero);
  TEST_ASSERT_EQUAL_INT(0, act_nonzero_torque_cmd_count());
}

void test_error_passive_pending_latches(void) {
  hal_test_set_ack(false);
  TEST_ASSERT_FALSE(act_cmd_torque(0.4f));
  TEST_ASSERT_EQUAL_INT(4, act_tx_reason());
  TEST_ASSERT_TRUE(hal_test_pending_tx() >= 1);
  const SafetyOutput nak = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(nak.fault));
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, nak.tau_final_nm);

  hal_test_reset();
  act_test_reset();
  hal_test_set_tx_hold(true);
  hal_test_set_error_passive(true);
  TEST_ASSERT_FALSE(act_cmd_torque(0.3f));
  TEST_ASSERT_EQUAL_INT(4, act_tx_reason());
  const SafetyOutput passive = safety_evaluate(assist_in());
  TEST_ASSERT_EQUAL_INT(FAULT_CAN_TX, static_cast<int>(passive.fault));
}

static void expect_no_pending_nonzero_torque(void) {
  TEST_ASSERT_EQUAL_INT(0, hal_test_pending_tx());
  for (int i = 0; i < hal_test_tx_mailbox_n(); ++i) {
    TEST_ASSERT_EQUAL_INT(8, hal_test_tx_mailbox_code(i));
    TEST_ASSERT_FALSE(hal_test_tx_mailbox_iflag(i));
    if (hal_test_tx_mailbox_id(i) != can_simple_id(kCanCmdSetTorque)) continue;
    float tau = 1.0f;
    uint8_t raw[4];
    for (int b = 0; b < 4; ++b) raw[b] = hal_test_tx_mailbox_byte(i, b);
    memcpy(&tau, raw, 4);
    TEST_ASSERT_TRUE(tau == 0.0f);
  }
}

static void queue_nonzero_via_safety(void) {
  SafetyInput live_in = assist_in();
  live_in.tau_request_nm = 1.1f;
  live_in.tau_limit_nm = kMountTorqueCeilingNm;
  live_in.stage = STAGE_HUMAN_VOLUNTEER;
  SafetyOutput live = safety_evaluate(live_in);
  TEST_ASSERT_FALSE(live.motor_disable);
  TEST_ASSERT_TRUE(live.tau_final_nm > 0.0f);
  hal_can_set_tx_hold(true);
  safety_command(live);
  TEST_ASSERT_TRUE(hal_test_pending_tx() >= 1);
  bool saw_nonzero = false;
  for (int i = 0; i < hal_test_tx_mailbox_n(); ++i) {
    if (hal_test_tx_mailbox_code(i) != 12) continue;
    if (hal_test_tx_mailbox_id(i) != can_simple_id(kCanCmdSetTorque)) continue;
    float tau = 0.0f;
    uint8_t raw[4];
    for (int b = 0; b < 4; ++b) raw[b] = hal_test_tx_mailbox_byte(i, b);
    memcpy(&tau, raw, 4);
    if (tau != 0.0f) saw_nonzero = true;
  }
  TEST_ASSERT_TRUE(saw_nonzero);
}

void test_kill_edge_with_frames_pending(void) {
  queue_nonzero_via_safety();
  SafetyInput kill_in = assist_in();
  kill_in.estop_fault = true;
  const SafetyOutput killed = safety_evaluate(kill_in);
  TEST_ASSERT_TRUE(killed.motor_disable);
  TEST_ASSERT_TRUE(killed.tau_final_nm == 0.0f);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(killed.fault));
  safety_command(killed);
  TEST_ASSERT_TRUE(hal_test_abort_count() >= 1);
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);
  expect_no_pending_nonzero_torque();

  // DISARM / IDLE kill, again with a nonzero frame queued through safety_command.
  safety_reset_kill_edge();
  hal_test_reset();
  act_test_reset();
  queue_nonzero_via_safety();
  SafetyInput idle = assist_in();
  idle.state = STATE_IDLE;
  const SafetyOutput disarmed = safety_evaluate(idle);
  TEST_ASSERT_TRUE(disarmed.motor_disable);
  safety_command(disarmed);
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);
  expect_no_pending_nonzero_torque();
}

void test_estop_kill_beats_rx_loss_while_feedback_held(void) {
  // Emulator keeps 0x009 fresh. TX_HOLD does not stop RX. After 30 ms the
  // link is still up, then e-stop latches ESTOP, not CAN_TIMEOUT.
  feed(0.0f, 0.0f, 1000u);
  act_set_expecting(true, 1000u);
  act_note_time(1000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 1000u)));

  SafetyInput armed = assist_in();
  armed.state = STATE_ARMED;
  armed.stage = STAGE_RIG_BRINGUP;
  armed.feedback_valid = true;
  armed.can_expecting = true;
  armed.feedback_age_ms = 0.0f;
  SafetyOutput live = safety_evaluate(armed);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(live.fault));
  TEST_ASSERT_FALSE(live.motor_disable);
  safety_command(live);

  hal_can_set_tx_hold(true);
  live.tau_final_nm = 0.0f;
  live.tau_cap_nm = kRigTorqueHoldNm;
  live.rig_stage = true;
  safety_command(live);
  TEST_ASSERT_TRUE(hal_test_pending_tx() >= 1);

  feed(0.0f, 0.0f, 31000u);
  act_note_time(31000u);
  TEST_ASSERT_FALSE(act_link_lost());
  armed.feedback_age_ms = act_feedback_age_ms();
  armed.can_timeout = act_link_lost();
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(safety_evaluate(armed).fault));

  armed.estop_fault = true;
  const SafetyOutput killed = safety_evaluate(armed);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(killed.fault));
  TEST_ASSERT_TRUE(killed.tau_final_nm == 0.0f);
  safety_command(killed);
  TEST_ASSERT_EQUAL_INT(FAULT_ESTOP, static_cast<int>(killed.fault));
  TEST_ASSERT_TRUE(act_last_tau_cmd() == 0.0f);
  TEST_ASSERT_EQUAL_INT(0, hal_test_pending_tx());

  // Hold must survive more writes than there are mailboxes.
  safety_reset_kill_edge();
  hal_test_reset();
  act_test_reset();
  feed(0.0f, 0.0f, 1000u);
  TEST_ASSERT_EQUAL_INT(ZERO_OK, static_cast<int>(act_cmd_zero(true, KIT_ELBOW, 1000u)));
  armed.estop_fault = false;
  armed.can_timeout = false;
  armed.feedback_age_ms = 0.0f;
  live = safety_evaluate(armed);
  TEST_ASSERT_FALSE(live.motor_disable);
  safety_command(live);
  hal_can_set_tx_hold(true);
  const int nmb = hal_test_tx_mailbox_n();
  for (int i = 0; i < nmb; ++i) safety_command(live);
  TEST_ASSERT_EQUAL_INT(nmb, hal_test_pending_tx());
  TEST_ASSERT_EQUAL_INT(0, hal_can_link_fault());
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
  RUN_TEST(test_urgent_zero_aborts_stale_tx);
  RUN_TEST(test_abort_only_on_kill_edge);
  RUN_TEST(test_noack_restore_sends_idle);
  RUN_TEST(test_error_passive_pending_latches);
  RUN_TEST(test_rx_rejects_extended_and_rtr);
  RUN_TEST(test_gear_ratio_and_sign);
  RUN_TEST(test_cmd_zero_disarmed_armed_stale);
  RUN_TEST(test_zero_boot_kit_stillness);
  RUN_TEST(test_kill_edge_with_frames_pending);
  RUN_TEST(test_estop_kill_beats_rx_loss_while_feedback_held);
  RUN_TEST(test_inf_torque_is_zero);
  return UNITY_END();
}
