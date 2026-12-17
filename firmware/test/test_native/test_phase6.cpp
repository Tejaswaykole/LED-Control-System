#include <unity.h>

#include "cloud/cloud_client.h"
#include "led/brightness_manager.h"
#include "led/engine/LightingEngine.h"
#include "state/device_state_manager.h"

void test_cloud_client_topics_and_idempotency() {
  cloud::CloudClient client;
  char buf[96];

  TEST_ASSERT_TRUE(client.formatTopic("commands", buf, sizeof(buf)));
  TEST_ASSERT_EQUAL_STRING("led-control/esp32-led-92px/commands", buf);

  TEST_ASSERT_TRUE(client.formatTopic("ack", buf, sizeof(buf)));
  TEST_ASSERT_EQUAL_STRING("led-control/esp32-led-92px/ack", buf);

  // Duplicate command detection
  TEST_ASSERT_FALSE(client.isDuplicateCommand("cmd-001"));
  TEST_ASSERT_TRUE(client.isDuplicateCommand("cmd-001"));
  TEST_ASSERT_FALSE(client.isDuplicateCommand("cmd-002"));
}

void test_cloud_client_offline_first_independence() {
  state::DeviceStateManager stateMgr;
  led_engine::LightingEngine engine;
  led_driver::BrightnessManager brightness(200, 155);
  cloud::CloudClient client;

  stateMgr.begin();
  engine.begin();
  client.begin(stateMgr);

  // Unpaired + offline: tick must return cleanly without altering engine state
  TEST_ASSERT_FALSE(client.isPaired());
  client.tick(1000, stateMgr, engine, brightness);
  TEST_ASSERT_EQUAL_INT(static_cast<int>(cloud::CloudStatus::Unpaired),
                        static_cast<int>(client.status()));

  // Provisioned but Wi-Fi offline: status is Offline, lighting engine unaffected
  TEST_ASSERT_TRUE(client.saveProvisioning("broker.example.com", 8883, "esp32-led-92px", "tok", "CA"));
  client.tick(2000, stateMgr, engine, brightness);
  TEST_ASSERT_EQUAL_INT(static_cast<int>(cloud::CloudStatus::Offline),
                        static_cast<int>(client.status()));

  // Remote command application + duplicate/invalid rejection
  TEST_ASSERT_TRUE(
      client.applyRemoteCommand("rem-1", "set_mode", 5, false, 3000, stateMgr, engine, brightness));
  TEST_ASSERT_EQUAL_UINT8(5, stateMgr.snapshot().mode);
  TEST_ASSERT_FALSE(
      client.applyRemoteCommand("rem-1", "set_mode", 2, false, 3100, stateMgr, engine, brightness));
  TEST_ASSERT_EQUAL_UINT8(5, stateMgr.snapshot().mode);
  TEST_ASSERT_FALSE(
      client.applyRemoteCommand("rem-2", "set_brightness", 999, false, 3200, stateMgr, engine, brightness));
}
