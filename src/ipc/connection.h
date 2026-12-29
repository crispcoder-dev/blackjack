#pragma once

#include "bjlogger.h"
#include "engine/message/factory.h"
#include "engine/message/message.h"
#include "engine/message/queue.h"
#include "ipc/message/codec.h"
#include "ipc/message/framer.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <unistd.h>

class Connection {
public:
  Connection(const std::string &peer_name,
             int sockfd,
             const std::shared_ptr<MessageQueue> &queue,
             const std::shared_ptr<MessageFactory> &message_factory)
      : peer_name_(peer_name),
        sockfd_(sockfd),
        queue_(queue),
        message_factory_(message_factory),
        is_marked_for_close_(false) {}

  bool isMarkedForClose() const {
    return is_marked_for_close_;
  }

  /**
   * Called when the socket has bytes to read. Reads them, then decodes every
   * complete message and places it in the connection's message queue.
   */
  void pump() {
    readFromConnection();
    deliverBuffered();
  }

  /**
   * Decodes every complete message already in the receive buffer and places
   * it in the message queue. Does not read from the socket, so it is safe to
   * call when nothing new has arrived. A partial message stays in the buffer
   * until the rest of it is read.
   */
  void deliverBuffered() {
    std::string frame;
    while (MessageFramer::extractFrame(recv_buffer_, frame)) {
      MessageCodec::DecodedFrame decodedFrame;
      if (!MessageCodec::decodeFrame(frame, decodedFrame)) {
        logger.LOG(bjlogger::ERROR, "Connection " + peer_name_ + ": failed to decode frame");
        continue;
      }
      deriveMessage(decodedFrame);
    }
  }

  void deriveMessage(const MessageCodec::DecodedFrame &frame) {
    std::shared_ptr<Message> msg;
    try {
      msg = message_factory_->create(frame.kind, frame.recipient, frame.body);
    } catch (const std::exception &e) {
      logger.LOG(bjlogger::ERROR, std::string("Connection " + peer_name_ + ": ") + e.what());
      return;
    }

    msg->setSender(peer_name_);
    queue_->receiveMessage(msg);
  }

  std::string getPeerName() const {
    return peer_name_;
  }

  int getSockfd() const {
    return sockfd_;
  }

  /**
   * Sets nonblocking flags on socket's file descriptor
   */
  void setNonBlocking() {
    int flags = fcntl(sockfd_, F_GETFL, 0);
    fcntl(sockfd_, F_SETFL, flags | O_NONBLOCK);
  }

  /**
   * Appends payload to the connection's receive buffer.
   * Used to carry over bytes that were read during the handshake but belong
   * to the messages that follow it.
   */
  void appendToBuffer(const std::string &payload) {
    recv_buffer_.append(payload);
  }

  /**
   * Reads from the socket until no more bytes are received.
   * Stores received bytes in recv_buffer_;
   */
  bool readFromConnection() {
    char buffer[4096];
    while (true) {
      ssize_t n = read(sockfd_, buffer, sizeof(buffer));
      if (n > 0) {
        recv_buffer_.append(buffer, n);
        continue;
      }
      if (n == 0) {
        logger.LOG(bjlogger::ERROR, "Connection: " + peer_name_ + " closed the connection");
        is_marked_for_close_ = true;
        return false;
      }
      break;
    }

    return true;
  };

  /**
   * Queues the message for the connection and writes as much as the socket
   * will take now. Whatever is left is written by flushSendBuffer() on later
   * ticks, so a peer that is slow to read never holds up this process.
   *
   * Returns false if the message was not queued: the connection is closing,
   * or the peer has fallen so far behind that the send buffer is full. In
   * the second case the connection is marked for close.
   */
  bool sendMessage(const std::shared_ptr<Message> &msg) {
    if (is_marked_for_close_) {
      return false;
    }
    logger.LOG(bjlogger::INFO, "Connection: writing " + msg->getName() + " to " + msg->getRecipient());
    std::string payload = MessageCodec::encodeMessage(msg);
    std::string frame;
    MessageFramer::insertFrame(payload, frame);

    // Close instead of dropping this message: a peer that later resumed
    // reading would have a gap in its messages and its state would no longer
    // match ours.
    if (send_buffer_.size() + frame.size() > kMaxSendBufferBytes) {
      logger.LOG(bjlogger::ERROR,
                 "Connection: " + peer_name_ + " is not reading, send buffer is full, closing the connection");
      send_buffer_.clear();
      is_marked_for_close_ = true;
      return false;
    }

    send_buffer_.append(frame);
    return flushSendBuffer();
  }

  /**
   * Called every tick. Writes as much of the send buffer as the socket will
   * take and keeps the rest for the next call. Never waits.
   *
   * Returns false if the write failed for a reason other than a full socket.
   * The unsent bytes are then dropped and the connection is marked for close.
   */
  bool flushSendBuffer() {
    while (!send_buffer_.empty()) {
      ssize_t n = write(sockfd_, send_buffer_.data(), send_buffer_.size());
      if (n > 0) {
        send_buffer_.erase(0, n);
        continue;
      }
      if (n == -1 && errno == EINTR) {
        continue;
      }
      if (n == -1 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
        return true; // the socket is full; the rest goes out on a later tick
      }
      // Any other error means the peer is gone and no later write can
      // succeed. Close instead of retrying every tick, or sending later
      // messages after a gap.
      logger.LOG(bjlogger::ERROR,
                 "Connection: write to " + peer_name_ + " failed: " + std::strerror(errno) + ", closing the connection");
      send_buffer_.clear();
      is_marked_for_close_ = true;
      return false;
    }
    return true;
  }

  /**
   * Number of bytes queued by sendMessage() that the socket has not taken yet.
   */
  size_t pendingSendBytes() const {
    return send_buffer_.size();
  }

  // The most that may wait in the send buffer. Messages are tens of bytes, so
  // a peer this far behind has stopped reading.
  static constexpr size_t kMaxSendBufferBytes = 1024 * 1024;

private:
  bool is_marked_for_close_;
  std::shared_ptr<MessageFactory> message_factory_;
  std::shared_ptr<MessageQueue> queue_;
  std::string recv_buffer_;
  std::string send_buffer_;
  std::string peer_name_;
  int sockfd_;
};
