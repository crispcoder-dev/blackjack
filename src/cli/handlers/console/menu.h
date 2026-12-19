#pragma once

#include "cli/message/messages/to_player/cash_in.h"
#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/check_balance.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/console/input_handler.h"
#include "engine/console/input_router.h"
#include "engine/message/messages/quit.h"
#include "engine/message/sender.h"
#include "utils.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

/**
 * The main menu. A command is selected by its number, by the letter shown in
 * brackets or by its full name. Cash in and change wager take the amount on
 * the same line, e.g. "3 100", "w 100" or "change wager 100".
 */
class MenuConsoleInputHandler : public ConsoleInputHandler {
public:
  MenuConsoleInputHandler(const std::shared_ptr<MessageSender> &message_sender,
                          const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(message_sender), router_(router) {}

  void prompt() override {
    std::cout << "Main Menu:\n";
    std::cout << "  1. (p)lay\n";
    std::cout << "  2. (c)ash in <amount>\n";
    std::cout << "  3. change (w)ager <amount>\n";
    std::cout << "  4. check (b)alance\n";
    std::cout << "  5. (q)uit\n";
    std::cout << "  6. (h)elp\n";
  }

  void handleLine(const std::string &input) override {
    std::vector<std::string> args;
    Command command = parse(input, args);

    if (command == CashIn) {
      int amount = 0;
      if (parseAmount("cash in", args, min_cash_in_, max_cash_in_, amount)) {
        sender_->sendMessage(std::make_shared<CashInMessage>("Player", std::to_string(amount)));
        router_->clearHandler();
      }
      return;
    }

    if (command == ChangeWager) {
      int amount = 0;
      if (parseAmount("change wager", args, min_wager_, max_wager_, amount)) {
        sender_->sendMessage(std::make_shared<ChangeWagerMessage>("Player", std::to_string(amount)));
        router_->clearHandler();
      }
      return;
    }

    // No other command takes an argument.
    if (command == Invalid || !args.empty()) {
      std::cout << "Invalid option.\n";
      prompt();
      return;
    }

    if (command == Help) {
      std::cout << "Type a number, the letter in brackets, or the full command.\n";
      std::cout << "Type \"play\" to begin a round of blackjack.\n";
      std::cout << "Type \"check balance\" to display player balance.\n";
      std::cout << "Type \"cash in <amount>\" to add money to player balance.\n";
      std::cout << "Type \"change wager <amount>\" to set a new wager amount per hand.\n";
      std::cout << "Type \"quit\" to exit the game.\n";
      prompt();
    } else if (command == Quit) {
      sender_->sendMessage(std::make_shared<QuitMessage>("Player", ""));
      router_->clearHandler();
    } else if (command == Play) {
      sender_->sendMessage(std::make_shared<PlayMessage>("Player", ""));
      router_->clearHandler();
    } else if (command == CheckBalance) {
      sender_->sendMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
      router_->clearHandler();
    }
  }

private:
  enum Command { Invalid,
                 Play,
                 CashIn,
                 ChangeWager,
                 CheckBalance,
                 Quit,
                 Help };

  static const int min_wager_ = 25;
  static const int max_wager_ = 3000;
  static const int min_cash_in_ = 25;
  static const int max_cash_in_ = 10000;

  /**
   * Works out which command a line selects. Whatever follows the command on
   * the line is returned in args, one entry per word.
   */
  static Command parse(const std::string &input, std::vector<std::string> &args) {
    std::vector<std::string> words;
    std::istringstream stream(input);
    std::string word;
    while (stream >> word) {
      words.push_back(word);
    }
    if (words.empty()) {
      return Invalid;
    }

    Command command = Invalid;
    size_t command_words = 1;
    if (words.size() >= 2 && words[0] == "cash" && words[1] == "in") {
      command = CashIn;
      command_words = 2;
    } else if (words.size() >= 2 && words[0] == "change" && words[1] == "wager") {
      command = ChangeWager;
      command_words = 2;
    } else if (words.size() >= 2 && words[0] == "check" && words[1] == "balance") {
      command = CheckBalance;
      command_words = 2;
    } else if (words[0] == "1" || words[0] == "p" || words[0] == "play") {
      command = Play;
    } else if (words[0] == "2" || words[0] == "c") {
      command = CashIn;
    } else if (words[0] == "3" || words[0] == "w") {
      command = ChangeWager;
    } else if (words[0] == "4" || words[0] == "b") {
      command = CheckBalance;
    } else if (words[0] == "5" || words[0] == "q" || words[0] == "quit") {
      command = Quit;
    } else if (words[0] == "6" || words[0] == "h" || words[0] == "help") {
      command = Help;
    }

    args.assign(words.begin() + command_words, words.end());
    return command;
  }

  /**
   * Reads the amount that follows a command. Returns true and sets amount if
   * args holds one whole number from min to max. Otherwise says what was
   * wrong, shows the menu again and returns false.
   */
  bool parseAmount(const std::string &command_name, const std::vector<std::string> &args,
                   int min, int max, int &amount) {
    const std::string range = std::to_string(min) + " and " + std::to_string(max);

    if (args.empty()) {
      std::cout << "Usage: " << command_name << " <amount>, between " << range << ".\n";
      prompt();
      return false;
    }

    if (args.size() > 1 || !utils::is_integer(args[0])) {
      std::cout << "Amount must be a whole number between " << range << ".\n";
      prompt();
      return false;
    }

    amount = std::stoi(args[0]);
    if (amount < min || amount > max) {
      std::cout << "Invalid amount. Min is " << min << ". Max is " << max << ".\n";
      prompt();
      return false;
    }

    return true;
  }

  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
