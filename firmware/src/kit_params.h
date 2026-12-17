#pragma once
// Per-kit parameters (IF-06) and kit-ID decode (IF-03, REQ-13).
//
// PROVISIONAL except where a decision says otherwise. ME has not landed
// docs/kit_params.md on main. Do not treat these numbers as measured.
//
// Elbow hard stops -5/125 (IF-06). Knee hard stops 0/95 (D-008).
// D-016 soft limits: elbow 0..120, knee 5..90. ARCHITECTURE.md still
// lists 5..115 and 5..85; D-016 wins. Margin stays exactly 5 deg.
// Knee soft min stays 5; 0 deg would need the hard stop moved.
//
// m_distal and l_com stay 0 so gravity compensation cannot apply a guessed
// torque. Kp/Kd are the CS starting gains, not an ME measurement.

#include "config.h"
#include "types.h"

#include <cmath>
#include <stdint.h>

// Integer degrees are the source of the placeholder table so the REQ-10
// margin can be locked with static_assert (QA-T-S01 must not regress).

constexpr int kElbowQMinDeg = 0;          // REQ-01
constexpr int kElbowQMaxDeg = 120;        // REQ-01
constexpr int kElbowHardMinDeg = -5;      // IF-06, confirmed by PM
constexpr int kElbowHardMaxDeg = 125;
constexpr int kElbowSoftMinDeg = 0;       // D-016
constexpr int kElbowSoftMaxDeg = 120;     // D-016

constexpr int kKneeQMinDeg = 0;           // REQ-02
constexpr int kKneeQMaxDeg = 90;          // REQ-02
constexpr int kKneeHardMinDeg = 0;        // D-008 provisional extension stop
constexpr int kKneeHardMaxDeg = 95;       // D-008 provisional flexion stop
constexpr int kKneeSoftMinDeg = 5;        // D-016, exactly 5 deg inside 0
constexpr int kKneeSoftMaxDeg = 90;       // D-016, exactly 5 deg inside 95

// D-015 trip start, D-024 operating ceiling. The old 0.9 rad/s value is
// not the ceiling this image uses. Raising 0.65 needs a new logged decision.
// D-024 covers the knee at every stage, including the rig: the knee
// OVERSPEED trip is min(1.3 * cap, 0.65 rad/s), never the 2.0 rig cap.
constexpr float kKneeHumanTripStartRadS = 0.65f;
constexpr float kKneeHumanStageCeilingRadS = 0.65f;
constexpr float kKneeHumanTripCeilingRadS = kKneeHumanStageCeilingRadS;
// Commanded knee speed stays under the 0.65 rad/s trip (D-024).
constexpr float kKneeCmdSpeedClampRadS = 0.585f;

constexpr float knee_human_overspeed_trip(float omega_eff_rad_s) {
  if (!(omega_eff_rad_s > 0.0f)) return 0.0f;
  float trip = kOverspeedRatio * omega_eff_rad_s;
  if (trip > kKneeHumanTripCeilingRadS) trip = kKneeHumanTripCeilingRadS;
  return trip;
}

// Non-finite becomes 0. Sign is kept. Magnitude never exceeds 0.585 rad/s.
inline float knee_clamp_cmd_speed(float qd_rad_s) {
  if (!std::isfinite(qd_rad_s)) return 0.0f;
  if (qd_rad_s > kKneeCmdSpeedClampRadS) return kKneeCmdSpeedClampRadS;
  if (qd_rad_s < -kKneeCmdSpeedClampRadS) return -kKneeCmdSpeedClampRadS;
  return qd_rad_s;
}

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
static_assert(kElbowQMinDeg == 0 && kElbowQMaxDeg == 120, "REQ-01 range");
static_assert(kKneeQMinDeg == 0 && kKneeQMaxDeg == 90, "REQ-02 range");
static_assert(kElbowSoftMinDeg == 0 && kElbowSoftMaxDeg == 120,
              "D-016: elbow soft limits are 0..120 deg");
