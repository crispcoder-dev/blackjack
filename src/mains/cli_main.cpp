#include <chrono>
#include <thread>
#include <memory>

#include "unix_socket_sender.h"
#include "message_sender.h"
#include "module.h"
#include "cli.h"

#include "bjlogger.h"

// Make global logger and open log file in logs directory
bjlogger::Logger logger("logs/game_process.log");

int main(int argc, char** argv){
  logger.LOG("Starting CLI Process...");

  // Make message sender. Routes messages between modules.
  std::shared_ptr<MessageSender> msg_sender = std::make_shared<UNIXSocketSender>();

  // Make modules. Modules send messages through sender.
  std::shared_ptr<Module> cli = std::make_shared<CLI>(msg_sender);

  // Register modules with sender so they can receive messages.
  msg_sender->registerReceiver(cli);

  // Handle queued messages every tick.
  while(true){
    cli->processMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting CLI Process...");
  return 0;
}

