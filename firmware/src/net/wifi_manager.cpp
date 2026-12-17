#include "wifi_manager.h"
#include <cstring>

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <ESPmDNS.h>
#include <Preferences.h>
#include <WiFi.h>
#endif

namespace net {

namespace {
constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS = 12000;
constexpr uint8_t WIFI_MAX_ATTEMPTS = 3;
constexpr uint32_t WIFI_RECONNECT_INTERVAL_MS = 15000;
}  // namespace

WiFiManager::WiFiManager()
    : hasCreds_(false),
      ssid_{},
      password_{},
      apSsid_("LED-Control-Setup"),
      apPassword_("ledsetup92"),
      mode_(state::NetworkMode::Offline),
      stateEnteredMs_(0),
      connectAttempts_(0),
      lastReconnectCheckMs_(0),
      mdnsStarted_(false) {}

void WiFiManager::begin(state::DeviceStateManager& stateMgr, uint32_t nowMs) {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_wifi", true)) {
    const size_t sLen = prefs.getString("ssid", ssid_, sizeof(ssid_));
    prefs.getString("pass", password_, sizeof(password_));
    hasCreds_ = sLen > 0;
    prefs.end();
  }
#endif

  if (hasCreds_) {
    connectAttempts_ = 0;
    startStationConnect(nowMs);
    stateMgr.setNetworkState(mode_, false, false, "0.0.0.0", nowMs);
  } else {
    startApFallback(stateMgr, nowMs);
  }
}

bool WiFiManager::saveCredentials(const char* ssid, const char* password) {
  if (ssid == nullptr || ssid[0] == '\0') {
    return false;
  }
  std::strncpy(ssid_, ssid, sizeof(ssid_) - 1);
  ssid_[sizeof(ssid_) - 1] = '\0';
  if (password != nullptr) {
    std::strncpy(password_, password, sizeof(password_) - 1);
    password_[sizeof(password_) - 1] = '\0';
  } else {
    password_[0] = '\0';
  }
  hasCreds_ = true;

#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_wifi", false)) {
    prefs.putString("ssid", ssid_);
    prefs.putString("pass", password_);
    prefs.end();
  }
#endif
  connectAttempts_ = 0;
  startStationConnect(0);
  return true;
}

void WiFiManager::resetCredentials(state::DeviceStateManager& stateMgr, uint32_t nowMs) {
  std::memset(ssid_, 0, sizeof(ssid_));
  std::memset(password_, 0, sizeof(password_));
  hasCreds_ = false;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_wifi", false)) {
    prefs.clear();
    prefs.end();
  }
  WiFi.disconnect(true, true);
#endif
  startApFallback(stateMgr, nowMs);
}

void WiFiManager::startStationConnect(uint32_t nowMs) {
  mode_ = state::NetworkMode::StationConnecting;
  stateEnteredMs_ = nowMs;
  mdnsStarted_ = false;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid_, password_);
#endif
}

void WiFiManager::startApFallback(state::DeviceStateManager& stateMgr, uint32_t nowMs) {
  mode_ = state::NetworkMode::ApFallback;
  stateEnteredMs_ = nowMs;
  mdnsStarted_ = false;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  WiFi.mode(WIFI_AP);
  WiFi.softAP(apSsid_, apPassword_);
  const String apIp = WiFi.softAPIP().toString();
  stateMgr.setNetworkState(mode_, false, true, apIp.c_str(), nowMs);
#else
  stateMgr.setNetworkState(mode_, false, true, "192.168.4.1", nowMs);
#endif
}

void WiFiManager::tick(state::DeviceStateManager& stateMgr, uint32_t nowMs) {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  if (mode_ == state::NetworkMode::StationConnecting) {
    if (WiFi.status() == WL_CONNECTED) {
      mode_ = state::NetworkMode::StationConnected;
      if (!mdnsStarted_) {
        mdnsStarted_ = MDNS.begin("led-control");
        if (mdnsStarted_) {
          MDNS.addService("http", "tcp", 80);
          MDNS.addService("ws", "tcp", 81);
        }
      }
      const String ip = WiFi.localIP().toString();
      stateMgr.setNetworkState(mode_, true, false, ip.c_str(), nowMs);
      return;
    }
    if ((nowMs - stateEnteredMs_) >= WIFI_CONNECT_TIMEOUT_MS) {
      ++connectAttempts_;
      if (connectAttempts_ >= WIFI_MAX_ATTEMPTS) {
        startApFallback(stateMgr, nowMs);
      } else {
        startStationConnect(nowMs);
      }
    }
    return;
  }

  if (mode_ == state::NetworkMode::StationConnected && WiFi.status() != WL_CONNECTED) {
    if ((nowMs - lastReconnectCheckMs_) >= WIFI_RECONNECT_INTERVAL_MS) {
      lastReconnectCheckMs_ = nowMs;
      startStationConnect(nowMs);
      stateMgr.setNetworkState(mode_, false, false, "0.0.0.0", nowMs);
    }
  }
#else
  (void)stateMgr;
  (void)nowMs;
#endif
}

}  // namespace net
