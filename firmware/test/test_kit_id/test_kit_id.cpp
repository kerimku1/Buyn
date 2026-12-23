#include <unity.h>

#include "kit_params.h"

#include <math.h>
#include <stddef.h>

void setUp(void) {}
void tearDown(void) {}

static void expect_id(uint16_t adc, int expect) {
  TEST_ASSERT_EQUAL_INT(expect, static_cast<int>(kit_id_from_adc(adc)));
}

// Windows are closed on the +/-150 counts. NO_KIT is adc > 3900.
// KIT_SHORT is adc < 200. REQ-13, IF-03, QA-T-H04, QA-T-S05.
void test_kit_id_windows_and_edges(void) {
  expect_id(0, KIT_SHORT);
  expect_id(199, KIT_SHORT);
  expect_id(200, KIT_UNKNOWN);
  expect_id(1897, KIT_UNKNOWN);
  expect_id(1898, KIT_ELBOW);  // 2048 - 150
  expect_id(2048, KIT_ELBOW);
  expect_id(2198, KIT_ELBOW);  // 2048 + 150
  expect_id(2199, KIT_UNKNOWN);
  expect_id(2432, KIT_UNKNOWN);
  expect_id(2665, KIT_UNKNOWN);
  expect_id(2666, KIT_KNEE);  // 2816 - 150
  expect_id(2816, KIT_KNEE);
  expect_id(2966, KIT_KNEE);  // 2816 + 150
  expect_id(2967, KIT_UNKNOWN);
  expect_id(3900, KIT_UNKNOWN);
  expect_id(3901, KIT_NO_KIT);
  expect_id(4095, KIT_NO_KIT);
}

void test_kit_motion_and_change(void) {
  TEST_ASSERT_TRUE(kit_allows_motion(KIT_ELBOW));
  TEST_ASSERT_TRUE(kit_allows_motion(KIT_KNEE));
  TEST_ASSERT_FALSE(kit_allows_motion(KIT_NO_KIT));
  TEST_ASSERT_FALSE(kit_allows_motion(KIT_SHORT));
  TEST_ASSERT_FALSE(kit_allows_motion(KIT_UNKNOWN));
  TEST_ASSERT_TRUE(kit_id_changed(KIT_ELBOW, KIT_KNEE));
  TEST_ASSERT_TRUE(kit_id_changed(KIT_ELBOW, KIT_NO_KIT));
  TEST_ASSERT_FALSE(kit_id_changed(KIT_ELBOW, KIT_ELBOW));
}

static void expect_deg(float rad, float deg) {
  TEST_ASSERT_FLOAT_WITHIN(0.02f, deg, rad_to_deg(rad));
}

