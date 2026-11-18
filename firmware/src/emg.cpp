#include "emg.h"

#include "config.h"

#include <math.h>

// ENV is already rectified. Software envelope, role spec §6:
//   env_f += alpha * (env - env_f), alpha = dt / (RC + dt), RC = 1/(2*pi*fc)
// fc is kEmgFcHz (PROVISIONAL).

namespace {

// Nominal three 3 s MVC windows at 1 kHz, plus a little jitter room.
// Overflow rejects the calibration. No heap.
constexpr int kMvcCap = 9600;

enum Phase : uint8_t { PH_IDLE = 0, PH_REST, PH_MVC, PH_GAP };

float g_env_f = 0.0f;
bool g_seeded = false;
uint32_t g_flat_us = 0;
uint16_t g_flat_min = 0;
uint16_t g_flat_max = 0;
bool g_have_flat = false;
uint32_t g_sat_us = 0;
// Lead-off watch: the first ~500 ms after CAL START.
bool g_lead_open = false;
bool g_lead_have = false;
uint16_t g_lead_min = 0;
uint16_t g_lead_max = 0;
uint32_t g_lead_us = 0;

bool g_running = false;
Phase g_phase = PH_IDLE;
uint32_t g_phase_us = 0;
int g_mvc_index = 0;
bool g_overflow = false;
int g_rest_n = 0;
float g_rest_mean_acc = 0.0f;
float g_rest_m2 = 0.0f;
float g_mvc_samples[kMvcCap];
int g_mvc_n = 0;

bool g_cal_ok = false;
EmgCalState g_cal_state = EMG_CAL_NONE;
EmgReject g_reject = EMG_REJECT_NONE;
float g_thr_on = 0.0f;
float g_thr_off = 0.0f;
float g_rest_mean = 0.0f;
float g_rest_std = 0.0f;
float g_mvc = 0.0f;
bool g_effort = false;
uint32_t g_on_us = 0;
uint32_t g_off_us = 0;
bool g_finished_pulse = false;
EmgNote g_note = EMG_NOTE_NONE;

uint32_t dt_to_us(float dt_s) {
  if (!(dt_s > 0.0f)) return 0u;
  const float us = dt_s * 1000000.0f;
  if (!(us > 0.0f)) return 0u;
  if (us >= 1000000.0f) return 1000000u;
  return static_cast<uint32_t>(us + 0.5f);
}

float counts_to_v(uint16_t counts) {
  if (counts > kAdcFullScale) counts = kAdcFullScale;
  return static_cast<float>(counts) * (kAdcVref / static_cast<float>(kAdcFullScale));
}

void update_filter(float env_v, float dt_s) {
  // PROVISIONAL: the spec does not define the filter's initial state.
  // The first sample seeds env_f so boot does not ramp up from 0 V.
  if (!g_seeded) {
    g_env_f = env_v;
    g_seeded = true;
    return;
  }
  if (!(dt_s > 0.0f)) return;
  const float rc = 1.0f / (2.0f * kPi * kEmgFcHz);
  const float alpha = dt_s / (rc + dt_s);
  g_env_f += alpha * (env_v - g_env_f);
}

void note_flat_sample(uint16_t counts, uint32_t dt_us) {
  // PROVISIONAL (kEmgFlatCounts): max - min <= 1 count over the run.
  if (!g_have_flat) {
    g_flat_min = counts;
    g_flat_max = counts;
    g_have_flat = true;
    g_flat_us = 0;
    return;
  }
  const uint16_t mn = (counts < g_flat_min) ? counts : g_flat_min;
  const uint16_t mx = (counts > g_flat_max) ? counts : g_flat_max;
  if (static_cast<uint16_t>(mx - mn) <= kEmgFlatCounts) {
    g_flat_min = mn;
    g_flat_max = mx;
    if (g_flat_us <= kEmgFlatUs) g_flat_us += dt_us;
  } else {
    g_flat_min = counts;
    g_flat_max = counts;
    g_flat_us = 0;
  }
}

void update_quality(uint16_t env_counts, float env_v, uint32_t dt_us) {
  note_flat_sample(env_counts, dt_us);
  if (env_v >= kEmgSatV) {
    if (g_sat_us <= kEmgSatUs) g_sat_us += dt_us;
  } else {
    g_sat_us = 0;
  }
}

// True once the opening ~500 ms after CAL START has stayed within the
// flat band. A jump of 2 or more counts closes the watch: that lead is
// not dead, and the 2 s flatline check still applies later.
bool lead_off_flat(uint16_t counts, uint32_t dt_us) {
  if (!g_lead_open) return false;
  if (!g_lead_have) {
    g_lead_min = counts;
    g_lead_max = counts;
    g_lead_have = true;
    g_lead_us = dt_us;
  } else {
    const uint16_t mn = (counts < g_lead_min) ? counts : g_lead_min;
    const uint16_t mx = (counts > g_lead_max) ? counts : g_lead_max;
    if (static_cast<uint16_t>(mx - mn) <= kEmgFlatCounts) {
      g_lead_min = mn;
      g_lead_max = mx;
      g_lead_us += dt_us;
    } else {
      g_lead_open = false;
      return false;
    }
  }
  if (g_lead_us > kEmgSatUs) {
    g_lead_open = false;
    return true;
  }
  return false;
}

bool sat_tripped(void) { return g_sat_us > kEmgSatUs; }
bool flat_tripped(void) { return g_flat_us > kEmgFlatUs; }

void clear_acceptance(void) {
  g_cal_ok = false;
  g_thr_on = 0.0f;
  g_thr_off = 0.0f;
  g_rest_mean = 0.0f;
  g_rest_std = 0.0f;
  g_mvc = 0.0f;
  g_effort = false;
  g_on_us = 0;
  g_off_us = 0;
}

// Place the value that belongs at `nth` (sorted ascending). No heap.
void select_nth(float* a, int n, int nth) {
  if (n <= 1 || nth < 0 || nth >= n) return;
  int lo = 0;
  int hi = n - 1;
  while (lo < hi) {
    const int mid = lo + (hi - lo) / 2;
    const float swap = a[mid];
    a[mid] = a[hi];
    a[hi] = swap;
    const float pivot = a[hi];
    int i = lo;
    for (int j = lo; j < hi; ++j) {
      if (a[j] <= pivot) {
        const float tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
        ++i;
      }
    }
    a[hi] = a[i];
    a[i] = pivot;
    if (i == nth) return;
    if (i < nth) lo = i + 1;
    else hi = i - 1;
  }
}

float mean_top_fraction(void) {
  const int n = g_mvc_n;
  // PROVISIONAL: "top 10%" does not say how to round. Ceil, so the mean
  // covers at least a tenth. At 1 kHz and 3 x 3 s, N is 9000 and k is 900.
  int k = (n + 9) / 10;
  if (k < 1) k = 1;
  if (k > n) k = n;
  select_nth(g_mvc_samples, n, n - k);
  float sum = 0.0f;
  for (int i = n - k; i < n; ++i) sum += g_mvc_samples[i];
  return sum / static_cast<float>(k);
}

void fail_cal(EmgReject why) {
  g_running = false;
  g_phase = PH_IDLE;
  g_cal_ok = false;
  g_cal_state = EMG_CAL_BAD;
  g_reject = why;
  g_finished_pulse = true;
  g_thr_on = 0.0f;
  g_thr_off = 0.0f;
  g_rest_mean = 0.0f;
  g_rest_std = 0.0f;
  g_mvc = 0.0f;
  g_effort = false;
  g_on_us = 0;
  g_off_us = 0;
  if (why == EMG_REJECT_SATURATED) g_note = EMG_NOTE_BAD_SAT;
  else if (why == EMG_REJECT_FLAT) g_note = EMG_NOTE_BAD_FLAT;
  else if (why == EMG_REJECT_THR) g_note = EMG_NOTE_FAIL_THR;
  else g_note = EMG_NOTE_BAD_SPAN;
}

void finish_cal(void) {
  g_running = false;
  g_phase = PH_IDLE;
  g_finished_pulse = true;
  // PROVISIONAL: rest_std is the sample standard deviation (divide by
  // N-1). The spec names rest_std and not the estimator. At 5 s and
  // 1 kHz the difference versus /N is about 0.01%.
  if (g_overflow || g_rest_n < 2 || g_mvc_n < 1) {
    fail_cal(g_rest_n < 2 ? EMG_REJECT_FLAT : EMG_REJECT_SPAN);
    return;
  }
  const float std = sqrtf(g_rest_m2 / static_cast<float>(g_rest_n - 1));
  const float mvc = mean_top_fraction();
  const float rest = g_rest_mean_acc;
  g_rest_mean = rest;
  g_rest_std = std;
  g_mvc = mvc;
  if (mvc - rest < kEmgSpanRejectV) {
    g_cal_ok = false;
    g_cal_state = EMG_CAL_BAD;
    g_reject = EMG_REJECT_SPAN;
    g_thr_on = 0.0f;
    g_thr_off = 0.0f;
    g_note = EMG_NOTE_BAD_SPAN;
    g_effort = false;
    return;
  }
  const float span = mvc - rest;
  const float std_term = kEmgStdK * std;
  const float frac_term = kEmgOnFraction * span;
  const float rise = (std_term > frac_term) ? std_term : frac_term;
  g_thr_on = rest + rise;
  g_thr_off = rest + kEmgOffFraction * (g_thr_on - rest);
  // PROVISIONAL fraction kEmgThrOnMaxFrac. Compared to the MVC value
  // already used for the threshold (mean of the top 10%).
  if (g_thr_on >= kEmgThrOnMaxFrac * mvc) {
    g_cal_ok = false;
    g_cal_state = EMG_CAL_BAD;
    g_reject = EMG_REJECT_THR;
    g_note = EMG_NOTE_FAIL_THR;
    g_thr_on = 0.0f;
    g_thr_off = 0.0f;
    g_effort = false;
    return;
  }
  g_cal_ok = true;
  g_cal_state = EMG_CAL_OK;
  g_reject = EMG_REJECT_NONE;
  g_note = EMG_NOTE_OK;
}

void take_cal_sample(float env_f, uint32_t dt_us) {
  if (g_phase == PH_REST) {
    g_rest_n += 1;
    const float delta = env_f - g_rest_mean_acc;
    g_rest_mean_acc += delta / static_cast<float>(g_rest_n);
    g_rest_m2 += delta * (env_f - g_rest_mean_acc);
    g_phase_us += dt_us;
    if (g_phase_us >= kEmgRestUs) {
      g_phase = PH_MVC;
      g_phase_us = 0;
      g_mvc_index = 1;
      g_note = EMG_NOTE_MVC_1;
    }
    return;
  }
  if (g_phase == PH_MVC) {
    if (g_mvc_n < kMvcCap) g_mvc_samples[g_mvc_n++] = env_f;
    else g_overflow = true;
    g_phase_us += dt_us;
    if (g_phase_us >= kEmgMvcUs) {
      if (g_mvc_index >= kEmgMvcRepeats) finish_cal();
      else {
        g_phase = PH_GAP;
        g_phase_us = 0;
        g_note = EMG_NOTE_GAP;
      }
    }
    return;
  }
  if (g_phase == PH_GAP) {
    g_phase_us += dt_us;
    if (g_phase_us >= kEmgGapUs) {
      g_mvc_index += 1;
      g_phase = PH_MVC;
      g_phase_us = 0;
      g_note = (g_mvc_index == 2) ? EMG_NOTE_MVC_2 : EMG_NOTE_MVC_3;
    }
  }
}

void update_detection(uint32_t dt_us) {
  if (!g_cal_ok) {
    g_effort = false;
    g_on_us = 0;
    g_off_us = 0;
    return;
  }
  if (!g_effort) {
    g_off_us = 0;
    if (g_env_f > g_thr_on) {
      if (g_on_us <= kEmgOnUs) g_on_us += dt_us;
      if (g_on_us >= kEmgOnUs) g_effort = true;
    } else {
      g_on_us = 0;
    }
    return;
  }
  g_on_us = 0;
  if (g_env_f < g_thr_off) {
    if (g_off_us <= kEmgOffUs) g_off_us += dt_us;
    if (g_off_us >= kEmgOffUs) {
      g_effort = false;
      g_off_us = 0;
    }
  } else {
    g_off_us = 0;
  }
}

float effort_level(void) {
  if (!g_cal_ok) return 0.0f;
  const float span = g_mvc - g_rest_mean;
  if (!(span > 0.0f)) return 0.0f;
  float e = (g_env_f - g_rest_mean) / span;
  if (e < 0.0f) e = 0.0f;
  if (e > 1.0f) e = 1.0f;
  return e;
}

}  // namespace

