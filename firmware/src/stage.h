#pragma once
// Provisional test-stage limits. Medical advice via PM, not frozen.
// No D-number yet. Pending the QA Human-Test Gate (05_QUALITY_ASSURANCE.md §8).
//
// Effective torque = min(kit tau_max, stage cap, SET LIMIT value).
// Effective speed  = min(kit omega_max, stage cap). SET LIMIT does not
// raise speed. SET LIMIT TAU can only lower the stored ceiling.
// Knee motion is refused in HUMAN_FIRST and HUMAN_VOLUNTEER.
// Move time is lengthened so 1.875*|dq|/T <= effective omega.
// OVERSPEED (safety check 8) is 1.3x the effective omega, not the kit cap.

#include "config.h"
#include "kit_params.h"
#include "types.h"

struct MotionLimits {
  float tau_nm;
  float omega_rad_s;
  float overspeed_rad_s;  // kOverspeedRatio * omega_rad_s
  bool motion_allowed;
};

const char* stage_name(TestStage stage);
bool stage_from_name(const char* name, TestStage* out);

// True for a knee kit in either HUMAN_* stage, and for any id that is
// not a real kit. Rig stages allow elbow and knee.
bool stage_blocks_motion(TestStage stage, KitId kit);

// set_limit_nm is the stored SET LIMIT ceiling (only ever lowered).
// It starts at the actuator peak so it does not bind until a command.
MotionLimits stage_limits(TestStage stage, KitId kit, float set_limit_nm);

// Accept requested only when it is strictly below *session_nm and >= 0.
// Does not change *session_nm on failure.
bool stage_try_lower_tau(float* session_nm, float requested_nm);

// Any stage change, including a raise, is allowed only in IDLE.
// On success *current is updated. On failure it is left alone.
bool stage_try_set(DeviceState state, TestStage requested, TestStage* current);

// Lengthen requested_s so the minimum-jerk peak stays within omega_rad_s.
// If omega_rad_s <= 0, returns requested_s (the caller must not start motion).
float stage_clamp_move_time(float requested_s, float dq_rad, float omega_rad_s);
