#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_game/wager.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/message/messages/to_interface/round_completed.h"
#include "unit_test/player/scripted.h"

class PlayerPlayInsufficientFundsTest : public ScriptedPlayerTest {
public:
  PlayerPlayInsufficientFundsTest() {
    addMessage(std::make_shared<ChangeWagerMessage>("Player", "1000"));
    addResponseMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));

    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "1000"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerRoundCompletedMessage>("Interface", ""));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));

    // Balance is now 0, this should reject.
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

  std::string getName() const override {
    return "PlayerPlayInsufficientFundsTest";
  }
};
