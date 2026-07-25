#include "bjlogger.h"
#include "config.h"
#include "game.h"
#include "game_message_factory.h"
#include "message_queue.h"
#include "message_receiver.h"
#include "subsystem.h"
#include "unix_socket_server.h"
#include <chrono>
#include <memory>
#include <thread>

// Make global logger and open log file in logs directory
bjlogger::Logger logger(Config::GAME_LOG_PATH, Config::GAME_LOG_LEVEL);

int main(int argc, char **argv) {
  logger.LOG("Starting Game Process...");

  // Build message factory
  std::shared_ptr<MessageFactory> message_factory = std::make_shared<GameMessageFactory>();

  // Build game server
  std::shared_ptr<UNIXSocketServer> game_server =
      std::make_shared<UNIXSocketServer>(Config::GAME_UNIX_SOCKET_PATH, message_factory);

  // Build game subsytem and local message queue
  std::shared_ptr<MessageReceiver> game_queue = std::make_shared<MessageQueue>("Game");
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(game_server, game_queue);

  // Register local queue with server
  game_server->registerReceiver(game_queue);

  while (true) {
    game_server->pump();
    game->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting Game Process...");
  return 0;
}
