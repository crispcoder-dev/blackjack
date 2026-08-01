#pragma once

#include "console_input_handler.h"
#include <fcntl.h>
#include <memory>
#include <unistd.h>

class ConsoleInput {
public:
  ConsoleInput() {
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
  }

  // Each tick, non-blocking:
  bool pollStdinLine(std::string &out_line) {
    char buf[256];
    while (true) {
      ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
      if (n > 0) {
        stdin_buffer_.append(buf, n);
        continue;
      }
      break;
    }

    // Check for newline in buffer
    size_t newline_pos = stdin_buffer_.find('\n');
    if (newline_pos == std::string::npos) {
      return false;
    }

    out_line = stdin_buffer_.substr(0, newline_pos);
    stdin_buffer_.erase(0, newline_pos + 1);
    return true;
  }

  void submitConsoleInput(const std::string &line) {
    if (current_input_handler_) {
      current_input_handler_->handleLine(line);
    }
  }

  void setInputHandler(const std::shared_ptr<ConsoleInputHandler> &handler) {
    current_input_handler_ = handler;
    current_input_handler_->prompt();
  }

private:
  std::shared_ptr<ConsoleInputHandler> current_input_handler_;
  std::string stdin_buffer_;
};
