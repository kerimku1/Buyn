#include <unity.h>

#include "config.h"
#include "stage.h"
#include "trajectory.h"

#include <math.h>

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

  // D-030 / IF-06: kit tau_max and the mount ceiling are 3.0 N·m.
  // BUYN_RIG_HOLD_2NM keeps every rig stage at 2.0 N·m, even RIG_FULL
  // and even when SET LIMIT TAU is 3.0. Ceiling 3.0 still applies off-rig.
  TEST_ASSERT_TRUE(kRigTorqueHoldOn);
  expect_tau(STAGE_RIG_FULL, KIT_ELBOW, open, 2.0f);
  expect_tau(STAGE_RIG_FULL, KIT_KNEE, open, 2.0f);
  expect_tau(STAGE_RIG_FULL, KIT_ELBOW, 3.0f, 2.0f);
  expect_tau(STAGE_RIG_FULL, KIT_KNEE, 3.0f, 2.0f);
  expect_tau(STAGE_RIG_FULL, KIT_ELBOW, 2.0f, 2.0f);

  expect_tau(STAGE_HUMAN_FIRST, KIT_ELBOW, open, 1.0f);     // stage
  expect_tau(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW, open, 3.0f); // ceiling applies off-rig
  expect_tau(STAGE_HUMAN_VOLUNTEER, KIT_ELBOW, 1.0f, 1.0f); // SET LIMIT
}

void test_effective_omega_and_overspeed_ratio(void) {
  MotionLimits lim = stage_limits(STAGE_RIG_BRINGUP, KIT_ELBOW, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, lim.omega_rad_s);
  // min(1.3 * 2.0, 2.0) = 2.0. A 2.6 rad/s trip would miss REQ-06.
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, lim.overspeed_rad_s);

  lim = stage_limits(STAGE_RIG_FULL, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, lim.omega_rad_s);
  // D-024: knee rig OVERSPEED is 0.65, not the 2.0 stage cap.
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, lim.overspeed_rad_s);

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
  TEST_ASSERT_FALSE(stage_try_set(STATE_ARMED, STAGE_RIG_FULL, &stage, true));
  TEST_ASSERT_FALSE(stage_try_set(STATE_FAULT, STAGE_RIG_BRINGUP, &stage, true));
  TEST_ASSERT_FALSE(stage_try_set(STATE_ASSIST, STAGE_HUMAN_FIRST, &stage, true));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_BRINGUP, static_cast<int>(stage));

  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_RIG_FULL, &stage, true));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_FULL, static_cast<int>(stage));
  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_HUMAN_FIRST, &stage, true));
  TEST_ASSERT_EQUAL_INT(STAGE_HUMAN_FIRST, static_cast<int>(stage));
}

// Both flag states. The default native build must leave the flag unset.
void test_human_stages_locked_unless_flag(void) {
  TEST_ASSERT_FALSE(human_stages_compiled());

  TestStage stage = STAGE_RIG_BRINGUP;
  TEST_ASSERT_FALSE(stage_try_set(STATE_IDLE, STAGE_HUMAN_FIRST, &stage, false));
  TEST_ASSERT_FALSE(stage_try_set(STATE_IDLE, STAGE_HUMAN_VOLUNTEER, &stage, false));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_BRINGUP, static_cast<int>(stage));
  TEST_ASSERT_EQUAL_STRING("ERR human stage locked",
                           stage_command_result(STATE_IDLE, STAGE_HUMAN_FIRST, false));
  TEST_ASSERT_EQUAL_STRING("ERR human stage locked",
                           stage_command_result(STATE_IDLE, STAGE_HUMAN_VOLUNTEER, false));

  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_RIG_FULL, &stage, false));
  TEST_ASSERT_EQUAL_INT(STAGE_RIG_FULL, static_cast<int>(stage));

  stage = STAGE_RIG_BRINGUP;
  TEST_ASSERT_TRUE(stage_try_set(STATE_IDLE, STAGE_HUMAN_FIRST, &stage, true));
  TEST_ASSERT_EQUAL_INT(STAGE_HUMAN_FIRST, static_cast<int>(stage));
  TEST_ASSERT_TRUE(stage_command_result(STATE_IDLE, STAGE_HUMAN_VOLUNTEER, true) == nullptr);
  TEST_ASSERT_EQUAL_STRING("ERR stage only in IDLE",
                           stage_command_result(STATE_ARMED, STAGE_HUMAN_FIRST, true));
}

