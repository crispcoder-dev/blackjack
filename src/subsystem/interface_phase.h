#pragma once

#include <cstdint>
#include <string>

enum class InterfacePhase : uint8_t {
  Menu,
  Waiting,
  InHand,
  Quit
};

class InterfacePhaseCodec {
public:
  static std::string toString(InterfacePhase phase) {
    switch (phase) {
      case InterfacePhase::Menu: return "Menu";
      case InterfacePhase::Waiting: return "Waiting";
      case InterfacePhase::InHand: return "InHand";
      case InterfacePhase::Quit: return "Quit";
      default: return "Menu";
    }
  }

  static InterfacePhase fromString(const std::string &s) {
    if (s == "Waiting") {
      return InterfacePhase::Waiting;
    }
    if (s == "InHand") {
      return InterfacePhase::InHand;
    }
    if (s == "Quit") {
      return InterfacePhase::Quit;
    }
    return InterfacePhase::Menu;
  }
};
