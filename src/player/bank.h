#pragma once

#include <string>

class Bank {
public:
  Bank() {
    balance_ = 0;
  }

  void reset() {
    balance_ = 0;
  }

  void add(size_t amount) {
    balance_ += amount;
  }

  void withdraw(size_t amount) {
    balance_ -= amount;
    if (balance_ < 0) {
      balance_ = 0;
    }
  }

  size_t getBalance() const {
    return balance_;
  }

  std::string getName() const {
    return "Bank";
  }

private:
  size_t balance_;
};
