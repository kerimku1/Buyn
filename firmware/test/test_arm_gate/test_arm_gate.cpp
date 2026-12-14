#include <unity.h>

#include "actuator.h"
#include "arm_gate.h"
#include "comms.h"
#include "hal_test.h"
#include "safety.h"
#include "state_machine.h"

#include <math.h>
#include <string.h>

void setUp(void) { hal_test_reset(); }
void tearDown(void) {}

static void hb(ArmGate* g, uint32_t t) {
  uint8_t d[8] = {};
  arm_gate_ingest(g, kCanCmdHeartbeat, d, 8, t);
}

static void bus(ArmGate* g, float v, float i, uint32_t t) {
  uint8_t d[8];
  memcpy(d, &v, 4);
  memcpy(d + 4, &i, 4);
  arm_gate_ingest(g, can_simple_id(kCanCmdBusVi), d, 8, t);
}

static void beats(ArmGate* g, uint32_t t0, uint32_t t1) {
  for (uint32_t t = t0; t <= t1; t += 100000u) hb(g, t);
}

static void arm_ready(ArmGate* g, float vref) {
  arm_gate_init(g);
  hb(g, 0);
  g->hb_first_us = 0;
  bus(g, vref, 0.1f, 0);
  g->v_ref = vref;
  g->vref_have = true;
  g->bad_us = 0;
}

static int ms_to_trip(ArmGate* g, float v, float i) {
  for (int ms = 1; ms <= 100; ++ms) {
    const uint32_t now = static_cast<uint32_t>(ms) * 1000u;
    bus(g, v, i, now);
    const FaultCode f = arm_gate_step(g, now, true, 1.0f);
    if (f == FAULT_BYPASS_OPEN) return ms;
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(f));
  }
  return -1;
}

static void expect_trip(float v, float amps) {
  ArmGate g;
  arm_ready(&g, 24.0f);
  const int ms = ms_to_trip(&g, v, amps);
  TEST_ASSERT_TRUE(ms >= 20 && ms <= 100);
}

void test_holdoff_boundary_and_restart_after_silence(void) {
  ArmGate g;
  arm_gate_init(&g);
  beats(&g, 0, 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1490000u));
  TEST_ASSERT_EQUAL_INT(FAULT_ARM_HOLDOFF_PRECHARGE,
                        static_cast<int>(arm_gate_refuse(&g, 1490000u)));
  hb(&g, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1500000u));
  TEST_ASSERT_TRUE(arm_gate_refuse(&g, 1500000u) != FAULT_ARM_HOLDOFF_PRECHARGE);

  const uint32_t lost = 1500000u + kHeartbeatLossUs;
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, lost));
  beats(&g, lost, lost + 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, lost + 1490000u));
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, lost + 1500000u));
}

void test_vref_taken_only_after_holdoff(void) {
  ArmGate g;
  arm_gate_init(&g);
  beats(&g, 0, 1000000u);
  bus(&g, 10.0f, 0.2f, 1000000u);
  TEST_ASSERT_FALSE(arm_gate_capture_vref(&g, 1000000u));
  TEST_ASSERT_FALSE(g.vref_have);
  beats(&g, 1100000u, 1500000u);
  bus(&g, 24.0f, 0.2f, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_capture_vref(&g, 1500000u));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 24.0f, g.v_ref);
}

void test_bypass_open_trips_within_100ms(void) {
  // 10 ohm stuck-open. 0.5 A sags 5 V, so the >2 V term trips (I is not > 0.5).
  expect_trip(24.0f - 0.5f * 10.0f, 0.5f);
  expect_trip(24.0f - 2.0f * 10.0f, 2.0f);
  expect_trip(24.0f - 5.8f * 10.0f, 5.8f);
  expect_trip(24.0f - 1.9f, 0.6f);    // R > 3 ohm, sag <= 2 V
  expect_trip(24.0f - 2.1f, 0.2f);    // >2 V at low current
}

void test_closed_bypass_cable_drop_does_not_trip(void) {
  ArmGate g;
  arm_ready(&g, 24.0f);
  TEST_ASSERT_EQUAL_INT(-1, ms_to_trip(&g, 23.7f, 2.0f));
  arm_ready(&g, 24.0f);
  TEST_ASSERT_EQUAL_INT(-1, ms_to_trip(&g, 23.0f, 0.5f));
}

void test_stale_bus_refuses_arm_and_safes_when_armed(void) {
  ArmGate g;
  arm_gate_init(&g);
  beats(&g, 0, 1500000u);
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE, static_cast<int>(arm_gate_refuse(&g, 1500000u)));
  bus(&g, 24.0f, 0.2f, 1500000u);
  const uint32_t fresh = 1500000u + kBusStaleUs;
  hb(&g, fresh);
  TEST_ASSERT_TRUE(arm_gate_bus_fresh(&g, fresh));
  hb(&g, fresh + 1u);
  TEST_ASSERT_FALSE(arm_gate_bus_fresh(&g, fresh + 1u));
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE, static_cast<int>(arm_gate_refuse(&g, fresh + 1u)));
  g.vref_have = true;
  g.v_ref = 24.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE,
                        static_cast<int>(arm_gate_step(&g, fresh + 1u, true, 1.0f)));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_gate_step(&g, fresh + 1u, false, 1.0f)));

  SafetyInput in = {};
  in.other_fault = FAULT_BUS_STALE;
  in.state = STATE_ARMED;
  in.tau_request_nm = 2.0f;
  in.tau_limit_nm = 2.0f;
  const SafetyOutput out = safety_evaluate(in);
  SmInput sm = {};
  sm.fault = out.fault;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_ARMED, sm)));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, out.tau_final_nm);
  TEST_ASSERT_TRUE(out.motor_disable);
}

