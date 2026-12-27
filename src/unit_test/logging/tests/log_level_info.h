#pragma once

#include "bjlogger.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <string>

// A mask of INFO logs ERROR, WARN and INFO lines, not DEBUG.
class LogLevelInfoWritesErrorWarnInfoTest : public Test {
public:
  std::string getName() const override {
    return "LogLevelInfoWritesErrorWarnInfoTest";
  }

  bool run() override {
    testutil::TempDir dir("log_info");
    std::string path = dir.file("test.log");

    bjlogger::Logger log(path, bjlogger::INFO);
    log.LOG(bjlogger::ERROR, "e");
    log.LOG(bjlogger::WARN, "w");
    log.LOG(bjlogger::INFO, "i");
    log.LOG(bjlogger::DEBUG, "d");

    return testutil::ReadFile(path) == "ERROR: e\nWARN: w\nINFO: i\n";
  }
};
