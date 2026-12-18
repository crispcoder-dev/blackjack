#pragma once

#include <memory>

#include "deck.h"
#include "hand.h"

class Dealer {
public:
  Dealer() {}

  virtual void dealCard(const std::shared_ptr<Hand> &hand,
                        const std::shared_ptr<Deck> &deck,
                        bool face_up) {
    hand->receiveCard(deck->drawCard(face_up));
  }

  virtual void setCardsFaceUp(const std::shared_ptr<Hand> &hand) {
    for (const auto &c : hand->getCards()) {
      c->setFaceUp(true);
    }
  }
};
