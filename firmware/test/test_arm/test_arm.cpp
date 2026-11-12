#include <unity.h>

#include "arm_button.h"

void setUp(void) {}
void tearDown(void) {}

static bool any_edge(ArmButton* button, bool pin_low, float total_ms, float step_ms) {
  float t = 0.0f;
  bool saw = false;
  while (t < total_ms) {
    if (arm_button_step(button, pin_low, step_ms)) saw = true;
    t += step_ms;
  }
  return saw;
}

void test_held_button_through_reset_never_arms(void) {
  ArmButton button;
  arm_button_reset(&button);
  // Held LOW across the reset, and kept held.
  TEST_ASSERT_FALSE(any_edge(&button, true, 500.0f, 1.0f));
  arm_button_reset(&button);
  TEST_ASSERT_FALSE(any_edge(&button, true, 200.0f, 1.0f));
}

void test_stuck_low_pin_never_arms(void) {
  ArmButton button;
  arm_button_reset(&button);
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 50.0f));
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 1000.0f));
  TEST_ASSERT_FALSE(button.qualified);
}

void test_release_then_debounced_press_arms_once(void) {
  ArmButton button;
  arm_button_reset(&button);

  // 49 ms released is not enough, even followed by a long press.
  TEST_ASSERT_FALSE(arm_button_step(&button, false, 49.0f));
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 30.0f));

  arm_button_reset(&button);
  TEST_ASSERT_FALSE(arm_button_step(&button, false, 50.0f));
  TEST_ASSERT_TRUE(button.qualified);
  // Press shorter than the debounce does not arm.
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 19.0f));
  TEST_ASSERT_TRUE(arm_button_step(&button, true, 1.0f));
  // Held down: no second edge.
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 100.0f));

  // After another qualified release, one new press arms again.
  TEST_ASSERT_FALSE(arm_button_step(&button, false, 50.0f));
  TEST_ASSERT_TRUE(arm_button_step(&button, true, 20.0f));
  TEST_ASSERT_FALSE(arm_button_step(&button, true, 20.0f));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_held_button_through_reset_never_arms);
  RUN_TEST(test_stuck_low_pin_never_arms);
  RUN_TEST(test_release_then_debounced_press_arms_once);
  return UNITY_END();
}
