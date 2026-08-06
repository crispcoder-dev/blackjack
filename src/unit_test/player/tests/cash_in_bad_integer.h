#pragma once

#include "cli/message/messages/to_player/cash_in.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/cash_in_response.h"
#include "unit_test/player/scripted.h"

class PlayerCashInBadIntegerTest : public ScriptedPlayerTest {
public:
  PlayerCashInBadIntegerTest() {
    addMessage(std::make_shared<CashInMessage>("Player", "abc"));
    addResponseMessage(std::make_shared<CashInResponseMessage>("Interface", "Rejected"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

  std::string getName() const override {
    return "PlayerCashInBadIntegerTest";
  }
};
