#include "local_auth.h"
#include <cstring>

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Preferences.h>
#endif

namespace net {

LocalAuth::LocalAuth() : tokenSet_(false), token_{} {}

void LocalAuth::begin() {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_auth", true)) {
    const size_t len = prefs.getString("token", token_, sizeof(token_));
    tokenSet_ = len > 0;
    prefs.end();
  }
#endif
}

void LocalAuth::setToken(const char* token) {
  if (token == nullptr || token[0] == '\0') {
    clearToken();
    return;
  }
  std::strncpy(token_, token, sizeof(token_) - 1);
  token_[sizeof(token_) - 1] = '\0';
  tokenSet_ = true;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_auth", false)) {
    prefs.putString("token", token_);
    prefs.end();
  }
#endif
}

void LocalAuth::clearToken() {
  std::memset(token_, 0, sizeof(token_));
  tokenSet_ = false;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Preferences prefs;
  if (prefs.begin("led_auth", false)) {
    prefs.remove("token");
    prefs.end();
  }
#endif
}

bool LocalAuth::verifyToken(const char* candidate) const {
  // If no token has been provisioned yet (initial AP setup), allow local onboarding
  if (!tokenSet_) {
    return true;
  }
  if (candidate == nullptr) {
    return false;
  }
  // Constant-time length + byte comparison
  const size_t expectedLen = std::strlen(token_);
  const size_t actualLen = std::strlen(candidate);
  if (expectedLen != actualLen) {
    return false;
  }
  uint8_t diff = 0;
  for (size_t i = 0; i < expectedLen; ++i) {
    diff |= static_cast<uint8_t>(token_[i] ^ candidate[i]);
  }
  return diff == 0;
}

}  // namespace net
