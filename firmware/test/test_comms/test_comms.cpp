#include <unity.h>

#include "comms.h"

#include <string.h>

void setUp(void) {}
void tearDown(void) {}

static int commas(const char* s) {
  int n = 0;
  for (; s && *s; ++s) {
    if (*s == ',') ++n;
  }
  return n;
}

void test_log_header_is_d005(void) {
  TEST_ASSERT_EQUAL_STRING(
      "t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,"
      "torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault",
      comms_log_header());
  TEST_ASSERT_EQUAL_INT(14, commas(comms_log_header()));
}

void test_log_line_fields(void) {
  LogFrame frame;
  frame.t_ms = 1500;
  frame.state = STATE_IDLE;
  frame.kit = KIT_ELBOW;
  frame.angle_deg = 10.0f;
  frame.vel_dps = -1.5f;
  frame.q_des_deg = 12.25f;
  frame.torque_cmd_nm = 1.5f;
  frame.torque_est_nm = 1.25f;
  frame.emg_raw = 2048;
  frame.emg_env = 0.25f;
  frame.emg_thr = 0.5f;
  frame.effort = 1;
  frame.vbus_v = 0.0f;
  frame.ibus_a = 0.0f;
  frame.fault = FAULT_NONE;

  char buf[192];
  TEST_ASSERT_TRUE(comms_format_log(frame, buf, static_cast<int>(sizeof buf)));
  TEST_ASSERT_EQUAL_STRING(
      "1500,IDLE,elbow,10.00,12.25,-1.50,1.500,1.250,2048,0.250,0.500,1,0.000,0.000,none", buf);
  TEST_ASSERT_EQUAL_INT(14, commas(buf));

  struct {
    char buf[8];
    char guard;
  } tiny;
  tiny.guard = 0x5a;
  TEST_ASSERT_FALSE(comms_format_log(frame, tiny.buf, 8));
  TEST_ASSERT_EQUAL_HEX8(0x5a, tiny.guard);
}

static void expect_cmd(const char* line, int id, bool ok) {
  const ParsedCmd cmd = comms_parse(line);
  TEST_ASSERT_EQUAL_INT(id, static_cast<int>(cmd.id));
  TEST_ASSERT_EQUAL_INT(ok ? 1 : 0, cmd.ok ? 1 : 0);
}

void test_if08_commands(void) {
  expect_cmd("HELP", CMD_HELP, true);
  expect_cmd("  STATUS  ", CMD_STATUS, true);
  expect_cmd("LOG ON", CMD_LOG_ON, true);
  expect_cmd("LOG OFF", CMD_LOG_OFF, true);
  expect_cmd("CAL START", CMD_CAL_START, true);
  expect_cmd("ARM", CMD_ARM, true);
  expect_cmd("DISARM", CMD_DISARM, true);
  expect_cmd("RESET", CMD_RESET, true);
  expect_cmd("ZERO", CMD_ZERO, true);
  expect_cmd("", CMD_NONE, false);
  expect_cmd("help", CMD_UNKNOWN, false);
  expect_cmd("NOPE", CMD_UNKNOWN, false);

  ParsedCmd cmd = comms_parse("SET TARGET 30.5");
  TEST_ASSERT_EQUAL_INT(CMD_SET_TARGET, static_cast<int>(cmd.id));
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 30.5f, cmd.number);

  cmd = comms_parse("SET TARGET -5");
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, -5.0f, cmd.number);

  cmd = comms_parse("SET TARGET");
  TEST_ASSERT_EQUAL_INT(CMD_SET_TARGET, static_cast<int>(cmd.id));
  TEST_ASSERT_FALSE(cmd.ok);

  cmd = comms_parse("SET TIME 1.5");
  TEST_ASSERT_EQUAL_INT(CMD_SET_TIME, static_cast<int>(cmd.id));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.5f, cmd.number);

  cmd = comms_parse("SET HOLD 3");
  TEST_ASSERT_EQUAL_INT(CMD_SET_HOLD, static_cast<int>(cmd.id));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 3.0f, cmd.number);

  cmd = comms_parse("SET LIMIT TAU 2");
  TEST_ASSERT_EQUAL_INT(CMD_SET_LIMIT_TAU, static_cast<int>(cmd.id));
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, cmd.number);

  cmd = comms_parse("SET LIMIT 2");
  TEST_ASSERT_EQUAL_INT(CMD_UNKNOWN, static_cast<int>(cmd.id));

  cmd = comms_parse("SET STAGE HUMAN_VOLUNTEER");
  TEST_ASSERT_EQUAL_INT(CMD_SET_STAGE, static_cast<int>(cmd.id));
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(STAGE_HUMAN_VOLUNTEER, static_cast<int>(cmd.stage));

  cmd = comms_parse("SET STAGE RIG_FULL");
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_FULL, static_cast<int>(cmd.stage));

  cmd = comms_parse("SET STAGE NOPE");
  TEST_ASSERT_EQUAL_INT(CMD_SET_STAGE, static_cast<int>(cmd.id));
  TEST_ASSERT_FALSE(cmd.ok);

  const char* injects[] = {"CAN_TIMEOUT", "ANGLE", "OVERSPEED", "EMG_BAD", "KIT"};
  const int expect_inject[] = {INJECT_CAN_TIMEOUT, INJECT_ANGLE, INJECT_OVERSPEED,
                               INJECT_EMG_BAD, INJECT_KIT};
  for (int i = 0; i < 5; ++i) {
    char line[40];
    strcpy(line, "FAULT_INJECT ");
    strcat(line, injects[i]);
    cmd = comms_parse(line);
    TEST_ASSERT_EQUAL_INT(CMD_FAULT_INJECT, static_cast<int>(cmd.id));
    TEST_ASSERT_TRUE(cmd.ok);
    TEST_ASSERT_EQUAL_INT(expect_inject[i], static_cast<int>(cmd.inject));
  }
  cmd = comms_parse("FAULT_INJECT NOPE");
  TEST_ASSERT_FALSE(cmd.ok);
  cmd = comms_parse("FAULT_INJECT TX_HOLD");
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(INJECT_TX_HOLD, static_cast<int>(cmd.inject));
#ifdef BUYN_ENABLE_FAULT_INJECT
  cmd = comms_parse("CAN MB");
  TEST_ASSERT_TRUE(cmd.ok);
  TEST_ASSERT_EQUAL_INT(CMD_CAN_MB, static_cast<int>(cmd.id));
#else
  cmd = comms_parse("CAN MB");
  TEST_ASSERT_FALSE(cmd.ok);
#endif
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_log_header_is_d005);
  RUN_TEST(test_log_line_fields);
  RUN_TEST(test_if08_commands);
  return UNITY_END();
}
