#pragma once

#include "engine/message/queue.h"
#include "game/deck.h"
#include "game/game.h"
#include "unit_test/step/harness.h"
#include "unit_test/step/test.h"
#include <memory>

class GameStepHarness : public StepHarness {
public:
  explicit GameStepHarness(const std::shared_ptr<Deck> &deck) {
    auto game_queue = std::make_shared<MessageQueue>("Game");
    game_ = std::make_shared<Game>(sender_, game_queue);
    game_->getTable()->setDeck(deck);
    attach(game_, game_queue);
  }

private:
  std::shared_ptr<Game> game_;
};

/**
 * Step test for the Game subsystem, dealt from a fresh DeckT on every run.
 */
template <class DeckT>
class GameStepTest : public StepTest {
protected:
  std::shared_ptr<StepHarness> makeHarness() override {
    return std::make_shared<GameStepHarness>(std::make_shared<DeckT>());
  }
};
