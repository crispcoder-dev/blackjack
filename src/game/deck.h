#pragma once

#include "bjlogger.h"
#include "card.h"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

class Deck {
public:
  Deck() : max_size_(0) {}
  virtual ~Deck() {}

  virtual void reset() = 0;

  virtual std::shared_ptr<Card> drawCard(bool face_up) {
    if (cards_.empty()) {
      logger.LOG(bjlogger::ERROR, "Deck: attempted to draw from an empty deck");
    }
    assert(!cards_.empty() && "Deck: attempted to draw from an empty deck");

    std::shared_ptr<Card> card = cards_[0];
    card->setFaceUp(face_up);
    cards_.erase(cards_.begin());
    return card;
  }

  virtual uint32_t getCardsRemaining() const {
    return cards_.size();
  }

  virtual uint32_t getMaxSize() const {
    return max_size_;
  }

  virtual void shuffle() {
    static std::mt19937 rng(std::random_device{}());
    std::shuffle(cards_.begin(), cards_.end(), rng);
  }

  virtual std::vector<std::shared_ptr<Card>> getCards() const {
    return cards_;
  }

protected:
  std::vector<std::shared_ptr<Card>> cards_;
  uint32_t max_size_;
};
