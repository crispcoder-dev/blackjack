#pragma once

#include "game/secure_random.h"
#include "unit_test/game/test.h"
#include <cstdint>
#include <string>
#include <vector>

// uniformIndex(upper) must stay in [0, upper], and over many draws it must
// reach every value in that range.
//
// False-failure rate: a value missing from 100,000 draws over 52 values has a
// chance of about 52 * (51/52)^100000, roughly 1e-830. For range 0..1 over
// 10,000 draws it is 2 * 2^-10000. Both are effectively zero.
class SecureRandomUniformIndexBoundsTest : public GameTest {
public:
  std::string getName() const override {
    return "SecureRandomUniformIndexBoundsTest";
  }

  bool run() override {
    SecureRandom rng;

    // Upper bound 0 has one possible answer.
    for (int i = 0; i < 1000; ++i) {
      if (rng.uniformIndex(0) != 0) {
        return false;
      }
    }

    // Upper bound 51: never above 51, and every value from 0 to 51 shows up.
    std::vector<bool> seen52(52, false);
    for (int i = 0; i < 100000; ++i) {
      uint32_t v = rng.uniformIndex(51);
      if (v > 51) {
        return false;
      }
      seen52[v] = true;
    }
    for (size_t i = 0; i < seen52.size(); ++i) {
      if (!seen52[i]) {
        return false;
      }
    }

    // Upper bound 1: both 0 and 1 show up.
    bool seen0 = false;
    bool seen1 = false;
    for (int i = 0; i < 10000; ++i) {
      uint32_t v = rng.uniformIndex(1);
      if (v > 1) {
        return false;
      }
      if (v == 0) {
        seen0 = true;
      } else {
        seen1 = true;
      }
    }
    return seen0 && seen1;
  }
};
