#pragma once

#include "stdint.h"
#include <string>

enum class MessageKind : uint8_t {
  Null,
  // CLI
  Quit,
  Restart,
  CashIn,
  ChangeWager,
  CheckBalance,
  Input,
  Insurance,
  PlayHand,
  // Player
  DoubleDown,
  Hit,
  InsuranceResponse,
  Split,
  Stand,
  Surrender,
  Wager,
  CashInResponse,
  ChangeWagerResponse,
  CLIRoundCompleted,
  DisplayBalance,
  DisplayHandResult,
  DisplayInsuranceResult,
  DisplayTable,
  InsufficientFunds,
  PlayResponse,
  RequestInput,
  RequestInsurance,
  // Game
  HandResult,
  InsuranceOffer,
  InsuranceResult,
  PlayerBlackjack,
  PlayerBust,
  PlayerChoice,
  PlayerLose,
  PlayerPush,
  PlayerSurrendered,
  PlayerWin,
  RoundCompleted,
  TableData,
  WagerResponse,
};

inline std::string messageKindToString(MessageKind kind) {
  switch (kind) {
    case MessageKind::Null: return "NullMessage";
    case MessageKind::Quit: return "QuitMessage";
    case MessageKind::Restart: return "RestartMessage";
    case MessageKind::CashIn: return "CashInMessage";
    case MessageKind::ChangeWager: return "ChangeWagerMessage";
    case MessageKind::CheckBalance: return "CheckBalanceMessage";
    case MessageKind::Input: return "InputMessage";
    case MessageKind::Insurance: return "InsuranceMessage";
    case MessageKind::PlayHand: return "PlayHandMessage";
    case MessageKind::DoubleDown: return "DoubleDownMessage";
    case MessageKind::Hit: return "HitMessage";
    case MessageKind::InsuranceResponse: return "InsuranceResponseMessage";
    case MessageKind::Split: return "SplitMessage";
    case MessageKind::Stand: return "StandMessage";
    case MessageKind::Surrender: return "SurrenderMessage";
    case MessageKind::Wager: return "WagerMessage";
    case MessageKind::CashInResponse: return "CashInResponseMessage";
    case MessageKind::ChangeWagerResponse: return "ChangeWagerResponseMessage";
    case MessageKind::CLIRoundCompleted: return "CLIRoundCompletedMessage";
    case MessageKind::DisplayBalance: return "DisplayBalanceMessage";
    case MessageKind::DisplayHandResult: return "DisplayHandResultMessage";
    case MessageKind::DisplayInsuranceResult: return "DisplayInsuranceResultMessage";
    case MessageKind::DisplayTable: return "DisplayTableMessage";
    case MessageKind::InsufficientFunds: return "InsufficientFundsMessage";
    case MessageKind::PlayResponse: return "PlayResponseMessage";
    case MessageKind::RequestInput: return "RequestInputMessage";
    case MessageKind::RequestInsurance: return "RequestInsuranceMessage";
    case MessageKind::HandResult: return "HandResultMessage";
    case MessageKind::InsuranceOffer: return "InsuranceOfferMessage";
    case MessageKind::InsuranceResult: return "InsuranceResultMessage";
    case MessageKind::PlayerBlackjack: return "PlayerBlackjackMessage";
    case MessageKind::PlayerBust: return "PlayerBustMessage";
    case MessageKind::PlayerChoice: return "PlayerChoiceMessage";
    case MessageKind::PlayerLose: return "PlayerLoseMessage";
    case MessageKind::PlayerPush: return "PlayerPushMessage";
    case MessageKind::PlayerSurrendered: return "PlayerSurrenderMessage";
    case MessageKind::PlayerWin: return "PlayerWinMessage";
    case MessageKind::RoundCompleted: return "RoundCompletedMessage";
    case MessageKind::TableData: return "TableDataMessage";
    case MessageKind::WagerResponse: return "WagerResponseMessage";
    default: return "UnknownMessage";
  }
}
