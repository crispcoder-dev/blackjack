#include "bjlogger.h"
#include "cli/cli.h"
#include "engine/message/messages/restart.h"
#include "engine/message/queue.h"
#include "engine/single_process/message/sender.h"
#include "engine/subsystem.h"
#include "engine/tick/frame_clock.h"
#include "game/game.h"
#include "player/player.h"
#include <chrono>
#include <memory>
#include <thread>

// Logger
bjlogger::Logger logger("logs/bj_single_process.log", bjlogger::LL::ERROR);

int main(int argc, char **argv) {
  logger.LOG(bjlogger::INFO, "Starting Blackjack Service...");

  // Make single process message sender. Routes messages between subsystems.
  std::shared_ptr<MessageSender> sender = std::make_shared<SingleProcessMessageSender>();

  // Make message receiver queues for each subsystem.
  std::shared_ptr<MessageReceiver> cli_queue = std::make_shared<MessageQueue>("Interface");
  std::shared_ptr<MessageReceiver> player_queue = std::make_shared<MessageQueue>("Player");
  std::shared_ptr<MessageReceiver> game_queue = std::make_shared<MessageQueue>("Game");

  // Make subsystems. Subsystems send messages through sender.
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(sender, game_queue);
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(sender, player_queue);
  std::shared_ptr<CLI> cli = std::make_shared<CLI>(sender, cli_queue);

  // Register receivers with sender so they can receive messages.
  sender->registerReceiver(game_queue);
  sender->registerReceiver(player_queue);
  sender->registerReceiver(cli_queue);

  // Starts the cli
  sender->sendMessage(std::make_shared<RestartMessage>("Interface", ""));

  FrameClock clock;
  while (true) {
    double dt = clock.tick();
    if (cli->isQuitState()) {
      player->tick(dt);
      game->tick(dt);
      break;
    }

    player->tick(dt);
    game->tick(dt);
    cli->tick(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting Blackjack service ...");
  return 0;
}
