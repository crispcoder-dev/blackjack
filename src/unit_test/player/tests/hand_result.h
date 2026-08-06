#pragma once

#include "cli/message/messages/to_player/play.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/messages/to_player/blackjack.h"
#include "game/message/messages/to_player/bust.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/surrender.h"
#include "game/message/messages/to_player/wager_response.h"
#include "game/message/messages/to_player/win.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_game/wager.h"
#include "player/message/messages/to_interface/display_hand_outcome.h"
#include "player/message/messages/to_interface/play_response.h"
#include "unit_test/player/scripted.h"

class PlayerWinTest : public ScriptedPlayerTest {
public:
  PlayerWinTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // WinHandler credits whatever integer is in the body -- 50 here
    // represents the payout Game decided on (e.g. 2x a 25 wager).
    addMessage(std::make_shared<WinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerWinTest";
  }
};

class PlayerLoseTest : public ScriptedPlayerTest {
public:
  PlayerLoseTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // LoseHandler ignores the body entirely (no bank change, no
    // parsing) -- unlike Win/Push/Blackjack/Surrender.
    addMessage(std::make_shared<LoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerLoseTest";
  }
};

class PlayerBustTest : public ScriptedPlayerTest {
public:
  PlayerBustTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // BustHandler also ignores the body -- same shape as LoseHandler.
    addMessage(std::make_shared<BustMessage>("Player", ""));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerBustTest";
  }
};

class PlayerPushTest : public ScriptedPlayerTest {
public:
  PlayerPushTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // PushHandler returns the wager -- 25 here, matching the wager above.
    addMessage(std::make_shared<PushMessage>("Player", "25"));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerPushTest";
  }
};

class PlayerBlackjackTest : public ScriptedPlayerTest {
public:
  PlayerBlackjackTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // 3:2 payout on a 25 wager.
    addMessage(std::make_shared<BlackjackMessage>("Player", "37"));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerBlackjackTest";
  }
};

class PlayerSurrenderOutcomeTest : public ScriptedPlayerTest {
public:
  PlayerSurrenderOutcomeTest() {
    addMessage(std::make_shared<PlayMessage>("Player", ""));
    addResponseMessage("Game", std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage("Interface", SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    addMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
    addResponseMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));

    // Half the wager returned on surrender.
    addMessage(std::make_shared<GameSurrenderMessage>("Player", "12"));
    addResponseMessage(std::make_shared<DisplayHandOutcomeMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerSurrenderOutcomeTest";
  }
};
