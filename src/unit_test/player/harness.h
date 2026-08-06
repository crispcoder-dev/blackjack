#pragma once

#include "engine/message/queue.h"
#include "player/player.h"
#include "unit_test/harness.h"
#include <memory>
#include <vector>

class PlayerTestHarness : public TestHarness {
public:
  void setupPlayer() {
    setupSender({ "Game", "Interface" });

    auto player_queue = std::make_shared<MessageQueue>("Player");
    player_ = std::make_shared<Player>(sender_, player_queue);

    attachTarget(player_, player_queue);
  }

  std::vector<std::shared_ptr<Message>> drainGameQueue() {
    return drainQueue("Game");
  }
  std::vector<std::shared_ptr<Message>> drainInterfaceQueue() {
    return drainQueue("Interface");
  }

private:
  std::shared_ptr<Player> player_;
};
