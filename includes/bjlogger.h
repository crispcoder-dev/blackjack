#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

namespace bjlogger {
// Each level includes the ones before it: a mask of INFO logs ERROR, WARN and
// INFO, and a mask of DEBUG logs everything.
enum LL : uint8_t {
  ERROR = 1,
  WARN = 2,
  INFO = 3,
  DEBUG = 4
};

class Logger {
public:
  Logger() {}
  Logger(const std::string &filename, LL mask) {
    open(filename, mask);
  }

  Logger(const std::string &filename) {
    open(filename, LL::ERROR);
  }

  ~Logger() {
    logFile.close();
  }

  /**
   * Logs a message if its level is within the mask. Each line is prefixed
   * with its level and flushed.
   *
   * Lines go to the log file. If no file is open, because open() has not been
   * called yet or it failed, only ERROR lines are written, to stderr. Nothing
   * is ever written to stdout, which the console interface uses.
   * */
  void LOG(LL level, const std::string &msg) {
    if (level > mask_) {
      return;
    }

    const char *name = levelName(level);
    if (name == nullptr) {
      return;
    }

    if (logFile.is_open()) {
      logFile << name << ": " << msg << std::endl;
    } else if (level == LL::ERROR) {
      std::cerr << name << ": " << msg << std::endl;
    }
  }

  void open(const std::string &filename, LL mask) {
    mask_ = mask;
    logFile.open(filename.c_str(), std::ios::app);
    if (!logFile.is_open()) {
      std::cerr << "Failed to open log file " << filename << "; only errors will be logged, to stderr." << std::endl;
    }
  }

private:
  static const char *levelName(LL level) {
    switch (level) {
      case LL::ERROR:
        return "ERROR";
      case LL::WARN:
        return "WARN";
      case LL::INFO:
        return "INFO";
      case LL::DEBUG:
        return "DEBUG";
    }
    return nullptr;
  }

  std::ofstream logFile;
  // Until open() sets it, only errors are logged.
  LL mask_ = LL::ERROR;
};

} // namespace bjlogger

extern bjlogger::Logger logger;
