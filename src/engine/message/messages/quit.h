#pragma once

#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include <string>

class QuitMessage : public Message {
public:
  QuitMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return engine_msg::Quit;
  }
};