void emg_init(void) {
  g_env_f = 0.0f;
  g_seeded = false;
  g_flat_us = 0;
  g_flat_min = 0;
  g_flat_max = 0;
  g_have_flat = false;
  g_sat_us = 0;
  g_lead_open = false;
  g_lead_have = false;
  g_lead_min = 0;
  g_lead_max = 0;
  g_lead_us = 0;
  g_running = false;
  g_phase = PH_IDLE;
  g_phase_us = 0;
  g_mvc_index = 0;
  g_overflow = false;
  g_rest_n = 0;
  g_rest_mean_acc = 0.0f;
  g_rest_m2 = 0.0f;
  g_mvc_n = 0;
  g_cal_state = EMG_CAL_NONE;
  g_reject = EMG_REJECT_NONE;
  g_finished_pulse = false;
  g_note = EMG_NOTE_NONE;
  clear_acceptance();
}

bool emg_cal_allowed(DeviceState state) {
  return state == STATE_IDLE || state == STATE_CALIBRATE;
}

void emg_cal_begin(void) {
  // PROVISIONAL: a new routine drops the previous acceptance. The spec
  // does not say whether a failed redo keeps the last good thresholds.
  // Dropping them means a bad electrode swap cannot stay armed.
  g_running = true;
  g_phase = PH_REST;
  g_phase_us = 0;
  g_mvc_index = 0;
  g_overflow = false;
  g_rest_n = 0;
  g_rest_mean_acc = 0.0f;
  g_rest_m2 = 0.0f;
  g_mvc_n = 0;
  g_cal_state = EMG_CAL_RUNNING;
  g_reject = EMG_REJECT_NONE;
  g_finished_pulse = false;
  g_note = EMG_NOTE_NONE;
  // The first ~500 ms is measured from this call, not from earlier samples.
  g_sat_us = 0;
  g_flat_us = 0;
  g_have_flat = false;
  g_lead_open = true;
  g_lead_have = false;
  g_lead_us = 0;
  clear_acceptance();
}

