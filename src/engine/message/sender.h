#pragma once

#include "engine/message/message.h"
#include "engine/message/receiver.h"
#include <memory>

class MessageSender {
public:
  /**
   * Virtual destructor for abstract message sender.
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

  /**
   * Attempt to reconnect if not connected.
   * Returns true only if this call made a new connection.
   */
  virtual bool reconnect() {
    return false;
  }
};
