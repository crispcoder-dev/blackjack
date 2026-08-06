#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_game/wager.h"
#include "player/message/messages/to_interface/play_response.h"
#include "unit_test/player/scripted.h"

class InsuranceTestSetup : public ScriptedPlayerTest {
protected:
  void startRound(const std::string &wager = "25") {
    if (wager != "25") {
      addMessage(std::make_shared<ChangeWagerMessage>("Player", wager));
      addResponseMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Accepted"));
      addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
    }

    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", wager));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));
  }
};
