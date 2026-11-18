#pragma once
// START/ARM (pin 4, active LOW) is edge-triggered. QA F1 / QA-T-S08.
//
// After boot or an accepted RESET the pin must be seen released (HIGH)
// for at least kArmReleaseQualifyMs. Only then does a new press, held
// for kArmPressDebounceMs, produce one arm edge. A button held through
// RESET, or a pin stuck LOW, never arms.

#include "config.h"

#include <stdbool.h>

struct ArmButton {
  float release_ms;
  float press_ms;
  bool qualified;
  bool edge_sent;
};

void arm_button_reset(ArmButton* button);

// pin_low is true when pin 4 reads LOW (pressed). Returns true for exactly
// one call when a qualified, debounced press is detected.
bool arm_button_step(ArmButton* button, bool pin_low, float dt_ms);
