#pragma once

#include "dispatcher.h"
#include "message.h"
#include "message_receiver.h"
#include "message_sender.h"
#include "state_machine.h"
#include <memory>

class Subsystem {
public:
  Subsystem() {}
  virtual ~Subsystem() {}

  void setMessageSender(const std::shared_ptr<MessageSender> &msg_sender) {
    msg_sender_ = msg_sender;
  }

  void setMessageReceiver(const std::shared_ptr<MessageReceiver> &msg_receiver) {
    msg_receiver_ = msg_receiver;
  }

  void setStateMachine(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  void setDispatcher(const std::shared_ptr<Dispatcher> &dispatcher) {
    dispatcher_ = dispatcher;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) {
    msg_sender_->sendMessage(msg);
  }

  virtual void receiveMessage(const std::shared_ptr<Message> &msg) {
    msg_receiver_->receiveMessage(msg);
  }

  void processMessage() {
    if (msg_receiver_->hasMessages()) {
      dispatcher_->dispatch(msg_receiver_->getMessage());
    }
  }

  virtual std::string getName() const {
    return name_;
  }

  void setName(const std::string &name) {
    name_ = name;
  }

  virtual bool isQuitState() {
    return false;
  }

protected:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> msg_receiver_;

private:
  std::string name_;
  std::shared_ptr<Dispatcher> dispatcher_;
};
