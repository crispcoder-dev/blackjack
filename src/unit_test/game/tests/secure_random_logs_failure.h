#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace secure_random_log {

inline ssize_t fakeSource(void *, size_t, unsigned int) {
  errno = EIO;
  return -1;
}

inline std::string readLog() {
  std::ifstream f("logs/unit_test.log", std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

} // namespace secure_random_log

// A failed call writes one error line to the unit test log, naming the
// strerror text of the errno. The log file keeps lines from earlier runs, so
// the test reads it before and after the call and only searches what was
// added. Otherwise an old line would make the test pass even if nothing was
// logged this time. The log is read as logs/unit_test.log relative to the
// current directory, so the unit tests must be run from the project root.
class SecureRandomLogsFailureTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomLogsFailureTest";
  }

  bool run() override {
    const std::string before = secure_random_log::readLog();

    unsigned char buf[8];
    try {
      SecureRandom::randomBytes(buf, sizeof(buf), secure_random_log::fakeSource);
      return false; // must throw
    } catch (const std::runtime_error &) {
    }

    const std::string after = secure_random_log::readLog();
    if (after.size() <= before.size() || after.compare(0, before.size(), before) != 0) {
      return false;
    }
    const std::string added = after.substr(before.size());
    const std::string expected = std::string("SecureRandom: getrandom failed: ") + std::strerror(EIO);
    return added.find(expected) != std::string::npos;
  }
};
