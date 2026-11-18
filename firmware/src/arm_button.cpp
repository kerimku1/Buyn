#include "arm_button.h"

void arm_button_reset(ArmButton* button) {
  if (!button) return;
  button->release_ms = 0.0f;
  button->press_ms = 0.0f;
  button->qualified = false;
  button->edge_sent = false;
}

bool arm_button_step(ArmButton* button, bool pin_low, float dt_ms) {
  if (!button) return false;
  if (dt_ms < 0.0f) dt_ms = 0.0f;

  if (!pin_low) {
    button->press_ms = 0.0f;
    button->edge_sent = false;
    button->release_ms += dt_ms;
    if (button->release_ms >= kArmReleaseQualifyMs) button->qualified = true;
    return false;
  }

  button->release_ms = 0.0f;
  if (!button->qualified || button->edge_sent) return false;
  button->press_ms += dt_ms;
  if (button->press_ms >= kArmPressDebounceMs) {
    button->edge_sent = true;
    return true;
  }
  return false;
}
