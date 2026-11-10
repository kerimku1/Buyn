#include <unity.h>

#include "config.h"
#include "stage.h"
#include "trajectory.h"

void setUp(void) {}
void tearDown(void) {}

static void expect_tau(TestStage stage, int kit, float set_limit, float tau) {
  const MotionLimits lim = stage_limits(stage, static_cast<KitId>(kit), set_limit);
  TEST_ASSERT_TRUE(lim.motion_allowed);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, tau, lim.tau_nm);
}

void test_boot_stage_is_rig_bringup(void) {
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_BRINGUP, static_cast<int>(kBootTestStage));
}

// Effective torque is min(kit tau_max, stage cap, SET LIMIT).
void test_effective_torque_is_the_min(void) {
  const float open = kTauHardwarePeakNm;

  expect_tau(STAGE_RIG_BRINGUP, KIT_ELBOW, open, 2.0f);     // stage
  expect_tau(STAGE_RIG_BRINGUP, KIT_ELBOW, 1.0f, 1.0f);     // SET LIMIT
  expect_tau(STAGE_RIG_BRINGUP, KIT_KNEE, open, 2.0f);      // stage, not knee 16

  expect_tau(STAGE_RIG_FULL, KIT_ELBOW, open, 8.0f);        // kit
  expect_tau(STAGE_RIG_FULL, KIT_KNEE, open, 16.0f);        // kit
  expect_tau(STAGE_RIG_FULL, KIT_ELBOW, 3.0f, 3.0f);        // SET LIMIT

  expect_tau(STAGE_HUMAN_FIRST, KIT_ELBOW, open, 1.0f);     // stage
  expect_tau(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW, open, 3.0f); // stage, elbow
  expect_tau(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW, 1.0f, 1.0f); // SET LIMIT
}

void test_effective_omega_and_overspeed_ratio(void) {
  MotionLimits lim = stage_limits(STAGE_RIG_BRINGUP, KIT_ELBOW, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, lim.omega_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.6f, lim.overspeed_rad_s);

  lim = stage_limits(STAGE_RIG_FULL, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, lim.omega_rad_s);

  lim = stage_limits(STAGE_HUMAN_FIRST, KIT_ELBOW, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.5f, lim.omega_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, lim.overspeed_rad_s);

  lim = stage_limits(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.0f, lim.omega_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.3f, lim.overspeed_rad_s);
}

void test_knee_blocked_in_human_stages(void) {
  const TestStage human[] = {STAGE_HUMAN_FIRST, STAGE_HUMAN_VOLUNTEER};
  for (unsigned i = 0; i < 2; ++i) {
    TEST_ASSERT_TRUE(stage_blocks_motion(human[i], KIT_KNEE));
    const MotionLimits lim = stage_limits(human[i], KIT_KNEE, 22.0f);
    TEST_ASSERT_FALSE(lim.motion_allowed);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, lim.tau_nm);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, lim.omega_rad_s);
  }
  TEST_ASSERT_FALSE(stage_blocks_motion(STAGE_HUMAN_FIRST, KIT_ELBOW));
  TEST_ASSERT_FALSE(stage_blocks_motion(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW));
  TEST_ASSERT_FALSE(stage_blocks_motion(STAGE_RIG_FULL, KIT_KNEE));
  TEST_ASSERT_FALSE(stage_blocks_motion(STAGE_RIG_BRINGUP, KIT_KNEE));
  TEST_ASSERT_TRUE(stage_blocks_motion(STAGE_RIG_FULL, KIT_NO_KIT));
  TEST_ASSERT_TRUE(stage_blocks_motion(STAGE_RIG_BRINGUP, KIT_UNKNOWN));
}

void test_set_limit_can_only_lower(void) {
  float session = kTauHardwarePeakNm;
  TEST_ASSERT_TRUE(stage_try_lower_tau(&session, 2.0f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, session);
  TEST_ASSERT_FALSE(stage_try_lower_tau(&session, 3.0f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, session);
  TEST_ASSERT_FALSE(stage_try_lower_tau(&session, 2.0f));
  TEST_ASSERT_FALSE(stage_try_lower_tau(&session, -0.1f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, session);
  TEST_ASSERT_TRUE(stage_try_lower_tau(&session, 0.0f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, session);
}

void test_stage_change_only_in_idle(void) {
  TestStage stage = STAGE_RIG_BRINGUP;
  TEST_ASSERT_FALSE(stage_try_set(STATE_ARMED, STAGE_RIG_FULL, &stage));
  TEST_ASSERT_FALSE(stage_try_set(STATE_FAULT, STAGE_RIG_BRINGUP, &stage));
  TEST_ASSERT_FALSE(stage_try_set(STATE_ASSIST, STAGE_HUMAN_FIRST, &stage));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_BRINGUP, static_cast<int>(stage));

  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_RIG_FULL, &stage));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_FULL, static_cast<int>(stage));
  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_HUMAN_FIRST, &stage));
  TEST_ASSERT_EQUAL_INT(STAGE_HUMAN_FIRST, static_cast<int>(stage));
}

void test_move_time_clamp_respects_effective_omega(void) {
  const float dq = deg_to_rad(90.0f);

  // 1.5 s for 90 deg peaks under the rig cap, so the request stands.
  float T = stage_clamp_move_time(1.5f, dq, 2.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.5f, T);
  TEST_ASSERT_TRUE(traj_peak_speed(0.0f, dq, T) <= 2.0f + 1e-3f);

  // HUMAN_FIRST is 0.5 rad/s. 1.5 s is too fast, so T grows until the
  // peak sits on the cap: 1.875*|dq|/T == omega.
  T = stage_clamp_move_time(1.5f, dq, 0.5f);
  TEST_ASSERT_TRUE(T > 1.5f);
  const float t_min = kMinJerkPeakFactor * dq / 0.5f;
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, t_min, T);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 0.5f, traj_peak_speed(0.0f, dq, T));

  const TrajSample mid = traj_eval(0.0f, dq, T, T * 0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 0.5f, mid.qd);

  // Already slow enough: do not shorten.
  T = stage_clamp_move_time(30.0f, dq, 0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 30.0f, T);
  TEST_ASSERT_TRUE(traj_peak_speed(0.0f, dq, T) < 0.5f);

  // Extension (negative dq) uses the absolute move.
  T = stage_clamp_move_time(0.2f, -1.0f, 2.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kMinJerkPeakFactor * 1.0f / 2.0f, T);
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_boot_stage_is_rig_bringup);
  RUN_TEST(test_effective_torque_is_the_min);
  RUN_TEST(test_effective_omega_and_overspeed_ratio);
  RUN_TEST(test_knee_blocked_in_human_stages);
  RUN_TEST(test_set_limit_can_only_lower);
  RUN_TEST(test_stage_change_only_in_idle);
  RUN_TEST(test_move_time_clamp_respects_effective_omega);
  return UNITY_END();
}
