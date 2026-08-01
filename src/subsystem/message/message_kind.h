#pragma once

#include "stdint.h"
#include <string>

enum class MessageKind : uint8_t {
  Null,
  // Interface
  Quit,
  Restart,
  CashIn,
  ChangeWager,
  CheckBalance,
  Choice,
  Insurance,
  PlayHand,
  // Player
  DoubleDown,
  Hit,
  InsuranceResponse,
  Split,
  Stand,
  PlayerSurrender,
  Wager,
  CashInResponse,
  ChangeWagerResponse,
  DisplayBalance,
  DisplayHandResult,
  DisplayInsuranceResult,
  DisplayTable,
  InsufficientFunds,
  PlayerRoundCompleted,
  PlayResponse,
  RequestChoice,
  RequestInsurance,
  SetInterfacePhase,
  // Game
  HandResult,
  InsuranceOffer,
  InsuranceResult,
  Blackjack,
  Bust,
  GameChoice,
  Lose,
  Push,
  GameSurrender,
  Win,
  GameRoundCompleted,
  TableData,
  WagerResponse,
};

inline std::string messageKindToString(MessageKind kind) {
  switch (kind) {
    case MessageKind::Null: return "Null";
    case MessageKind::Quit: return "Quit";
    case MessageKind::Restart: return "Restart";
    case MessageKind::CashIn: return "CashIn";
    case MessageKind::ChangeWager: return "ChangeWager";
    case MessageKind::CheckBalance: return "CheckBalance";
    case MessageKind::Choice: return "Choice";
    case MessageKind::Insurance: return "Insurance";
    case MessageKind::PlayHand: return "PlayHand";
    case MessageKind::DoubleDown: return "DoubleDown";
    case MessageKind::Hit: return "Hit";
    case MessageKind::InsuranceResponse: return "InsuranceResponse";
    case MessageKind::Split: return "Split";
    case MessageKind::Stand: return "Stand";
    case MessageKind::GameSurrender: return "GameSurrender";
    case MessageKind::PlayerSurrender: return "PlayerSurrender";
    case MessageKind::Wager: return "WagerMessage";
    case MessageKind::CashInResponse: return "CashInResponse";
    case MessageKind::ChangeWagerResponse: return "ChangeWagerResponse";
    case MessageKind::PlayerRoundCompleted: return "PlayerRoundCompleted";
    case MessageKind::DisplayBalance: return "DisplayBalance";
    case MessageKind::DisplayHandResult: return "DisplayHandResult";
    case MessageKind::DisplayInsuranceResult: return "DisplayInsuranceResult";
    case MessageKind::DisplayTable: return "DisplayTable";
    case MessageKind::InsufficientFunds: return "InsufficientFunds";
    case MessageKind::PlayResponse: return "PlayResponse";
    case MessageKind::RequestChoice: return "RequestChoice";
    case MessageKind::RequestInsurance: return "RequestInsurance";
    case MessageKind::HandResult: return "HandResult";
    case MessageKind::InsuranceOffer: return "InsuranceOffer";
    case MessageKind::InsuranceResult: return "InsuranceResult";
    case MessageKind::Blackjack: return "Blackjack";
    case MessageKind::Bust: return "Bust";
    case MessageKind::GameChoice: return "GameChoice";
    case MessageKind::Lose: return "Lose";
    case MessageKind::Push: return "Push";
    case MessageKind::Win: return "Win";
    case MessageKind::GameRoundCompleted: return "GameRoundCompleted";
    case MessageKind::TableData: return "TableData";
    case MessageKind::WagerResponse: return "WagerResponse";
    case MessageKind::SetInterfacePhase: return "SetInterfacePhase";
    default: return "Unknown";
  }
}
