#include <unity.h>

#include "actuator.h"
#include "arm_gate.h"
#include "comms.h"
#include "hal_test.h"
#include "kit_params.h"
#include "safety.h"
#include "state_machine.h"

#include <math.h>
#include <string.h>

void setUp(void) {
  hal_test_reset();
  limit_readback_test_inject(false, 0.0f);
}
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

// Heartbeats continue through the 1.5 s. A silent 1.5 s is a 150 ms loss.
static void expect_window_from(ArmGate* g, uint32_t anchor) {
  beats(g, anchor, anchor + 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(g, anchor + 1490000u));
  hb(g, anchor + 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(g, anchor + 1500000u));
}

static void arm_ready(ArmGate* g, float vref) {
  arm_gate_init(g);
  arm_gate_note_power(g, false, false, false, 0);
  hb(g, 0);
  g->holdoff_done = true;
  g->hb_since_restore = true;
  bus(g, vref, 0.10f, 0);
  TEST_ASSERT_TRUE(arm_gate_capture_vref(g, 0));
}

// Samples every 20 ms. Two bad samples trip; one does not.
static int ms_to_trip(ArmGate* g, float v, float i) {
  for (int ms = 1; ms <= 100; ++ms) {
    const uint32_t now = static_cast<uint32_t>(ms) * 1000u;
    if ((ms % 20) == 0) bus(g, v, i, now);
    const FaultCode f = arm_gate_step(g, now, true, 1.0f);
    if (f == FAULT_BYPASS_OPEN) return ms;
    TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(f));
  }
  return -1;
}

void test_holdoff_boundary_and_150ms_gap(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1490000u));
  TEST_ASSERT_EQUAL_INT(FAULT_ARM_HOLDOFF_PRECHARGE,
                        static_cast<int>(arm_gate_refuse(&g, 1490000u)));
  hb(&g, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1500000u));

  // 149 ms is not a loss. 150 ms is.
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1500000u + 149000u));
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1500000u + kHeartbeatLossUs));
  TEST_ASSERT_EQUAL_INT(FAULT_NO_HEARTBEAT,
                        static_cast<int>(arm_gate_refuse(&g, 1500000u + kHeartbeatLossUs)));
  const uint32_t lost = 1500000u + kHeartbeatLossUs;
  beats(&g, lost, lost + 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, lost + 1490000u));
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, lost + 1500000u));
}

void test_pin2_restarts_with_heartbeat_continuous(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 2000000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 2000000u));

  arm_gate_note_power(&g, true, false, false, 2000000u);
  for (uint32_t t = 2100000u; t <= 3000000u; t += 100000u) {
    hb(&g, t);
    arm_gate_note_power(&g, true, false, false, t);
    TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, t));
  }
  arm_gate_note_power(&g, false, false, false, 3000000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 3000000u));
  hb(&g, 3100000u);
  expect_window_from(&g, 3100000u);
}

void test_vbus_floor_restarts_holdoff(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1500000u);
  bus(&g, 24.0f, 0.10f, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1500000u));
  bus(&g, kVbusFloorV - 1.0f, 0.10f, 1600000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1600000u));
  bus(&g, 24.0f, 0.10f, 1700000u);
  hb(&g, 1800000u);
  expect_window_from(&g, 1800000u);
}

void test_pin6_phase2_only(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1500000u));
  arm_gate_note_power(&g, false, true, false, 1600000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, 1600000u));
  arm_gate_note_power(&g, false, true, true, 1700000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1700000u));
  TEST_ASSERT_FALSE(kPhase2CutFitted);
}

void test_vref_taken_only_after_holdoff(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1000000u);
  bus(&g, 22.0f, 0.2f, 1000000u);
  g.vref_have = true;
  g.v_ref = 99.0f;
  TEST_ASSERT_FALSE(arm_gate_capture_vref(&g, 1000000u));
  TEST_ASSERT_FALSE(g.vref_have);
  beats(&g, 1100000u, 1500000u);
  bus(&g, 24.0f, 0.2f, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_capture_vref(&g, 1500000u));
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 24.0f, g.v_ref);
}

