#pragma once

#include "bjlogger.h"
#include "engine/message/message.h"
#include "interface/pi_msg.h"
#include "utils.h"
#include <memory>
#include <string>

class DisplayHandOutcomeMessage : public Message {
public:
  DisplayHandOutcomeMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
    decode(body, outcome_, payout_, balance_);
  }

  MessageKind kind() const override {
    return pi_msg::DisplayHandOutcome;
  }

  const std::string &outcome() const {
    return outcome_;
  }

  size_t payout() const {
    return payout_;
  }

  size_t balance() const {
    return balance_;
  }

  static std::shared_ptr<DisplayHandOutcomeMessage> to(const std::string &recipient,
                                                       const std::string &outcome,
                                                       size_t payout,
                                                       size_t balance) {
    return std::make_shared<DisplayHandOutcomeMessage>(recipient, encode(outcome, payout, balance));
  }

private:
  static std::string encode(const std::string &outcome, size_t payout, size_t balance) {
    return outcome + "|" + std::to_string(payout) + "|" + std::to_string(balance);
  }

  static void decode(const std::string &body, std::string &outcome, size_t &payout, size_t &balance) {
    auto parts = utils::split(body, '|');
    if (parts.size() < 3) {
      logger.LOG(bjlogger::ERROR, "DisplayHandOutcomeMessage: malformed body '" + body + "'");
      outcome = "Error";
      payout = 0;
      balance = 0;
      return;
    }
    try {
      outcome = parts[0];
      payout = std::stoi(parts[1]);
      balance = std::stoi(parts[2]);
    } catch (const std::exception &) {
      logger.LOG(bjlogger::ERROR, "DisplayHandOutcomeMessage: bad numeric field in '" + body + "'");
      outcome = "Error";
      balance = 0;
      payout = 0;
    }
  }

  std::string outcome_;
  size_t payout_;
  size_t balance_;
};
