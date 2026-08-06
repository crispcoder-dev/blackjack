#pragma once

#include "unit_test/player/harness.h"
#include "unit_test/scripted.h"
#include <memory>

class ScriptedPlayerTest : public ScriptedTest {
public:
  ScriptedPlayerTest() : ScriptedTest("Interface", makeHarness()) {}

private:
  static std::shared_ptr<TestHarness> makeHarness() {
    auto h = std::make_shared<PlayerTestHarness>();
    h->setupPlayer();
    return h;
  }
};
