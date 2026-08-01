#pragma once

#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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
    StateKind target = toStateKind(InterfacePhaseCodec::fromString(msg->getBody()));
    if (state_machine_->getCurrentState()->kind() != target) {
      state_machine_->transition(target);
    }
  }

private:
  StateKind toStateKind(InterfacePhase phase) {
    switch (phase) {
      case InterfacePhase::Menu: return StateKind::CLIStart;
      case InterfacePhase::InHand: return StateKind::CLIPlay;
      case InterfacePhase::Waiting: return StateKind::CLIWait;
      case InterfacePhase::Quit: return StateKind::Quit;
      default: return StateKind::CLIStart;
    }
  }

  std::shared_ptr<StateMachine> state_machine_;
};
