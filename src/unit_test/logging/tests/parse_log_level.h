#pragma once

#include "bjlogger.h"
#include "config/config.h"
#include "unit_test/test.h"
#include <string>

// ParseLogLevel maps DEBUG, WARN and ERROR to their levels. INFO and anything
// else, including an empty string and lower-case names, gives INFO.
class ParseLogLevelTest : public Test {
public:
  std::string getName() const override {
    return "ParseLogLevelTest";
  }

  bool run() override {
    return config::ParseLogLevel("DEBUG") == bjlogger::DEBUG &&
           config::ParseLogLevel("WARN") == bjlogger::WARN &&
           config::ParseLogLevel("ERROR") == bjlogger::ERROR &&
           config::ParseLogLevel("INFO") == bjlogger::INFO &&
           config::ParseLogLevel("bogus") == bjlogger::INFO &&
           config::ParseLogLevel("") == bjlogger::INFO &&
           config::ParseLogLevel("debug") == bjlogger::INFO;
  }
};
