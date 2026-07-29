#pragma once

#include "deck.h"
#include "game.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/message_queue.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/single_process/message_sender.h"
#include <memory>
#include <vector>

class GameTestHarness {
public:
  void setupGame(const std::shared_ptr<Deck> &deck) {
    msg_sender_ = std::make_shared<SingleProcessMessageSender>();
    game_msg_receiver_ = std::make_shared<MessageQueue>("Game");
    player_msg_receiver_ = std::make_shared<MessageQueue>("Player");
    msg_sender_->registerReceiver(game_msg_receiver_);
    msg_sender_->registerReceiver(player_msg_receiver_);

    game_ = std::make_shared<Game>(msg_sender_, game_msg_receiver_);
    deck_ = deck;
    game_->getTable()->setDeck(deck_);
  }

  void send(const std::shared_ptr<Message> &msg) {
    msg_sender_->sendMessage(msg);
    game_->processAllMessages();
  }

  // Drains every currently-queued player message, returning them so the
  // caller (a subclass) can inspect/react however it needs to.
  std::vector<std::shared_ptr<Message>> drainPlayerQueue() {
    std::vector<std::shared_ptr<Message>> drained;
    while (player_msg_receiver_->hasMessages()) {
      drained.push_back(player_msg_receiver_->getMessage());
    }
    return drained;
  }

  // checks if a "kind" of message is present.
  // purpose is to help a test class inspect the presence of an expected message
  bool containsKind(const std::vector<std::shared_ptr<Message>> &msgs, MessageKind kind) {
    for (const auto &m : msgs) {
      if (m->kind() == kind) {
        return true;
      }
    }
    return false;
  }

  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> game_msg_receiver_;
  std::shared_ptr<MessageReceiver> player_msg_receiver_;
  std::shared_ptr<Game> game_;
  std::shared_ptr<Deck> deck_;
};
