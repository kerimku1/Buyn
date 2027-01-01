#include "stage.h"

#include "trajectory.h"

#include <string.h>

namespace {

float min2(float a, float b) { return (a < b) ? a : b; }

float stage_tau_cap(TestStage stage, float kit_tau) {
  switch (stage) {
    case STAGE_RIG_BRINGUP: return kTauBringupNm;
    case STAGE_RIG_FULL: return kit_tau;
    case STAGE_HUMAN_FIRST: return kStageHumanFirstTauNm;
    case STAGE_HUMAN_VOLUNTEER: return kStageHumanVolunteerTauNm;
  }
  return 0.0f;
}

float stage_omega_cap(TestStage stage) {
  switch (stage) {
    case STAGE_RIG_BRINGUP: return kOmegaMaxRadS;
    case STAGE_RIG_FULL: return kOmegaMaxRadS;
    case STAGE_HUMAN_FIRST: return kStageHumanFirstOmega;
    case STAGE_HUMAN_VOLUNTEER: return kStageHumanVolunteerOmega;
  }
  return 0.0f;
}

bool human_stage(TestStage stage) {
  return stage == STAGE_HUMAN_FIRST || stage == STAGE_HUMAN_VOLUNTEER;
}

}  // namespace

const char* stage_name(TestStage stage) {
  switch (stage) {
    case STAGE_RIG_BRINGUP: return "RIG_BRINGUP";
    case STAGE_RIG_FULL: return "RIG_FULL";
    case STAGE_HUMAN_FIRST: return "HUMAN_FIRST";
    case STAGE_HUMAN_VOLUNTEER: return "HUMAN_VOLUNTEER";
  }
  return "RIG_BRINGUP";
}

bool stage_from_name(const char* name, TestStage* out) {
  if (!name || !out) return false;
  if (strcmp(name, "RIG_BRINGUP") == 0) {
    *out = STAGE_RIG_BRINGUP;
    return true;
  }
  if (strcmp(name, "RIG_FULL") == 0) {
    *out = STAGE_RIG_FULL;
    return true;
  }
  if (strcmp(name, "HUMAN_FIRST") == 0) {
    *out = STAGE_HUMAN_FIRST;
    return true;
  }
  if (strcmp(name, "HUMAN_VOLUNTEER") == 0) {
    *out = STAGE_HUMAN_VOLUNTEER;
    return true;
  }
  return false;
}

bool stage_blocks_motion(TestStage stage, KitId kit) {
  if (kit != KIT_ELBOW && kit != KIT_KNEE) return true;
  if (human_stage(stage) && kit == KIT_KNEE) return true;
  return false;
}

MotionLimits stage_limits(TestStage stage, KitId kit, float set_limit_nm) {
  MotionLimits out;
  out.tau_nm = 0.0f;
  out.omega_rad_s = 0.0f;
  out.overspeed_rad_s = 0.0f;
  out.motion_allowed = false;
  if (stage_blocks_motion(stage, kit)) {
    // D-015. Knee motion stays refused. The knee OVERSPEED trip is still set:
    // D-024: 0.65 rad/s at every stage, including rig and human stages
    // (commanded clamp 0.585 rad/s). The old 0.9 rad/s is not used.
    if (kit == KIT_KNEE && human_stage(stage)) {
      out.overspeed_rad_s = knee_human_overspeed_trip(stage_omega_cap(stage));
    }
    return out;
  }

  const KitParams* kp = kit_params_for(kit);
  if (!kp) return out;

  const float tau_cap = stage_tau_cap(stage, kp->tau_max);
  const float omega_cap = stage_omega_cap(stage);
  float tau = min2(kp->tau_max, tau_cap);
  tau = min2(tau, set_limit_nm);
  tau = min2(tau, kMountTorqueCeilingNm);
  if (kRigTorqueHoldOn && (stage == STAGE_RIG_BRINGUP || stage == STAGE_RIG_FULL)) {
    tau = min2(tau, kRigTorqueHoldNm);
  }
  if (tau < 0.0f) tau = 0.0f;
  float omega = min2(kp->omega_max, omega_cap);
  if (omega < 0.0f) omega = 0.0f;

  out.tau_nm = tau;
  out.omega_rad_s = omega;
  // D-024: the knee trip is 0.65 rad/s on the rig as well as the human stages.
  out.overspeed_rad_s = (kit == KIT_KNEE) ? knee_human_overspeed_trip(omega)
                                          : stage_overspeed_trip(omega);
  out.motion_allowed = true;
  return out;
}

bool human_stages_compiled(void) {
  // Off unless the build explicitly defines the flag. Do not set that
  // flag until QA has signed the Human-Test Gate.
#ifdef BUYN_ENABLE_HUMAN_STAGES
  return true;
#else
  return false;
#endif
}

const char* stage_command_result(DeviceState state, TestStage requested,
                                 bool human_stages_enabled) {
  if (state != STATE_IDLE) return "ERR stage only in IDLE";
  if (!human_stages_enabled &&
      (requested == STAGE_HUMAN_FIRST || requested == STAGE_HUMAN_VOLUNTEER)) {
    return "ERR human stage locked";
  }
  return nullptr;
}

bool stage_try_lower_tau(float* session_nm, float requested_nm) {
  if (!session_nm) return false;
  if (!(requested_nm >= 0.0f)) return false;
  if (!(requested_nm < *session_nm)) return false;
  *session_nm = requested_nm;
  return true;
}

bool stage_try_set(DeviceState state, TestStage requested, TestStage* current,
                   bool human_stages_enabled) {
  if (!current) return false;
  if (stage_command_result(state, requested, human_stages_enabled) != nullptr) return false;
  *current = requested;
  return true;
}

float stage_overspeed_trip(float omega_eff_rad_s) {
  if (!(omega_eff_rad_s > 0.0f)) return 0.0f;
  float trip = kOverspeedRatio * omega_eff_rad_s;
  if (trip > kOmegaMaxRadS) trip = kOmegaMaxRadS;
  return trip;
}

float stage_clamp_move_time(float requested_s, float dq_rad, float omega_rad_s) {
  const float trip = stage_overspeed_trip(omega_rad_s);
  const float peak_lim = kPlanPeakFraction * trip;
  if (!(peak_lim > 0.0f)) return requested_s;
  float adq = dq_rad;
  if (adq < 0.0f) adq = -adq;
  const float t_min = kMinJerkPeakFactor * adq / peak_lim;
  if (!(requested_s > 0.0f)) return t_min;
  return (requested_s < t_min) ? t_min : requested_s;
}
