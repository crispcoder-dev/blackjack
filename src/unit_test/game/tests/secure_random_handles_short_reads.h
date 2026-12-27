#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <string>

namespace secure_random_short {

const size_t kRequest = 16;
int calls = 0;
bool args_ok = true;

// Writes one byte per call, with values 1, 2, 3 and so on, and records
// whether each call got the right remaining length and flags == 0.
inline ssize_t fakeSource(void *buf, size_t len, unsigned int flags) {
  size_t expected_remaining = kRequest - static_cast<size_t>(calls);
  if (len != expected_remaining || flags != 0) {
    args_ok = false;
  }
  ++calls;
  *static_cast<unsigned char *>(buf) = static_cast<unsigned char>(calls);
  return 1;
}

} // namespace secure_random_short

// A source that returns one byte at a time must still fill the whole request,
// in order, with the remaining length passed on each call.
class SecureRandomHandlesShortReadsTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomHandlesShortReadsTest";
  }

  bool run() override {
    secure_random_short::calls = 0;
    secure_random_short::args_ok = true;

    unsigned char buf[secure_random_short::kRequest] = {0};
    try {
      SecureRandom::randomBytes(buf, sizeof(buf), secure_random_short::fakeSource);
    } catch (...) {
      return false;
    }

    for (size_t i = 0; i < sizeof(buf); ++i) {
      if (buf[i] != static_cast<unsigned char>(i + 1)) {
        return false;
      }
    }
    return secure_random_short::calls == static_cast<int>(secure_random_short::kRequest) && secure_random_short::args_ok;
  }
};
