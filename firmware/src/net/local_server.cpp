#include "local_server.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <ArduinoJson.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#endif

namespace net {

#if defined(ARDUINO) && !defined(UNIT_TEST)
namespace {
constexpr size_t MAX_BODY_BYTES = 1024;
WebServer g_httpServer(80);
WebSocketsServer g_wsServer(81);
LocalServer* g_instance = nullptr;
state::DeviceStateManager* g_state = nullptr;
led_engine::LightingEngine* g_engine = nullptr;
led_driver::BrightnessManager* g_brightness = nullptr;
led_mapping::PixelMapping* g_mapping = nullptr;
WiFiManager* g_wifi = nullptr;
LocalAuth* g_auth = nullptr;

void applyCorsHeaders() {
  const String origin = g_httpServer.header("Origin");
  if (origin.length() > 0) {
    g_httpServer.sendHeader("Access-Control-Allow-Origin", origin);
    g_httpServer.sendHeader("Vary", "Origin");
  }
  g_httpServer.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  g_httpServer.sendHeader("Access-Control-Allow-Headers",
                          "Content-Type, Authorization, X-Device-Token, X-Client-Source");
}

void sendJsonError(int code, const char* errCode, const char* message) {
  applyCorsHeaders();
  JsonDocument doc;
  doc["error"]["code"] = errCode;
  doc["error"]["message"] = message;
  String out;
  serializeJson(doc, out);
  g_httpServer.send(code, "application/json", out);
}

bool checkAuthorized() {
  if (!g_auth || !g_auth->hasConfiguredToken()) return true;
  String authHdr = g_httpServer.header("Authorization");
  if (authHdr.startsWith("Bearer ")) {
    authHdr = authHdr.substring(7);
  } else {
    authHdr = g_httpServer.header("X-Device-Token");
  }
  if (!g_auth->verifyToken(authHdr.c_str())) {
    sendJsonError(401, "UNAUTHORIZED", "Missing or invalid local device token.");
    return false;
  }
  return true;
}

state::InputSource parseSourceHeader() {
  const String src = g_httpServer.header("X-Client-Source");
  if (src == "mobile") return state::InputSource::Mobile;
  if (src == "web") return state::InputSource::Web;
  return state::InputSource::System;
}

bool parseJsonBody(JsonDocument& doc) {
  if (!g_httpServer.hasArg("plain")) {
    sendJsonError(400, "EMPTY_BODY", "Request body is required.");
    return false;
  }
  const String& body = g_httpServer.arg("plain");
  if (body.length() > MAX_BODY_BYTES) {
    sendJsonError(413, "PAYLOAD_TOO_LARGE", "Request body exceeds 1024 bytes.");
    return false;
  }
  const DeserializationError err = deserializeJson(doc, body);
  if (err) {
    sendJsonError(400, "INVALID_JSON", err.c_str());
    return false;
  }
  return true;
}

void serializeStateToJson(JsonObject root, const state::DeviceSnapshot& s) {
  root["deviceId"] = s.deviceId;
  root["firmwareVersion"] = s.firmwareVersion;
  root["power"] = s.power;
  root["brightness"] = s.brightness;
  root["mode"] = s.mode;
  root["subEffectId"] = s.subEffectId;
  root["color"]["r"] = s.color.r;
  root["color"]["g"] = s.color.g;
  root["color"]["b"] = s.color.b;
  root["speed"] = s.speed;
  root["musicReactive"]["autoCycle"] = s.musicAutoCycle;
  root["musicReactive"]["cycleIntervalSec"] = s.musicCycleIntervalSec;
  root["musicReactive"]["sensitivity"] = s.musicSensitivity;
  root["musicReactive"]["noiseThreshold"] = s.musicNoiseThreshold;
  root["calibration"]["totalPixels"] = s.calibration.totalPixels;
  root["calibration"]["startCorner"] = s.calibration.startReferenceIndex;
  root["calibration"]["direction"] =
      s.calibration.direction == led_mapping::Direction::Clockwise ? "cw" : "ccw";
  root["calibration"]["pixelOffset"] = s.calibration.pixelOffset;
  JsonArray edges = root["calibration"]["edgeLengths"].to<JsonArray>();
  for (uint8_t i = 0; i < 4; ++i) edges.add(s.calibration.edgeLengths[i]);
  root["network"]["mode"] = state::DeviceStateManager::networkModeName(s.networkMode);
  root["network"]["wifiConnected"] = s.wifiConnected;
  root["network"]["provisioningActive"] = s.provisioningActive;
  root["network"]["ip"] = s.ipAddress;
  root["network"]["mdnsHost"] = s.mdnsHost;
  root["lastInputSource"] = state::DeviceStateManager::inputSourceName(s.lastInputSource);
  root["revision"] = s.revision;
  root["updatedAtMs"] = s.updatedAtMs;
}

void sendStateResponse() {
  applyCorsHeaders();
  JsonDocument doc;
  serializeStateToJson(doc.to<JsonObject>(), g_state->snapshot());
  String out;
  serializeJson(doc, out);
  g_httpServer.send(200, "application/json", out);
}

void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  (void)payload;
  (void)length;
  if (type == WStype_CONNECTED && g_state != nullptr) {
    JsonDocument doc;
    doc["type"] = "state_snapshot";
    doc["protocolVersion"] = 1;
    serializeStateToJson(doc["payload"].to<JsonObject>(), g_state->snapshot());
    String out;
    serializeJson(doc, out);
    g_wsServer.sendTXT(num, out);
  }
}
}  // namespace
#endif

