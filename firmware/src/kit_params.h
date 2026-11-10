#pragma once
// Per-kit parameters (IF-06) and kit-ID decode (IF-03, REQ-13).
//
// PROVISIONAL except where a decision says otherwise. ME has not landed
// docs/kit_params.md on main. Do not treat these numbers as measured.
//
// Elbow hard stops are -5/125 deg, matching Mechanical kit_params.md
// (IF-06), confirmed by PM. Soft stops stay 5/115, a 10 deg margin.
// Usable range stays 0..120 (REQ-01).
//
// Knee stops are D-008 (provisional, pending the medical partner).
// Extension hard stop is 0 deg and soft extension stays at 5 deg, so the
// REQ-10 margin is exactly 5 deg and the check is >=, not >. Flexion hard
// stop is 95 deg and the soft flexion limit stays at 85 deg (margin 10).
// Usable range stays 0..90 (REQ-02).
//
// m_distal and l_com stay 0 so gravity compensation cannot apply a guessed
// torque. Kp/Kd are the CS starting gains, not an ME measurement.

#include "config.h"
#include "types.h"

#include <stdint.h>

// Integer degrees are the source of the placeholder table so the REQ-10
// margin can be locked with static_assert (QA-T-S01 must not regress).

constexpr int kElbowQMinDeg = 0;          // REQ-01
constexpr int kElbowQMaxDeg = 120;        // REQ-01
constexpr int kElbowHardMinDeg = -5;      // IF-06, confirmed by PM
constexpr int kElbowHardMaxDeg = 125;
constexpr int kElbowSoftMinDeg = 5;       // 10 deg inside the hard stop
constexpr int kElbowSoftMaxDeg = 115;

constexpr int kKneeQMinDeg = 0;           // REQ-02
constexpr int kKneeQMaxDeg = 90;          // REQ-02
constexpr int kKneeHardMinDeg = 0;        // D-008 provisional extension stop
constexpr int kKneeHardMaxDeg = 95;       // D-008 provisional flexion stop
constexpr int kKneeSoftMinDeg = 5;        // REQ-10, exactly 5 deg inside 0
constexpr int kKneeSoftMaxDeg = 85;

constexpr int kReq10MarginDeg = 5;

static_assert(kElbowHardMinDeg == -5 && kElbowHardMaxDeg == 125,
              "IF-06: elbow hard stops are -5 and 125 deg");
static_assert(kElbowSoftMinDeg - kElbowHardMinDeg >= kReq10MarginDeg,
              "REQ-10: elbow soft min must be >= 5 deg inside the hard stop");
static_assert(kElbowHardMaxDeg - kElbowSoftMaxDeg >= kReq10MarginDeg,
              "REQ-10: elbow soft max must be >= 5 deg inside the hard stop");
// D-008: extension hard stop is 0 and soft is 5, so the margin is exactly
// 5 deg. The comparison is >=. A strict > would reject this placeholder.
static_assert(kKneeHardMinDeg == 0, "D-008: knee extension hard stop is 0 deg");
static_assert(kKneeSoftMinDeg - kKneeHardMinDeg >= kReq10MarginDeg,
              "REQ-10: knee soft min must be >= 5 deg inside the hard stop");
static_assert(kKneeHardMaxDeg - kKneeSoftMaxDeg >= kReq10MarginDeg,
              "REQ-10: knee soft max must be >= 5 deg inside the hard stop");
static_assert(kKneeHardMaxDeg == 95, "D-008: knee flexion hard stop is 95 deg");
static_assert(kKneeSoftMaxDeg == 85, "knee soft flexion limit stays 85 deg");
static_assert(kElbowQMinDeg == 0 && kElbowQMaxDeg == 120, "REQ-01 range");
static_assert(kKneeQMinDeg == 0 && kKneeQMaxDeg == 90, "REQ-02 range");
static_assert(kElbowSoftMinDeg == 5 && kElbowSoftMaxDeg == 115,
              "REQ-10 elbow placeholder is 5..115, not 2..118");
static_assert(kKneeSoftMinDeg == 5 && kKneeSoftMaxDeg == 85,
              "REQ-10 knee placeholder is 5..85, not 2..88");