void test_two_samples_and_physical_currents(void) {
  ArmGate g;
  // I_bus 0.30 A through 10 ohm is 3.0 V, the bench precondition. Above the 18 V floor.
  arm_ready(&g, 24.0f);
  const int sag3 = ms_to_trip(&g, 24.0f - 3.0f, 0.30f);
  TEST_ASSERT_TRUE(sag3 >= 40 && sag3 <= 100);
  // R path only: I > 0.5 A, R > 3 ohm, sag <= 2 V.
  arm_ready(&g, 24.0f);
  const int r_only = ms_to_trip(&g, 24.0f - 1.9f, 0.60f);
  TEST_ASSERT_TRUE(r_only >= 40 && r_only <= 100);
  arm_ready(&g, 24.0f);
  TEST_ASSERT_EQUAL_INT(-1, ms_to_trip(&g, 24.0f - 1.7f, 0.60f));
  arm_ready(&g, 24.0f);
  TEST_ASSERT_EQUAL_INT(-1, ms_to_trip(&g, 23.7f, 2.0f));

  // One lost reply: bad samples 20 ms and 60 ms apart. Trip at 60 ms, still <= 100.
  arm_ready(&g, 24.0f);
  bus(&g, 21.0f, 0.30f, 20000u);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_gate_step(&g, 20000u, true, 1.0f)));
  bus(&g, 21.0f, 0.30f, 60000u);
  TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(arm_gate_step(&g, 60000u, true, 1.0f)));
}

void test_phased_50hz_within_100ms(void) {
  int worst = 0;
  for (int phase = 0; phase < 20; ++phase) {
    ArmGate g;
    arm_ready(&g, 24.0f);
    int saw = -1;
    for (int ms = 1; ms <= 100; ++ms) {
      const uint32_t now = static_cast<uint32_t>(ms) * 1000u;
      if (ms >= phase && ((ms - phase) % 20) == 0) bus(&g, 21.0f, 0.30f, now);
      if (arm_gate_step(&g, now, true, 1.0f) == FAULT_BYPASS_OPEN) {
        saw = ms;
        break;
      }
    }
    TEST_ASSERT_TRUE(saw > 0 && saw <= 100);
    if (saw > worst) worst = saw;
  }
  TEST_ASSERT_TRUE(worst <= 60);
}

void test_stale_clears_and_safes(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  TEST_ASSERT_EQUAL_INT(FAULT_NO_HEARTBEAT, static_cast<int>(arm_gate_refuse(&g, 0)));
  beats(&g, 0, 1500000u);
  bus(&g, 24.0f, 0.2f, 1500000u);
  TEST_ASSERT_TRUE(arm_gate_bus_fresh(&g, 1500000u + kBusStaleUs));
  TEST_ASSERT_FALSE(arm_gate_bus_fresh(&g, 1500000u + kBusStaleUs + 1u));
  TEST_ASSERT_FALSE(g.bus_have);
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE,
                        static_cast<int>(arm_gate_refuse(&g, 1500000u + kBusStaleUs + 1u)));
  g.vref_have = true;
  g.v_ref = 24.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE, static_cast<int>(arm_gate_step(
                                              &g, 1500000u + kBusStaleUs + 1u, true, 1.0f)));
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
}

void test_rig_hold_limit_readback_inject(void) {
  TEST_ASSERT_TRUE(kRigTorqueHoldOn);
  TEST_ASSERT_EQUAL_INT(LIMIT_UNVERIFIED, static_cast<int>(limit_readback_status()));
  limit_readback_test_inject(true, 1.5f);
  TEST_ASSERT_EQUAL_INT(LIMIT_MISMATCH, static_cast<int>(limit_readback_status()));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_MISMATCH,
                        static_cast<int>(fault_from_limit(limit_readback_status())));
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1500000u);
  bus(&g, 24.0f, 0.10f, 1500000u);
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_MISMATCH, static_cast<int>(arm_gate_refuse(&g, 1500000u)));
  limit_readback_test_inject(true, 1.0f);
  TEST_ASSERT_EQUAL_INT(LIMIT_MATCH, static_cast<int>(limit_readback_status()));
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_gate_refuse(&g, 1500000u)));
  limit_readback_test_inject(true, 0.9f);
  TEST_ASSERT_EQUAL_INT(LIMIT_MATCH, static_cast<int>(limit_readback_status()));
  // Both kits. 0 A only lowers the stored limit, so it matches. Negative
  // and NaN fail closed.
  const KitId kits[] = {KIT_ELBOW, KIT_KNEE};
  for (unsigned i = 0; i < 2; ++i) {
    TEST_ASSERT_TRUE(kit_allows_motion(kits[i]));
    limit_readback_test_inject(true, 0.0f);
    TEST_ASSERT_EQUAL_INT(LIMIT_MATCH, static_cast<int>(limit_readback_status()));
    limit_readback_test_inject(true, -0.1f);
    TEST_ASSERT_EQUAL_INT(LIMIT_MISMATCH, static_cast<int>(limit_readback_status()));
    limit_readback_test_inject(true, nanf(""));
    TEST_ASSERT_EQUAL_INT(LIMIT_MISMATCH, static_cast<int>(limit_readback_status()));
    limit_readback_test_inject(true, 1.5f);
    TEST_ASSERT_EQUAL_INT(LIMIT_MISMATCH, static_cast<int>(limit_readback_status()));
    limit_readback_test_inject(true, 1.0f);
    TEST_ASSERT_EQUAL_INT(LIMIT_MATCH, static_cast<int>(limit_readback_status()));
  }
  limit_readback_test_inject(false, 0.0f);
  TEST_ASSERT_EQUAL_INT(LIMIT_UNVERIFIED, static_cast<int>(limit_readback_status()));
}

