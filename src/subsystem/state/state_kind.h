#pragma once

#include "stdint.h"
#include <string>

enum class StateKind : uint8_t {
  Null,
  Start,
  Quit,
  Wait,

  // GUI
  GUIStart,
  GUIPlay,

  // CLI
  CLIStart,
  CLIPlay,
  CLIWait,

  // Player
  PlayerStart,
  PlayerPlay,

  // Game
  GameStart,
  Wager,
  Deal,
  PlayerTurn,
  Insurance,
  DealerTurn,
  Showdown,
};

inline std::string stateKindToString(StateKind kind) {
  switch (kind) {
    case StateKind::Null: return "Null";
    case StateKind::GUIStart: return "GUIStart";
    case StateKind::GUIPlay: return "GUIPlay";
    case StateKind::CLIStart: return "CLIStart";
    case StateKind::CLIPlay: return "CLIPlay";
    case StateKind::CLIWait: return "CLIWait";
    case StateKind::Quit: return "Quit";
    case StateKind::Wait: return "Wait";
    case StateKind::PlayerStart: return "PlayerStart";
    case StateKind::PlayerPlay: return "PlayerPlay";
    case StateKind::DealerTurn: return "DealerTurn";
    case StateKind::Deal: return "Deal";
    case StateKind::GameStart: return "GameStart";
    case StateKind::Insurance: return "Insurance";
    case StateKind::PlayerTurn: return "PlayerTurn";
    case StateKind::Showdown: return "Showdown";
    case StateKind::Wager: return "Wager";
    default: return "Unknown";
  }
}
