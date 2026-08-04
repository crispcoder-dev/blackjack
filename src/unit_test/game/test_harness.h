#pragma once

#include "deck.h"
#include "engine/message/queue.h"
#include "game.h"
#include "unit_test/test_harness.h"
#include <memory>

class GameTestHarness : public TestHarness {
public:
  void setupGame(const std::shared_ptr<Deck> &deck) {
    setupSender({ "Player" });

    auto game_queue = std::make_shared<MessageQueue>("Game");
    game_ = std::make_shared<Game>(sender_, game_queue);
    deck_ = deck;
    game_->getTable()->setDeck(deck_);

    attachTarget(game_, game_queue);
  }

  std::vector<std::shared_ptr<Message>> drainPlayerQueue() {
    return drainQueue("Player");
  }

protected:
  std::shared_ptr<Deck> deck_;

private:
  std::shared_ptr<Game> game_;
};
