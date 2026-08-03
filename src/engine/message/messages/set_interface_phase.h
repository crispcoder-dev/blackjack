#pragma once

#include "engine/interface/phase_kind.h"
#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include <memory>
#include <string>

class SetInterfacePhaseMessage : public Message {
public:
  SetInterfacePhaseMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return engine_msg::SetInterfacePhase;
  }

  static std::shared_ptr<SetInterfacePhaseMessage> to(const std::string &recipient, const PhaseKind &phase) {
    return std::make_shared<SetInterfacePhaseMessage>(recipient, phase.name());
  }
};
