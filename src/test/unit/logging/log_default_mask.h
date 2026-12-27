#pragma once

#include "bjlogger.h"
#include "test/config_test_util.h"
#include "test/test.h"
#include <string>

// The constructor that takes only a file name logs ERROR lines only.
class LogDefaultMaskIsErrorTest : public Test {
public:
  std::string getName() const override {
    return "LogDefaultMaskIsErrorTest";
  }

  bool run() override {
    testutil::TempDir dir("log_default");
    std::string path = dir.file("test.log");

    bjlogger::Logger log(path);
    log.LOG(bjlogger::ERROR, "e");
    log.LOG(bjlogger::WARN, "w");
    log.LOG(bjlogger::INFO, "i");
    log.LOG(bjlogger::DEBUG, "d");

    return testutil::ReadFile(path) == "ERROR: e\n";
  }
};
