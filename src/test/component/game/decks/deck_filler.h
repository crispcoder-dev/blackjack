#pragma once

#include "card.h"
#include <algorithm>
#include <memory>
#include <vector>

/**
 * Appends every card of a standard 52-card deck that is not already in `cards`,
 * in a fixed order. Rigged test decks set their first cards, then call this so
 * the deck is always a full 52.
 */
inline void appendRemainingCards(std::vector<std::shared_ptr<Card>> &cards) {
  static const Suit suits[] = {Suit::Hearts, Suit::Spades, Suit::Clubs, Suit::Diamonds};
  static const Rank ranks[] = {Rank::Ace, Rank::Two, Rank::Three, Rank::Four, Rank::Five,
                               Rank::Six, Rank::Seven, Rank::Eight, Rank::Nine, Rank::Ten,
                               Rank::Jack, Rank::Queen, Rank::King};

  for (Suit suit : suits) {
    for (Rank rank : ranks) {
      bool present = std::any_of(cards.begin(), cards.end(),
                                 [&](const std::shared_ptr<Card> &c) {
                                   return c->getSuit() == suit && c->getRank() == rank;
                                 });
      if (!present) {
        cards.push_back(std::make_shared<Card>(suit, rank));
      }
    }
  }
}
