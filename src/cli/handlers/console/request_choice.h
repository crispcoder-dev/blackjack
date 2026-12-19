#pragma once

#include "cli/message/messages/to_player/choice.h"
#include "engine/console/input_handler.h"
#include "engine/console/input_router.h"
#include "engine/message/sender.h"
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

/**
 * The prompt for a player's move in a round. Only the moves the game offers
 * are listed. A move is selected by its number, by the letter shown in
 * brackets or by its full name. Each move keeps the same number whether or
 * not the others are offered, so a number never changes meaning between hands.
 */
class RequestChoiceConsoleHandler : public ConsoleInputHandler {
public:
  RequestChoiceConsoleHandler(
      const std::shared_ptr<MessageSender> &sender,
      const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(sender), router_(router) {}

  void prompt() override {
    std::cout << "Select:\n";
    for (size_t i = 0; i < move_count_; i++) {
      if (isOffered(moves()[i])) {
        std::cout << "  " << moves()[i].number << ". " << moves()[i].label << "\n";
      }
    }
  }

  void handleLine(const std::string &input) override {
    for (size_t i = 0; i < move_count_; i++) {
      const Move &move = moves()[i];
      if (input != move.number && input != move.letter && input != move.name) {
        continue;
      }
      if (!isOffered(move)) {
        break;
      }
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", move.choice));
      router_->clearHandler();
      return;
    }

    std::cout << "Invalid option\n";
    prompt();
  }

  /**
   * Sets the moves on offer, as the game names them: "Hit", "Stand", "Split",
   * "Surrender", "Double Down".
   */
  void setPlayerOptions(std::vector<std::string> &options) {
    options_ = options;
  }

private:
  struct Move {
    const char *option; // how the game names the move when it offers it
    const char *number;
    const char *letter;
    const char *name;   // what the player types in full
    const char *label;  // how the prompt shows it
    const char *choice; // what is sent to the player subsystem
  };

  static const size_t move_count_ = 5;

  static const Move *moves() {
    static const Move all[move_count_] = {
      { "Hit", "1", "h", "hit", "(h)it", "Hit" },
      { "Stand", "2", "s", "stand", "(s)tand", "Stand" },
      { "Split", "3", "p", "split", "s(p)lit", "Split" },
      { "Surrender", "4", "r", "surrender", "su(r)render", "Surrender" },
      { "Double Down", "5", "d", "double down", "(d)ouble down", "DoubleDown" },
    };
    return all;
  }

  bool isOffered(const Move &move) const {
    for (const auto &option : options_) {
      if (option == move.option) {
        return true;
      }
    }
    return false;
  }

  std::vector<std::string> options_;
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
