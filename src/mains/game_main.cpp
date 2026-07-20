#include <chrono>
#include <thread>
#include <memory>

#include "unix_socket_server.h"
#include "message_sender.h"
#include "message_receiver.h"
#include "message_queue.h"
#include "subsystem.h"
#include "game.h"
#include "cli.h"

#include "bjlogger.h"

// Make global logger and open log file in logs directory
bjlogger::Logger logger("logs/game_process.log");

int main(int argc, char** argv){
  logger.LOG("Starting Game Process...");

  std::shared_ptr<MessageSender> unix_server = std::make_shared<UNIXSocketServer>("/tmp/bj-server");
  std::shared_ptr<MessageReceiver> game_queue = std::make_shared<MessageQueue>();
  std::shared_ptr<Subsystem> game = std::make_shared<Game>(unix_server, game_queue);

  while(true){
    // Continuously check for new connections
    msg_sender->accept();

    // Process Game messages each tick
    game->processMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }

  logger.LOG("Exiting Game Process...");
  return 0;
}

