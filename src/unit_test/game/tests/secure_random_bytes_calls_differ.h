#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cstring>
#include <string>

// Two reads of 32 bytes must not be equal. The chance that a correct source
// returns the same 32 bytes twice is 2^-256.
class SecureRandomBytesCallsDifferTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomBytesCallsDifferTest";
  }

  bool run() override {
    unsigned char a[32];
    unsigned char b[32];
    SecureRandom::randomBytes(a, sizeof(a));
    SecureRandom::randomBytes(b, sizeof(b));
    return std::memcmp(a, b, sizeof(a)) != 0;
  }
};
