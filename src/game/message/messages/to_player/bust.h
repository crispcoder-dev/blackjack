#pragma once

#include "game/message/kinds.h"
#include "game/message/messages/to_player/hand_outcome.h"
#include <memory>
#include <string>

class BustMessage : public HandOutcomeMessage {
public:
  BustMessage(const std::string &recipient, const std::string &body)
      : HandOutcomeMessage(
            recipient,
            body,
            gp_msg::Bust) {}

  MessageKind kind() const override {
    return gp_msg::Bust;
  }

  static std::shared_ptr<BustMessage> to(
      const std::string &recipient,
      size_t seat_id,
      size_t hand_id,
      size_t payout) {
    return std::make_shared<BustMessage>(recipient, encode(seat_id, hand_id, payout));
  }
};
