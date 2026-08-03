#pragma once

#include <chrono>

class FrameClock {
public:
  FrameClock() : last_(std::chrono::steady_clock::now()) {}

  double tick() {
    auto now = std::chrono::steady_clock::now();
    double dt = std::chrono::duration<double>(now - last_).count();
    last_ = now;
    return dt;
  }

private:
  std::chrono::steady_clock::time_point last_;
};
