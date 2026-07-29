#pragma once

#include "bjlogger.h"
#include "game/card.h"
#include <cassert>
#include <memory>
#include <vector>

class Hand {
public:
  Hand() {
    wager_ = 0;
    surrendered_ = false;
  }

  void receiveCard(const std::shared_ptr<Card> &card) {
    cards_.push_back(card);
  }

  std::shared_ptr<Card> removeCard() {
    if (cards_.size() < 1) {
      logger.LOG(bjlogger::ERROR, "Removing card from empty hand...");
    }
    assert(!cards_.empty() && "Hand: attempted to remove a card from an empty hand");
    std::shared_ptr<Card> card = cards_[0];
    cards_.erase(cards_.begin());
    return card;
  }

  const std::vector<std::shared_ptr<Card>> &getCards() const {
    return cards_;
  }

  void clear() {
    cards_.clear();
  }

  void setWager(uint32_t amount) {
    wager_ = amount;
  }

  uint32_t getWager() const {
    return wager_;
  }

  uint32_t getSize() const {
    return cards_.size();
  }

  bool hasAceUp() const {
    for (const auto &c : cards_) {
      if (c->getRank() == Rank::Ace && c->isFaceUp()) {
        return true;
      }
    }
    return false;
  }

  bool isSurrendered() const {
    return surrendered_;
  }

  void setSurrendered(bool input) {
    surrendered_ = input;
  }

private:
  std::vector<std::shared_ptr<Card>> cards_;
  uint32_t wager_;
  bool surrendered_;
};
