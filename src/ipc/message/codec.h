#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_kind.h"
#include <cstdint>
#include <memory>
#include <string>

// Shared wire format for UNIXSocketClient and UNIXSocketServer.
//
// Frame on the wire:  [4-byte big-endian length][payload]
// Payload layout:     [1-byte kind][1-byte recipient length][recipient][body]
//
// The 4-byte length prefix is handled by Connection::extractFrame/pump()
// callers; everything here operates on the payload only.

namespace MessageCodec {
struct DecodedFrame {
  MessageKind kind;
  std::string recipient;
  std::string body;
};

inline std::string encodeMessage(const std::shared_ptr<Message> &msg) {
  std::string recipient = msg->getRecipient();
  std::string body = msg->getBody();
  uint8_t kind = (uint8_t)msg->kind();
  uint8_t recipient_len = (uint8_t)recipient.size();

  std::string payload;
  payload.push_back((char)kind);
  payload.push_back((char)recipient_len);
  payload.append(recipient);
  payload.append(body);
  return payload;
}

inline bool decodeFrame(const std::string &payload, DecodedFrame &out) {
  if (payload.size() < 2) {
    return false;
  }

  uint8_t recipient_len = (uint8_t)payload[1];
  if (payload.size() < (size_t)(2 + recipient_len)) {
    return false;
  }

  out.kind = (MessageKind)(uint8_t)payload[0];
  out.recipient = payload.substr(2, recipient_len);
  out.body = payload.substr(2 + recipient_len);
  return true;
}
}; // namespace MessageCodec
