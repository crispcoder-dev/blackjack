#pragma once

#include "cli/messages/to_player/cash_in_message.h"
#include "cli/messages/to_player/change_wager_message.h"
#include "cli/messages/to_player/check_balance_message.h"
#include "cli/messages/to_player/play_hand_message.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/quit_message.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include "utils.h"
#include <iostream>
#include <memory>
#include <set>

class CLIStartState : public State {
public:
  CLIStartState(const std::shared_ptr<MessageSender> &message_sender,
                const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  StateKind kind() const override {
    return StateKind::CLIStart;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::InsufficientFunds,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    while (true) {
      std::cout << "Main Menu: <play> <cash in> <change wager> <check balance> "
                   "<quit> <help>\n";
      std::string input = "";
      Utils::receiveInput(std::cin, input);

      if (input == "help") {
        std::cout << "Type \"play\" to begin a round of blackjack.\n";
        std::cout << "Type \"check balance\" to display player balance.\n";
        std::cout << "Type \"cash in\" to add money to player balance.\n";
        std::cout << "Type \"change wager\" to set a new wager amount per hand.\n";
        std::cout << "Type \"quit\" to exit the game.\n";
        continue;
      }

      if (input == "quit") {
        message_sender_->sendMessage(std::make_shared<QuitMessage>("Player", ""));
        message_sender_->sendMessage(std::make_shared<QuitMessage>("Game", ""));
        state_machine_->transition(StateKind::Quit);
        break;
      }

      if (input == "play") {
        message_sender_->sendMessage(std::make_shared<PlayHandMessage>("Player", ""));
        state_machine_->transition(StateKind::Wait);
        break;
      }

      if (input == "cash in") {
        cashIn();
        break;
      }

      if (input == "change wager") {
        changeWager();
        break;
      }

      if (input == "check balance") {
        message_sender_->sendMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
        break;
      }

      std::cout << "Invalid option.\n";
    }
  }

  void cashIn() {
    while (true) {
      std::cout << "Enter an amount betwwn 25 and 10000 to cash in:\n";
      std::string input = "";
      Utils::receiveInput(std::cin, input);
      if (Utils::isInteger(input)) {
        int amount = std::stoi(input);
        if ((amount >= 25) && (amount <= 10000)) {
          message_sender_->sendMessage(std::make_shared<CashInMessage>("Player", std::to_string(amount)));
          state_machine_->transition(StateKind::Wait);
          break;

        } else {
          std::cout << "Invalid amount. Min is 25. Max is 10000.\n";
        }
      } else {
        std::cout << "Input is not a number, try again.\n";
      }
    }
  }

  void changeWager() {
    while (true) {
      std::cout << "Enter an amount between 25 and 3000 to wager:\n";
      std::string input = "";
      Utils::receiveInput(std::cin, input);
      if (Utils::isInteger(input)) {
        int amount = std::stoi(input);
        if ((amount >= 25) && (amount <= 3000)) {
          message_sender_->sendMessage(std::make_shared<ChangeWagerMessage>("Player", std::to_string(amount)));
          state_machine_->transition(StateKind::Wait);
          break;
        } else {
          std::cout << "Invalid amount. Min is 25. Max is 3000.\n";
        }
      } else {
        std::cout << "Input is not a number, try again.\n";
      }
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
