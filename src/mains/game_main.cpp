#include "bjlogger.h"
#include "config/config.h"
#include "game/game.h"
#include "game/game_message_factory.h"
#include "ipc/unix_socket/server.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_receiver.h"
#include "subsystem/multi_process/message_receiver.h"
#include "subsystem/multi_process/message_sender.h"
#include "subsystem/subsystem.h"
#include "utils/utils.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger;

int main(int argc, char **argv) {
  Config::GAME_LOG_LEVEL =
      Config::ParseLogLevel(Utils::GetArg(argc, argv, "--log-level", "INFO"));
  Config::GAME_LOG_PATH =
      Utils::GetArg(argc, argv, "--log-path", Config::GAME_LOG_PATH);
  Config::GAME_UNIX_SOCKET_PATH =
      Utils::GetArg(argc, argv, "--socket-path", Config::GAME_UNIX_SOCKET_PATH);

  logger.open(Config::GAME_LOG_PATH, Config::GAME_LOG_LEVEL);
  logger.LOG(bjlogger::INFO, "Starting Game Process...");

  std::shared_ptr<MessageFactory> message_factory =
      std::make_shared<GameMessageFactory>();

  std::shared_ptr<UNIXSocketServer> game_server =
      std::make_shared<UNIXSocketServer>("Game", Config::GAME_UNIX_SOCKET_PATH, message_factory);

  std::shared_ptr<MessageReceiver> message_receiver =
      std::make_shared<MultiProcessMessageReceiver>("Game", nullptr, game_server);

  std::shared_ptr<MultiProcessMessageSender> message_sender =
      std::make_shared<MultiProcessMessageSender>(nullptr, game_server);

  // Register that the player is a client connection.
  message_sender->registerReceiver("Player", false);
  std::shared_ptr<Subsystem> game =
      std::make_shared<Game>(message_sender, message_receiver);

  while (true) {
    if (game->isQuitState()) {
      break;
    }
    game_server->pump();
    game->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting Game Process...");
  return 0;
}
