#include <unity.h>

#include "config.h"
#include "trajectory.h"

void setUp(void) {}
void tearDown(void) {}

void test_endpoints_and_outside_interval(void) {
  const float q0 = 0.3f;
  const float qf = 1.1f;
  const float T = 1.5f;

  const TrajSample a = traj_eval(q0, qf, T, 0.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, q0, a.q);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, a.qd);

  const TrajSample b = traj_eval(q0, qf, T, T);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, qf, b.q);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, b.qd);

  const TrajSample before = traj_eval(q0, qf, T, -0.2f);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, q0, before.q);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, before.qd);

  const TrajSample after = traj_eval(q0, qf, T, 9.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, qf, after.q);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, after.qd);

  const TrajSample bad = traj_eval(q0, qf, 0.0f, 0.4f);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, q0, bad.q);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, bad.qd);
  TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, traj_peak_speed(q0, qf, 0.0f));
}

void test_monotonic_both_directions(void) {
  const float T = 1.5f;
  float prev = traj_eval(0.1f, 1.2f, T, 0.0f).q;
  for (int i = 1; i <= 100; ++i) {
    const float q = traj_eval(0.1f, 1.2f, T, T * static_cast<float>(i) / 100.0f).q;
    TEST_ASSERT_TRUE(q + 1e-5f >= prev);
    prev = q;
  }
  prev = traj_eval(1.2f, 0.1f, T, 0.0f).q;
  for (int i = 1; i <= 100; ++i) {
    const float q = traj_eval(1.2f, 0.1f, T, T * static_cast<float>(i) / 100.0f).q;
    TEST_ASSERT_TRUE(q <= prev + 1e-5f);
    prev = q;
  }
}

void test_peak_velocity_is_1_875_dq_over_T(void) {
  const float q0 = 0.2f;
  const float qf = 1.7f;
  const float T = 2.0f;
  const float expected = kMinJerkPeakFactor * (qf - q0) / T;
  const TrajSample mid = traj_eval(q0, qf, T, T * 0.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, expected, mid.qd);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, expected, traj_peak_speed(q0, qf, T));

  float peak = 0.0f;
  for (int i = 0; i <= 200; ++i) {
    const float qd = traj_eval(q0, qf, T, T * static_cast<float>(i) / 200.0f).qd;
    if (qd > peak) peak = qd;
  }
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, expected, peak);

  const TrajSample down = traj_eval(1.0f, 0.0f, 2.0f, 1.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, -kMinJerkPeakFactor * 0.5f, down.qd);
}

// REQ-06: 90 deg in 1.5 s peaks near 1.96 rad/s, under 2.0.
void test_req06_ninety_deg_in_1_5_s(void) {
  const float qf = deg_to_rad(90.0f);
  const float peak = traj_peak_speed(0.0f, qf, 1.5f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, kMinJerkPeakFactor * qf / 1.5f, peak);
  TEST_ASSERT_TRUE(peak < 2.0f);
  TEST_ASSERT_TRUE(peak > 1.9f);
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_endpoints_and_outside_interval);
  RUN_TEST(test_monotonic_both_directions);
  RUN_TEST(test_peak_velocity_is_1_875_dq_over_T);
  RUN_TEST(test_req06_ninety_deg_in_1_5_s);
  return UNITY_END();
}
