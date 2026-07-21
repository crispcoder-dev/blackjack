#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "player/bank.h"
#include "player/messages/to_interface/request_insurance_message.h"
#include "state_machine.h"
#include <memory>
#include <string>

class InsuranceOfferHandler : public MessageHandler {
public:
  InsuranceOfferHandler(const std::shared_ptr<MessageSender> &sender,
                        const std::shared_ptr<StateMachine> &state_machine,
                        const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "InsuranceOfferHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<RequestInsuranceMessage>("CLI", ""));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
