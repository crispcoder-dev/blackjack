#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include <cstdint>
#include <memory>
#include <string>

// Payload layout: [1-byte kind-name length][kind name][1-byte recipient length][recipient][body]

namespace MessageCodec {
struct DecodedFrame {
  MessageKind kind{ "null" };
  std::string recipient;
  std::string body;
};

inline std::string encodeMessage(const std::shared_ptr<Message> &msg) {
  const std::string &kind_name = msg->kind().name();
  std::string recipient = msg->getRecipient();
  std::string body = msg->getBody();

  std::string payload;
  payload.push_back((char)(uint8_t)kind_name.size());
  payload.append(kind_name);
  payload.push_back((char)(uint8_t)recipient.size());
  payload.append(recipient);
  payload.append(body);
  return payload;
}

inline bool decodeFrame(const std::string &payload, DecodedFrame &out) {
  if (payload.empty()) {
    return false;
  }
  uint8_t kind_len = (uint8_t)payload[0];
  size_t recipient_len_pos = 1 + kind_len;
  if (payload.size() < recipient_len_pos + 1) {
    return false;
  }

  std::string kind_name = payload.substr(1, kind_len);
  uint8_t recipient_len = (uint8_t)payload[recipient_len_pos];
  size_t recipient_pos = recipient_len_pos + 1;
  if (payload.size() < recipient_pos + recipient_len) {
    return false;
  }

  out.kind = MessageKind(kind_name);
  out.recipient = payload.substr(recipient_pos, recipient_len);
  out.body = payload.substr(recipient_pos + recipient_len);
  return true;
}
}; // namespace MessageCodec