// IF-03 divider, 12-bit. Windows are +/- this many counts around adc_center.
// Spec: >3900 NO_KIT, <200 KIT_SHORT, anything else outside a window
// KIT_UNKNOWN. Edges are exclusive on those two thresholds.
constexpr uint16_t kKitAdcWindow = 150;
constexpr uint16_t kKitAdcNoKitAbove = 3900;
constexpr uint16_t kKitAdcShortBelow = 200;
constexpr uint16_t kElbowAdcCenter = 2048;  // 10 kOhm, ~1.65 V
constexpr uint16_t kKneeAdcCenter = 2816;   // 22 kOhm, ~2.27 V

struct KitParams {
  const char* name;
  uint16_t adc_center;
  float q_min;         // usable range, rad (REQ-01 / REQ-02)
  float q_max;
  float q_hard_min;    // mechanical hard stop, rad (REQ-11). Separate from q_min.
  float q_hard_max;
  float q_soft_min;    // software stop, rad, >= 5 deg inside the hard stop (REQ-10)
  float q_soft_max;
  float tau_max;       // N·m. Elbow 8 (REQ-03), knee 16 (REQ-04).
  float omega_max;     // rad/s (REQ-06)
  float m_distal;      // kg, distal mass for gravity comp. Provisional 0.
  float l_com;         // m, COM distance from the joint. Provisional 0.
  float kp;            // N·m/rad, starting gain
  float kd;            // N·m·s/rad, starting gain
  float assist_ratio_max;  // knee <= 0.6 (REQ-04), elbow 1
};

// Starting impedance: 0.3 N·m/deg ≈ 17.2 N·m/rad, Kd = 0.6 N·m·s/rad.
// Stored in SI units (radians). Tune on the rig; safety still clamps.
constexpr float kStartKpNmPerRad = 0.3f * kRadToDeg;
constexpr float kStartKdNmSPerRad = 0.6f;

constexpr KitParams kKitElbow = {
    "elbow",
    kElbowAdcCenter,
    deg_to_rad(static_cast<float>(kElbowQMinDeg)),
    deg_to_rad(static_cast<float>(kElbowQMaxDeg)),
    deg_to_rad(static_cast<float>(kElbowHardMinDeg)),
    deg_to_rad(static_cast<float>(kElbowHardMaxDeg)),
    deg_to_rad(static_cast<float>(kElbowSoftMinDeg)),
    deg_to_rad(static_cast<float>(kElbowSoftMaxDeg)),
    8.0f,
    kOmegaMaxRadS,
    0.0f,
    0.0f,
    kStartKpNmPerRad,
    kStartKdNmSPerRad,
    1.0f,
};

constexpr KitParams kKitKnee = {
    "knee",
    kKneeAdcCenter,
    deg_to_rad(static_cast<float>(kKneeQMinDeg)),
    deg_to_rad(static_cast<float>(kKneeQMaxDeg)),
    deg_to_rad(static_cast<float>(kKneeHardMinDeg)),
    deg_to_rad(static_cast<float>(kKneeHardMaxDeg)),
    deg_to_rad(static_cast<float>(kKneeSoftMinDeg)),
    deg_to_rad(static_cast<float>(kKneeSoftMaxDeg)),
    16.0f,
    kOmegaMaxRadS,
    0.0f,
    0.0f,
    kStartKpNmPerRad,
    kStartKdNmSPerRad,
    0.6f,
};

// Decode one 12-bit sample. Windows are checked before the open/short
// rails so a center that someday sits near a rail still wins.
KitId kit_id_from_adc(uint16_t adc);

const KitParams* kit_params_for(KitId id);

// REQ-13. NO_KIT, KIT_SHORT, and KIT_UNKNOWN must not move.
bool kit_allows_motion(KitId id);

// True when the decoded identity changed. The caller raises KIT_CHANGED
// if that happens while the device is powered (REQ-13).
bool kit_id_changed(KitId previous, KitId now);

const char* kit_name(KitId id);

// SET LIMIT TAU cannot exceed the kit limit (REQ-03 / REQ-04) or the
// actuator peak (REQ-05). Null kit caps at the actuator peak. Negatives
// become 0. This only lowers a ceiling; it does not command torque.
float kit_clamp_session_tau(float requested_nm, const KitParams* kit);
