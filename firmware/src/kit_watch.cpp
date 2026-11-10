#include "kit_watch.h"

namespace {

bool armed_family(DeviceState state) {
  return state == STATE_ARMED || state == STATE_ASSIST || state == STATE_HOLD ||
         state == STATE_RETURN;
}

}  // namespace

void kit_watch_init(KitWatch* watch) {
  if (!watch) return;
  watch->captured = KIT_UNKNOWN;
  watch->has_capture = false;
  watch->stable = KIT_UNKNOWN;
  watch->has_stable = false;
  watch->pending = KIT_UNKNOWN;
  watch->pending_ms = 0.0f;
  watch->have_pending = false;
}

void kit_watch_release(KitWatch* watch) {
  if (!watch) return;
  watch->has_capture = false;
  watch->captured = KIT_UNKNOWN;
}

bool kit_watch_capture(KitWatch* watch) {
  if (!watch || !watch->has_stable) return false;
  if (watch->pending != watch->stable) return false;
  if (!(watch->pending_ms >= kKitChangeDebounceMs)) return false;
  if (!kit_allows_motion(watch->stable)) return false;
  watch->captured = watch->stable;
  watch->has_capture = true;
  return true;
}

KitWatchOut kit_watch_step(KitWatch* watch, KitId sample, float dt_ms, DeviceState state) {
  KitWatchOut out;
  out.limits_kit = KIT_UNKNOWN;
  out.have_limits = false;
  out.kit_changed = false;
  out.reset_kit_ok = false;
  out.captured = KIT_UNKNOWN;
  out.has_capture = false;
  if (!watch) return out;
  if (dt_ms < 0.0f) dt_ms = 0.0f;

  if (!watch->have_pending || sample != watch->pending) {
    watch->pending = sample;
    watch->pending_ms = dt_ms;
    watch->have_pending = true;
  } else {
    watch->pending_ms += dt_ms;
  }

  const bool settled = watch->pending_ms >= kKitChangeDebounceMs;
  if (settled) {
    watch->stable = watch->pending;
    watch->has_stable = true;
  }
  const bool steady_valid = settled && kit_allows_motion(watch->pending);

  if (watch->has_capture && armed_family(state) && settled && watch->stable != watch->captured) {
    out.kit_changed = true;
  }

  // Armed motion, and the fault that ends it, keep the captured limits.
  if (watch->has_capture && (armed_family(state) || state == STATE_FAULT)) {
    out.limits_kit = watch->captured;
    out.have_limits = kit_allows_motion(watch->captured);
  } else if (steady_valid) {
    out.limits_kit = watch->stable;
    out.have_limits = true;
  }

  out.reset_kit_ok = steady_valid;
  out.captured = watch->captured;
  out.has_capture = watch->has_capture;
  return out;
}
