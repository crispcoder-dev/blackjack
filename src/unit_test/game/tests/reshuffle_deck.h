#pragma once

#include "game/message/kinds.h"
#include "game/single_deck.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/test.h"
#include "unit_test/step/game.h"
#include <memory>
#include <vector>

class ReshuffleDeckTest : public GameTest {
public:
  std::string getName() const override {
    return "ReshuffleDeckTest";
  }

  bool run() override {
    auto deck = std::make_shared<SingleDeck>();
    GameStepHarness harness(deck);

    uint32_t starting_cards = deck->getCardsRemaining();
    bool saw_reshuffle = false;

    for (int round = 0; round < 10 && !saw_reshuffle; round++) {
      harness.send(std::make_shared<WagerMessage>("Game", "25"));

      auto msgs = harness.takeSent();
      bool round_done = containsKind(msgs, gp_msg::RoundCompleted);

      // Reject insurance offer messages from game.
      if (containsKind(msgs, gp_msg::InsuranceOffer)) {
        harness.send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
        auto more = harness.takeSent();
        round_done = round_done || containsKind(more, gp_msg::RoundCompleted);
      }

      // Stand on every round.
      if (!round_done) {
        harness.send(std::make_shared<StandMessage>("Game", ""));
        harness.takeSent();
      }

      // Check if deck was reshuffled after each round.
      uint32_t remaining_now = deck->getCardsRemaining();
      if (remaining_now > starting_cards) {
        saw_reshuffle = true;
      }
      starting_cards = remaining_now;
    }

    return saw_reshuffle;
  }

private:
  static bool containsKind(const std::vector<std::shared_ptr<Message>> &msgs, const MessageKind &kind) {
    for (const auto &m : msgs) {
      if (m->kind() == kind) {
        return true;
      }
    }
    return false;
  }
};