void emg_clear_cal(void) {
  clear_acceptance();
  if (!g_running) g_cal_state = EMG_CAL_NONE;
}

void emg_cal_abort(void) {
  if (!g_running) return;
  g_running = false;
  g_phase = PH_IDLE;
  g_cal_state = EMG_CAL_NONE;
  g_reject = EMG_REJECT_NONE;
  clear_acceptance();
}

bool emg_fault_is_active(DeviceState state, FaultCode latched, bool quality_bad) {
  if (!quality_bad) return false;
  if (latched == FAULT_EMG_BAD) return true;
  return state == STATE_ARMED || state == STATE_ASSIST || state == STATE_HOLD ||
         state == STATE_RETURN;
}

EmgOutput emg_update(uint16_t env_counts, uint16_t raw_counts, float dt_s, bool in_calibrate) {
  g_finished_pulse = false;
  g_note = EMG_NOTE_NONE;

  const uint32_t dt_us = dt_to_us(dt_s);
  const float env_v = counts_to_v(env_counts);
  update_filter(env_v, dt_s);
  update_quality(env_counts, env_v, dt_us);

  // PROVISIONAL: end the routine once saturation (> 500 ms at >= 3.25 V)
  // or a flatline (> 2 s exactly constant) is already true, instead of
  // waiting out the ~20 s. The span check still waits for both windows.
  if (g_running && in_calibrate) {
    const bool lead_flat = lead_off_flat(env_counts, dt_us);
    if (sat_tripped()) fail_cal(EMG_REJECT_SATURATED);
    else if (lead_flat) fail_cal(EMG_REJECT_FLAT);
    else if (flat_tripped()) fail_cal(EMG_REJECT_FLAT);
    else take_cal_sample(g_env_f, dt_us);
  }

  update_detection(dt_us);

  EmgOutput out;
  out.raw_counts = raw_counts;
  out.env_v = env_v;
  out.env_f = g_env_f;
  out.thr_on = g_cal_ok ? g_thr_on : 0.0f;
  out.thr_off = g_cal_ok ? g_thr_off : 0.0f;
  out.rest_mean = g_rest_mean;
  out.rest_std = g_rest_std;
  out.mvc = g_mvc;
  out.effort_level = effort_level();
  out.effort = g_effort;
  out.cal_ok = g_cal_ok;
  out.cal_running = g_running;
  out.cal_finished = g_finished_pulse;
  out.cal_state = g_cal_state;
  out.reject = g_reject;
  out.note = g_note;
  out.quality_bad = sat_tripped() || flat_tripped();
  return out;
}
