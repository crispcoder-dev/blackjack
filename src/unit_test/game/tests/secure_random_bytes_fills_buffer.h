#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cstddef>
#include <string>
#include <vector>

// randomBytes must write the whole requested length, and must leave the buffer
// alone when the length is 0. Uses the real getrandom source.
class SecureRandomBytesFillsBufferTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomBytesFillsBufferTest";
  }

  bool run() override {
    const size_t kLen = 1024 * 1024;
    const unsigned char kSentinel = 0xAA;

    // Length 0: nothing is written.
    std::vector<unsigned char> untouched(64, kSentinel);
    SecureRandom::randomBytes(untouched.data(), 0);
    for (size_t i = 0; i < untouched.size(); ++i) {
      if (untouched[i] != kSentinel) {
        return false;
      }
    }

    // 1 MiB: not all sentinel, and the tail is written too, so a short fill
    // that stops early would be caught. The chance that random bytes match the
    // sentinel everywhere is below 2^-1000 for the tail check alone.
    std::vector<unsigned char> buf(kLen, kSentinel);
    SecureRandom::randomBytes(buf.data(), buf.size());

    bool any_changed = false;
    for (size_t i = 0; i < buf.size(); ++i) {
      if (buf[i] != kSentinel) {
        any_changed = true;
        break;
      }
    }
    if (!any_changed) {
      return false;
    }

    const size_t kTail = 4096;
    for (size_t i = buf.size() - kTail; i < buf.size(); ++i) {
      if (buf[i] != kSentinel) {
        return true;
      }
    }
    return false;
  }
};
