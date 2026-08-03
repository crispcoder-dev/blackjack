#pragma once

#include "bjlogger.h"
#include "cli/state/kinds.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/state/kinds.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include <cassert>
#include <map>
#include <memory>
#include <string>

class SetInterfacePhaseHandler : public MessageHandler {
public:
  SetInterfacePhaseHandler(const std::shared_ptr<StateMachine> &state_machine)
      : state_machine_(state_machine) {}

  std::string getName() const override {
    return "SetInterfacePhaseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    PhaseKind phase(msg->getBody());
    StateKind target = toStateKind(phase);
    if (state_machine_->getCurrentState()->kind() != target) {
      state_machine_->transition(target);
    }
  }

private:
  static StateKind toStateKind(const PhaseKind &phase) {
    static const std::map<PhaseKind, StateKind> phase_to_state = {
      { bj_phase::Menu, cli_state::Start },
      { bj_phase::Play, cli_state::Play },
      { bj_phase::Wait, cli_state::Wait },
      { bj_phase::Quit, engine_state::Quit },
    };
    auto it = phase_to_state.find(phase);
    if (it == phase_to_state.end()) {
      logger.LOG(bjlogger::ERROR, "SetInterfacePhaseHandler: no state mapped for phase '" + std::string(phase.name()) + "'");
    }
    assert(it != phase_to_state.end() && "SetInterfacePhaseHandler didn't find phase");
    return it->second;
  }

  std::shared_ptr<StateMachine> state_machine_;
};
