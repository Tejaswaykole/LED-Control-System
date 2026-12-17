#include <unity.h>

void test_configuration_constants();
void test_led_index_boundaries_and_safe_startup();
void test_pixel_mapping_and_unverified_delta();
void test_touch_debounce_single_event_per_hold();
void test_audio_baseline_and_threshold();
void test_brightness_ceiling_and_ramp();

void test_mode_switching_and_touch_cycle();
void test_effect_counts_and_ambient_themes();
void test_game_and_ambient_auto_cycling();
void test_transition_interruption_and_power_off();
void test_music_reactive_manual_auto_and_invalid_fallback();

void test_device_state_manager_revisions_and_validation();
void test_local_auth_token_verification();
void test_wifi_manager_ap_fallback_when_unconfigured();

void test_cloud_client_topics_and_idempotency();
void test_cloud_client_offline_first_independence();

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_configuration_constants);
  RUN_TEST(test_led_index_boundaries_and_safe_startup);
  RUN_TEST(test_pixel_mapping_and_unverified_delta);
  RUN_TEST(test_touch_debounce_single_event_per_hold);
  RUN_TEST(test_audio_baseline_and_threshold);
  RUN_TEST(test_brightness_ceiling_and_ramp);

  RUN_TEST(test_mode_switching_and_touch_cycle);
  RUN_TEST(test_effect_counts_and_ambient_themes);
  RUN_TEST(test_game_and_ambient_auto_cycling);
  RUN_TEST(test_transition_interruption_and_power_off);
  RUN_TEST(test_music_reactive_manual_auto_and_invalid_fallback);

  RUN_TEST(test_device_state_manager_revisions_and_validation);
  RUN_TEST(test_local_auth_token_verification);
  RUN_TEST(test_wifi_manager_ap_fallback_when_unconfigured);

  RUN_TEST(test_cloud_client_topics_and_idempotency);
  RUN_TEST(test_cloud_client_offline_first_independence);
  return UNITY_END();
}
