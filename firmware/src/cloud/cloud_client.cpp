#include "cloud_client.h"
#include <cstdio>
#include <cstring>

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <ArduinoJson.h>
#include <Preferences.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#endif

namespace cloud {

#if defined(ARDUINO) && !defined(UNIT_TEST)
namespace {
WiFiClientSecure g_tlsClient;
PubSubClient g_mqtt(g_tlsClient);
char g_rootCa[2048] = {0};
}  // namespace
#endif

CloudClient::CloudClient()
    : paired_(false),
      status_(CloudStatus::Unpaired),
      brokerHost_{},
      brokerPort_(8883),
      deviceId_("esp32-led-92px"),
      deviceToken_{},
      lastReconnectAttemptMs_(0),
      lastReportedRevision_(0),
      lastCommandIds_{},
      nextCmdSlot_(0) {}

void CloudClient::begin(state::DeviceStateManager& stateMgr) {
  (void)stateMgr;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_cloud", true)) {
    prefs.getString("host", brokerHost_, sizeof(brokerHost_));
    brokerPort_ = prefs.getUShort("port", 8883);
    prefs.getString("dev_id", deviceId_, sizeof(deviceId_));
    prefs.getString("dev_tok", deviceToken_, sizeof(deviceToken_));
    prefs.getString("ca_pem", g_rootCa, sizeof(g_rootCa));
    prefs.end();
  }
  paired_ = (brokerHost_[0] != '\0' && deviceToken_[0] != '\0' && g_rootCa[0] != '\0');
  if (paired_) {
    // Enforce TLS certificate validation (never call setInsecure())
    g_tlsClient.setCACert(g_rootCa);
    g_mqtt.setServer(brokerHost_, brokerPort_);
    status_ = CloudStatus::Offline;
  } else {
    status_ = CloudStatus::Unpaired;
  }
#endif
}

bool CloudClient::saveProvisioning(const char* brokerHost,
                                   uint16_t port,
                                   const char* deviceId,
                                   const char* deviceToken,
                                   const char* rootCaPem) {
  if (!brokerHost || !deviceId || !deviceToken || !rootCaPem ||
      brokerHost[0] == '\0' || deviceToken[0] == '\0' || rootCaPem[0] == '\0') {
    return false;
  }
  std::strncpy(brokerHost_, brokerHost, sizeof(brokerHost_) - 1);
  brokerPort_ = port == 0 ? 8883 : port;
  std::strncpy(deviceId_, deviceId, sizeof(deviceId_) - 1);
  std::strncpy(deviceToken_, deviceToken, sizeof(deviceToken_) - 1);
  paired_ = true;
  status_ = CloudStatus::Offline;

#if defined(ARDUINO) && !defined(UNIT_TEST)
  std::strncpy(g_rootCa, rootCaPem, sizeof(g_rootCa) - 1);
  Preferences prefs;
  if (prefs.begin("led_cloud", false)) {
    prefs.putString("host", brokerHost_);
    prefs.putUShort("port", brokerPort_);
    prefs.putString("dev_id", deviceId_);
    prefs.putString("dev_tok", deviceToken_);
    prefs.putString("ca_pem", g_rootCa);
    prefs.end();
  }
  g_tlsClient.setCACert(g_rootCa);
  g_mqtt.setServer(brokerHost_, brokerPort_);
#endif
  return true;
}

void CloudClient::clearProvisioning() {
  std::memset(brokerHost_, 0, sizeof(brokerHost_));
  std::memset(deviceToken_, 0, sizeof(deviceToken_));
  paired_ = false;
  status_ = CloudStatus::Unpaired;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  std::memset(g_rootCa, 0, sizeof(g_rootCa));
  g_mqtt.disconnect();
  Preferences prefs;
  if (prefs.begin("led_cloud", false)) {
    prefs.clear();
    prefs.end();
  }
#endif
}

bool CloudClient::formatTopic(const char* channel, char* outBuf, size_t outSize) const {
  if (!channel || !outBuf || outSize == 0) return false;
  const int written = std::snprintf(outBuf, outSize, "led-control/%s/%s", deviceId_, channel);
  return written > 0 && static_cast<size_t>(written) < outSize;
}

