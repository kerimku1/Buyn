#pragma once
// EMG acquisition (S2, role spec §6, REQ-08, REQ-09).
//
// IF-04: A0 / PIN_EMG_ENV is MyoWare 2.0 ENV. That pin is already
// rectified, so this module does not rectify again. A2 / PIN_EMG_RAW is
// the optional RAW pin and is what IF-07 logs as emg_raw (12-bit counts).
// emg_env is the smoothed ENV in volts. emg_thr is thr_on. The log column
// `effort` is the debounced bool. effort_level is the 0..1 scale and is
// not a log column.
//
// Sampled at the control rate. The routine advances only while the caller
// passes in_calibrate (STATE_CALIBRATE). CAL START is accepted from IDLE
// or CALIBRATE. A rejected calibration does not raise EMG_BAD: cal_ok
// stays false and ARM is refused. Saturation or a flat ENV raises
// EMG_BAD only once armed. See emg_fault_is_active().

#include "types.h"

#include <stdint.h>

// Role spec §6. These match the text.
constexpr float kEmgSpanRejectV = 0.3f;
constexpr float kEmgOnFraction = 0.2f;
constexpr float kEmgStdK = 5.0f;
constexpr float kEmgOffFraction = 0.6f;
constexpr float kEmgSatV = 3.25f;
constexpr uint32_t kEmgOnUs = 30000u;       // effort sets at >= this above thr_on
constexpr uint32_t kEmgOffUs = 100000u;     // effort clears at >= this below thr_off
constexpr uint32_t kEmgSatUs = 500000u;     // quality / reject when strictly greater
constexpr uint32_t kEmgFlatUs = 2000000u;   // flat run, fault when strictly greater
constexpr uint32_t kEmgRestUs = 5000000u;
constexpr uint32_t kEmgMvcUs = 3000000u;
constexpr uint32_t kEmgGapUs = 3000000u;
constexpr int kEmgMvcRepeats = 3;
// PM confirmed 20.0 s: 5 s rest, then MVC / rest / MVC / rest / MVC.
// PROVISIONAL: a run whose ENV counts stay within this many counts
// (max - min) is flat. PM, so a 1-count rest is not "exactly constant".
constexpr uint16_t kEmgFlatCounts = 1;
// PROVISIONAL: QA/PM. Reject when thr_on is at or above this fraction
// of the MVC value (mean of the top 10% envelope). Otherwise a noisy
// rest can accept a threshold the contraction never crosses.
constexpr float kEmgThrOnMaxFrac = 0.8f;

// PROVISIONAL: §6 allows a 1st-order low-pass with fc ≈ 5–10 Hz and does
// not name one cutoff. 8 Hz is inside that band and close to a 50 ms
// moving average, so the 30 ms debounce stays the main delay inside the
// 200 ms REQ-09 budget.
constexpr float kEmgFcHz = 8.0f;

enum EmgReject : uint8_t {
  EMG_REJECT_NONE = 0,
  EMG_REJECT_SATURATED,
  EMG_REJECT_FLAT,
  EMG_REJECT_SPAN,
  EMG_REJECT_THR
};

// One-tick prompts. main prints them. The opening CAL REST is printed
// when the routine actually starts.
enum EmgNote : uint8_t {
  EMG_NOTE_NONE = 0,
  EMG_NOTE_MVC_1,
  EMG_NOTE_MVC_2,
  EMG_NOTE_MVC_3,
  EMG_NOTE_GAP,
  EMG_NOTE_OK,
  EMG_NOTE_BAD_SAT,
  EMG_NOTE_BAD_FLAT,
  EMG_NOTE_BAD_SPAN,
  EMG_NOTE_FAIL_THR
};

enum EmgCalState : uint8_t {
  EMG_CAL_NONE = 0,
  EMG_CAL_RUNNING,
  EMG_CAL_OK,
  EMG_CAL_BAD
};

struct EmgOutput {
  uint16_t raw_counts;  // A2, 12-bit. IF-07 emg_raw.
  float env_v;          // A0 volts, before the software low-pass
  float env_f;          // smoothed envelope, volts. IF-07 emg_env.
  float thr_on;         // volts. IF-07 emg_thr. 0 until a calibration is accepted.
  float thr_off;        // hysteresis, volts. Not an IF-07 column.
  float rest_mean;
  float rest_std;
  float mvc;
  float effort_level;   // clamp((env_f - rest) / (mvc - rest), 0, 1)
  bool effort;
  bool cal_ok;
  bool cal_running;
  bool cal_finished;    // true only on the tick the routine ends
  EmgCalState cal_state;
  EmgReject reject;
  EmgNote note;
  bool quality_bad;
};

void emg_init(void);
bool emg_cal_allowed(DeviceState state);
void emg_cal_begin(void);
void emg_cal_abort(void);
// Drop a previously accepted calibration. main calls this when EMG_BAD
// latches, so RESET returns to IDLE with ARM still refused.
void emg_clear_cal(void);
bool emg_fault_is_active(DeviceState state, FaultCode latched, bool quality_bad);
EmgOutput emg_update(uint16_t env_counts, uint16_t raw_counts, float dt_s, bool in_calibrate);
