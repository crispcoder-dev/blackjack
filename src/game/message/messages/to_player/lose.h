#pragma once

#include "game/message/kinds.h"
#include "game/message/messages/to_player/hand_outcome.h"
#include <memory>
#include <string>

class LoseMessage : public HandOutcomeMessage {
public:
  LoseMessage(const std::string &recipient, const std::string &body)
      : HandOutcomeMessage(
            recipient,
            body,
            gp_msg::Lose) {}

  MessageKind kind() const override {
    return gp_msg::Lose;
  }

  static std::shared_ptr<LoseMessage> to(
      const std::string &recipient,
      size_t seat_id,
      size_t hand_id,
      size_t payout) {
    return std::make_shared<LoseMessage>(recipient, encode(seat_id, hand_id, payout));
  }
};