void test_limit_stub_and_set_limits_refused(void) {
  TEST_ASSERT_EQUAL_INT(LIMIT_UNVERIFIED, static_cast<int>(limit_readback_status()));
  ArmGate g;
  arm_gate_init(&g);
  beats(&g, 0, 1500000u);
  bus(&g, 24.0f, 0.1f, 1500000u);
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_UNVERIFIED, static_cast<int>(arm_gate_refuse(&g, 1500000u)));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_MISMATCH, static_cast<int>(fault_from_limit(LIMIT_MISMATCH)));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_NO_REPLY, static_cast<int>(fault_from_limit(LIMIT_NO_REPLY)));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(fault_from_limit(LIMIT_MATCH)));

  uint8_t payload[8] = {};
  TEST_ASSERT_EQUAL_INT(CAN_TX_REFUSED, static_cast<int>(can_simple_send(0x00F, payload, 8)));
  TEST_ASSERT_EQUAL_INT(CAN_TX_REFUSED,
                        static_cast<int>(can_simple_send((1u << 5) | 0x0Fu, payload, 8)));
  hal_can_send(0x00F, payload, 8);
  hal_can_send_rtr(0x0Fu);
  TEST_ASSERT_EQUAL_INT(0, hal_test_can_tx_count());
  TEST_ASSERT_EQUAL_INT(0, hal_test_can_rtr_count());
  TEST_ASSERT_EQUAL_INT(CAN_TX_HAL_FAIL, static_cast<int>(can_simple_send(0x0D, payload, 8)));
  TEST_ASSERT_EQUAL_INT(1, hal_test_can_tx_count());
  TEST_ASSERT_EQUAL_INT(CAN_TX_HAL_FAIL, static_cast<int>(can_simple_request_bus()));
  TEST_ASSERT_EQUAL_INT(static_cast<int>(can_simple_id(kCanCmdBusVi)),
                        static_cast<int>(hal_test_last_rtr_id()));
  TEST_ASSERT_TRUE(kBusPollHz >= 50u);
}

void test_safe_torque_exactly_zero_and_log_tokens(void) {
  SafetyInput in = {};
  in.other_fault = FAULT_BYPASS_OPEN;
  in.state = STATE_ASSIST;
  in.tau_request_nm = 2.0f;
  in.tau_limit_nm = 2.0f;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(out.fault));
  TEST_ASSERT_EQUAL_FLOAT(0.0f, out.tau_final_nm);
  TEST_ASSERT_TRUE(out.motor_disable);
  safety_command(out);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, act_last_tau_cmd());
  TEST_ASSERT_FALSE(act_is_enabled());
  in.other_fault = FAULT_NONE;
  in.tau_request_nm = nanf("");
  TEST_ASSERT_EQUAL_FLOAT(0.0f, safety_evaluate(in).tau_final_nm);

  TEST_ASSERT_EQUAL_STRING("ARM_HOLDOFF_PRECHARGE", fault_name(FAULT_ARM_HOLDOFF_PRECHARGE));
  TEST_ASSERT_EQUAL_STRING("BYPASS_OPEN", fault_name(FAULT_BYPASS_OPEN));
  TEST_ASSERT_EQUAL_STRING("BUS_STALE", fault_name(FAULT_BUS_STALE));
  TEST_ASSERT_EQUAL_STRING("LIMIT_UNVERIFIED", fault_name(FAULT_LIMIT_UNVERIFIED));
  TEST_ASSERT_EQUAL_STRING("LIMIT_MISMATCH", fault_name(FAULT_LIMIT_MISMATCH));
  TEST_ASSERT_EQUAL_STRING("LIMIT_NO_REPLY", fault_name(FAULT_LIMIT_NO_REPLY));
  LogFrame frame = {};
  frame.state = STATE_FAULT;
  frame.kit = KIT_ELBOW;
  frame.fault = FAULT_BYPASS_OPEN;
  char line[192];
  TEST_ASSERT_TRUE(comms_format_log(frame, line, static_cast<int>(sizeof line)));
  TEST_ASSERT_NOT_NULL(strstr(line, "BYPASS_OPEN"));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_holdoff_boundary_and_restart_after_silence);
  RUN_TEST(test_vref_taken_only_after_holdoff);
  RUN_TEST(test_bypass_open_trips_within_100ms);
  RUN_TEST(test_closed_bypass_cable_drop_does_not_trip);
  RUN_TEST(test_stale_bus_refuses_arm_and_safes_when_armed);
  RUN_TEST(test_limit_stub_and_set_limits_refused);
  RUN_TEST(test_safe_torque_exactly_zero_and_log_tokens);
  return UNITY_END();
}
