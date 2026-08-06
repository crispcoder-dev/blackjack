#pragma once

#include "unit_test/game/harness.h"
#include "unit_test/scripted.h"
#include <memory>

class ScriptedGameTest : public ScriptedTest {
public:
  explicit ScriptedGameTest(const std::shared_ptr<Deck> &deck)
      : ScriptedTest("Player", makeHarness(deck)) {}

private:
  static std::shared_ptr<TestHarness> makeHarness(const std::shared_ptr<Deck> &deck) {
    auto h = std::make_shared<GameTestHarness>();
    h->setupGame(deck);
    return h;
  }
};
