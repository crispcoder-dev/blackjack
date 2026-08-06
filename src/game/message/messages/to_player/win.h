#pragma once

#include "game/message/kinds.h"
#include "game/message/messages/to_player/hand_outcome.h"
#include <memory>
#include <string>

class WinMessage : public HandOutcomeMessage {
public:
  WinMessage(const std::string &recipient, const std::string &body)
      : HandOutcomeMessage(
            recipient,
            body,
            gp_msg::Win) {}

  MessageKind kind() const override {
    return gp_msg::Win;
  }

  static std::shared_ptr<WinMessage> to(
      const std::string &recipient,
      size_t seat_id,
      size_t hand_id,
      size_t payout) {
    return std::make_shared<WinMessage>(recipient, encode(seat_id, hand_id, payout));
  }
};
