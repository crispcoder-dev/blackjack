#pragma once

#include "cli/handlers/console/cash_in_console_handler.h"
#include "cli/handlers/console/change_wager_console_handler.h"
#include "cli/messages/to_player/check_balance_message.h"
#include "cli/messages/to_player/play_hand_message.h"
#include "subsystem/console_input_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/quit_message.h"
#include "utils.h"
#include <iostream>
#include <memory>

class MenuConsoleInputHandler : public ConsoleInputHandler {
public:
  MenuConsoleInputHandler(const std::shared_ptr<MessageSender> &message_sender,
                          const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(message_sender), router_(router) {}

  void prompt() override {
    std::cout << "Main Menu: <play> <cash in> <change wager> <check balance> "
                 "<quit> <help>\n";
  }

  void handleLine(const std::string &input) override {
    if (input == "help") {
      std::cout << "Type \"play\" to begin a round of blackjack.\n";
      std::cout << "Type \"check balance\" to display player balance.\n";
      std::cout << "Type \"cash in\" to add money to player balance.\n";
      std::cout << "Type \"change wager\" to set a new wager amount per hand.\n";
      std::cout << "Type \"quit\" to exit the game.\n";
      prompt();
    } else if (input == "quit") {
      sender_->sendMessage(std::make_shared<QuitMessage>("Player", ""));
      router_->clearHandler();
    } else if (input == "play") {
      sender_->sendMessage(std::make_shared<PlayHandMessage>("Player", ""));
      router_->clearHandler();
    } else if (input == "cash in") {
      auto handler = std::make_shared<CashInConsoleInputHandler>(sender_, router_);
      router_->setHandler(handler);
    } else if (input == "change wager") {
      auto handler = std::make_shared<ChangeWagerConsoleInputHandler>(sender_, router_);
      router_->setHandler(handler);
    } else if (input == "check balance") {
      sender_->sendMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
      router_->clearHandler();
    } else {
      std::cout << "Invalid option.\n";
      prompt();
    }
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