void test_positive_path_is_limit_unverified(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  beats(&g, 0, 1500000u);
  bus(&g, 24.0f, 0.10f, 1500000u);
  TEST_ASSERT_EQUAL_INT(LIMIT_UNVERIFIED, static_cast<int>(limit_readback_status()));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_UNVERIFIED, static_cast<int>(arm_gate_refuse(&g, 1500000u)));
  char line[48];
  TEST_ASSERT_TRUE(arm_format_refuse(FAULT_LIMIT_UNVERIFIED, line, 48));
  TEST_ASSERT_EQUAL_STRING("ERR ARM LIMIT_UNVERIFIED\n", line);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(fault_from_limit(LIMIT_MATCH)));
}

void test_reset_restarts_holdoff_and_needs_fresh_bus(void) {
  ArmGate g;
  arm_ready(&g, 24.0f);
  bus(&g, 21.0f, 0.30f, 20000u);
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(arm_gate_step(&g, 20000u, true, 1.0f)));
  bus(&g, 21.0f, 0.30f, 40000u);
  TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(arm_gate_step(&g, 40000u, true, 1.0f)));
  arm_gate_on_reset(&g, 50000u);
  TEST_ASSERT_FALSE(g.vref_have);
  TEST_ASSERT_FALSE(g.bus_have);
  hb(&g, 60000u);
  beats(&g, 160000u, 60000u + 1400000u);
  TEST_ASSERT_EQUAL_INT(FAULT_ARM_HOLDOFF_PRECHARGE,
                        static_cast<int>(arm_gate_refuse(&g, 60000u + 1490000u)));
  hb(&g, 60000u + 1500000u);
  TEST_ASSERT_EQUAL_INT(FAULT_BUS_STALE,
                        static_cast<int>(arm_gate_refuse(&g, 60000u + 1500000u)));
  bus(&g, 24.0f, 0.10f, 60000u + 1500000u);
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_UNVERIFIED,
                        static_cast<int>(arm_gate_refuse(&g, 60000u + 1500000u)));
}

void test_set_limits_and_foreign_node(void) {
  uint8_t payload[8] = {};
  TEST_ASSERT_EQUAL_INT(CAN_TX_REFUSED, static_cast<int>(can_simple_send(0x00F, payload, 8)));
  TEST_ASSERT_EQUAL_INT(CAN_TX_REFUSED,
                        static_cast<int>(can_simple_send((1u << 5) | 0x0Fu, payload, 8)));
  hal_can_send(0x00F, payload, 8);
  hal_can_send_rtr(0x0Fu);
  TEST_ASSERT_EQUAL_INT(0, hal_test_can_tx_count());
  TEST_ASSERT_EQUAL_INT(0, hal_test_can_rtr_count());
  ArmGate g;
  arm_gate_init(&g);
  TEST_ASSERT_FALSE(arm_gate_ingest(&g, (1u << 5) | kCanCmdHeartbeat, payload, 8, 0));
  TEST_ASSERT_FALSE(g.hb_have);
}

void test_bus_sag_does_not_fake_a_fresh_sample(void) {
  ArmGate g;
  arm_gate_init(&g);
  // No real 0x017. The inject must not clear BUS_STALE.
  arm_gate_inject_sag(&g, 1000u);
  TEST_ASSERT_FALSE(g.bus_have);
  TEST_ASSERT_FALSE(arm_gate_bus_fresh(&g, 1000u));
  TEST_ASSERT_TRUE(arm_gate_vbus(&g) != arm_gate_vbus(&g));

  // micros() wrap: a deadline just past the counter must not fire early,
  // and it must fire once the wrapped time reaches it.
  arm_gate_init(&g);
  const uint32_t t0 = 0xFFFFF000u;
  arm_gate_inject_sag(&g, t0);
  TEST_ASSERT_EQUAL_UINT8(1, g.sag_hold);
  arm_gate_step(&g, t0 + 0x100u, false, 1.0f);
  TEST_ASSERT_EQUAL_UINT8(1, g.sag_hold);
  const uint32_t due = t0 + (1000000u / kBusPollHz);
  arm_gate_step(&g, due, false, 1.0f);
  TEST_ASSERT_EQUAL_UINT8(0, g.sag_hold);
  TEST_ASSERT_FALSE(g.bus_have);
}

