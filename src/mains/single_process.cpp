#include "bjlogger.h"
#include "cli/cli.h"
#include "game/game.h"
#include "player/player.h"
#include "subsystem/message/message_queue.h"
#include "subsystem/message/restart_message.h"
#include "subsystem/single_process/message_sender.h"
#include "subsystem/subsystem.h"
#include <chrono>
#include <memory>
#include <thread>

// LOGGER
bjlogger::Logger logger("logs/bj_single_process.log", bjlogger::LL::ERROR);

int main(int argc, char **argv) {
  logger.LOG("Starting Blackjack Service...");

  // Make single process message sender. Routes messages between subsystems.
  std::shared_ptr<MessageSender> msg_sender = std::make_shared<SingleProcessMessageSender>();

  // Make message receiver queues for each subsystem.
  std::shared_ptr<MessageReceiver> cli_queue = std::make_shared<MessageQueue>("Interface");
  std::shared_ptr<MessageReceiver> player_queue = std::make_shared<MessageQueue>("Player");
  std::shared_ptr<MessageReceiver> game_queue = std::make_shared<MessageQueue>("Game");

  // Make subsystems. Subsystems send messages through sender.
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(msg_sender, game_queue);
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(msg_sender, player_queue);
  std::shared_ptr<CLI> cli = std::make_shared<CLI>(msg_sender, cli_queue);

  // Register receivers with sender so they can receive messages.
  msg_sender->registerReceiver(game_queue);
  msg_sender->registerReceiver(player_queue);
  msg_sender->registerReceiver(cli_queue);

  // Starts the game
  msg_sender->sendMessage(std::make_shared<RestartMessage>("Interface", ""));

  while (true) {
    if (cli->isQuitState()) {
      player->processAllMessages();
      game->processAllMessages();
      break;
    }

    cli->consolePump();

    player->processAllMessages();
    game->processAllMessages();
    cli->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting Blackjack service ...");
  return 0;
}
