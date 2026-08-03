#pragma once

#include "engine/dispatcher.h"
#include "engine/message/message.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include "engine/state/kinds.h"
#include "engine/state_machine.h"
#include <cstdint>
#include <memory>

class Subsystem {
public:
  Subsystem() : max_msgs_per_tick_(100) {}
  virtual ~Subsystem() {}
  virtual const std::string getName() const = 0;

  void setMessageSender(const std::shared_ptr<MessageSender> &sender) {
    sender_ = sender;
  }

  void setMessageReceiver(const std::shared_ptr<MessageReceiver> &receiver) {
    receiver_ = receiver;
  }

  void setStateMachine(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  void setDispatcher(const std::shared_ptr<Dispatcher> &dispatcher) {
    dispatcher_ = dispatcher;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) {
    sender_->sendMessage(msg);
  }

  virtual void receiveMessage(const std::shared_ptr<Message> &msg) {
    receiver_->receiveMessage(msg);
  }

  virtual bool isQuitState() {
    return state_machine_->getCurrentState()->kind() == engine_state::Quit;
  }

  virtual bool isConnected() {
    return sender_->isConnected();
  }

  void tick(double dt) {
    if (!isConnected()) {
      sender_->reconnect();
      onReconnected();
    }

    pumpTransport();
    pollInput();
    processAllMessages();

    if (state_machine_->getCurrentState()) {
      state_machine_->getCurrentState()->onTick(dt);
    }
  }

  virtual void processMessage() {
    if (receiver_->hasMessages()) {
      dispatcher_->dispatch(receiver_->getMessage());
    }
  }

  virtual void processAllMessages() {
    uint32_t count = 0;
    while (receiver_->hasMessages() && count < max_msgs_per_tick_) {
      dispatcher_->dispatch(receiver_->getMessage());
      count++;
    }

    if (count >= max_msgs_per_tick_) {
      // TODO: should probably log this. Means subsystem is being drowned in messages every tick
    }
  }

protected:
  virtual void pumpTransport() {
    if (receiver_) {
      receiver_->pump();
    }
  }

  virtual void pollInput() {}
  virtual void onReconnected() {}

  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<MessageReceiver> receiver_;

private:
  uint32_t max_msgs_per_tick_;
  std::shared_ptr<Dispatcher> dispatcher_;
};
