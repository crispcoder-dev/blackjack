#include <chrono>
#include <thread>
#include <memory>

#include "unix_socket_client.h"
#include "message_sender.h"
#include "message_receiver.h"
#include "message_queue.h"
#include "subsystem.h"
#include "cli.h"

#include "bjlogger.h"

// Make global logger and open log file in logs directory
bjlogger::Logger logger("logs/game_process.log");

int main(int argc, char** argv){
    logger.LOG("Starting CLI Process...");

    std::shared_ptr<MessageSender> msg_sender = std::make_shared<UNIXSocketClient>();
    std::shared_ptr<MessageReceiver> msg_receiver = std::make_shared<MessageQueue>();
    std::shared_ptr<Subsystem> cli = std::make_shared<CLI>(msg_sender, msg_receiver);

    // Setup connections
    bool connected = false;
    msg_sender->connect("/tmp/bj-player");
    connected = true;

    while(connected){
        // Handle queued messages every tick.
        cli->processMessage();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    logger.LOG("Exiting CLI Process...");
    return 0;
}
