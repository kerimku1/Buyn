#include "emg.h"

#include "config.h"

EmgOutput emg_update(uint16_t env_counts, uint16_t raw_counts, float dt_s) {
  (void)dt_s;
  EmgOutput out;
  out.raw_counts = raw_counts;
  const float scale = kAdcVref / static_cast<float>(kAdcFullScale);
  out.env_v = static_cast<float>(env_counts) * scale;
  out.env_f = out.env_v;  // low-pass lands with the detector (W3)
  out.thr_on = 0.0f;
  out.effort = false;
  out.cal_ok = false;
  out.quality_bad = false;
  return out;
}
