#pragma once

#include "player.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/message_queue.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/single_process/single_process_message_sender.h"
#include <memory>
#include <vector>

class PlayerTestHarness {
public:
  void setupPlayer() {
    // Create a message sender that routes messages to receivers
    msg_sender_ = std::make_shared<SingleProcessMessageSender>();
    game_msg_receiver_ = std::make_shared<MessageQueue>("Game");
    cli_msg_receiver_ = std::make_shared<MessageQueue>("CLI");
    player_msg_receiver_ = std::make_shared<MessageQueue>("Player");
    msg_sender_->registerReceiver(game_msg_receiver_);
    msg_sender_->registerReceiver(cli_msg_receiver_);
    msg_sender_->registerReceiver(player_msg_receiver_);

    // Create the player module to run tests against
    player_ = std::make_shared<Player>(msg_sender_, player_msg_receiver_);
  }

  // Send a message through the message sender,
  // then have the player process all received messages.
  void send(const std::shared_ptr<Message> &msg) {
    msg_sender_->sendMessage(msg);
    player_->processAllMessages();
  }

  // Drains queued game messages, returning them.
  std::vector<std::shared_ptr<Message>> drainGameQueue() {
    std::vector<std::shared_ptr<Message>> drained;
    while (game_msg_receiver_->hasMessages()) {
      drained.push_back(game_msg_receiver_->getMessage());
    }
    return drained;
  }

  // Drains queued cli messages, returning them.
  std::vector<std::shared_ptr<Message>> drainCLIQueue() {
    std::vector<std::shared_ptr<Message>> drained;
    while (cli_msg_receiver_->hasMessages()) {
      drained.push_back(cli_msg_receiver_->getMessage());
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

  std::shared_ptr<Player> player_;
  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> game_msg_receiver_;
  std::shared_ptr<MessageReceiver> cli_msg_receiver_;
  std::shared_ptr<MessageReceiver> player_msg_receiver_;
};
