#pragma once

#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <unistd.h>

class MessageFramer {
public:
  static bool insertFrame(const std::string &payload_in, std::string &buffer_out) {
    std::string frame;
    uint32_t len = htonl((uint32_t)payload_in.size());
    frame.append((char *)&len, sizeof(len));
    frame.append(payload_in);
    buffer_out.append(frame);
    return true;
  }

  static bool extractFrame(std::string &buffer_in, std::string &payload_out) {
    if (buffer_in.size() < sizeof(uint32_t)) {
      return false;
    }

    uint32_t frame_len;
    memcpy(&frame_len, buffer_in.data(), sizeof(uint32_t));
    frame_len = ntohl(frame_len);

    if (buffer_in.size() < sizeof(uint32_t) + frame_len) {
      return false;
    }

    payload_out = buffer_in.substr(sizeof(uint32_t), frame_len);
    buffer_in.erase(0, sizeof(uint32_t) + frame_len);
    return true;
  }
};