// D-024. Start and every knee stage, including the rig, trip at 0.65.
// Command clamp is 0.585. The old 0.9 operating ceiling is not used.
void test_d015_knee_human_trip(void) {
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, kKneeHumanTripStartRadS);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, kKneeHumanTripCeilingRadS);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, kKneeHumanStageCeilingRadS);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.585f, kKneeCmdSpeedClampRadS);
  TEST_ASSERT_TRUE(kKneeCmdSpeedClampRadS < kKneeHumanStageCeilingRadS);

  const MotionLimits first = stage_limits(STAGE_HUMAN_FIRST, KIT_KNEE, 22.0f);
  TEST_ASSERT_FALSE(first.motion_allowed);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kKneeHumanTripStartRadS, first.overspeed_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, knee_human_overspeed_trip(kStageHumanFirstOmega));

  const MotionLimits vol = stage_limits(STAGE_HUMAN_VOLUNTEER, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kKneeHumanStageCeilingRadS, vol.overspeed_rad_s);
  TEST_ASSERT_TRUE(vol.overspeed_rad_s <= kKneeHumanStageCeilingRadS);
  TEST_ASSERT_TRUE(vol.overspeed_rad_s < kOverspeedRatio * kStageHumanVolunteerOmega);

  const MotionLimits rig = stage_limits(STAGE_RIG_FULL, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, rig.overspeed_rad_s);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 2.0f, rig.omega_rad_s);
  const MotionLimits bring = stage_limits(STAGE_RIG_BRINGUP, KIT_KNEE, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.65f, bring.overspeed_rad_s);

  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.50f, knee_clamp_cmd_speed(0.50f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.585f, knee_clamp_cmd_speed(0.585f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.585f, knee_clamp_cmd_speed(2.0f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, -0.585f, knee_clamp_cmd_speed(-1.0f));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, knee_clamp_cmd_speed(nanf("")));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, knee_clamp_cmd_speed(INFINITY));
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.0f, knee_clamp_cmd_speed(-INFINITY));
}

void test_move_time_clamp_respects_effective_omega(void) {
  const float dq = deg_to_rad(90.0f);
  // Rig trip is min(1.3*2, 2) = 2. Planned peak is 0.8*2 = 1.6 rad/s.
  const float rig_peak = kPlanPeakFraction * stage_overspeed_trip(2.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.6f, rig_peak);

  float T = stage_clamp_move_time(1.5f, dq, 2.0f);
  const float t_rig = kMinJerkPeakFactor * dq / rig_peak;
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, t_rig, T);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 1.6f, traj_peak_speed(0.0f, dq, T));

  // HUMAN_FIRST trip is 0.65. Planned peak is 0.8*0.65 = 0.52 rad/s.
  const float human_peak = kPlanPeakFraction * stage_overspeed_trip(0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.52f, human_peak);
  T = stage_clamp_move_time(1.5f, dq, 0.5f);
  TEST_ASSERT_TRUE(T > 1.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, kMinJerkPeakFactor * dq / human_peak, T);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, human_peak, traj_peak_speed(0.0f, dq, T));

  const TrajSample mid = traj_eval(0.0f, dq, T, T * 0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, human_peak, mid.qd);

  // Already slower than the planned cap: do not shorten.
  T = stage_clamp_move_time(30.0f, dq, 0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, 30.0f, T);
  TEST_ASSERT_TRUE(traj_peak_speed(0.0f, dq, T) < human_peak);

  // Extension (negative dq) uses the absolute move, against the 1.6 cap.
  T = stage_clamp_move_time(0.2f, -1.0f, 2.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, kMinJerkPeakFactor * 1.0f / rig_peak, T);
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
  RUN_TEST(test_human_stages_locked_unless_flag);
  RUN_TEST(test_d015_knee_human_trip);
  RUN_TEST(test_move_time_clamp_respects_effective_omega);
  return UNITY_END();
}
