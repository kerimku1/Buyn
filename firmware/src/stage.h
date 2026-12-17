#pragma once
// Provisional test-stage limits. Medical advice via PM, not frozen.
// No D-number yet. Pending the QA Human-Test Gate (docs/team/05_QUALITY.md).
//
// Effective torque = min(kit tau_max, stage cap, SET LIMIT value).
// Effective speed  = min(kit omega_max, stage cap). SET LIMIT does not
// raise speed. SET LIMIT TAU can only lower the stored ceiling.
// Knee motion is refused in HUMAN_FIRST and HUMAN_VOLUNTEER.
// OVERSPEED trip = min(1.3 * effective omega, 2.0 rad/s) (REQ-06).
// Knee, every stage including the rig: min(1.3 * omega, 0.65 rad/s) (D-024).
// Move time is lengthened so the planned peak is at most 0.8 * that trip.
//
// BUYN_ENABLE_HUMAN_STAGES may be defined only after QA signs the
// Human-Test Gate. It is off unless the build sets it. Do not add it
// to platformio.ini.

#include "config.h"
#include "kit_params.h"
#include "types.h"

struct MotionLimits {
  float tau_nm;
  float omega_rad_s;
  float overspeed_rad_s;  // min(1.3 * omega, 2.0); knee caps at 0.65 (D-024)
  bool motion_allowed;
};

// True only when this build was compiled with BUYN_ENABLE_HUMAN_STAGES.
bool human_stages_compiled(void);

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

// Any stage change is allowed only in IDLE. Human stages also require
// human_stages_enabled (the build flag). On success *current is updated.
// On failure it is left alone.
bool stage_try_set(DeviceState state, TestStage requested, TestStage* current,
                   bool human_stages_enabled);

// nullptr when the command is accepted. Otherwise the serial error line
// (also the log), without a newline.
const char* stage_command_result(DeviceState state, TestStage requested,
                                 bool human_stages_enabled);

// Trip speed for check 8. omega_eff is min(kit, stage). Never above 2.0.
float stage_overspeed_trip(float omega_eff_rad_s);

// Lengthen requested_s so the planned peak is <= 0.8 * the overspeed trip.
// If the trip is 0, returns requested_s (the caller must not start motion).
float stage_clamp_move_time(float requested_s, float dq_rad, float omega_rad_s);
