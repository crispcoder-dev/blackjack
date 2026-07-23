#pragma once

#include "bjlogger.h"
#include "subsystem.h"
#include "test.h"
#include <cstdint>

class TestRunner : public Subsystem {
public:
  TestRunner(const std::shared_ptr<MessageSender> &message_sender,
             const std::shared_ptr<MessageReceiver> &message_receiver,
             const std::shared_ptr<MessageReceiver> &target_message_receiver) {
    name_ = "TestRunner";
    setMessageSender(message_sender);
    setMessageReceiver(message_receiver);
    target_msg_receiver_ = target_message_receiver;
    failed_ = false;
    message_count_ = 0;
  }

  /**
   * Sets the test runner subsystem name. This is needed so the test runner
   * can pretend to be any other subsystem and send and receive messages
   * through the message sender to the target subsystem.
   */
  void setName(const std::string &name) {
    name_ = name;
  }

  const std::string getName() const override {
    return name_;
  }

  /**
   * Set the current test to execute.
   */
  void setTest(const std::shared_ptr<Test> &test) {
    test_ = test;
  }

  /**
   * Called to receive a message from the sender.
   * Compares the received message to the expected response in the current test.
   * Marks test failed if unexpected message is received.
   * Increments number of responses received.
   * */
  void receiveMessage(const std::shared_ptr<Message> &received_msg) override {
    logger.LOG(bjlogger::DEBUG, "TestRunner::" + test_->getName() + " received message " + received_msg->getName());
    logger.LOG(bjlogger::DEBUG, "Body:\n" + received_msg->getBody());

    std::shared_ptr<Message> expected_msg = test_->getNextResponse();
    if (received_msg->kind() != expected_msg->kind()) {
      logger.LOG(bjlogger::ERROR, "TestRunner::" + test_->getName() + " unexpected message received " +
                                      received_msg->getName());

      failed_ = true;
      return;
    }
    message_count_++;
  }

  /**
   * This method sends all the messages in the current test.
   * If the message receiver marks the test failed, the test stops
   * and logs the failure.
   */
  bool executeTest() {
    failed_ = false;
    message_count_ = 0;
    logger.LOG(bjlogger::DEBUG, "#############################################");
    logger.LOG(bjlogger::DEBUG, "Begin " + test_->getName());

    test_->setup(msg_sender_, target_msg_receiver_);

    std::shared_ptr<Message> msg;
    while ((msg = test_->getNextMessage())->kind() != MessageKind::Null && !failed_) {
      msg_sender_->sendMessage(msg);
      test_->getTarget()->processMessage();

      // Drain the test runners message queue.
      while (msg_receiver_->hasMessages()) {
        receiveMessage(msg_receiver_->getMessage());
      }
    }

    if (test_->getResponseCount() != message_count_) {
      failed_ = true;
      logger.LOG(bjlogger::ERROR,
                 "TestRunner::" + test_->getName() + " received only " +
                     std::to_string(message_count_) + " of " +
                     std::to_string(test_->getResponseCount()) + " messages.");
    }

    failed_ ? logger.LOG(bjlogger::DEBUG, "Test " + test_->getName() + " Failed.")
            : logger.LOG(bjlogger::DEBUG, "Test " + test_->getName() + " Passed.");

    return failed_;
  }

private:
  std::string name_;
  std::shared_ptr<MessageReceiver> target_msg_receiver_;
  std::shared_ptr<Test> test_;
  bool failed_;
  uint32_t message_count_ = 0;
};