void test_inject_sag_does_not_enable(void) {
  ArmGate g;
  arm_ready(&g, 24.0f);
  act_test_reset();
  // One command holds two bad samples a poll period apart.
  arm_gate_inject_sag(&g, 1000u);
  FaultCode saw = FAULT_NONE;
  const uint32_t period = 1000000u / kBusPollHz;
  for (uint32_t t = 1000u; t <= 1000u + period; t += 1000u) {
    const FaultCode f = arm_gate_step(&g, t, true, 1.0f);
    if (f == FAULT_BYPASS_OPEN) saw = f;
  }
  TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(saw));
  TEST_ASSERT_FALSE(act_is_enabled());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, act_last_tau_cmd());
  TEST_ASSERT_EQUAL_INT(0, act_nonzero_torque_cmd_count());
}

void test_one_bus_sag_latches_bypass_open(void) {
  ArmGate g;
  arm_ready(&g, 24.0f);
  arm_gate_inject_sag(&g, 0);
  FaultCode saw = FAULT_NONE;
  const uint32_t period = 1000000u / kBusPollHz;
  for (uint32_t t = 0; t <= period + 1000u; t += 1000u) {
    // A live good 0x017 during the hold must not clear the streak.
    if (t == 5000u) bus(&g, 24.0f, 0.10f, t);
    const FaultCode f = arm_gate_step(&g, t, true, 1.0f);
    if (f != FAULT_NONE && f != FAULT_BYPASS_OPEN) {
      TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(f));
    }
    if (f == FAULT_BYPASS_OPEN) saw = f;
  }
  TEST_ASSERT_EQUAL_INT(FAULT_BYPASS_OPEN, static_cast<int>(saw));
  TEST_ASSERT_FALSE(act_is_enabled());
}

void test_holdoff_anchors_on_first_heartbeat_after_restore(void) {
  ArmGate g;
  arm_gate_init(&g);
  arm_gate_note_power(&g, false, false, false, 0);
  // Heartbeat inside the blocked window must not start the 1.5 s clock.
  arm_gate_note_power(&g, true, false, false, 100000u);
  hb(&g, 200000u);
  arm_gate_note_power(&g, true, false, false, 200000u);
  TEST_ASSERT_FALSE(g.hb_since_restore);
  arm_gate_note_power(&g, false, false, false, 300000u);
  TEST_ASSERT_FALSE(g.hb_since_restore);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 300000u));
  const uint32_t anchor = 400000u;
  hb(&g, anchor);
  TEST_ASSERT_TRUE(g.hb_since_restore);
  TEST_ASSERT_EQUAL_UINT32(anchor, g.hb_anchor_us);
  // Last beat 1.7 s. A clock anchored on the in-window beat (200 ms) would
  // already be clear at 1.75 s. The real anchor is 400 ms, so it is not.
  beats(&g, anchor + 100000u, 1700000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, 1750000u));
  beats(&g, 1800000u, anchor + 1400000u);
  TEST_ASSERT_FALSE(arm_gate_holdoff_clear(&g, anchor + 1490000u));
  hb(&g, anchor + 1500000u);
  TEST_ASSERT_TRUE(arm_gate_holdoff_clear(&g, anchor + 1500000u));
}

