#pragma once

#include "bjlogger.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <string>

// A mask of ERROR logs ERROR lines only.
class LogLevelErrorWritesOnlyErrorTest : public Test {
public:
  std::string getName() const override {
    return "LogLevelErrorWritesOnlyErrorTest";
  }

  bool run() override {
    testutil::TempDir dir("log_error");
    std::string path = dir.file("test.log");

    bjlogger::Logger log(path, bjlogger::ERROR);
    log.LOG(bjlogger::ERROR, "e");
    log.LOG(bjlogger::WARN, "w");
    log.LOG(bjlogger::INFO, "i");
    log.LOG(bjlogger::DEBUG, "d");

    return testutil::ReadFile(path) == "ERROR: e\n";
  }
};
