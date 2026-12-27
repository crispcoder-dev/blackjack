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
  const bjlogger::LL log_level = config::ParseLogLevel(utils::get_arg(argc, argv, "--log-level", config::DEFAULT_CLI_LOG_LEVEL));
  const std::string log_path = utils::get_arg(argc, argv, "--log-path", config::DEFAULT_CLI_LOG_PATH);
  const std::string socket_path = utils::get_arg(argc, argv, "--socket-path", config::DEFAULT_CLI_UNIX_SOCKET_PATH);
  const std::string peer_socket_path = utils::get_arg(argc, argv, "--peer-socket-path", config::DEFAULT_PLAYER_UNIX_SOCKET_PATH);

  // Logger
  logger.open(log_path, log_level);
  logger.LOG(bjlogger::INFO, "Starting CLI Process...");

  // CLI subsystem
  std::shared_ptr<MessageFactory> factory = std::make_shared<CLIMessageFactory>();
  std::shared_ptr<UNIXSocketClient> client = std::make_shared<UNIXSocketClient>("Interface", factory);
  std::shared_ptr<MessageReceiver> receiver = std::make_shared<MultiProcessMessageReceiver>("CLI", client, nullptr);
  std::shared_ptr<MultiProcessMessageSender> sender = std::make_shared<MultiProcessMessageSender>(client, nullptr);
  sender->registerReceiver("Player", true);
  sender->setReconnectTarget(peer_socket_path, "Player");
  std::shared_ptr<CLI> cli = std::make_shared<CLI>(sender, receiver);

  // Main loop
  FrameClock clock;
  while (!cli->isQuitState()) {
    double dt = clock.tick();
    cli->tick(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG(bjlogger::INFO, "Exiting CLI Process...");
  return 0;
}
