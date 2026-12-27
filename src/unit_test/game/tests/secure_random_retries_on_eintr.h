#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cerrno>
#include <cstring>
#include <string>

namespace secure_random_eintr {

int calls = 0;

// Fails twice with EINTR, then fills the buffer with 0x5A.
inline ssize_t fakeSource(void *buf, size_t len, unsigned int) {
  ++calls;
  if (calls <= 2) {
    errno = EINTR;
    return -1;
  }
  std::memset(buf, 0x5A, len);
  return static_cast<ssize_t>(len);
}

} // namespace secure_random_eintr

// An EINTR from the source is retried and does not throw.
class SecureRandomRetriesOnEintrTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomRetriesOnEintrTest";
  }

  bool run() override {
    secure_random_eintr::calls = 0;

    unsigned char buf[16];
    std::memset(buf, 0, sizeof(buf));
    try {
      SecureRandom::randomBytes(buf, sizeof(buf), secure_random_eintr::fakeSource);
    } catch (...) {
      return false;
    }

    for (size_t i = 0; i < sizeof(buf); ++i) {
      if (buf[i] != 0x5A) {
        return false;
      }
    }
    return secure_random_eintr::calls == 3;
  }
};
