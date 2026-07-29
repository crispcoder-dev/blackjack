#pragma once

#include "stdint.h"
#include <string>

enum class StateKind : uint8_t {
  Null,
  // CLI
  CLIStart,
  PlayingHand,
  Quit,
  Wait,
  // Player
  PlayerStart,
  Play,
  // Game
  DealerTurn,
  Deal,
  GameStart,
  Insurance,
  PlayerTurn,
  Showdown,
  Wager,
};

inline std::string stateKindToString(StateKind kind) {
  switch (kind) {
    case StateKind::Null: return "Null";
    case StateKind::CLIStart: return "CLIStart";
    case StateKind::PlayingHand: return "PlayingHand";
    case StateKind::Quit: return "Quit";
    case StateKind::Wait: return "Wait";
    case StateKind::PlayerStart: return "PlayerStart";
    case StateKind::Play: return "Play";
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
