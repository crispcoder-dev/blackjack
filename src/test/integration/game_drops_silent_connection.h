#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <cerrno>
#include <chrono>
#include <cstring>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <vector>

// A peer that connects to bj_game and never sends its name must be
// disconnected, and the Game must log it once and keep running. A second
// connection that does send its name must not be affected.
//
// This test takes about 5 seconds. The Game's handshake timeout is a constant
// (HANDSHAKE_TIMEOUT_SECONDS, 5) and cannot be changed from outside, so the
// test has to wait it out.
class GameDropsConnectionThatSendsNoNameTest : public Test {
public:
  std::string getName() const override {
    return "GameDropsConnectionThatSendsNoName";
  }

  bool run() override {
    testutil::TempDir dir("gamedrops");
    std::string log = dir.file("game.log");
    std::string sock = dir.file("g.sock");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");

    std::vector<std::string> args;
    args.push_back("--log-level=INFO");
    args.push_back("--log-path=" + log);
    args.push_back("--socket-path=" + sock);
    testutil::Proc game(BJ_GAME_PATH, args, out, err, false);
    if (!game.started()) {
      return false;
    }
    if (!testutil::WaitForFiles(std::vector<std::string>(1, sock), 5000)) {
      return false;
    }

    // The silent peer connects and sends nothing.
    Fd silent(connectTo(sock));
    if (silent.get() < 0) {
      return false;
    }
    const std::chrono::steady_clock::time_point opened = std::chrono::steady_clock::now();

    // A real peer: one length byte, then the name.
    Fd named(connectTo(sock));
    if (named.get() < 0) {
      return false;
    }
    const std::string name = "Player";
    const std::string handshake = std::string(1, static_cast<char>(name.size())) + name;
    if (write(named.get(), handshake.data(), handshake.size()) != static_cast<ssize_t>(handshake.size())) {
      return false;
    }
    if (!testutil::WaitForText(log, "Player connected", 5000)) {
      return false;
    }

    // The Game must close the silent connection: not at once, and before the deadline.
    const int deadline_ms = 8000;
    bool closed = false;
    while (true) {
      const int elapsed = elapsedMs(opened);
      if (elapsed >= deadline_ms) {
        break;
      }
      pollfd pfd = { silent.get(), POLLIN, 0 };
      const int ready = poll(&pfd, 1, deadline_ms - elapsed);
      if (ready < 0) {
        return false;
      }
      if (ready == 0) {
        break;
      }
      char buf[64];
      const ssize_t n = read(silent.get(), buf, sizeof(buf));
      if (n == 0) {
        closed = true;
        break;
      }
      if (n < 0) {
        return false;
      }
      // The Game sent something. It should not, but keep waiting for the close.
    }
    if (!closed) {
      return false;
    }
    if (elapsedMs(opened) < 4000) {
      return false;
    }

    if (testutil::CountOccurrences(testutil::ReadFile(log), "Handshake: evicting connection, handshake never completed") !=
        1) {
      return false;
    }

    // The named connection must still be open: no end of file.
    char buf[64];
    const ssize_t n = recv(named.get(), buf, sizeof(buf), MSG_DONTWAIT);
    if (n == 0) {
      return false;
    }
    if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
      return false;
    }

    return game.Alive();
  }

private:
  // Closes the descriptor when it goes out of scope.
  class Fd {
  public:
    explicit Fd(int fd) : fd_(fd) {}
    ~Fd() {
      if (fd_ >= 0) {
        close(fd_);
      }
    }
    Fd(const Fd &) = delete;
    Fd &operator=(const Fd &) = delete;
    int get() const {
      return fd_;
    }

  private:
    int fd_;
  };

  static int connectTo(const std::string &path) {
    sockaddr_un addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    if (path.size() >= sizeof(addr.sun_path)) {
      return -1;
    }
    std::memcpy(addr.sun_path, path.c_str(), path.size());
    const int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
      return -1;
    }
    if (connect(fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0) {
      close(fd);
      return -1;
    }
    return fd;
  }

  static int elapsedMs(std::chrono::steady_clock::time_point since) {
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - since).count());
  }
};
