#pragma once

#include "engine/message/message.h"
#include "engine/message/receiver.h"
#include "engine/subsystem.h"
#include "unit_test/step/recording_sender.h"
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

/**
 * Holds one subsystem under test and stands in for all of its peers.
 * Each subsystem has its own harness that builds the subsystem and attaches it.
 */
class StepHarness {
public:
  virtual ~StepHarness() {}

  /**
   * Name the subsystem under test receives messages as.
   */
  const std::string &targetName() const {
    return target_name_;
  }

  /**
   * Delivers a message to the subsystem and lets it process everything pending.
   * Returns what the subsystem printed to stdout.
   */
  std::string send(const std::shared_ptr<Message> &msg) {
    return captureStdout([&] {
      target_receiver_->receiveMessage(msg);
      target_->processAllMessages();
    });
  }

  /**
   * True if the subsystem takes lines of console input.
   */
  virtual bool acceptsLines() const {
    return false;
  }

  /**
   * Feeds a line of console input to the subsystem.
   * Returns what the subsystem printed to stdout.
   */
  virtual std::string submitLine(const std::string &) {
    return "";
  }

  /**
   * Name of the subsystem's current state, empty if the harness does not expose it.
   */
  virtual std::string currentStateName() const {
    return "";
  }

  /**
   * Returns every message the subsystem sent since the last call, in send order.
   */
  std::vector<std::shared_ptr<Message>> takeSent() {
    return sender_->takeSent();
  }

protected:
  StepHarness() : sender_(std::make_shared<RecordingMessageSender>()) {}

  /**
   * Sets the subsystem under test and the receiver it reads from.
   */
  void attach(const std::shared_ptr<Subsystem> &target,
              const std::shared_ptr<MessageReceiver> &target_receiver) {
    target_ = target;
    target_receiver_ = target_receiver;
    target_name_ = target_receiver->getName();
    sender_->registerReceiver(target_receiver);
  }

  std::string captureStdout(const std::function<void()> &fn) {
    std::ostringstream captured;
    std::streambuf *old_buf = std::cout.rdbuf(captured.rdbuf());
    try {
      fn();
    } catch (...) {
      std::cout.rdbuf(old_buf);
      throw;
    }
    std::cout.rdbuf(old_buf);
    return captured.str();
  }

  std::shared_ptr<RecordingMessageSender> sender_;

private:
  std::shared_ptr<Subsystem> target_;
  std::shared_ptr<MessageReceiver> target_receiver_;
  std::string target_name_;
};
