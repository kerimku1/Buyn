#pragma once
// Kit captured at ARM (REQ-13, QA F3).
//
// While ARMED, ASSIST, HOLD, or RETURN, a decode that differs from the
// captured kit (another kit, NO_KIT, KIT_SHORT, or KIT_UNKNOWN) and that
// stays for kKitChangeDebounceMs latches KIT_CHANGED. Limits keep coming
// from the captured kit, never from the kit that appeared after ARM.
//
// RESET may clear KIT_CHANGED only when some valid kit (elbow or knee)
// has been steady for the debounce while the cause is being cleared. It
// does not have to be the original kit. That kit's limits load in IDLE,
// and the next ARM captures it. NO_KIT, KIT_SHORT, KIT_UNKNOWN, and an
// unstable decode still refuse RESET.

#include "config.h"
#include "kit_params.h"
#include "types.h"

struct KitWatch {
  KitId captured;
  bool has_capture;
  KitId stable;
  bool has_stable;
  KitId pending;
  float pending_ms;
  bool have_pending;
};

struct KitWatchOut {
  KitId limits_kit;
  bool have_limits;
  bool kit_changed;
  bool reset_kit_ok;
  KitId captured;
  bool has_capture;
};

void kit_watch_init(KitWatch* watch);

// Drop the captured kit after an accepted RESET. The debounce state stays,
// so a kit that is already steady remains the IDLE limit source.
void kit_watch_release(KitWatch* watch);

// Capture the steady valid kit. False when the decode is not steady.
bool kit_watch_capture(KitWatch* watch);

KitWatchOut kit_watch_step(KitWatch* watch, KitId sample, float dt_ms, DeviceState state);
