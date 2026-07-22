#include <chrono>
#include <memory>
#include <thread>

#include "cli.h"
#include "cli/messages/restart_message.h"
#include "game.h"
#include "message_queue.h"
#include "player.h"
#include "single_process_message_sender.h"
#include "subsystem.h"

#include "bjlogger.h"

// Make global logger and open log file in logs directory
bjlogger::Logger logger("logs/blackjack_runtime.log", bjlogger::LL::ERROR);

int main(int argc, char **argv) {

  logger.LOG("Starting Blackjack CLI Service...");

  // Make single process message sender. Routes messages between subsystems.
  std::shared_ptr<MessageSender> msg_sender = std::make_shared<SingleProcessMessageSender>();

  // Make message receiver queues for each subsystem.
  std::shared_ptr<MessageReceiver> cli_queue = std::make_shared<MessageQueue>("CLI");
  std::shared_ptr<MessageReceiver> player_queue = std::make_shared<MessageQueue>("Player");
  std::shared_ptr<MessageReceiver> game_queue = std::make_shared<MessageQueue>("Game");

  // Make subsystems. Subsystems send messages through sender.
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(msg_sender, game_queue);
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(msg_sender, player_queue);
  std::shared_ptr<Subsystem> cli = std::make_shared<CLI>(msg_sender, cli_queue);

  // Register receivers with sender so they can receive messages.
  msg_sender->registerReceiver(game_queue);
  msg_sender->registerReceiver(player_queue);
  msg_sender->registerReceiver(cli_queue);

  msg_sender->sendMessage(std::make_shared<RestartMessage>("CLI", ""));

  // Handle queued messages every tick.
  while (true) {
    if (cli->isQuitState()) {
      player->processMessage();
      game->processMessage();
      break;
    }
    player->processMessage();
    game->processMessage();
    cli->processMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting Blackjack service ...");
  return 0;
}
