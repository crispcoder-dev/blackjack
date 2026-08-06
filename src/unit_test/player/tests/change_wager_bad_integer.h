#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "unit_test/player/scripted.h"

class PlayerChangeWagerBadIntegerTest : public ScriptedPlayerTest {
public:
  PlayerChangeWagerBadIntegerTest() {
    addMessage(std::make_shared<ChangeWagerMessage>("Player", "abc"));
    addResponseMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

  std::string getName() const override {
    return "PlayerChangeWagerBadIntegerTest";
  }
};
