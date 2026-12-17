#include <unity.h>

#include "net/local_auth.h"
#include "net/wifi_manager.h"
#include "state/device_state_manager.h"

void test_device_state_manager_revisions_and_validation() {
  state::DeviceStateManager mgr;
  mgr.begin();
  TEST_ASSERT_EQUAL_UINT32(1, mgr.snapshot().revision);

  // Invalid mode rejected
  TEST_ASSERT_FALSE(mgr.setMode(0, state::InputSource::Web, 100));
  TEST_ASSERT_FALSE(mgr.setMode(7, state::InputSource::Web, 100));
  TEST_ASSERT_EQUAL_UINT32(1, mgr.snapshot().revision);

  // Valid mode change bumps revision and records source
  TEST_ASSERT_TRUE(mgr.setMode(5, state::InputSource::Touch, 200));
  TEST_ASSERT_EQUAL_UINT8(5, mgr.snapshot().mode);
  TEST_ASSERT_EQUAL_UINT32(2, mgr.snapshot().revision);
  TEST_ASSERT_EQUAL_STRING("touch", state::DeviceStateManager::inputSourceName(mgr.snapshot().lastInputSource));

  // Mode 5 allows 1..30 themes; 31 rejected
  TEST_ASSERT_TRUE(mgr.setSubEffect(30, state::InputSource::Mobile, 300));
  TEST_ASSERT_FALSE(mgr.setSubEffect(31, state::InputSource::Mobile, 310));
}

void test_local_auth_token_verification() {
  net::LocalAuth auth;
  auth.begin();
  // Unprovisioned state allows onboarding
  TEST_ASSERT_FALSE(auth.hasConfiguredToken());
  TEST_ASSERT_TRUE(auth.verifyToken("anything"));

  auth.setToken("secret-local-token");
  TEST_ASSERT_TRUE(auth.hasConfiguredToken());
  TEST_ASSERT_TRUE(auth.verifyToken("secret-local-token"));
  TEST_ASSERT_FALSE(auth.verifyToken("wrong-token"));
  TEST_ASSERT_FALSE(auth.verifyToken(nullptr));

  auth.clearToken();
  TEST_ASSERT_FALSE(auth.hasConfiguredToken());
}

void test_wifi_manager_ap_fallback_when_unconfigured() {
  state::DeviceStateManager mgr;
  mgr.begin();
  net::WiFiManager wifi;
  wifi.begin(mgr, 0);

  TEST_ASSERT_EQUAL_INT(static_cast<int>(state::NetworkMode::ApFallback),
                        static_cast<int>(mgr.snapshot().networkMode));
  TEST_ASSERT_TRUE(mgr.snapshot().provisioningActive);
  TEST_ASSERT_FALSE(mgr.snapshot().wifiConnected);
}