// REQ-10 / QA-T-S01 / D-016. Soft stops are exactly 5 deg inside the
// hard stops. ARCHITECTURE.md still says elbow 5..115 and knee 5..85.
void test_req10_soft_margin_inside_hard_stops(void) {
  expect_deg(kKitElbow.q_min, 0.0f);
  expect_deg(kKitElbow.q_max, 120.0f);
  expect_deg(kKitElbow.q_hard_min, -5.0f);
  expect_deg(kKitElbow.q_hard_max, 125.0f);
  expect_deg(kKitElbow.q_soft_min, 0.0f);
  expect_deg(kKitElbow.q_soft_max, 120.0f);

  expect_deg(kKitKnee.q_min, 0.0f);
  expect_deg(kKitKnee.q_max, 90.0f);
  expect_deg(kKitKnee.q_hard_min, 0.0f);
  expect_deg(kKitKnee.q_hard_max, 95.0f);
  expect_deg(kKitKnee.q_soft_min, 5.0f);
  expect_deg(kKitKnee.q_soft_max, 90.0f);

  const KitParams* kits[] = {&kKitElbow, &kKitKnee};
  for (size_t i = 0; i < 2; ++i) {
    const float min_margin = rad_to_deg(kits[i]->q_soft_min - kits[i]->q_hard_min);
    const float max_margin = rad_to_deg(kits[i]->q_hard_max - kits[i]->q_soft_max);
    // >= so a margin of exactly 5 deg passes (D-008 knee extension).
    TEST_ASSERT_TRUE(min_margin >= 5.0f - 1e-3f);
    TEST_ASSERT_TRUE(max_margin >= 5.0f - 1e-3f);
  }

  // D-008 provisional: extension hard stop 0 deg, soft 5 deg. The integer
  // margin is exactly 5, so the check is >= and a strict > would fail.
  const int knee_ext = kKneeSoftMinDeg - kKneeHardMinDeg;
  TEST_ASSERT_EQUAL_INT(0, kKneeHardMinDeg);
  TEST_ASSERT_EQUAL_INT(5, knee_ext);
  TEST_ASSERT_TRUE(knee_ext >= 5);
  TEST_ASSERT_EQUAL_INT(95, kKneeHardMaxDeg);
  TEST_ASSERT_EQUAL_INT(90, kKneeSoftMaxDeg);
  TEST_ASSERT_EQUAL_INT(5, kKneeHardMaxDeg - kKneeSoftMaxDeg);

  // D-016. Elbow hard stops stay -5/125. Soft is 0/120, margin exactly 5.
  const int elbow_ext = kElbowSoftMinDeg - kElbowHardMinDeg;
  const int elbow_flex = kElbowHardMaxDeg - kElbowSoftMaxDeg;
  TEST_ASSERT_EQUAL_INT(-5, kElbowHardMinDeg);
  TEST_ASSERT_EQUAL_INT(125, kElbowHardMaxDeg);
  TEST_ASSERT_EQUAL_INT(5, elbow_ext);
  TEST_ASSERT_EQUAL_INT(5, elbow_flex);
  TEST_ASSERT_TRUE(elbow_ext >= 5);
  TEST_ASSERT_TRUE(elbow_flex >= 5);

  // D-030 / IF-06. REQ-03/04 stay 8/16; this image holds both kits at 3.0.
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.0f, kKitElbow.tau_max);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.0f, kKitKnee.tau_max);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.03f, kKitElbow.mount_play_deg);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.03f, kKitKnee.mount_play_deg);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, kKitElbow.assist_ratio_max);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.6f, kKitKnee.assist_ratio_max);
}

void test_session_tau_cannot_exceed_kit_or_hardware(void) {
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 3.0f, kit_clamp_session_tau(100.0f, &kKitElbow));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 3.0f, kit_clamp_session_tau(100.0f, &kKitKnee));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.5f, kit_clamp_session_tau(1.5f, &kKitElbow));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, kit_clamp_session_tau(-1.0f, &kKitElbow));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, kit_clamp_session_tau(40.0f, nullptr));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, kit_clamp_session_tau(nanf(""), &kKitElbow));

  KitParams high = kKitElbow;
  high.tau_max = 8.0f;
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 3.0f, kit_clamp_session_tau(100.0f, &high));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&high)));

  KitParams ok = kKitElbow;
  ok.tau_max = 3.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(kit_arm_fault(&ok)));
  ok.tau_max = 1.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_NONE, static_cast<int>(kit_arm_fault(&ok)));

  KitParams zero = kKitElbow;
  zero.tau_max = 0.0f;
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&zero)));
  zero.tau_max = -0.1f;
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&zero)));
  zero.tau_max = nanf("");
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(&zero)));
  TEST_ASSERT_EQUAL_INT(FAULT_LIMIT_KIT, static_cast<int>(kit_arm_fault(nullptr)));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_kit_id_windows_and_edges);
  RUN_TEST(test_kit_motion_and_change);
  RUN_TEST(test_req10_soft_margin_inside_hard_stops);
  RUN_TEST(test_session_tau_cannot_exceed_kit_or_hardware);
  return UNITY_END();
}
