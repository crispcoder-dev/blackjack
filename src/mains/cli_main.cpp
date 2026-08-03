#include "bjlogger.h"
#include "cli/cli.h"
#include "cli/message/factory.h"
#include "config/config.h"
#include "engine/message/factory.h"
#include "engine/message/receiver.h"
#include "engine/multi_process/message/receiver.h"
#include "engine/multi_process/message/sender.h"
#include "engine/tick/frame_clock.h"
#include "ipc/unix_socket/client.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger;

int main(int argc, char **argv) {

  // Args
  Config::CLI_LOG_LEVEL = Config::ParseLogLevel(utils::get_arg(argc, argv, "--log-level", "INFO"));
  Config::CLI_LOG_PATH = utils::get_arg(argc, argv, "--log-path", Config::CLI_LOG_PATH);
  Config::CLI_UNIX_SOCKET_PATH = utils::get_arg(argc, argv, "--socket-path", Config::CLI_UNIX_SOCKET_PATH);
  Config::PLAYER_UNIX_SOCKET_PATH = utils::get_arg(argc, argv, "--peer-socket-path", Config::PLAYER_UNIX_SOCKET_PATH);

  // Logger
  logger.open(Config::CLI_LOG_PATH, Config::CLI_LOG_LEVEL);
  logger.LOG("Starting CLI Process...");

  // CLI subsystem
  std::shared_ptr<MessageFactory> factory = std::make_shared<CLIMessageFactory>();
  std::shared_ptr<UNIXSocketClient> client = std::make_shared<UNIXSocketClient>("Interface", factory);
  std::shared_ptr<MessageReceiver> receiver = std::make_shared<MultiProcessMessageReceiver>("CLI", client, nullptr);
  std::shared_ptr<MultiProcessMessageSender> sender = std::make_shared<MultiProcessMessageSender>(client, nullptr);
  sender->registerReceiver("Player", true);
  sender->setReconnectTarget(Config::PLAYER_UNIX_SOCKET_PATH, "Player");
  std::shared_ptr<CLI> cli = std::make_shared<CLI>(sender, receiver);

  // Main loop
  FrameClock clock;
  while (!cli->isQuitState()) {
    double dt = clock.tick();
    cli->tick(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting CLI Process...");
  return 0;
}
