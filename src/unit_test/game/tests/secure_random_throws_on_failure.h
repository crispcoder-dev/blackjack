#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cerrno>
#include <stdexcept>
#include <string>

namespace secure_random_failure {

int calls = 0;

// Always fails with EIO.
inline ssize_t fakeSource(void *, size_t, unsigned int) {
  ++calls;
  errno = EIO;
  return -1;
}

} // namespace secure_random_failure

// Any error other than EINTR throws std::runtime_error("getrandom failed")
// and is not retried.
class SecureRandomThrowsOnFailureTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomThrowsOnFailureTest";
  }

  bool run() override {
    secure_random_failure::calls = 0;

    unsigned char buf[16];
    bool threw = false;
    std::string what;
    try {
      SecureRandom::randomBytes(buf, sizeof(buf), secure_random_failure::fakeSource);
    } catch (const std::runtime_error &e) {
      threw = true;
      what = e.what();
    } catch (...) {
      return false;
    }

    return threw && what == "getrandom failed" && secure_random_failure::calls == 1;
  }
};
