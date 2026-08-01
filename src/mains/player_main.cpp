#include "bjlogger.h"
#include "config/config.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include "player/player.h"
#include "player/player_message_factory.h"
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

  // Args
  Config::PLAYER_LOG_LEVEL = Config::ParseLogLevel(Utils::GetArg(argc, argv, "--log-level", "INFO"));
  Config::PLAYER_LOG_PATH = Utils::GetArg(argc, argv, "--log-path", Config::PLAYER_LOG_PATH);
  Config::PLAYER_UNIX_SOCKET_PATH = Utils::GetArg(argc, argv, "--socket-path", Config::PLAYER_UNIX_SOCKET_PATH);
  Config::GAME_UNIX_SOCKET_PATH = Utils::GetArg(argc, argv, "--peer-socket-path", Config::GAME_UNIX_SOCKET_PATH);

  // Logger
  logger.open(Config::PLAYER_LOG_PATH, Config::PLAYER_LOG_LEVEL);
  logger.LOG(bjlogger::INFO, "Starting Player Process...");

  // Build player subsystem
  std::shared_ptr<MessageFactory> message_factory = std::make_shared<PlayerMessageFactory>();
  // Player has a client to the game, and has a server receiving input from interface.
  std::shared_ptr<UNIXSocketServer> player_server = std::make_shared<UNIXSocketServer>("Player", Config::PLAYER_UNIX_SOCKET_PATH, message_factory);
  std::shared_ptr<UNIXSocketClient> player_client = std::make_shared<UNIXSocketClient>("Player", message_factory);
  std::shared_ptr<MultiProcessMessageSender> message_sender = std::make_shared<MultiProcessMessageSender>(player_client, player_server);
  message_sender->registerReceiver("Interface", false);
  message_sender->registerReceiver("Game", true);
  std::shared_ptr<MessageReceiver> message_receiver = std::make_shared<MultiProcessMessageReceiver>("Player", player_client, player_server);
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(message_sender, message_receiver);

  while (!player->isQuitState()) {
    // Reconnect if disconnected before quitting
    if (!player->isConnected()) {
      player_client->connect(Config::GAME_UNIX_SOCKET_PATH, "Game");
      sleep(1);
    }

    // Receive messages and distribute
    player_server->pump();
    player_client->pump();

    // Process all received messages this tick
    player->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting Player Process...");
  return 0;
}
