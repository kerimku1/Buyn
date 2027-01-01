#include <unity.h>

#include "config.h"
#include "controller.h"
#include "emg.h"
#include "safety.h"
#include "state_machine.h"

void setUp(void) { emg_init(); }
void tearDown(void) {}

static uint16_t counts_of(float volts) {
  float c = volts / kAdcVref * static_cast<float>(kAdcFullScale);
  if (c < 0.0f) c = 0.0f;
  if (c > static_cast<float>(kAdcFullScale)) c = static_cast<float>(kAdcFullScale);
  return static_cast<uint16_t>(c + 0.5f);
}

static float volts_of(uint16_t counts) {
  return static_cast<float>(counts) * (kAdcVref / static_cast<float>(kAdcFullScale));
}

// Rest alternates 0.20/0.22 V. Each MVC ramps 1.2 → 2.4 V so the top 10%
// sits near 2.33 V, clear of the mean of the whole ramp (~1.8 V).
static uint16_t good_counts(int i) {
  const uint16_t rest = (i % 2 == 0) ? counts_of(0.20f) : counts_of(0.22f);
  int k = -1;
  if (i >= 5000 && i < 8000) k = i - 5000;
  else if (i >= 11000 && i < 14000) k = i - 11000;
  else if (i >= 17000 && i < 20000) k = i - 17000;
  if (k < 0) return rest;
  return counts_of(1.2f + 1.2f * (static_cast<float>(k) / 2999.0f));
}

static EmgOutput run_good_cal(int* samples) {
  emg_init();
  emg_cal_begin();
  EmgOutput out = {};
  int n = 0;
  for (; n < 25000; ++n) {
    out = emg_update(good_counts(n), 1000, 0.001f, true);
    if (out.cal_finished) {
      n += 1;
      break;
    }
  }
  if (samples) *samples = n;
  return out;
}

// 800 ms of rest. Long enough for the MVC tail to set and then release
// effort, and for the envelope to sit back on the rest level.
static EmgOutput settle_at_rest(void) {
  const uint16_t a = counts_of(0.20f);
  const uint16_t b = counts_of(0.22f);
  EmgOutput out = {};
  for (int i = 0; i < 800; ++i) {
    out = emg_update((i % 2 == 0) ? a : b, 0, 0.001f, false);
  }
  return out;
}

void test_spec_constants_and_provisional_cutoff(void) {
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.3f, kEmgSpanRejectV);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.2f, kEmgOnFraction);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 5.0f, kEmgStdK);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.6f, kEmgOffFraction);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 3.25f, kEmgSatV);
  TEST_ASSERT_EQUAL_INT(30000, static_cast<int>(kEmgOnUs));
  TEST_ASSERT_EQUAL_INT(100000, static_cast<int>(kEmgOffUs));
  TEST_ASSERT_EQUAL_INT(500000, static_cast<int>(kEmgSatUs));
  TEST_ASSERT_EQUAL_INT(2000000, static_cast<int>(kEmgFlatUs));
  TEST_ASSERT_EQUAL_INT(5000000, static_cast<int>(kEmgRestUs));
  TEST_ASSERT_EQUAL_INT(3000000, static_cast<int>(kEmgMvcUs));
  TEST_ASSERT_EQUAL_INT(3000000, static_cast<int>(kEmgGapUs));
  TEST_ASSERT_EQUAL_INT(3, kEmgMvcRepeats);
  TEST_ASSERT_TRUE(kEmgFcHz >= 5.0f);
  TEST_ASSERT_TRUE(kEmgFcHz <= 10.0f);
}

void test_envelope_step_response(void) {
  const float dt = 0.001f;
  const EmgOutput seed = emg_update(0, 0, dt, false);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, seed.env_f);

  const uint16_t counts = counts_of(1.0f);
  const float v = volts_of(counts);
  const float rc = 1.0f / (2.0f * kPi * kEmgFcHz);
  const float alpha = dt / (rc + dt);
  const int n_rc = static_cast<int>(rc / dt + 0.5f);
  float expect = 0.0f;
  EmgOutput out = {};
  for (int i = 0; i < n_rc; ++i) {
    out = emg_update(counts, 0, dt, false);
    expect += alpha * (v - expect);
  }
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, expect, out.env_f);
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.63212055f, out.env_f / v);
  TEST_ASSERT_TRUE(n_rc >= 15);
  TEST_ASSERT_TRUE(n_rc <= 32);
}

