#pragma once

#include "unit_test/game/test.h"
#include "unit_test/game/test_harness.h"
#include "unit_test/scripted_test.h"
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
