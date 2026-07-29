#pragma once

#include "game/deck.h"
#include "game/hand.h"
#include <memory>

class RuleBook {
public:
  RuleBook() {}

  bool isSurrendered(const std::shared_ptr<Hand> &hand) const {
    return hand->isSurrendered();
  }

  bool is21(const std::shared_ptr<Hand> &hand) const {
    return getValue(hand) == 21;
  }

  bool isNatural(const std::shared_ptr<Hand> &hand) const {
    return getValue(hand) == 21 && hand->getSize() == 2;
  }

  bool isPush(const std::shared_ptr<Hand> &hand_a, const std::shared_ptr<Hand> &hand_b) const {
    return !isBust(hand_a) && !isBust(hand_b) &&
           (getValue(hand_a) == getValue(hand_b));
  }

  bool isWin(const std::shared_ptr<Hand> &hand_a, const std::shared_ptr<Hand> &hand_b) const {
    return (!isBust(hand_a) && isBust(hand_b)) ||
           (!isBust(hand_a) && !isBust(hand_b) &&
            getValue(hand_a) > getValue(hand_b));
  }

  bool isBust(const std::shared_ptr<Hand> &hand) const {
    return getValue(hand) > 21;
  }

  bool isTimeToShuffle(const std::shared_ptr<Deck> &deck) const {
    return deck->getCardsRemaining() < deck->getMaxSize() / 2;
  }

  // Dealer turn options
  bool canDraw(const std::shared_ptr<Hand> &dealer_hand) const {
    return (getValue(dealer_hand) < 17) ||
           (getValue(dealer_hand) == 17 && !isHardValue(dealer_hand));
  }

  // Player Turn option conditions
  bool canHit(const std::shared_ptr<Hand> &hand) const {
    return getValue(hand) < 21;
  }

  bool canStand(const std::shared_ptr<Hand> &hand) const {
    return true;
  }

  bool canSplit(const std::shared_ptr<Hand> &hand) const {
    if (hand->getSize() == 2) {
      auto cards = hand->getCards();
      return cards[0]->getValue() == cards[1]->getValue();
    }

    return false;
  }

  // Can surrender when dealer is showing an ace or a 10 but doesn't have blackjack.
  bool canSurrender(const std::shared_ptr<Hand> &player_hand,
                    const std::shared_ptr<Hand> &dealer_hand) const {
    return player_hand->getSize() == 2 && getValue(player_hand) != 21 &&
           (getUpCardValue(dealer_hand) == 11 ||
            getUpCardValue(dealer_hand) == 10) &&
           !is21(dealer_hand);
  }

  bool canInsure(const std::shared_ptr<Hand> &dealer_hand) const {
    auto cards = dealer_hand->getCards();
    if (cards.size() != 2) {
      return false;
    }

    // First card is face up
    if (cards[0]->isFaceUp() && !cards[1]->isFaceUp()) {
      return cards[0]->getRank() == Rank::Ace;
    }

    // Second card is face up
    if (!cards[0]->isFaceUp() && cards[1]->isFaceUp()) {
      return cards[1]->getRank() == Rank::Ace;
    }

    return false;
  }

  bool canDoubleDown(const std::shared_ptr<Hand> &hand) const {
    return hand->getSize() == 2 && getValue(hand) < 21;
  }

  /**
   * Scan hand for first faceUp card and return its value.
   */
  uint8_t getUpCardValue(const std::shared_ptr<Hand> &dealer_hand) const {
    for (const auto &c : dealer_hand->getCards()) {
      if (c->isFaceUp()) {
        return c->getValue();
      }
    }
    return 0;
  }

  /**
   * Returns the number of aces in a hand.
   */
  uint8_t countAces(const std::shared_ptr<Hand> &hand) const {
    int num_aces = 0;
    auto cards = hand->getCards();
    for (const auto &c : cards) {
      if (c->getRank() == Rank::Ace) {
        num_aces++;
      }
    }

    return num_aces;
  }

  /**
   * Returns the raw value of a hand without adding 10 to aces.
   */
  uint32_t rawValue(const std::shared_ptr<Hand> &hand) const {
    uint32_t sum = 0;
    for (const auto &c : hand->getCards()) {
      sum += c->getValue();
    }
    return sum;
  }

  /**
   * Calculate the value of the hand.
   */
  uint32_t getValue(const std::shared_ptr<Hand> &hand) const {
    uint32_t num_hard_aces = countAces(hand);
    uint32_t value = rawValue(hand);

    while (value + 10 <= 21 && num_hard_aces) {
      value += 10;
      num_hard_aces--;
    }

    return value;
  }

  /**
   * Returns true if all aces are hard aces.
   * A hard ace is always value 1.
   */
  bool isHardValue(const std::shared_ptr<Hand> &hand) const {
    uint32_t num_hard_aces = countAces(hand);
    uint32_t value = rawValue(hand);
    uint32_t num_soft_aces = 0;

    while (value + 10 <= 21 && num_soft_aces) {
      value += 10;
      num_soft_aces++;
      num_hard_aces--;
    }

    return num_soft_aces == 0;
  }
};
