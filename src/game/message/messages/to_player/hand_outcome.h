#pragma once

#include "bjlogger.h"
#include "engine/message/message.h"
#include "utils.h"
#include <string>

class HandOutcomeMessage : public Message {
public:
  HandOutcomeMessage(const std::string &recipient, const std::string &body, const MessageKind &kind)
      : kind_(kind) {
    setRecipient(recipient);
    setBody(body);
    decode(body, seat_id_, hand_id_, payout_);
  }

  MessageKind kind() const override {
    return kind_;
  }

  size_t seatId() const {
    return seat_id_;
  }
  size_t handId() const {
    return hand_id_;
  }
  size_t payout() const {
    return payout_;
  }

protected:
  static std::string encode(size_t seat_id, size_t hand_id, size_t payout) {
    return std::to_string(seat_id) + "|" + std::to_string(hand_id) + "|" + std::to_string(payout);
  }

private:
  static void decode(const std::string &body, size_t &seat_id, size_t &hand_id, size_t &payout) {
    auto parts = utils::split(body, '|');
    if (parts.size() < 3) {
      logger.LOG(bjlogger::ERROR, "HandOutcomeMessage: malformed body '" + body + "'");
      seat_id = 0;
      hand_id = 0;
      payout = 0;
      return;
    }
    try {
      seat_id = std::stoul(parts[0]);
      hand_id = std::stoul(parts[1]);
      payout = std::stoul(parts[2]);
    } catch (const std::exception &) {
      logger.LOG(bjlogger::ERROR, "HandOutcomeMessage: bad numeric field in '" + body + "'");
      seat_id = 0;
      hand_id = 0;
      payout = 0;
    }
  }

  MessageKind kind_;
  size_t seat_id_;
  size_t hand_id_;
  size_t payout_;
};
