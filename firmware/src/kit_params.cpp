#include "kit_params.h"

namespace {

bool in_window(uint16_t adc, uint16_t center) {
  const uint16_t half = kKitAdcWindow;
  const uint16_t lo = (center > half) ? static_cast<uint16_t>(center - half) : 0;
  const uint32_t hi32 = static_cast<uint32_t>(center) + static_cast<uint32_t>(half);
  const uint16_t hi = (hi32 > 65535u) ? 65535u : static_cast<uint16_t>(hi32);
  return adc >= lo && adc <= hi;
}

}  // namespace

KitId kit_id_from_adc(uint16_t adc) {
  // REQ-13, IF-03. Elbow ~2048, knee ~2816, each +/- 150 counts.
  if (in_window(adc, kKitElbow.adc_center)) return KIT_ELBOW;
  if (in_window(adc, kKitKnee.adc_center)) return KIT_KNEE;
  if (adc > kKitAdcNoKitAbove) return KIT_NO_KIT;    // > 3900, open connector
  if (adc < kKitAdcShortBelow) return KIT_SHORT;     // < 200, shorted kit
  return KIT_UNKNOWN;
}

const KitParams* kit_params_for(KitId id) {
  if (id == KIT_ELBOW) return &kKitElbow;
  if (id == KIT_KNEE) return &kKitKnee;
  return nullptr;
}

bool kit_allows_motion(KitId id) {
  return id == KIT_ELBOW || id == KIT_KNEE;
}

bool kit_id_changed(KitId previous, KitId now) {
  return previous != now;
}

const char* kit_name(KitId id) {
  switch (id) {
    case KIT_ELBOW: return "elbow";
    case KIT_KNEE: return "knee";
    case KIT_NO_KIT: return "none";
    case KIT_SHORT: return "short";
    case KIT_UNKNOWN: return "unknown";
  }
  return "unknown";
}

float kit_clamp_session_tau(float requested_nm, const KitParams* kit) {
  float cap = kTauHardwarePeakNm;  // REQ-05
  if (kit && kit->tau_max < cap) cap = kit->tau_max;  // REQ-03 elbow, REQ-04 knee
  if (requested_nm < 0.0f) return 0.0f;
  if (requested_nm > cap) return cap;
  return requested_nm;
}
