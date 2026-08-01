#pragma once

#include "cli/handlers/console/request_choice_console_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include <algorithm>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class RequestChoiceHandler : public MessageHandler {
public:
  RequestChoiceHandler(const std::shared_ptr<MessageSender> &sender,
                       const std::shared_ptr<ConsoleInputRouter> &router)
      : message_sender_(sender),
        router_(router) {}

  std::string getName() const override {
    return "RequestChoiceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    // Parse options from message
    std::vector<std::string> options;
    std::stringstream ss;
    ss << msg->getBody();
    std::string opt = "";
    while (std::getline(ss, opt)) {
      opt.erase(std::remove(opt.begin(), opt.end(), '\n'), opt.cend());
      options.push_back(opt);
    }

    // Make console input handler and supply options
    auto handler = std::make_shared<RequestChoiceConsoleHandler>(message_sender_, router_);
    handler->setPlayerOptions(options);
    router_->setHandler(handler);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
