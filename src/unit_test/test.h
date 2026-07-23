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
 * Tests should be run from a test runner.
 */
class Test {
public:
  Test() : msg_num_(0), resp_num_(0) {}
  virtual ~Test() {}

  /**
   * Creates test objects needed to run test.
   * Called by the test runner before executing the test.
   */
  virtual void setup(const std::shared_ptr<MessageSender> &msg_sender,
                     const std::shared_ptr<MessageReceiver> &msg_receiver) = 0;

  /**
   * Set the target subsystem to be tested.
   * The target will receive the messages sent by the test runner.
   * The test runner will compare response messages from the target
   * to the expected response in the test.
   */
  void setTarget(const std::shared_ptr<Subsystem> &target) {
    target_ = target;
  }

  /**
   * Returns a reference to the target subsystem for this test.
   */
  const std::shared_ptr<Subsystem> &getTarget() const {
    return target_;
  }

  /**
   * Pulls the next message to send for the test and increments the message
   * counter.
   */
  std::shared_ptr<Message> getNextMessage() {
    if (msg_num_ < message_sequence_.size()) {
      return message_sequence_[msg_num_++];
    }

    return std::make_shared<NullMessage>();
  }

  /**
   * Pulls the next expected response message for the test and increments the
   * message counter.
   */
  std::shared_ptr<Message> getNextResponse() {
    if (resp_num_ < response_sequence_.size()) {
      return response_sequence_[resp_num_++];
    }

    return std::make_shared<NullMessage>();
  }

  /**
   * Returns the name of the test.
   */
  virtual std::string getName() const = 0;

  /**
   * Returns the number of responses the test expects.
   */
  uint32_t getResponseCount() const {
    return response_sequence_.size();
  }

protected:
  void addMessage(const std::shared_ptr<Message> &msg) {
    message_sequence_.push_back(msg);
  }

  /**
   * Adds a response message to the test.
   */
  void addResponseMessage(const std::shared_ptr<Message> &response_msg) {
    response_sequence_.push_back(response_msg);
  }

private:
  std::shared_ptr<Subsystem> target_;
  std::vector<std::shared_ptr<Message>> message_sequence_;
  std::vector<std::shared_ptr<Message>> response_sequence_;
  uint32_t msg_num_;
  uint32_t resp_num_;
};
