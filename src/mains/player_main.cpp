#include "bjlogger.h"
#include "config.h"
#include "message_factory.h"
#include "message_queue.h"
#include "message_receiver.h"
#include "player.h"
#include "player_message_factory.h"
#include "subsystem.h"
#include "unix_socket_client.h"
#include "unix_socket_server.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger(Config::PLAYER_LOG_PATH, Config::PLAYER_LOG_LEVEL);

int main(int argc, char **argv) {
  logger.LOG("Starting Player Process...");

  // Build message factory
  std::shared_ptr<MessageFactory> message_factory = std::make_shared<PlayerMessageFactory>();

  // Create Player server
  std::shared_ptr<UNIXSocketServer> player_server =
      std::make_shared<UNIXSocketServer>(Config::PLAYER_UNIX_SOCKET_PATH, message_factory);

  // Create Player client
  std::shared_ptr<UNIXSocketClient> player_client =
      std::make_shared<UNIXSocketClient>("Player", message_factory);

  // Build Player subsystem and local message queue
  std::shared_ptr<MessageReceiver> player_queue = std::make_shared<MessageQueue>("Player");
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(player_client, player_queue);

  // Register local queue with client
  player_client->registerReceiver(player_queue);

  // Register local queue with server
  player_server->registerReceiver(player_queue);

  // Player connects to game
  player_client->connect(Config::GAME_UNIX_SOCKET_PATH);

  while (!player->isQuitState()) {
    player_client->pump();
    player_server->pump();
    player->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  return 0;
}
