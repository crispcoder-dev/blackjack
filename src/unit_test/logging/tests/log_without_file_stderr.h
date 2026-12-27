#pragma once

#include "bjlogger.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <fcntl.h>
#include <iostream>
#include <string>
#include <unistd.h>

// With no log file open, only ERROR lines are written, to stderr. A failed
// open() prints one line to stderr. Nothing goes to stdout.
//
// Descriptors 1 and 2 are pointed at temp files while the logger runs. The
// guard below puts them back when it goes out of scope, on every return path.
class LogWithoutFileWritesErrorsToStderrOnlyTest : public Test {
public:
  std::string getName() const override {
    return "LogWithoutFileWritesErrorsToStderrOnlyTest";
  }

  bool run() override {
    testutil::TempDir dir("log_no_file");
    std::string out_path = dir.file("out.txt");
    std::string err_path = dir.file("err.txt");
    std::string bad_path = dir.path() + "/no_such_dir/x.log"; // directory is never created

    {
      Redirect redirect(out_path, err_path);
      if (!redirect.ok()) {
        return false;
      }

      // A logger with no file: ERROR goes to stderr, WARN is dropped.
      bjlogger::Logger log;
      log.LOG(bjlogger::ERROR, "e");
      log.LOG(bjlogger::WARN, "w");

      // A file that cannot be opened prints the failure line.
      log.open(bad_path, bjlogger::DEBUG);
    }

    std::string out = testutil::ReadFile(out_path);
    std::string err = testutil::ReadFile(err_path);
    std::string expected_err = "ERROR: e\n"
                               "Failed to open log file " + bad_path +
                               "; only errors will be logged, to stderr.\n";
    return out.empty() && err == expected_err;
  }

private:
  // Sends fd 1 and fd 2 to files, and restores them in the destructor.
  class Redirect {
  public:
    Redirect(const std::string &out_path, const std::string &err_path)
        : saved_out_(-1), saved_err_(-1), ok_(false) {
      std::cout.flush();
      int out_fd = open(out_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
      int err_fd = open(err_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
      saved_out_ = dup(1);
      saved_err_ = dup(2);
      if (out_fd >= 0 && err_fd >= 0 && saved_out_ >= 0 && saved_err_ >= 0) {
        ok_ = dup2(out_fd, 1) >= 0 && dup2(err_fd, 2) >= 0;
      }
      if (out_fd >= 0) {
        close(out_fd);
      }
      if (err_fd >= 0) {
        close(err_fd);
      }
    }

    ~Redirect() {
      std::cout.flush();
      if (saved_out_ >= 0) {
        dup2(saved_out_, 1);
        close(saved_out_);
      }
      if (saved_err_ >= 0) {
        dup2(saved_err_, 2);
        close(saved_err_);
      }
    }

    bool ok() const { return ok_; }

  private:
    int saved_out_;
    int saved_err_;
    bool ok_;
  };
};
