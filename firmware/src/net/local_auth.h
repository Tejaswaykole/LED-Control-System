#pragma once

#include <cstdint>

namespace net {

class LocalAuth {
 public:
  LocalAuth();

  void begin();
  bool hasConfiguredToken() const { return tokenSet_; }
  void setToken(const char* token);
  void clearToken();
  bool verifyToken(const char* candidate) const;

 private:
  bool tokenSet_;
  char token_[65];
};

}  // namespace net