void test_good_calibration_threshold_formula(void) {
  int samples = 0;
  const EmgOutput out = run_good_cal(&samples);
  TEST_ASSERT_EQUAL_INT(20000, samples);
  TEST_ASSERT_TRUE(out.cal_finished);
  TEST_ASSERT_TRUE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_CAL_OK, static_cast<int>(out.cal_state));
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_NONE, static_cast<int>(out.reject));
  TEST_ASSERT_EQUAL_INT(EMG_NOTE_OK, static_cast<int>(out.note));
  TEST_ASSERT_EQUAL_INT(1000, static_cast<int>(out.raw_counts));
  TEST_ASSERT_FALSE(out.effort);
  TEST_ASSERT_FALSE(out.quality_bad);
  TEST_ASSERT_FLOAT_WITHIN(0.02f, 0.210f, out.rest_mean);
  TEST_ASSERT_FLOAT_WITHIN(0.08f, 2.33f, out.mvc);
  TEST_ASSERT_TRUE(out.mvc - out.rest_mean >= kEmgSpanRejectV);

  const float span = out.mvc - out.rest_mean;
  const float std_term = kEmgStdK * out.rest_std;
  const float frac_term = kEmgOnFraction * span;
  const float rise = (std_term > frac_term) ? std_term : frac_term;
  const float thr_on = out.rest_mean + rise;
  const float thr_off = out.rest_mean + kEmgOffFraction * (thr_on - out.rest_mean);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, thr_on, out.thr_on);
  TEST_ASSERT_FLOAT_WITHIN(1e-4f, thr_off, out.thr_off);
  TEST_ASSERT_TRUE(out.thr_off > out.rest_mean);
  TEST_ASSERT_TRUE(out.thr_off < out.thr_on);
  TEST_ASSERT_TRUE(out.thr_on < out.mvc);
}

void test_rest_only_does_not_trigger(void) {
  TEST_ASSERT_TRUE(run_good_cal(0).cal_ok);
  const EmgOutput settled = settle_at_rest();
  TEST_ASSERT_FALSE(settled.effort);
  TEST_ASSERT_TRUE(settled.env_f < settled.thr_on);

  const uint16_t a = counts_of(0.20f);
  const uint16_t b = counts_of(0.22f);
  bool saw = false;
  EmgOutput out = settled;
  for (int i = 0; i < 2000; ++i) {
    out = emg_update((i % 2 == 0) ? a : b, 0, 0.001f, false);
    if (out.effort) saw = true;
  }
  TEST_ASSERT_FALSE(saw);
  TEST_ASSERT_FALSE(out.quality_bad);
}

void test_clean_burst_triggers_within_latency(void) {
  TEST_ASSERT_TRUE(run_good_cal(0).cal_ok);
  TEST_ASSERT_FALSE(settle_at_rest().effort);

  const uint16_t high = counts_of(2.2f);
  int t_cross = -1;
  int t_effort = -1;
  for (int i = 0; i < 500; ++i) {
    const EmgOutput out = emg_update(high, 0, 0.001f, false);
    if (t_cross < 0 && out.env_f > out.thr_on) t_cross = i;
    if (out.effort) {
      t_effort = i;
      break;
    }
  }
  TEST_ASSERT_TRUE(t_cross >= 0);
  TEST_ASSERT_TRUE(t_effort >= 0);
  // 30 samples of 1 ms. The crossing sample is the first, so the index
  // delta is 29 and the time above thr_on is 30 ms.
  TEST_ASSERT_EQUAL_INT(29, t_effort - t_cross);
  TEST_ASSERT_TRUE(t_effort < 200);
}

