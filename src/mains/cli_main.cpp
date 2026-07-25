#include "bjlogger.h"
#include "cli.h"
#include "cli_message_factory.h"
#include "config.h"
#include "message_factory.h"
#include "message_queue.h"
#include "message_receiver.h"
#include "subsystem.h"
#include "unix_socket_client.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger(Config::CLI_LOG_PATH, Config::CLI_LOG_LEVEL);

int main(int argc, char **argv) {
  logger.LOG("Starting CLI Process...");

  // Build message factory
  std::shared_ptr<MessageFactory> message_factory = std::make_shared<CLIMessageFactory>();

  // Create CLI client
  std::shared_ptr<UNIXSocketClient> cli_client = std::make_shared<UNIXSocketClient>("CLI", message_factory);

  // Build CLI subsystem and local message queue
  std::shared_ptr<MessageReceiver> msg_receiver = std::make_shared<MessageQueue>("CLI");
  std::shared_ptr<Subsystem> cli = std::make_shared<CLI>(cli_client, msg_receiver);

  // Register local queue with client
  cli_client->registerReceiver(msg_receiver);

  // CLI connects to Player
  cli_client->connect(Config::PLAYER_UNIX_SOCKET_PATH);

  // Restart CLI
  cli_client->sendMessage(std::make_shared<RestartMessage>("CLI", ""));

  while (!cli->isQuitState()) {
    cli_client->pump();
    cli->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  return 0;
}