LocalServer::LocalServer()
    : stateMgr_(nullptr),
      engine_(nullptr),
      brightness_(nullptr),
      mapping_(nullptr),
      wifi_(nullptr),
      auth_(nullptr),
      lastBroadcastRevision_(0) {}

void LocalServer::begin(state::DeviceStateManager& stateMgr,
                        led_engine::LightingEngine& engine,
                        led_driver::BrightnessManager& brightness,
                        led_mapping::PixelMapping& mapping,
                        WiFiManager& wifi,
                        LocalAuth& auth) {
  stateMgr_ = &stateMgr;
  engine_ = &engine;
  brightness_ = &brightness;
  mapping_ = &mapping;
  wifi_ = &wifi;
  auth_ = &auth;
  lastBroadcastRevision_ = stateMgr.snapshot().revision;

#if defined(ARDUINO) && !defined(UNIT_TEST)
  g_instance = this;
  g_state = stateMgr_;
  g_engine = engine_;
  g_brightness = brightness_;
  g_mapping = mapping_;
  g_wifi = wifi_;
  g_auth = auth_;

  const char* headerKeys[] = {"Origin", "Authorization", "X-Device-Token", "X-Client-Source"};
  g_httpServer.collectHeaders(headerKeys, 4);

  g_httpServer.onNotFound([]() {
    if (g_httpServer.method() == HTTP_OPTIONS) {
      applyCorsHeaders();
      g_httpServer.send(204);
      return;
    }
    sendJsonError(404, "NOT_FOUND", "Endpoint not found.");
  });

  g_httpServer.on("/api/v1/device", HTTP_GET, []() {
    applyCorsHeaders();
    JsonDocument doc;
    const auto& s = g_state->snapshot();
    doc["deviceId"] = s.deviceId;
    doc["firmwareVersion"] = s.firmwareVersion;
    doc["pixelCount"] = s.calibration.totalPixels;
    doc["mdnsHost"] = s.mdnsHost;
    doc["networkMode"] = state::DeviceStateManager::networkModeName(s.networkMode);
    String out;
    serializeJson(doc, out);
    g_httpServer.send(200, "application/json", out);
  });

  g_httpServer.on("/api/v1/status", HTTP_GET, sendStateResponse);
  g_httpServer.on("/api/v1/config", HTTP_GET, sendStateResponse);

  g_httpServer.on("/api/v1/modes", HTTP_GET, []() {
    applyCorsHeaders();
    JsonDocument doc;
    JsonArray arr = doc["modes"].to<JsonArray>();
    for (uint8_t m = 1; m <= 6; ++m) {
      JsonObject obj = arr.add<JsonObject>();
      const auto modeEnum = static_cast<led_engine::PrimaryMode>(m);
      obj["id"] = m;
      obj["name"] = led_engine::ModeManager::modeName(modeEnum);
      obj["subEffectCount"] = led_engine::ModeManager::maxSubEffects(modeEnum);
    }
    String out;
    serializeJson(doc, out);
    g_httpServer.send(200, "application/json", out);
  });

  g_httpServer.on("/api/v1/effects", HTTP_GET, []() {
    applyCorsHeaders();
    JsonDocument doc;
    doc["activeMode"] = g_state->snapshot().mode;
    doc["activeSubEffectId"] = g_state->snapshot().subEffectId;
    String out;
    serializeJson(doc, out);
    g_httpServer.send(200, "application/json", out);
  });

  g_httpServer.on("/api/v1/power", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc) || !doc["power"].is<bool>()) {
      if (doc["power"].isUnbound()) sendJsonError(400, "INVALID_PAYLOAD", "Boolean 'power' required.");
      return;
    }
    const bool pwr = doc["power"].as<bool>();
    const uint32_t now = millis();
    g_engine->setPower(pwr, now);
    g_state->setPower(pwr, parseSourceHeader(), now);
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/brightness", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    if (!doc["brightness"].is<int>()) {
      sendJsonError(400, "INVALID_PAYLOAD", "Integer 'brightness' (0-255) required.");
      return;
    }
    const int val = doc["brightness"].as<int>();
    if (val < 0 || val > 255) {
      sendJsonError(400, "OUT_OF_RANGE", "Brightness must be 0..255.");
      return;
    }
    const uint8_t b = static_cast<uint8_t>(val);
    g_brightness->setTarget(b);
    g_state->setBrightness(b, parseSourceHeader(), millis());
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/mode", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const int m = doc["mode"] | -1;
    if (!led_engine::ModeManager::isValidMode(static_cast<uint8_t>(m))) {
      sendJsonError(400, "INVALID_MODE", "Mode must be 1..6.");
      return;
    }
    const uint32_t now = millis();
    g_engine->selectMode(static_cast<led_engine::PrimaryMode>(m), now);
    g_state->setMode(static_cast<uint8_t>(m), parseSourceHeader(), now);
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/effect", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const int id = doc["subEffectId"] | -1;
    if (id < 1 || !g_state->setSubEffect(static_cast<uint8_t>(id), parseSourceHeader(), millis())) {
      sendJsonError(400, "INVALID_EFFECT", "subEffectId out of range for active mode.");
      return;
    }
    g_engine->selectSubEffect(static_cast<uint8_t>(id), millis());
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/theme", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const int themeId = doc["themeId"] | -1;
    if (themeId < 1 || themeId > 30) {
      sendJsonError(400, "INVALID_THEME", "themeId must be 1..30.");
      return;
    }
    const uint32_t now = millis();
    g_engine->selectMode(led_engine::PrimaryMode::AMBIENT_THEMES, now);
    g_engine->selectSubEffect(static_cast<uint8_t>(themeId), now);
    g_state->setMode(5, parseSourceHeader(), now);
    g_state->setSubEffect(static_cast<uint8_t>(themeId), parseSourceHeader(), now);
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/music/config", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const auto& cur = g_state->snapshot();
    const bool autoCycle = doc["autoCycle"] | cur.musicAutoCycle;
    const uint16_t interval = doc["cycleIntervalSec"] | cur.musicCycleIntervalSec;
    const uint8_t sens = doc["sensitivity"] | cur.musicSensitivity;
    const uint16_t thresh = doc["noiseThreshold"] | cur.musicNoiseThreshold;
    g_engine->setMusicConfig(autoCycle, interval, sens, thresh);
    g_state->setMusicConfig(autoCycle, interval, sens, thresh, parseSourceHeader(), millis());
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/settings", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const uint32_t now = millis();
    const auto src = parseSourceHeader();
    if (doc["speed"].is<int>()) {
      const int sp = doc["speed"].as<int>();
      if (sp >= 0 && sp <= 255) {
        g_engine->setSpeed(static_cast<uint8_t>(sp));
        g_state->setSpeed(static_cast<uint8_t>(sp), src, now);
      }
    }
    if (doc["color"].is<JsonObject>()) {
      const led_engine::RgbColor col{
          static_cast<uint8_t>(doc["color"]["r"] | 0),
          static_cast<uint8_t>(doc["color"]["g"] | 0),
          static_cast<uint8_t>(doc["color"]["b"] | 0)};
      g_engine->setPrimaryColor(col);
      g_state->setColor(col, src, now);
    }
    if (doc["calibration"].is<JsonObject>()) {
      auto cal = g_mapping->profile();
      cal.startReferenceIndex = doc["calibration"]["startCorner"] | cal.startReferenceIndex;
      cal.pixelOffset = doc["calibration"]["pixelOffset"] | cal.pixelOffset;
      const char* dir = doc["calibration"]["direction"] | "cw";
      cal.direction = (std::strcmp(dir, "ccw") == 0) ? led_mapping::Direction::CounterClockwise
                                                     : led_mapping::Direction::Clockwise;
      if (doc["calibration"]["edgeLengths"].is<JsonArray>()) {
        JsonArray edges = doc["calibration"]["edgeLengths"].as<JsonArray>();
        if (edges.size() == 4) {
          for (uint8_t i = 0; i < 4; ++i) {
            cal.edgeLengths[i] = edges[i] | cal.edgeLengths[i];
          }
          cal.edgesCalibrated = true;
        }
      }
      if (g_mapping->applyCalibration(cal)) {
        g_state->setCalibration(cal, src, now);
      }
    }
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/provisioning", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    JsonDocument doc;
    if (!parseJsonBody(doc)) return;
    const char* ssid = doc["ssid"] | "";
    const char* pass = doc["password"] | "";
    if (ssid[0] == '\0') {
      sendJsonError(400, "INVALID_SSID", "Wi-Fi 'ssid' is required.");
      return;
    }
    if (doc["localToken"].is<const char*>()) {
      g_auth->setToken(doc["localToken"].as<const char*>());
    }
    g_wifi->saveCredentials(ssid, pass);
    sendStateResponse();
  });

  g_httpServer.on("/api/v1/provisioning/reset", HTTP_POST, []() {
    if (!checkAuthorized()) return;
    g_wifi->resetCredentials(*g_state, millis());
    sendStateResponse();
  });

  g_httpServer.begin();
  g_wsServer.begin();
  g_wsServer.onEvent(onWsEvent);
#endif
}

void LocalServer::tick(uint32_t nowMs) {
  (void)nowMs;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  g_httpServer.handleClient();
  g_wsServer.loop();
  broadcastStateIfChanged();
#endif
}

void LocalServer::broadcastStateIfChanged() {
  if (stateMgr_ == nullptr) return;
  const uint32_t rev = stateMgr_->snapshot().revision;
  if (rev == lastBroadcastRevision_) return;
  lastBroadcastRevision_ = rev;

#if defined(ARDUINO) && !defined(UNIT_TEST)
  JsonDocument doc;
  doc["type"] = "state_update";
  doc["protocolVersion"] = 1;
  serializeStateToJson(doc["payload"].to<JsonObject>(), stateMgr_->snapshot());
  String out;
  serializeJson(doc, out);
  g_wsServer.broadcastTXT(out);
#endif
}

}  // namespace net
