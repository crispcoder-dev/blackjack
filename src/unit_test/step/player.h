#pragma once

#include "engine/message/queue.h"
#include "player/player.h"
#include "unit_test/step/harness.h"
#include "unit_test/step/test.h"
#include <memory>

class PlayerStepHarness : public StepHarness {
public:
  PlayerStepHarness() {
    auto player_queue = std::make_shared<MessageQueue>("Player");
    player_ = std::make_shared<Player>(sender_, player_queue);
    attach(player_, player_queue);
  }

private:
  std::shared_ptr<Player> player_;
};

class PlayerStepTest : public StepTest {
protected:
  std::shared_ptr<StepHarness> makeHarness() override {
    return std::make_shared<PlayerStepHarness>();
  }
};
