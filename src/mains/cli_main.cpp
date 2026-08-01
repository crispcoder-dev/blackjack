#include "bjlogger.h"
#include "cli/cli.h"
#include "cli/message_factory.h"
#include "config/config.h"
#include "ipc/unix_socket/client.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_receiver.h"
#include "subsystem/multi_process/message_receiver.h"
#include "subsystem/multi_process/message_sender.h"
#include <chrono>
#include <memory>
#include <thread>

bjlogger::Logger logger;

int main(int argc, char **argv) {

  // Args
  Config::CLI_LOG_LEVEL = Config::ParseLogLevel(Utils::GetArg(argc, argv, "--log-level", "INFO"));
  Config::CLI_LOG_PATH = Utils::GetArg(argc, argv, "--log-path", Config::CLI_LOG_PATH);
  Config::CLI_UNIX_SOCKET_PATH = Utils::GetArg(argc, argv, "--socket-path", Config::CLI_UNIX_SOCKET_PATH);
  Config::PLAYER_UNIX_SOCKET_PATH = Utils::GetArg(argc, argv, "--peer-socket-path", Config::PLAYER_UNIX_SOCKET_PATH);

  // Logger
  logger.open(Config::CLI_LOG_PATH, Config::CLI_LOG_LEVEL);
  logger.LOG("Starting CLI Process...");

  // Build CLI Subsystem
  std::shared_ptr<MessageFactory> message_factory = std::make_shared<CLIMessageFactory>();
  std::shared_ptr<UNIXSocketClient> cli_client = std::make_shared<UNIXSocketClient>("Interface", message_factory);
  // Message receiver doesn't need server for cli
  std::shared_ptr<MessageReceiver> msg_receiver = std::make_shared<MultiProcessMessageReceiver>("CLI", cli_client, nullptr);
  // Message sender doesn't need server for cli
  std::shared_ptr<MultiProcessMessageSender> msg_sender = std::make_shared<MultiProcessMessageSender>(cli_client, nullptr);
  msg_sender->registerReceiver("Player", true);
  std::shared_ptr<CLI> cli = std::make_shared<CLI>(msg_sender, msg_receiver);

  while (!cli->isQuitState()) {
    // Reconnect if disconnected before quitting.
    if (!cli->isConnected()) {
      cli_client->connect(Config::PLAYER_UNIX_SOCKET_PATH, "Player");
      cli->receiveMessage(std::make_shared<RestartMessage>("Interface", ""));
    }
    cli->consolePump();
    // Pump method reads from client and distributes messages.
    cli_client->pump();

    // Process all received messages this tick.
    cli->processAllMessages();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting CLI Process...");
  return 0;
}
