#pragma once

#include "player/messages/to_interface/play_response_message.h"
#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class WagerResponseHandler : public MessageHandler {
public:
  WagerResponseHandler(const std::shared_ptr<MessageSender> &message_sender,
                       const std::shared_ptr<StateMachine> &state_machine)
      : sender_(message_sender),
        state_machine_(state_machine) {}

  std::string getName() const override {
    return "WagerResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Accepted"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::InHand));
      state_machine_->transition(StateKind::PlayerPlay);
      return;
    }

    if (msg->getBody() == "Rejected") {
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      state_machine_->transition(StateKind::PlayerStart);
      return;
    }
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
