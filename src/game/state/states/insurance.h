#pragma once

#include "engine/message/kinds.h"
#include "engine/message/sender.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/kinds.h"
#include "game/message/messages/to_player/insurance_offer.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>
#include <set>

class InsuranceState : public State {
public:
  InsuranceState(const std::shared_ptr<MessageSender> &message_sender,
                 const std::shared_ptr<StateMachine> &state_machine,
                 const std::shared_ptr<Table> &table) {
    state_machine_ = state_machine;
    message_sender_ = message_sender;
    table_ = table;
  }

  const StateKind &kind() const override {
    return game_state::Insurance;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static auto accept_list = std::set<MessageKind>{
      engine_msg::Quit,
      engine_msg::Restart,
      gp_msg::InsuranceResponse,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    message_sender_->sendMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<Table> table_;
};