bool CloudClient::isDuplicateCommand(const char* commandId) {
  if (!commandId || commandId[0] == '\0') return true;
  for (const auto& existing : lastCommandIds_) {
    if (std::strncmp(existing, commandId, sizeof(existing)) == 0) {
      return true;
    }
  }
  std::strncpy(lastCommandIds_[nextCmdSlot_], commandId, sizeof(lastCommandIds_[0]) - 1);
  lastCommandIds_[nextCmdSlot_][sizeof(lastCommandIds_[0]) - 1] = '\0';
  nextCmdSlot_ = static_cast<uint8_t>((nextCmdSlot_ + 1) % 4);
  return false;
}

bool CloudClient::applyRemoteCommand(const char* commandId,
                                     const char* commandType,
                                     int32_t intValue,
                                     bool boolValue,
                                     uint32_t nowMs,
                                     state::DeviceStateManager& stateMgr,
                                     led_engine::LightingEngine& engine,
                                     led_driver::BrightnessManager& brightness) {
  if (!commandType || isDuplicateCommand(commandId)) {
    return false;
  }
  if (std::strcmp(commandType, "set_power") == 0) {
    engine.setPower(boolValue, nowMs);
    stateMgr.setPower(boolValue, state::InputSource::System, nowMs);
    return true;
  }
  if (std::strcmp(commandType, "set_brightness") == 0 && intValue >= 0 && intValue <= 255) {
    const uint8_t b = static_cast<uint8_t>(intValue);
    brightness.setTarget(b);
    stateMgr.setBrightness(b, state::InputSource::System, nowMs);
    return true;
  }
  if (std::strcmp(commandType, "set_mode") == 0 && intValue >= 1 && intValue <= 6) {
    const uint8_t m = static_cast<uint8_t>(intValue);
    engine.selectMode(static_cast<led_engine::PrimaryMode>(m), nowMs);
    stateMgr.setMode(m, state::InputSource::System, nowMs);
    return true;
  }
  if ((std::strcmp(commandType, "set_effect") == 0 || std::strcmp(commandType, "set_theme") == 0) &&
      intValue >= 1 && intValue <= 30) {
    const uint8_t id = static_cast<uint8_t>(intValue);
    if (std::strcmp(commandType, "set_theme") == 0) {
      engine.selectMode(led_engine::PrimaryMode::AMBIENT_THEMES, nowMs);
      stateMgr.setMode(5, state::InputSource::System, nowMs);
    }
    if (stateMgr.setSubEffect(id, state::InputSource::System, nowMs)) {
      engine.selectSubEffect(id, nowMs);
      return true;
    }
  }
  return false;
}

void CloudClient::tick(uint32_t nowMs,
                       state::DeviceStateManager& stateMgr,
                       led_engine::LightingEngine& engine,
                       led_driver::BrightnessManager& brightness) {
  (void)engine;
  (void)brightness;
  // Local-first: if not paired or Wi-Fi is not connected, do nothing and never block LightingEngine
  if (!paired_ || !stateMgr.snapshot().wifiConnected) {
    status_ = paired_ ? CloudStatus::Offline : CloudStatus::Unpaired;
    return;
  }

#if defined(ARDUINO) && !defined(UNIT_TEST)
  if (!g_mqtt.connected()) {
    status_ = CloudStatus::Connecting;
    if (nowMs - lastReconnectAttemptMs_ >= 10000) {
      lastReconnectAttemptMs_ = nowMs;
      if (g_mqtt.connect(deviceId_, deviceId_, deviceToken_)) {
        status_ = CloudStatus::Connected;
        char cmdTopic[96];
        if (formatTopic("commands", cmdTopic, sizeof(cmdTopic))) {
          g_mqtt.subscribe(cmdTopic);
        }
      }
    }
    return;
  }

  status_ = CloudStatus::Connected;
  g_mqtt.loop();

  // Publish reported state whenever revision advances (including physical touch changes)
  const auto& s = stateMgr.snapshot();
  if (s.revision != lastReportedRevision_) {
    lastReportedRevision_ = s.revision;
    char stateTopic[96];
    if (formatTopic("state", stateTopic, sizeof(stateTopic))) {
      JsonDocument doc;
      doc["reported_revision"] = s.revision;
      doc["reported_state"]["power"] = s.power;
      doc["reported_state"]["brightness"] = s.brightness;
      doc["reported_state"]["mode"] = s.mode;
      doc["reported_state"]["subEffectId"] = s.subEffectId;
      doc["reported_state"]["lastInputSource"] = state::DeviceStateManager::inputSourceName(s.lastInputSource);
      String out;
      serializeJson(doc, out);
      g_mqtt.publish(stateTopic, out.c_str(), true);
    }
  }
#else
  (void)nowMs;
#endif
}

}  // namespace cloud
