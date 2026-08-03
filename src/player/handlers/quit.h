#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state/kinds.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "utils/utils.h"
#include <memory>
#include <string>

class PlayerQuitHandler : public MessageHandler {
public:
  PlayerQuitHandler(const std::shared_ptr<MessageSender> &sender,
                    const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayerQuitHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<QuitMessage>("Game", ""));
    state_machine_->transition(engine_state::Quit);
    message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Quit));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