void test_noise_spike_shorter_than_debounce_does_not_trigger(void) {
  TEST_ASSERT_TRUE(run_good_cal(0).cal_ok);
  TEST_ASSERT_FALSE(settle_at_rest().effort);

  const int spike_ms = 8;
  const uint16_t a = counts_of(0.20f);
  const uint16_t b = counts_of(0.22f);
  int above_run = 0;
  int max_above = 0;
  bool crossed = false;
  bool saw = false;
  for (int i = 0; i < spike_ms + 200; ++i) {
    const uint16_t c = (i < spike_ms) ? static_cast<uint16_t>(kAdcFullScale)
                                      : ((i % 2 == 0) ? a : b);
    const EmgOutput out = emg_update(c, 0, 0.001f, false);
    if (out.env_f > out.thr_on) {
      crossed = true;
      above_run += 1;
      if (above_run > max_above) max_above = above_run;
    } else {
      above_run = 0;
    }
    if (out.effort) saw = true;
  }
  TEST_ASSERT_TRUE(crossed);
  TEST_ASSERT_TRUE(max_above < 30);
  TEST_ASSERT_FALSE(saw);
}

void test_release_needs_100_ms_below_thr_off(void) {
  TEST_ASSERT_TRUE(run_good_cal(0).cal_ok);
  TEST_ASSERT_FALSE(settle_at_rest().effort);

  bool got = false;
  for (int i = 0; i < 500; ++i) {
    if (emg_update(counts_of(2.2f), 0, 0.001f, false).effort) {
      got = true;
      break;
    }
  }
  TEST_ASSERT_TRUE(got);

  int first_below = -1;
  int released_at = -1;
  bool still_true_at_50 = false;
  EmgOutput out = {};
  for (int i = 0; i < 800; ++i) {
    out = emg_update(0, 0, 0.001f, false);
    if (first_below < 0 && out.env_f < out.thr_off) first_below = i;
    if (first_below >= 0 && i == first_below + 49) still_true_at_50 = out.effort;
    if (first_below >= 0 && !out.effort) {
      released_at = i;
      break;
    }
  }
  TEST_ASSERT_TRUE(first_below >= 0);
  TEST_ASSERT_TRUE(still_true_at_50);
  TEST_ASSERT_EQUAL_INT(99, released_at - first_below);
  TEST_ASSERT_FALSE(out.effort);
}

void test_flat_calibration_rejected_and_arm_refused(void) {
  emg_cal_begin();
  const uint16_t stuck = counts_of(0.50f);
  TEST_ASSERT_TRUE(volts_of(stuck) < kEmgSatV);
  EmgOutput out = {};
  int samples = 0;
  for (int i = 0; i < 5000; ++i) {
    out = emg_update(stuck, 0, 0.001f, true);
    samples += 1;
    if (out.cal_finished) break;
  }
  // Flat for the whole opening. Lead-off aborts once that run exceeds 500 ms.
  TEST_ASSERT_EQUAL_INT(501, samples);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_FLAT, static_cast<int>(out.reject));
  TEST_ASSERT_EQUAL_INT(EMG_NOTE_BAD_FLAT, static_cast<int>(out.note));

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = out.cal_ok;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, sm)));
}

void test_saturated_calibration_rejected(void) {
  emg_cal_begin();
  const uint16_t lo = counts_of(0.20f);
  const uint16_t hi = counts_of(0.22f);
  const uint16_t sat_a = 4040;
  const uint16_t sat_b = 4095;
  TEST_ASSERT_TRUE(volts_of(sat_a) >= kEmgSatV);
  TEST_ASSERT_TRUE(volts_of(sat_b) >= kEmgSatV);
  TEST_ASSERT_TRUE(sat_a != sat_b);

  EmgOutput out = {};
  for (int i = 0; i < 1000; ++i) {
    out = emg_update((i % 2 == 0) ? lo : hi, 0, 0.001f, true);
    TEST_ASSERT_FALSE(out.cal_finished);
  }
  int sat_samples = 0;
  for (int i = 0; i < 2000; ++i) {
    out = emg_update((i % 2 == 0) ? sat_a : sat_b, 0, 0.001f, true);
    sat_samples += 1;
    if (out.cal_finished) break;
  }
  TEST_ASSERT_EQUAL_INT(501, sat_samples);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_SATURATED, static_cast<int>(out.reject));
}

