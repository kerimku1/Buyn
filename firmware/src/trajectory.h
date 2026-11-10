#pragma once
// Minimum-jerk position/velocity from q0 to qf over duration T (REQ-06).
//
//   s = t / T, clamped to [0, 1]
//   q(t)  = q0 + (qf - q0) * (10 s^3 - 15 s^4 + 6 s^5)
//   qd(t) = (qf - q0) / T * (30 s^2 - 60 s^3 + 30 s^4)
//   peak |qd| = kMinJerkPeakFactor * |qf - q0| / T
//
// 90 deg in 1.5 s peaks at about 1.96 rad/s, under the 2.0 rad/s cap.
// Units are radians, rad/s, and seconds. No heap, no delay.

// Max of (30s^2 - 60s^3 + 30s^4) on [0, 1]. REQ-06.
constexpr float kMinJerkPeakFactor = 1.875f;

struct TrajSample {
  float q;
  float qd;
};

// T <= 0 is rejected: the sample stays at q0 with zero velocity.
TrajSample traj_eval(float q0, float qf, float T, float t);

// Analytic peak speed, rad/s. 0 if T <= 0.
float traj_peak_speed(float q0, float qf, float T);
