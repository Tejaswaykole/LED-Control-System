#include <unity.h>

#include "config/pixel_mapping.h"
#include "firmware_config.h"
#include "hardware_config.h"
#include "input/touch_sensor.h"
#include "led/brightness_manager.h"
#include "led/led_driver.h"
#include "sensors/ky037_audio.h"

void test_configuration_constants() {
  TEST_ASSERT_EQUAL_UINT16(92, led_config::LED_PIXEL_COUNT);
  TEST_ASSERT_EQUAL_UINT16(7, led_config::LED_START_REFERENCE_INDEX);
  TEST_ASSERT_EQUAL_UINT8(155, fw_config::BRIGHTNESS_DEFAULT_TARGET);
  TEST_ASSERT_FALSE(led_config::LED_HARDWARE_VERIFIED);
}

void test_led_index_boundaries_and_safe_startup() {
  led_driver::SafeLedDriver driver;
  TEST_ASSERT_TRUE(driver.begin());
  TEST_ASSERT_EQUAL_UINT8(0, driver.brightness());
  TEST_ASSERT_EQUAL_UINT16(92, driver.pixelCount());

  TEST_ASSERT_FALSE(driver.setPixel(-1, 10, 20, 30));
  TEST_ASSERT_FALSE(driver.setPixel(92, 10, 20, 30));
  TEST_ASSERT_TRUE(driver.setPixel(0, 10, 20, 30));
  TEST_ASSERT_TRUE(driver.setPixel(91, 40, 50, 60));

  led_driver::RgbColor px{};
  TEST_ASSERT_TRUE(driver.getPixel(91, px));
  TEST_ASSERT_EQUAL_UINT8(40, px.r);
  TEST_ASSERT_EQUAL_UINT8(50, px.g);
  TEST_ASSERT_EQUAL_UINT8(60, px.b);

  driver.clearAll();
  TEST_ASSERT_TRUE(driver.getPixel(91, px));
  TEST_ASSERT_EQUAL_UINT8(0, px.r);
  TEST_ASSERT_EQUAL_UINT8(0, px.g);
  TEST_ASSERT_EQUAL_UINT8(0, px.b);
}

void test_pixel_mapping_and_unverified_delta() {
  led_mapping::PixelMapping mapping;
  TEST_ASSERT_EQUAL_UINT16(90, mapping.mappedEdgeSum());
  TEST_ASSERT_EQUAL_UINT16(2, mapping.unmappedPixelCount());

  // Default start reference is LED 7 clockwise
  TEST_ASSERT_EQUAL_INT32(7, mapping.toPhysicalIndex(0));
  TEST_ASSERT_EQUAL_INT32(8, mapping.toPhysicalIndex(1));
  TEST_ASSERT_EQUAL_INT32(6, mapping.toPhysicalIndex(91));
  TEST_ASSERT_EQUAL_INT32(-1, mapping.toPhysicalIndex(92));

  // Calibrated profile must reject sum != 92 when edgesCalibrated == true
  auto bad = led_mapping::PixelMapping::defaultUnverifiedProfile();
  bad.edgesCalibrated = true;
  TEST_ASSERT_FALSE(mapping.applyCalibration(bad));

  auto good = bad;
  good.edgeLengths[0] = 16;
  good.edgeLengths[2] = 16;
  TEST_ASSERT_TRUE(mapping.applyCalibration(good));
  TEST_ASSERT_EQUAL_UINT16(0, mapping.unmappedPixelCount());
}

void test_touch_debounce_single_event_per_hold() {
  input::TouchSensor touch(true, 35);
  touch.begin();

  // Bounce at t=10ms -> must not trigger yet
  TEST_ASSERT_FALSE(touch.update(true, 10));
  TEST_ASSERT_FALSE(touch.update(false, 20));
  TEST_ASSERT_FALSE(touch.update(true, 30));

  // Stable held past 35ms -> triggers once at t=65ms
  TEST_ASSERT_TRUE(touch.update(true, 65));
  // Continued hold -> must NOT re-trigger
  TEST_ASSERT_FALSE(touch.update(true, 100));
  TEST_ASSERT_FALSE(touch.update(true, 500));

  // Release & debounce
  TEST_ASSERT_FALSE(touch.update(false, 520));
  TEST_ASSERT_FALSE(touch.update(false, 560));

  // Second clean touch triggers once
  TEST_ASSERT_FALSE(touch.update(true, 600));
  TEST_ASSERT_TRUE(touch.update(true, 640));
}

void test_audio_baseline_and_threshold() {
  sensors::Ky037Audio audio;
  audio.begin();
  audio.setNoiseThreshold(50);

  // Quiet baseline around 2000
  for (uint32_t t = 0; t < 20; ++t) {
    auto tel = audio.processSample(2000, t * 5);
    TEST_ASSERT_FALSE(tel.aboveNoiseThreshold);
  }

  // Loud spike well above baseline + threshold
  auto spike = audio.processSample(2400, 150);
  TEST_ASSERT_TRUE(spike.aboveNoiseThreshold);
  TEST_ASSERT_TRUE(spike.rawAmplitude > 50);
  TEST_ASSERT_TRUE(spike.filteredAmplitude > 0.0f);
}

void test_brightness_ceiling_and_ramp() {
  led_driver::BrightnessManager bm(200, 155);
  TEST_ASSERT_EQUAL_UINT8(0, bm.current());
  TEST_ASSERT_EQUAL_UINT8(155, bm.target());

  bm.setTarget(255);
  TEST_ASSERT_EQUAL_UINT8(200, bm.target());  // Clamped to ceiling

  TEST_ASSERT_TRUE(bm.update(20));
  TEST_ASSERT_TRUE(bm.current() > 0 && bm.current() < 200);

  bm.forceOff();
  TEST_ASSERT_EQUAL_UINT8(0, bm.current());
  TEST_ASSERT_EQUAL_UINT8(0, bm.target());
}
