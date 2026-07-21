#pragma once

#include <string>

class WagerControl {
public:
  WagerControl() {
    wager_ = 25;
  }

  void setWager(int wager) {
    if (wager < 0) {
      wager_ = 0;
    } else {
      wager_ = wager;
    }
  }

  int getWager() {
    return wager_;
  }

  std::string getName() {
    return "WagerControl";
  }

private:
  int wager_;
};