void test_set_limits_standard_and_extended(void) {
  TEST_ASSERT_TRUE(can_id_is_set_limits(0x00Fu));
  TEST_ASSERT_TRUE(hal_can_id_blocked(0x00Fu, false));
  TEST_ASSERT_TRUE(hal_can_id_blocked(0x00Fu, true));
  TEST_ASSERT_TRUE(can_id_is_set_limits((1u << 5) | 0x0Fu));
  TEST_ASSERT_TRUE(hal_can_id_blocked((1u << 5) | 0x0Fu, true));
  TEST_ASSERT_TRUE(hal_can_id_blocked(0x8000000Fu, true));
  TEST_ASSERT_FALSE(hal_can_id_blocked(0x00Eu, false));
  TEST_ASSERT_FALSE(hal_can_id_blocked(0x00Eu, true));
  TEST_ASSERT_FALSE(can_id_is_set_limits(can_simple_id(kCanCmdSetTorque)));
  TEST_ASSERT_FALSE(hal_can_id_blocked(can_simple_id(kCanCmdBusVi), false));

  uint8_t payload[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  hal_test_reset();
  TEST_ASSERT_FALSE(hal_can_send(0x00Fu, payload, 8));
  TEST_ASSERT_FALSE(hal_can_send_rtr(0x00Fu));
  TEST_ASSERT_FALSE(hal_can_send(0x8000000Fu, payload, 8));
  TEST_ASSERT_FALSE(hal_can_send((1u << 5) | 0x0Fu, payload, 8));
  TEST_ASSERT_EQUAL_INT(0, hal_test_can_tx_count());
  TEST_ASSERT_EQUAL_INT(0, hal_test_tx_count());
  TEST_ASSERT_TRUE(hal_can_send(can_simple_id(kCanCmdSetTorque), payload, 8));
  TEST_ASSERT_EQUAL_INT(1, hal_test_can_tx_count());
  TEST_ASSERT_EQUAL_UINT32(can_simple_id(kCanCmdSetTorque), hal_test_tx_id(0));
}

void test_stale_vbus_is_nan(void) {
  ArmGate g;
  arm_gate_init(&g);
  TEST_ASSERT_TRUE(arm_gate_vbus(&g) != arm_gate_vbus(&g));
  bus(&g, 24.0f, 0.2f, 0);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 24.0f, arm_gate_vbus(&g));
  arm_gate_note_power(&g, false, false, false, kBusStaleUs + 1u);
  TEST_ASSERT_FALSE(g.bus_have);
  TEST_ASSERT_TRUE(arm_gate_vbus(&g) != arm_gate_vbus(&g));
  LogFrame frame = {};
  frame.vbus_v = arm_gate_vbus(&g);
  frame.ibus_a = arm_gate_ibus(&g);
  frame.state = STATE_IDLE;
  frame.kit = KIT_ELBOW;
  frame.fault = FAULT_NONE;
  char line[192];
  TEST_ASSERT_TRUE(comms_format_log(frame, line, 192));
  TEST_ASSERT_NOT_NULL(strstr(line, "nan"));
}

void test_safe_torque_and_tokens(void) {
  SafetyInput in = {};
  in.other_fault = FAULT_BYPASS_OPEN;
  in.state = STATE_ASSIST;
  in.tau_request_nm = 2.0f;
  in.tau_limit_nm = 2.0f;
  SafetyOutput out = safety_evaluate(in);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, out.tau_final_nm);
  TEST_ASSERT_TRUE(out.motor_disable);
  safety_command(out);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, act_last_tau_cmd());
  TEST_ASSERT_FALSE(act_is_enabled());
  in.other_fault = FAULT_NONE;
  in.tau_request_nm = nanf("");
  TEST_ASSERT_EQUAL_FLOAT(0.0f, safety_evaluate(in).tau_final_nm);
  TEST_ASSERT_EQUAL_STRING("NO_HEARTBEAT", fault_name(FAULT_NO_HEARTBEAT));
  TEST_ASSERT_EQUAL_STRING("BYPASS_OPEN", fault_name(FAULT_BYPASS_OPEN));
  const ParsedCmd cmd = comms_parse("FAULT_INJECT BUS_SAG");
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(INJECT_BUS_SAG, static_cast<int>(cmd.inject));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_holdoff_boundary_and_150ms_gap);
  RUN_TEST(test_pin2_restarts_with_heartbeat_continuous);
  RUN_TEST(test_vbus_floor_restarts_holdoff);
  RUN_TEST(test_pin6_phase2_only);
  RUN_TEST(test_vref_taken_only_after_holdoff);
  RUN_TEST(test_two_samples_and_physical_currents);
  RUN_TEST(test_phased_50hz_within_100ms);
  RUN_TEST(test_stale_clears_and_safes);
  RUN_TEST(test_rig_hold_limit_readback_inject);
  RUN_TEST(test_positive_path_is_limit_unverified);
  RUN_TEST(test_reset_restarts_holdoff_and_needs_fresh_bus);
  RUN_TEST(test_set_limits_and_foreign_node);
  RUN_TEST(test_bus_sag_does_not_fake_a_fresh_sample);
  RUN_TEST(test_inject_sag_does_not_enable);
  RUN_TEST(test_one_bus_sag_latches_bypass_open);
  RUN_TEST(test_holdoff_anchors_on_first_heartbeat_after_restore);
  RUN_TEST(test_set_limits_standard_and_extended);
  RUN_TEST(test_stale_vbus_is_nan);
  RUN_TEST(test_safe_torque_and_tokens);
  return UNITY_END();
}
