#pragma once

#include "message.h"
#include "message_sender.h"
#include "null_message.h"
#include "subsystem.h"
#include <memory>
#include <string>
#include <vector>

/**
 * A test is a collection of messages and their expected responses.
 * Tests should be run from a test module.
 */
class Test {
public:
  Test() : msg_num_(0), resp_num_(0) {}
  virtual ~Test() {}

  /**
   * Creates test objects needed to run test. Called before executing the test
   * by the test runner.
   */
  virtual void setup(const std::shared_ptr<MessageSender> &msg_sender,
                     const std::shared_ptr<MessageReceiver> &msg_receiver) = 0;

  /**
   * Set the target module to be tested.
   * The target will receive the messages sent by the test runner.
   * The test runner will compare response messages from the target
   * to the expected response in the test.
   */
  void setTarget(const std::shared_ptr<Subsystem> &target) {
    target_ = target;
  }

  const std::shared_ptr<Subsystem> &getTarget() {
    return target_;
  }

  const std::string &getName() {
    return name_;
  }

  void setName(const std::string &name) {
    name_ = name;
  }

  void addMessage(const std::shared_ptr<Message> &msg) {
    message_sequence_.push_back(msg);
  }

  void addResponseMessage(const std::shared_ptr<Message> &response_msg) {
    response_sequence_.push_back(response_msg);
  }

  std::shared_ptr<Message> getNextMessage() {
    if (msg_num_ < message_sequence_.size()) {
      return message_sequence_[msg_num_++];
    } else {
      return std::make_shared<NullMessage>("", "");
    }
  }

  std::shared_ptr<Message> getNextResponse() {
    if (resp_num_ < response_sequence_.size()) {
      return response_sequence_[resp_num_++];
    } else {
      return std::make_shared<NullMessage>("", "");
    }
  }

private:
  std::string name_;
  std::shared_ptr<Subsystem> target_;
  std::vector<std::shared_ptr<Message>> message_sequence_;
  std::vector<std::shared_ptr<Message>> response_sequence_;
  int msg_num_;
  int resp_num_;
};
