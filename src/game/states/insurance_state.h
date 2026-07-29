#pragma once

#include "game/messages/to_player/insurance_offer_message.h"
#include "game/table.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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

  StateKind kind() const override {
    return StateKind::Insurance;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static auto accept_list = std::set<MessageKind>{
      MessageKind::InsuranceResponse,
      MessageKind::Restart,
      MessageKind::Quit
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
