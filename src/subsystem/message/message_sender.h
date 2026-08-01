#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_receiver.h"
#include <memory>

class MessageSender {
public:
  /**
   * Virtual destructor for message sender.
   */
  virtual ~MessageSender() {}

  /**
   * Adds a receiver to the list of registered receivers.
   */
  virtual void registerReceiver(const std::shared_ptr<MessageReceiver> &msg_receiver) = 0;

  /**
   * Sends a message to one or more receivers.
   */
  virtual void sendMessage(const std::shared_ptr<Message> &msg) = 0;

  /**
   * Returns true if sender is connected to a receiver.
   */
  virtual bool isConnected() = 0;

  /**
   * Returns the name of the class
   */
  virtual const std::string getName() const = 0;
};
