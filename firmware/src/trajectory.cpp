#include "trajectory.h"

namespace {

float shape_q(float s) {
  // 10 s^3 - 15 s^4 + 6 s^5
  const float s2 = s * s;
  const float s3 = s2 * s;
  const float s4 = s3 * s;
  const float s5 = s4 * s;
  return 10.0f * s3 - 15.0f * s4 + 6.0f * s5;
}

float shape_qd(float s) {
  // 30 s^2 - 60 s^3 + 30 s^4
  const float s2 = s * s;
  const float s3 = s2 * s;
  const float s4 = s3 * s;
  return 30.0f * s2 - 60.0f * s3 + 30.0f * s4;
}

}  // namespace

TrajSample traj_eval(float q0, float qf, float T, float t) {
  TrajSample out;
  out.q = q0;
  out.qd = 0.0f;
  if (!(T > 0.0f)) return out;
  if (t <= 0.0f) return out;
  if (t >= T) {
    out.q = qf;
    out.qd = 0.0f;
    return out;
  }
  const float s = t / T;
  const float dq = qf - q0;
  out.q = q0 + dq * shape_q(s);
  out.qd = (dq / T) * shape_qd(s);
  return out;
}

float traj_peak_speed(float q0, float qf, float T) {
  if (!(T > 0.0f)) return 0.0f;
  float dq = qf - q0;
  if (dq < 0.0f) dq = -dq;
  return kMinJerkPeakFactor * dq / T;
}
