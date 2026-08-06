#pragma once

#include "cli/message/messages/to_player/check_balance.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/display_balance.h"
#include "unit_test/player/scripted.h"

class PlayerCheckBalanceTest : public ScriptedPlayerTest {
public:
  PlayerCheckBalanceTest() {
    addMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
    addResponseMessage(std::make_shared<DisplayBalanceMessage>("Interface", "1000"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

  std::string getName() const override {
    return "PlayerCheckBalanceTest";
  }
};
