#pragma once

#include <cstddef>

/**
 * The insurance bet the player has accepted in the current round, if any.
 * Shared by the handler that accepts insurance and the handler that settles it,
 * so a result is only applied to a bet that was placed.
 */
class InsuranceBet {
public:
  InsuranceBet() {
    clear();
  }

  /**
   * The stake for a wager: half of it, rounded down, since there are no half-dollar chips.
   */
  static size_t stakeFor(size_t wager) {
    return wager / 2;
  }

  void place(size_t stake) {
    placed_ = true;
    stake_ = stake;
  }

  void clear() {
    placed_ = false;
    stake_ = 0;
  }

  bool isPlaced() const {
    return placed_;
  }

  size_t getStake() const {
    return stake_;
  }

private:
  bool placed_;
  size_t stake_;
};
