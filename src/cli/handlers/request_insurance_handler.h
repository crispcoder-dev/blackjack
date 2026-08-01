#pragma once

#include "cli/handlers/console/request_insurance_console_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include <memory>
#include <string>

class RequestInsuranceHandler : public MessageHandler {
public:
  RequestInsuranceHandler(const std::shared_ptr<MessageSender> &sender,
                          const std::shared_ptr<ConsoleInputRouter> &router)
      : message_sender_(sender),
        router_(router) {}

  std::string getName() const override {
    return "RequestInsuranceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    router_->setHandler(std::make_shared<InsuranceConsoleHandler>(message_sender_, router_));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
