#pragma once

#include "bjlogger.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <string>

// A mask of WARN logs ERROR and WARN lines.
class LogLevelWarnWritesErrorAndWarnTest : public Test {
public:
  std::string getName() const override {
    return "LogLevelWarnWritesErrorAndWarnTest";
  }

  bool run() override {
    testutil::TempDir dir("log_warn");
    std::string path = dir.file("test.log");

    bjlogger::Logger log(path, bjlogger::WARN);
    log.LOG(bjlogger::ERROR, "e");
    log.LOG(bjlogger::WARN, "w");
    log.LOG(bjlogger::INFO, "i");
    log.LOG(bjlogger::DEBUG, "d");

    return testutil::ReadFile(path) == "ERROR: e\nWARN: w\n";
  }
};
