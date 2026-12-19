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

  /**
   * Takes amount out of the balance.
   * Returns false and leaves the balance unchanged if amount is more than the balance.
   * */
  bool withdraw(size_t amount) {
    if (amount > balance_) {
      return false;
    }
    balance_ -= amount;
    return true;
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
