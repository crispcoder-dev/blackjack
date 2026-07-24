#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

namespace bjlogger {
enum LL : uint8_t {
  ERROR = 1,
  WARN = 2,
  DEBUG = 3,
  INFO = 4
};

class Logger {
public:
  Logger(const std::string &filename, LL mask) {
    mask_ = mask;
    logFile.open(filename.c_str(), std::ios::app);
    if (!logFile.is_open()) {
      std::cout << "Failed to open log file." << std::endl;
    }
  }

  void setMask(LL mask) {
    mask_ = mask;
  }

  Logger(const std::string &filename) {
    mask_ = ERROR;
    logFile.open(filename.c_str(), std::ios::app);
    if (!logFile.is_open()) {
      std::cout << "Failed to open log file." << std::endl;
    }
  }

  ~Logger() {
    logFile.close();
  }

  /**
   * Prints message to log file.
   * */
  void LOG(const std::string &msg) {
    logFile << msg << "\n";
  }

  /**
   * Logs a message with a level used for filtering.
   * If the logger level is lower than the level of the message,
   * the message will NOT be logged.
   * */
  void LOG(LL level, const std::string &msg) {
    if (mask_ >= level) {
      switch (level) {
        case LL::INFO:
          logFile << "INFO: " << msg << "\n";
          break;
        case LL::DEBUG:
          logFile << "DEBUG: " << msg << "\n";
          break;
        case LL::WARN:
          logFile << "WARN: " << msg << "\n";
          break;
        case LL::ERROR:
          logFile << "ERROR: " << msg << std::endl;
          break;
        default: { /* do nothing.*/
        }
      }
    }
  }

  /**
   * Simply prints message to log file.
   * */
  std::ofstream &operator<<(const std::string &msg) {
    logFile << msg;
    return logFile;
  }

  /**
   * Change Logger message level using stream insertion.
   * Also prints the log level message to log file.
   *
   * Usage: logger << log_level << message << std::endl;
   * */
  std::ofstream &operator<<(LL level) {
    switch (level) {
      case LL::INFO:
        logFile << "INFO: ";
        break;
      case LL::DEBUG:
        logFile << "DEBUG: ";
        break;
      case LL::WARN:
        logFile << "WARN: ";
        break;
      case LL::ERROR:
        logFile << "ERROR: ";
        break;
      default: {
        /* do nothing.*/
      }
    }
    return logFile;
  }

private:
  std::ofstream logFile;
  LL mask_;
};

} // namespace bjlogger

extern bjlogger::Logger logger;