void test_span_calibration_rejected(void) {
  emg_cal_begin();
  EmgOutput out = {};
  int samples = 0;
  for (int i = 0; i < 25000; ++i) {
    const bool mvc = (i >= 5000 && i < 8000) || (i >= 11000 && i < 14000) ||
                     (i >= 17000 && i < 20000);
    const float v = mvc ? ((i % 2 == 0) ? 0.30f : 0.32f) : ((i % 2 == 0) ? 0.20f : 0.22f);
    out = emg_update(counts_of(v), 0, 0.001f, true);
    samples += 1;
    if (out.cal_finished) break;
  }
  TEST_ASSERT_EQUAL_INT(20000, samples);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_SPAN, static_cast<int>(out.reject));
  TEST_ASSERT_TRUE(out.mvc - out.rest_mean < kEmgSpanRejectV);
  TEST_ASSERT_TRUE(out.mvc > out.rest_mean);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, out.thr_on);

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = out.cal_ok;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, sm)));
}

void test_calibration_counts_only_in_calibrate(void) {
  emg_cal_begin();
  const uint16_t a = counts_of(0.20f);
  const uint16_t b = counts_of(0.22f);
  for (int i = 0; i < 5000; ++i) {
    const EmgOutput idle = emg_update((i % 2 == 0) ? a : b, 0, 0.001f, false);
    TEST_ASSERT_FALSE(idle.cal_finished);
    TEST_ASSERT_TRUE(idle.cal_running);
  }
  int n = 0;
  EmgOutput out = {};
  for (; n < 25000; ++n) {
    out = emg_update(good_counts(n), 0, 0.001f, true);
    if (out.cal_finished) {
      n += 1;
      break;
    }
  }
  TEST_ASSERT_EQUAL_INT(20000, n);
  TEST_ASSERT_TRUE(out.cal_ok);
}

void test_effort_level_clamps(void) {
  const EmgOutput cal = run_good_cal(0);
  TEST_ASSERT_TRUE(cal.cal_ok);
  const float span = cal.mvc - cal.rest_mean;

  EmgOutput out = {};
  for (int i = 0; i < 400; ++i) out = emg_update(counts_of(0.05f), 0, 0.001f, false);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 0.0f, out.effort_level);

  for (int i = 0; i < 400; ++i) out = emg_update(counts_of(1.20f), 0, 0.001f, false);
  const float expect = (out.env_f - out.rest_mean) / span;
  TEST_ASSERT_TRUE(expect > 0.2f);
  TEST_ASSERT_TRUE(expect < 0.8f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, expect, out.effort_level);

  const uint16_t high = counts_of(3.0f);
  TEST_ASSERT_TRUE(volts_of(high) < kEmgSatV);
  for (int i = 0; i < 400; ++i) out = emg_update(high, 0, 0.001f, false);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 1.0f, out.effort_level);
}

void test_calibrate_transitions_and_effort_stays_armed(void) {
  TEST_ASSERT_TRUE(emg_cal_allowed(STATE_IDLE));
  TEST_ASSERT_TRUE(emg_cal_allowed(STATE_CALIBRATE));
  TEST_ASSERT_FALSE(emg_cal_allowed(STATE_ARMED));
  TEST_ASSERT_FALSE(emg_cal_allowed(STATE_FAULT));
  TEST_ASSERT_FALSE(emg_cal_allowed(STATE_ASSIST));

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.cal_request = true;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = true;
  TEST_ASSERT_EQUAL_INT(STATE_CALIBRATE, static_cast<int>(sm_step(STATE_IDLE, sm)));

  sm.cal_request = false;
  sm.cal_done = true;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_CALIBRATE, sm)));

  sm.cal_done = false;
  TEST_ASSERT_EQUAL_INT(STATE_CALIBRATE, static_cast<int>(sm_step(STATE_CALIBRATE, sm)));

  sm.fault = FAULT_ESTOP;
  TEST_ASSERT_EQUAL_INT(STATE_FAULT, static_cast<int>(sm_step(STATE_CALIBRATE, sm)));

  sm.fault = FAULT_NONE;
  sm.effort = true;
  TEST_ASSERT_EQUAL_INT(STATE_ARMED, static_cast<int>(sm_step(STATE_IDLE, sm)));
  sm.arm_request = false;
  TEST_ASSERT_EQUAL_INT(STATE_ASSIST, static_cast<int>(sm_step(STATE_ARMED, sm)));

  CtrlInput ctrl = {};
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, ctrl_torque_request(ctrl));
  SafetyInput sin = {};
  sin.tau_request_nm = 4.0f;
  const SafetyOutput sout = safety_evaluate(sin);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, sout.tau_final_nm);
  TEST_ASSERT_TRUE(sout.motor_disable);
}

