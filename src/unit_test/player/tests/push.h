#pragma once

#include "cli/message/messages/to_player/play.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_game/wager.h"
#include "player/message/messages/to_interface/display_hand_outcome.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/scripted.h"
#include "unit_test/player/scripted.h"

class PlayerPushTest : public ScriptedPlayerTest {
public:
  PlayerPushTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<PushMessage>("Player", "25"));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerPushTest";
  }
};
