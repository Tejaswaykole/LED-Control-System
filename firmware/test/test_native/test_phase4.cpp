#include <unity.h>

#include "config/pixel_mapping.h"
#include "led/brightness_manager.h"
#include "led/effects/ambient/ambient_themes.h"
#include "led/effects/games/game_animations.h"
#include "led/effects/indoor/indoor_shows.h"
#include "led/effects/music/music_reactive.h"
#include "led/effects/rgb/rgb_effects.h"
#include "led/engine/LightingEngine.h"
#include "led/led_driver.h"

void test_mode_switching_and_touch_cycle() {
  led_engine::LightingEngine engine;
  engine.begin();
  TEST_ASSERT_EQUAL_UINT8(1, static_cast<uint8_t>(engine.modeManager().currentMode()));

  // Touch cycle: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 1
  for (uint8_t expected = 2; expected <= 6; ++expected) {
    auto next = engine.cycleModeByTouch(expected * 100u);
    TEST_ASSERT_EQUAL_UINT8(expected, static_cast<uint8_t>(next));
  }
  auto wrapped = engine.cycleModeByTouch(700u);
  TEST_ASSERT_EQUAL_UINT8(1, static_cast<uint8_t>(wrapped));
}

void test_effect_counts_and_ambient_themes() {
  TEST_ASSERT_EQUAL_UINT8(8, led_engine::RgbEffectsMode::effectCount());
  TEST_ASSERT_EQUAL_UINT8(10, led_engine::IndoorShowsMode::sceneCount());
  TEST_ASSERT_EQUAL_UINT8(10, led_engine::GameAnimationsMode::animationCount());
  TEST_ASSERT_EQUAL_UINT8(30, led_engine::AmbientThemesMode::themeCount());
  TEST_ASSERT_EQUAL_UINT8(4, led_engine::MusicReactiveMode::effectCount());

  // Verify distinct names for first and last ambient themes
  TEST_ASSERT_EQUAL_STRING("Nordic Dawn", led_engine::AmbientThemesMode::themeSpec(1).name);
  TEST_ASSERT_EQUAL_STRING("Obsidian Halo", led_engine::AmbientThemesMode::themeSpec(30).name);
}

void test_game_and_ambient_auto_cycling() {
  led_engine::GameAnimationsMode games;
  games.setAutoCycle(true, 18000);
  TEST_ASSERT_EQUAL_UINT8(1, games.activeAnimationId(0, 1));
  TEST_ASSERT_EQUAL_UINT8(2, games.activeAnimationId(18000, 1));
  TEST_ASSERT_EQUAL_UINT8(10, games.activeAnimationId(162000, 1));

  led_engine::AmbientThemesMode ambient;
  ambient.setAutoCycle(true, 18000);
  TEST_ASSERT_EQUAL_UINT8(1, ambient.activeThemeId(0, 5));
  TEST_ASSERT_EQUAL_UINT8(2, ambient.activeThemeId(18000, 5));

  ambient.setAutoCycle(false, 18000);
  TEST_ASSERT_EQUAL_UINT8(17, ambient.activeThemeId(18000, 17));
}

void test_transition_interruption_and_power_off() {
  led_engine::LightingEngine engine;
  led_mapping::PixelMapping mapping;
  led_driver::BrightnessManager brightness(200, 155);
  led_driver::SafeLedDriver driver;
  driver.begin();
  engine.begin();

  sensors::AudioTelemetry quiet{2000, 2000.0f, 0, 0.0f, false};

  engine.selectMode(led_engine::PrimaryMode::RGB_EFFECTS, 10);
  engine.tick(20, quiet, false, mapping, brightness, driver);

  // Interrupt transition immediately with Mode 5
  engine.selectMode(led_engine::PrimaryMode::AMBIENT_THEMES, 40);
  TEST_ASSERT_TRUE(engine.transitions().isTransitioning());
  engine.tick(60, quiet, false, mapping, brightness, driver);

  // Power off transitions safely without reset
  engine.setPower(false, 80);
  TEST_ASSERT_FALSE(engine.power());
}

void test_music_reactive_manual_auto_and_invalid_fallback() {
  led_engine::MusicReactiveMode music;
  led_engine::FrameBuffer buf{};
  led_engine::EffectContext ctx{};
  ctx.pixelCount = 92;
  ctx.nowMs = 1000;
  ctx.primaryColor = {56, 189, 248};
  ctx.palette = {{{56, 189, 248}, {129, 140, 248}, {52, 211, 153}, {244, 114, 182}}};

  // Invalid mic input -> safe neutral ambient fallback (non-zero calm blue, no crash)
  ctx.audioValid = false;
  music.render(ctx, buf);
  TEST_ASSERT_TRUE(buf[0].b > 0);
  TEST_ASSERT_EQUAL_UINT8(buf[0].r, buf[91].r);

  // Manual vs Auto selection
  ctx.audioValid = true;
  ctx.musicAutoCycle = false;
  ctx.subEffectId = 3;
  TEST_ASSERT_EQUAL_UINT8(3, music.activeEffectId(ctx));

  ctx.musicAutoCycle = true;
  ctx.musicCycleIntervalSec = 10;
  ctx.nowMs = 20000;
  TEST_ASSERT_EQUAL_UINT8(3, music.activeEffectId(ctx));
}
