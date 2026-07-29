#pragma once

#include "cli.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/message_queue.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/single_process/single_process_message_sender.h"
#include <memory>
#include <vector>

class CLITestHarness {
public:
  void setupCLI() {
    // Create a message sender that routes messages to receivers
    msg_sender_ = std::make_shared<SingleProcessMessageSender>();
    cli_msg_receiver_ = std::make_shared<MessageQueue>("CLI");
    player_msg_receiver_ = std::make_shared<MessageQueue>("Player");
    msg_sender_->registerReceiver(cli_msg_receiver_);
    msg_sender_->registerReceiver(player_msg_receiver_);

    // Create the player module to run tests against
    cli_ = std::make_shared<CLI>(msg_sender_, cli_msg_receiver_);
  }

  // Send a message through the message sender,
  // then have the player process all received messages.
  void send(const std::shared_ptr<Message> &msg) {
    msg_sender_->sendMessage(msg);
    cli_->processAllMessages();
  }

  // Drains queued cli messages, returning them.
  std::vector<std::shared_ptr<Message>> drainPlayerQueue() {
    std::vector<std::shared_ptr<Message>> drained;
    while (player_msg_receiver_->hasMessages()) {
      drained.push_back(player_msg_receiver_->getMessage());
    }
    return drained;
  }

  // checks if a "kind" of message is present.
  bool containsKind(const std::vector<std::shared_ptr<Message>> &msgs, MessageKind kind) {
    for (const auto &m : msgs) {
      if (m->kind() == kind) {
        return true;
      }
    }
    return false;
  }

  std::shared_ptr<CLI> cli_;
  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> cli_msg_receiver_;
  std::shared_ptr<MessageReceiver> player_msg_receiver_;
};
