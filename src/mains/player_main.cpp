#include "bjlogger.h"
#include "config/config.h"
#include "engine/message/factory.h"
#include "engine/message/receiver.h"
#include "engine/multi_process/message/receiver.h"
#include "engine/multi_process/message/sender.h"
#include "engine/subsystem.h"
#include "engine/tick/frame_clock.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include "player/message/factory.h"
#include "player/player.h"
#include "utils/utils.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger;

int main(int argc, char **argv) {

  // Args
  const bjlogger::LL log_level = config::ParseLogLevel(utils::get_arg(argc, argv, "--log-level", config::DEFAULT_PLAYER_LOG_LEVEL));
  const std::string log_path = utils::get_arg(argc, argv, "--log-path", config::DEFAULT_PLAYER_LOG_PATH);
  const std::string socket_path = utils::get_arg(argc, argv, "--socket-path", config::DEFAULT_PLAYER_UNIX_SOCKET_PATH);
  const std::string peer_socket_path = utils::get_arg(argc, argv, "--peer-socket-path", config::DEFAULT_GAME_UNIX_SOCKET_PATH);

  // Logger
  logger.open(log_path, log_level);
  logger.LOG(bjlogger::INFO, "Starting Player Process...");

  // Player subsystem
  std::shared_ptr<MessageFactory> factory = std::make_shared<PlayerMessageFactory>();
  std::shared_ptr<UNIXSocketServer> server = std::make_shared<UNIXSocketServer>("Player", socket_path, factory);
  std::shared_ptr<UNIXSocketClient> client = std::make_shared<UNIXSocketClient>("Player", factory);
  std::shared_ptr<MultiProcessMessageSender> sender = std::make_shared<MultiProcessMessageSender>(client, server);
  sender->registerReceiver("Interface", false);
  sender->registerReceiver("Game", true);
  std::shared_ptr<MessageReceiver> receiver = std::make_shared<MultiProcessMessageReceiver>("Player", client, server);
  sender->setReconnectTarget(peer_socket_path, "Game");
  std::shared_ptr<Subsystem> player = std::make_shared<Player>(sender, receiver);

  // Main loop
  FrameClock clock;
  while (!player->isQuitState()) {
    double dt = clock.tick();
    player->tick(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting Player Process...");
  return 0;
}
