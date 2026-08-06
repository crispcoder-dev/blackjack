#pragma once

#include "cli/message/messages/to_player/play.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/player/scripted.h"

class PlayerPlayAcceptedTest : public ScriptedPlayerTest {
public:
  PlayerPlayAcceptedTest() {
    // Harness sends play message as if from interface
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    // Harness receives wager message from player as game
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    // Harness receives set interface from player as interface
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));
  }

  std::string getName() const override {
    return "PlayerPlayAcceptedTest";
  }
};
