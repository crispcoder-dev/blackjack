#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "unit_test/player/scripted.h"

class PlayerChangeWagerInsufficientFundsTest : public ScriptedPlayerTest {
public:
  PlayerChangeWagerInsufficientFundsTest() {
    // Starting balance is 1000
    addMessage(std::make_shared<ChangeWagerMessage>("Player", "1001"));
    addResponseMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
    addResponseMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

  std::string getName() const override {
    return "PlayerChangeWagerInsufficientFundsTest";
  }
};
