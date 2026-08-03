#pragma once

#include "engine/message/message.h"
#include <memory>
#include <string>

class MessageReceiver {
public:
  /**
   * Virtual destructor for abstract message receiver class.
   */
  virtual ~MessageReceiver() {}

  /**
   * Places the msg parameter into the receiver queue
   */
  virtual void receiveMessage(const std::shared_ptr<Message> &msg) = 0;

  /**
   * Consumes one message from the receiver queue and returns the message
   * to the caller.
   */
  virtual std::shared_ptr<Message> getMessage() = 0;

  /**
   * Returns true if there are messages available to consume.
   */
  virtual bool hasMessages() const = 0;

  /**
   * Returns the name of the receiver, useful for logging.
   */
  virtual std::string getName() const = 0;

  /**
   * Pull pending bytes from transport layer and feed them into the
   * recevier queue.
   */
  virtual void pump() {}
};
