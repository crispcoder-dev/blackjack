#pragma once

#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_kind.h"
#include <memory>
#include <string>

class SetInterfacePhaseMessage : public Message {
public:
  SetInterfacePhaseMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::SetInterfacePhase;
  }

  static std::shared_ptr<SetInterfacePhaseMessage> to(const std::string &recipient, InterfacePhase phase) {
    return std::make_shared<SetInterfacePhaseMessage>(recipient, InterfacePhaseCodec::toString(phase));
  }
};