static_assert(kKneeSoftMinDeg == 5 && kKneeSoftMaxDeg == 90,
              "D-016: knee soft limits are 5..90 deg");
static_assert(kKneeCmdSpeedClampRadS < kKneeHumanStageCeilingRadS,
              "D-024: commanded knee speed stays under the 0.65 rad/s ceiling");
static_assert(kKneeHumanTripCeilingRadS == kKneeHumanStageCeilingRadS,
              "D-024: human-stage ceiling is the trip ceiling");
static_assert(knee_human_overspeed_trip(2.0f) == kKneeHumanStageCeilingRadS,
              "D-024: knee rig OVERSPEED trip is 0.65 rad/s");
static_assert(kElbowSoftMaxDeg - kElbowSoftMinDeg > 24,
              "capped soft-wall lead fits the elbow window");
static_assert(kKneeSoftMaxDeg - kKneeSoftMinDeg > 24,
              "capped soft-wall lead fits the knee window");
static_assert(kMountTorqueCeilingNm == 2.0f, "D-030: pre-v7 mount ceiling is 2.0 N·m");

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
  float tau_max;       // N·m. Held at the pre-v7 mount ceiling (D-030).
  float omega_max;     // rad/s (REQ-06)
  float m_distal;      // kg, distal mass for gravity comp. Provisional 0.
  float l_com;         // m, COM distance from the joint. Provisional 0.
  float kp;            // N·m/rad, starting gain
  float kd;            // N·m·s/rad, starting gain
  float assist_ratio_max;  // knee <= 0.6 (REQ-04), elbow 1
  // IF-06 computed play until it is measured on the rig (D-030). Pulled
  // in full on each side of the D-016 soft limits. 0 is allowed.
  float mount_play_deg;
};

// D-030. 3.03 deg until a rig measurement replaces it.
constexpr float kMountPlayDeg = 3.03f;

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
    // PM/QA 17 Dec 2026, D-030: 2.0 N·m until the v7 mount passes QA.
    // REQ-03 stays 8 N·m. A follow-up raises this with the ceiling.
    kMountTorqueCeilingNm,
    kOmegaMaxRadS,
    0.0f,
    0.0f,
    kStartKpNmPerRad,
    kStartKdNmSPerRad,
    1.0f,
    kMountPlayDeg,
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
    // PM/QA 17 Dec 2026, D-030: 2.0 N·m until the v7 mount passes QA.
    // REQ-04 stays 16 N·m. A follow-up raises this with the ceiling.
    kMountTorqueCeilingNm,
    kOmegaMaxRadS,
    0.0f,
    0.0f,
    kStartKpNmPerRad,
    kStartKdNmSPerRad,
    0.6f,
    kMountPlayDeg,
};

static_assert(kKitElbow.tau_max <= kMountTorqueCeilingNm, "elbow tau_max above mount ceiling");
static_assert(kKitKnee.tau_max <= kMountTorqueCeilingNm, "knee tau_max above mount ceiling");
static_assert(kKitElbow.mount_play_deg == kMountPlayDeg, "elbow mount play");
static_assert(kKitKnee.mount_play_deg == kMountPlayDeg, "knee mount play");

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

// SET LIMIT TAU cannot exceed the kit limit, the mount ceiling (D-030),
// or the actuator peak (REQ-05). A null kit or a non-finite tau_max
// commands 0. Negatives and NaN become 0. This only lowers a ceiling.
float kit_clamp_session_tau(float requested_nm, const KitParams* kit);

// D-016 soft limit pulled in by the full mount_play_deg on this side.
float kit_eff_soft_min(const KitParams& kit);
float kit_eff_soft_max(const KitParams& kit);

// FAULT_LIMIT_KIT when tau_max is NaN, <= 0, or above the mount ceiling,
// or mount_play_deg is NaN, negative, or collapses the soft window.
// 0 play and tau_max == kMountTorqueCeilingNm are allowed. Null is refused.
FaultCode kit_arm_fault(const KitParams* kit);