void test_emg_bad_latch_clears_calibration(void) {
  TEST_ASSERT_TRUE(run_good_cal(0).cal_ok);
  emg_clear_cal();
  const EmgOutput out = emg_update(counts_of(0.20f), 0, 0.001f, false);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_CAL_NONE, static_cast<int>(out.cal_state));

  SmInput sm = {};
  sm.self_test_ok = true;
  sm.arm_request = true;
  sm.kit_valid = true;
  sm.calibrated = out.cal_ok;
  sm.reset_accepted = true;
  // After RESET the latch is gone and the state is IDLE, but ARM still
  // needs a new calibration.
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_FAULT, sm)));
  sm.reset_accepted = false;
  TEST_ASSERT_EQUAL_INT(STATE_IDLE, static_cast<int>(sm_step(STATE_IDLE, sm)));
}

void test_thr_on_above_mvc_fraction_rejected(void) {
  emg_cal_begin();
  EmgOutput out = {};
  int samples = 0;
  for (int i = 0; i < 25000; ++i) {
    const bool mvc = (i >= 5000 && i < 8000) || (i >= 11000 && i < 14000) ||
                     (i >= 17000 && i < 20000);
    // Slow rest square so env_f actually moves and 5*rest_std dominates.
    // MVC alternates by more than 1 count so it is not a flatline.
    float v = ((i % 2) == 0) ? 2.10f : 2.30f;
    if (!mvc) v = ((i / 250) % 2 == 0) ? 0.15f : 1.60f;
    out = emg_update(counts_of(v), 0, 0.001f, true);
    samples += 1;
    if (out.cal_finished) break;
  }
  TEST_ASSERT_EQUAL_INT(20000, samples);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_THR, static_cast<int>(out.reject));
  TEST_ASSERT_EQUAL_INT(EMG_NOTE_FAIL_THR, static_cast<int>(out.note));
  TEST_ASSERT_TRUE(out.mvc - out.rest_mean >= kEmgSpanRejectV);
  TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.8f, kEmgThrOnMaxFrac);
}

void test_flatline_one_count_tolerance(void) {
  TEST_ASSERT_EQUAL_INT(1, static_cast<int>(kEmgFlatCounts));

  // Runtime: a 1-count wander is flat after > 2 s. A 2-count wander is not.
  emg_init();
  emg_update(counts_of(1.0f), 0, 0.001f, false);
  const uint16_t base = counts_of(0.40f);
  int at = -1;
  for (int i = 0; i < 3000; ++i) {
    const uint16_t c = (i % 2 == 0) ? base : static_cast<uint16_t>(base + 1);
    const EmgOutput out = emg_update(c, 0, 0.001f, false);
    if (out.quality_bad) {
      at = i;
      break;
    }
  }
  TEST_ASSERT_EQUAL_INT(2001, at);

  emg_init();
  emg_update(counts_of(1.0f), 0, 0.001f, false);
  bool bad = false;
  for (int i = 0; i < 2500; ++i) {
    const uint16_t c = (i % 2 == 0) ? base : static_cast<uint16_t>(base + 2);
    if (emg_update(c, 0, 0.001f, false).quality_bad) bad = true;
  }
  TEST_ASSERT_FALSE(bad);

  // Calibration, after a live opening so the 500 ms lead-off watch has
  // closed: the same 1-count band still fails, on the 2 s rule.
  emg_init();
  emg_cal_begin();
  const uint16_t hi = counts_of(0.80f);
  EmgOutput out = {};
  for (int i = 0; i < 600; ++i) {
    out = emg_update((i % 2 == 0) ? base : hi, 0, 0.001f, true);
    TEST_ASSERT_FALSE(out.cal_finished);
  }
  int n = 0;
  for (int i = 0; i < 3000; ++i) {
    const uint16_t c = (i % 2 == 0) ? base : static_cast<uint16_t>(base + 1);
    out = emg_update(c, 0, 0.001f, true);
    n += 1;
    if (out.cal_finished) break;
  }
  TEST_ASSERT_EQUAL_INT(2002, n);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_FLAT, static_cast<int>(out.reject));
}

