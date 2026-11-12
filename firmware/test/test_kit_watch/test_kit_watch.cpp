#include <unity.h>

#include "kit_watch.h"
#include "stage.h"

void setUp(void) {}
void tearDown(void) {}

static KitWatchOut feed(KitWatch* watch, KitId id, float dt_ms, DeviceState state) {
  return kit_watch_step(watch, id, dt_ms, state);
}

static void settle_and_capture(KitWatch* watch, KitId id) {
  kit_watch_init(watch);
  const KitWatchOut steady = feed(watch, id, kKitChangeDebounceMs, STATE_IDLE);
  TEST_ASSERT_TRUE(steady.reset_kit_ok);
  TEST_ASSERT_TRUE(kit_watch_capture(watch));
}

void test_elbow_to_knee_glitch_does_not_fault(void) {
  KitWatch watch;
  settle_and_capture(&watch, KIT_ELBOW);
  const KitWatchOut glitch = feed(&watch, KIT_KNEE, kKitChangeDebounceMs - 1.0f, STATE_ARMED);
  TEST_ASSERT_FALSE(glitch.kit_changed);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(glitch.limits_kit));
  const KitWatchOut back = feed(&watch, KIT_ELBOW, 1.0f, STATE_ARMED);
  TEST_ASSERT_FALSE(back.kit_changed);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(back.limits_kit));
}

void test_sustained_change_latches_and_keeps_captured_limits(void) {
  KitWatch watch;
  settle_and_capture(&watch, KIT_ELBOW);
  const KitWatchOut changed = feed(&watch, KIT_KNEE, kKitChangeDebounceMs, STATE_ARMED);
  TEST_ASSERT_TRUE(changed.kit_changed);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(changed.limits_kit));
  const MotionLimits lim = stage_limits(STAGE_RIG_FULL, changed.limits_kit, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 8.0f, lim.tau_nm);

  const KitWatchOut unplugged = feed(&watch, KIT_NO_KIT, kKitChangeDebounceMs, STATE_FAULT);
  TEST_ASSERT_FALSE(unplugged.reset_kit_ok);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(unplugged.limits_kit));
  const KitWatchOut shorted = feed(&watch, KIT_SHORT, kKitChangeDebounceMs, STATE_FAULT);
  TEST_ASSERT_FALSE(shorted.reset_kit_ok);
  const KitWatchOut unknown = feed(&watch, KIT_UNKNOWN, kKitChangeDebounceMs, STATE_FAULT);
  TEST_ASSERT_FALSE(unknown.reset_kit_ok);
}

void test_transient_under_debounce_is_not_a_steady_kit(void) {
  KitWatch watch;
  settle_and_capture(&watch, KIT_ELBOW);
  feed(&watch, KIT_KNEE, kKitChangeDebounceMs, STATE_ARMED);
  const KitWatchOut knee = feed(&watch, KIT_KNEE, kKitChangeDebounceMs, STATE_FAULT);
  TEST_ASSERT_TRUE(knee.reset_kit_ok);
  // A new id that has not finished the debounce is unstable.
  const KitWatchOut partial = feed(&watch, KIT_ELBOW, 10.0f, STATE_FAULT);
  TEST_ASSERT_FALSE(partial.reset_kit_ok);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(partial.limits_kit));
}

void test_elbow_to_knee_swap_then_reset_captures_knee(void) {
  KitWatch watch;
  settle_and_capture(&watch, KIT_ELBOW);

  const KitWatchOut fault = feed(&watch, KIT_KNEE, kKitChangeDebounceMs, STATE_ASSIST);
  TEST_ASSERT_TRUE(fault.kit_changed);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(fault.limits_kit));

  const KitWatchOut steady_knee = feed(&watch, KIT_KNEE, kKitChangeDebounceMs, STATE_FAULT);
  TEST_ASSERT_TRUE(steady_knee.reset_kit_ok);
  TEST_ASSERT_EQUAL_INT(KIT_ELBOW, static_cast<int>(steady_knee.limits_kit));

  kit_watch_release(&watch);
  const KitWatchOut idle = feed(&watch, KIT_KNEE, 1.0f, STATE_IDLE);
  TEST_ASSERT_TRUE(idle.reset_kit_ok);
  TEST_ASSERT_EQUAL_INT(KIT_KNEE, static_cast<int>(idle.limits_kit));
  TEST_ASSERT_FALSE(idle.has_capture);
  const MotionLimits knee_lim = stage_limits(STAGE_RIG_FULL, idle.limits_kit, 22.0f);
  TEST_ASSERT_FLOAT_WITHIN(1e-3f, 16.0f, knee_lim.tau_nm);

  TEST_ASSERT_TRUE(kit_watch_capture(&watch));
  const KitWatchOut armed = feed(&watch, KIT_KNEE, 1.0f, STATE_ARMED);
  TEST_ASSERT_TRUE(armed.has_capture);
  TEST_ASSERT_EQUAL_INT(KIT_KNEE, static_cast<int>(armed.captured));
  TEST_ASSERT_EQUAL_INT(KIT_KNEE, static_cast<int>(armed.limits_kit));
  TEST_ASSERT_FALSE(armed.kit_changed);
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_elbow_to_knee_glitch_does_not_fault);
  RUN_TEST(test_sustained_change_latches_and_keeps_captured_limits);
  RUN_TEST(test_transient_under_debounce_is_not_a_steady_kit);
  RUN_TEST(test_elbow_to_knee_swap_then_reset_captures_knee);
  return UNITY_END();
}
