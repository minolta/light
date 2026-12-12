#include <Arduino.h>
#include <unity.h>
#include "Light.h"

constexpr uint8_t PIN_PIR = D5;
constexpr uint8_t PIN_LED = D6;

Light light(PIN_PIR, PIN_LED, 400, 3000, A0, 1500);

void setUp(void) {}
void tearDown(void) {}

void test_setters_and_getters_on_esp8266(void) {
  light.begin();
  light.setHoldTime(6000);
  light.setLightThreshold(300);
  light.setLightPin(A0);
  light.setDetectDelaySec(2.0f);

  TEST_ASSERT_EQUAL_UINT32(6000, light.getHoldTime());
  TEST_ASSERT_EQUAL(300, light.getLightThreshold());
  TEST_ASSERT_EQUAL(A0, light.getLightPin());
  TEST_ASSERT_EQUAL_UINT32(2000, light.getDetectDelayMs());
  TEST_ASSERT_EQUAL(LOW, digitalRead(PIN_LED));
}

void test_update_loop_runs(void) {
  light.begin();
  light.update();
  TEST_ASSERT_TRUE(true);
}

void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_setters_and_getters_on_esp8266);
  RUN_TEST(test_update_loop_runs);
  UNITY_END();
}

void loop() {}