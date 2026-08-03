#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/state/kinds.h"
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
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));
      state_machine_->transition(player_state::Play);
      return;
    }

    if (msg->getBody() == "Rejected") {
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      state_machine_->transition(player_state::Start);
      return;
    }
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
