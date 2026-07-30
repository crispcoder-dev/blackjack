#pragma once

#include "game_test.h"
#include "game_test_harness.h"
#include "player/messages/to_game/insurance_response_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/wager_message.h"
#include "single_deck.h"
#include <memory>

class ReshuffleDeckTest : public GameTestHarness, public GameTest {
public:
  std::string getName() const override {
    return "ReshuffleDeckTest";
  }

  bool run() override {
    setupGame(std::make_shared<SingleDeck>());

    uint32_t starting_cards = deck_->getCardsRemaining();
    bool saw_reshuffle = false;

    for (int round = 0; round < 10 && !saw_reshuffle; round++) {
      send(std::make_shared<WagerMessage>("Game", "25"));

      auto msgs = drainPlayerQueue();
      bool round_done = containsKind(msgs, MessageKind::GameRoundCompleted);

      // Reject insurance offer messages from game.
      if (containsKind(msgs, MessageKind::InsuranceOffer)) {
        send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
        auto more = drainPlayerQueue();
        round_done = round_done || containsKind(more, MessageKind::GameRoundCompleted);
      }

      // Stand on every round.
      if (!round_done) {
        send(std::make_shared<StandMessage>("Game", ""));
        drainPlayerQueue();
      }

      // Check if deck was reshuffled after each round.
      uint32_t remaining_now = deck_->getCardsRemaining();
      if (remaining_now > starting_cards) {
        saw_reshuffle = true;
      }
      starting_cards = remaining_now;
    }

    return saw_reshuffle;
  }
};
