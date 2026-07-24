#pragma once

#include <string>

class Connection {
public:
  Connection(const std::string &name, int sockfd) {
    name_ = name;
    sockfd_ = sockfd;
  }

  std::string getName() const {
    return name_;
  }

  int getSockfd() const {
    return sockfd_;
  }

private:
  std::string name_;
  int sockfd_;
};
