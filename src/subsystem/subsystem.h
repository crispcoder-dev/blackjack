#pragma once

#include "subsystem/dispatcher.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_receiver.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>

class Subsystem {
public:
  Subsystem() : max_msgs_per_tick_(100) {
  }
  virtual ~Subsystem() {}
  virtual const std::string getName() const = 0;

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

  virtual void processMessage() {
    if (msg_receiver_->hasMessages()) {
      dispatcher_->dispatch(msg_receiver_->getMessage());
    }
  }

  virtual void processAllMessages() {
    uint32_t count = 0;
    while (msg_receiver_->hasMessages() && count < max_msgs_per_tick_) {
      logger.LOG(bjlogger::INFO, "Subsystem " + getName() + ": Processing a received message...");
      count++;

      // Pass message to handlers
      dispatcher_->dispatch(msg_receiver_->getMessage());
    }
    if (count >= max_msgs_per_tick_) {
      logger.LOG(bjlogger::ERROR, "Subsystem " + getName() + " hit max_msgs_per_tick_ cap");
    }
  }

  virtual bool isQuitState() {
    return state_machine_->getCurrentState()->kind() == StateKind::Quit;
  }

  virtual bool isConnected() {
    return msg_sender_->isConnected();
  }

protected:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> msg_sender_;
  std::shared_ptr<MessageReceiver> msg_receiver_;
  uint32_t max_msgs_per_tick_;

private:
  std::shared_ptr<Dispatcher> dispatcher_;
};