void test_lead_off_saturated_aborts_within_500_ms(void) {
  emg_cal_begin();
  const uint16_t sat_a = 4040;
  const uint16_t sat_b = 4095;
  TEST_ASSERT_TRUE(volts_of(sat_a) >= kEmgSatV);
  TEST_ASSERT_TRUE(sat_a + 2 < sat_b);
  EmgOutput out = {};
  int samples = 0;
  for (int i = 0; i < 2000; ++i) {
    out = emg_update((i % 2 == 0) ? sat_a : sat_b, 0, 0.001f, true);
    samples += 1;
    if (out.cal_finished) break;
  }
  TEST_ASSERT_EQUAL_INT(501, samples);
  TEST_ASSERT_FALSE(out.cal_ok);
  TEST_ASSERT_EQUAL_INT(EMG_REJECT_SATURATED, static_cast<int>(out.reject));
  TEST_ASSERT_EQUAL_INT(EMG_NOTE_BAD_SAT, static_cast<int>(out.note));
}

void test_quality_fault_only_while_assisting(void) {
  TEST_ASSERT_FALSE(emg_fault_is_active(STATE_IDLE, FAULT_NONE, true));
  TEST_ASSERT_FALSE(emg_fault_is_active(STATE_CALIBRATE, FAULT_NONE, true));
  TEST_ASSERT_FALSE(emg_fault_is_active(STATE_BOOT, FAULT_NONE, true));
  TEST_ASSERT_TRUE(emg_fault_is_active(STATE_ARMED, FAULT_NONE, true));
  TEST_ASSERT_TRUE(emg_fault_is_active(STATE_ASSIST, FAULT_NONE, true));
  TEST_ASSERT_TRUE(emg_fault_is_active(STATE_HOLD, FAULT_NONE, true));
  TEST_ASSERT_TRUE(emg_fault_is_active(STATE_RETURN, FAULT_NONE, true));
  TEST_ASSERT_FALSE(emg_fault_is_active(STATE_ARMED, FAULT_NONE, false));
  TEST_ASSERT_TRUE(emg_fault_is_active(STATE_FAULT, FAULT_EMG_BAD, true));
  TEST_ASSERT_FALSE(emg_fault_is_active(STATE_FAULT, FAULT_EMG_BAD, false));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_spec_constants_and_provisional_cutoff);
  RUN_TEST(test_envelope_step_response);
  RUN_TEST(test_good_calibration_threshold_formula);
  RUN_TEST(test_rest_only_does_not_trigger);
  RUN_TEST(test_clean_burst_triggers_within_latency);
  RUN_TEST(test_noise_spike_shorter_than_debounce_does_not_trigger);
  RUN_TEST(test_release_needs_100_ms_below_thr_off);
  RUN_TEST(test_flat_calibration_rejected_and_arm_refused);
  RUN_TEST(test_saturated_calibration_rejected);
  RUN_TEST(test_span_calibration_rejected);
  RUN_TEST(test_calibration_counts_only_in_calibrate);
  RUN_TEST(test_effort_level_clamps);
  RUN_TEST(test_calibrate_transitions_and_effort_stays_armed);
  RUN_TEST(test_quality_fault_only_while_assisting);
  RUN_TEST(test_emg_bad_latch_clears_calibration);
  RUN_TEST(test_thr_on_above_mvc_fraction_rejected);
  RUN_TEST(test_flatline_one_count_tolerance);
  RUN_TEST(test_lead_off_saturated_aborts_within_500_ms);
  return UNITY_END();
}
