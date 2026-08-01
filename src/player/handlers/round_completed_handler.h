#pragma once

#include "player/messages/to_interface/round_completed_message.h"
#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class RoundCompletedHandler : public MessageHandler {
public:
  RoundCompletedHandler(const std::shared_ptr<MessageSender> &sender,
                        const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "RoundCompletedHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(StateKind::PlayerStart);
    message_sender_->sendMessage(std::make_shared<PlayerRoundCompletedMessage>("Interface", ""));
    message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
