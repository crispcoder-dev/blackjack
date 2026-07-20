#pragma once

#include "dispatcher.h"
#include "message.h"
#include "message_receiver.h"
#include "message_sender.h"
#include "state_machine.h"
#include <memory>

class MessageSender;

class Subsystem {
public:
  Subsystem() {}

  void setMessageSender(std::shared_ptr<MessageSender> &msg_sender) {
    msg_sender_ = msg_sender;
  }

  void setMessageReceiver(std::shared_ptr<MessageReceiver> &msg_receiver) {
    msg_receiver_ = msg_receiver;
  }

  void setStateMachine(std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  void setDispatcher(std::shared_ptr<Dispatcher> &dispatcher) {
    dispatcher_ = dispatcher;
  }

  void sendMessage(Message msg) { msg_sender_->sendMessage(msg); }

  virtual void receiveMessage(Message msg) {
    logger.LOG("receiving message" + msg.getName() + " for system " + name_);
    msg_receiver_->receiveMessage(msg);
  }

  void processMessage() {
    logger.LOG("processing messages for system " + name_);
    if (msg_receiver_->hasMessages()) {
      dispatcher_->dispatch(msg_receiver_->getMessage());
    }
  }

  virtual std::string getName() { return name_; }

  void setName(std::string name) { name_ = name; }

  virtual bool isQuitState() { return false; }

protected:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> msg_receiver_;

private:
  std::string name_;
  std::shared_ptr<Dispatcher> dispatcher_;
};
