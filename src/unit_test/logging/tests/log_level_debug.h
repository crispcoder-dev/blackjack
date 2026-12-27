#pragma once

#include "bjlogger.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <string>

// A mask of DEBUG logs all four levels, each as "<LEVEL>: <message>".
class LogLevelDebugWritesAllTest : public Test {
public:
  std::string getName() const override {
    return "LogLevelDebugWritesAllTest";
  }

  bool run() override {
    testutil::TempDir dir("log_debug");
    std::string path = dir.file("test.log");

    bjlogger::Logger log(path, bjlogger::DEBUG);
    log.LOG(bjlogger::ERROR, "e");
    log.LOG(bjlogger::WARN, "w");
    log.LOG(bjlogger::INFO, "i");
    log.LOG(bjlogger::DEBUG, "d");

    return testutil::ReadFile(path) == "ERROR: e\nWARN: w\nINFO: i\nDEBUG: d\n";
  }
};
