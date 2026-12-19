#pragma once

#include "cli/message/messages/to_player/cash_in.h"
#include "engine/message/kinds.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerCashInAcceptedTest : public PlayerStepTest {
public:
  PlayerCashInAcceptedTest() {
    send(std::make_shared<CashInMessage>("Player", "100"))
        .expect("Interface", pi_msg::CashInResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
  }

  std::string getName() const override {
    return "PlayerCashInAcceptedTest";
  }
};
