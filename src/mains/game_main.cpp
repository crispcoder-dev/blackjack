#include "bjlogger.h"
#include "config/config.h"
#include "engine/message/factory.h"
#include "engine/message/receiver.h"
#include "engine/multi_process/message/receiver.h"
#include "engine/multi_process/message/sender.h"
#include "engine/subsystem.h"
#include "engine/tick/frame_clock.h"
#include "game/game.h"
#include "game/message/factory.h"
#include "ipc/unix_socket/server.h"
#include "utils/utils.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger;

int main(int argc, char **argv) {

  // Args
  const bjlogger::LL log_level = config::ParseLogLevel(utils::get_arg(argc, argv, "--log-level", config::DEFAULT_GAME_LOG_LEVEL));
  const std::string log_path = utils::get_arg(argc, argv, "--log-path", config::DEFAULT_GAME_LOG_PATH);
  const std::string socket_path = utils::get_arg(argc, argv, "--socket-path", config::DEFAULT_GAME_UNIX_SOCKET_PATH);

  // Logger
  logger.open(log_path, log_level);
  logger.LOG(bjlogger::INFO, "Starting Game Process...");

  // Game subsystem
  std::shared_ptr<MessageFactory> factory = std::make_shared<GameMessageFactory>();
  std::shared_ptr<UNIXSocketServer> server = std::make_shared<UNIXSocketServer>("Game", socket_path, factory);
  std::shared_ptr<MessageReceiver> receiver = std::make_shared<MultiProcessMessageReceiver>("Game", nullptr, server);
  std::shared_ptr<MultiProcessMessageSender> sender = std::make_shared<MultiProcessMessageSender>(nullptr, server);
  sender->registerReceiver("Player", false);
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(sender, receiver);

  // Main loop
  FrameClock clock;
  while (!game->isQuitState()) {
    double dt = clock.tick();
    game->tick(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting Game Process...");
  return 0;
}
