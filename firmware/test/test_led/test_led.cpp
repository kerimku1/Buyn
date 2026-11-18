#include <unity.h>

#include "hal_test.h"
#include "status_led.h"

void setUp(void) { hal_test_reset(); }

void tearDown(void) {}

void test_inject_mode_holds_led_and_one_rising_edge(void) {
  StatusLed led;
  status_led_init(&led);
  hal_test_reset();
  led.on = false;

  // Heartbeat would toggle. Injection mode ignores it and stays low.
  TEST_ASSERT_FALSE(status_led_step(&led, true, false, true));
  TEST_ASSERT_FALSE(status_led_step(&led, true, false, false));
  TEST_ASSERT_FALSE(status_led_step(&led, true, false, true));
  TEST_ASSERT_EQUAL_INT(0, hal_test_led_rising_edges());
  TEST_ASSERT_FALSE(hal_test_led_on());

  // The injection instant is the only rising edge. QA-T-S06.
  TEST_ASSERT_TRUE(status_led_step(&led, true, true, false));
  TEST_ASSERT_EQUAL_INT(1, hal_test_led_rising_edges());
  TEST_ASSERT_TRUE(hal_test_led_on());

  TEST_ASSERT_TRUE(status_led_step(&led, true, false, true));
  TEST_ASSERT_TRUE(status_led_step(&led, true, false, false));
  TEST_ASSERT_TRUE(status_led_step(&led, true, true, true));
  TEST_ASSERT_EQUAL_INT(1, hal_test_led_rising_edges());
  TEST_ASSERT_TRUE(hal_test_led_on());
}

void test_heartbeat_blinks_when_injection_is_off(void) {
  StatusLed led;
  status_led_init(&led);
  hal_test_reset();
  led.on = false;

  TEST_ASSERT_TRUE(status_led_step(&led, false, false, true));
  TEST_ASSERT_FALSE(status_led_step(&led, false, false, false));
  TEST_ASSERT_TRUE(status_led_step(&led, false, false, true));
  TEST_ASSERT_EQUAL_INT(2, hal_test_led_rising_edges());
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_inject_mode_holds_led_and_one_rising_edge);
  RUN_TEST(test_heartbeat_blinks_when_injection_is_off);
  return UNITY_END();
}
