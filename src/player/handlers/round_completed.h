#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/message/messages/to_interface/round_completed.h"
#include "player/state/kinds.h"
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
    state_machine_->transition(player_state::Start);
    message_sender_->sendMessage(std::make_shared<PlayerRoundCompletedMessage>("Interface", ""));
    message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
