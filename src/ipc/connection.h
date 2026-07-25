#pragma once

#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <string>

class Connection {
public:
  Connection(const std::string &name, int sockfd) : name_(name), sockfd_(sockfd) {}

  std::string getName() const {
    return name_;
  }

  int getSockfd() const {
    return sockfd_;
  }

  void setNonBlocking() {
    int flags = fcntl(sockfd_, F_GETFL, 0);
    fcntl(sockfd_, F_SETFL, flags | O_NONBLOCK);
  }

  void appendToBuffer(const char *data, size_t len) {
    recv_buffer_.append(data, len);
  }

  bool extractFrame(std::string &payload_out) {
    // If the bytes of the frame len haven't arrived, stop.
    if (recv_buffer_.size() < sizeof(uint32_t)) {
      return false;
    }

    // Read length data from receive buffer
    uint32_t frame_len;
    memcpy(&frame_len, recv_buffer_.data(), sizeof(uint32_t));
    // Convert length to host byte order
    frame_len = ntohl(frame_len);

    // If all bytes of the message have not been received, stop.
    if (recv_buffer_.size() < sizeof(uint32_t) + frame_len) {
      return false;
    }

    // Copy message bytes from receive buffer to output buffer.
    payload_out = recv_buffer_.substr(sizeof(uint32_t) + frame_len);

    // Clear the receive buffer
    recv_buffer_.erase(0, sizeof(uint32_t) + frame_len);
    return true;
  }

private:
  std::string name_;
  std::string recv_buffer_;
  int sockfd_;
};
