#pragma once
// EMG acquisition interface (S2, week 3–4). The detector is not implemented.
// MyoWare ENV is already rectified. Processing, once filled in:
//   sample A0 at 1 kHz, 12-bit (REQ-08, REQ-09)
//   smooth ~50 ms, calibrate via CAL START, debounce effort >= 30 ms on
//   and >= 100 ms off, reject a calibration if mvc - rest < 0.3 V
// Quality faults (saturation, flatline) become EMG_BAD. This stub only
// converts the ENV counts to volts and never reports effort.

#include <stdint.h>

struct EmgOutput {
  uint16_t raw_counts;  // optional A2 sample, 12-bit (IF-04)
  float env_v;          // A0 volts
  float env_f;          // smoothed envelope, volts
  float thr_on;         // onset threshold, volts
  bool effort;
  bool cal_ok;
  bool quality_bad;
};

EmgOutput emg_update(uint16_t env_counts, uint16_t raw_counts, float dt_s);
