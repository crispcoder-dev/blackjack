#pragma once

#include <string>

class WagerControl {
public:
  WagerControl() {
    wager_ = 25;
  }

  void setWager(size_t wager) {
    if (wager < 0) {
      wager_ = 0;
    } else {
      wager_ = wager;
    }
  }

  size_t getWager() {
    return wager_;
  }

  std::string getName() {
    return "WagerControl";
  }

private:
  size_t wager_;
};
