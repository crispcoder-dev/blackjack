#pragma once

#include "test/config_test_util.h"
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace testutil {

// A started bj_multi in its own process group. The whole group is killed when
// this object is destroyed, so no child outlives a test.
class Multi {
public:
  Multi(const std::string &config, const std::string &out, const std::string &err, bool stdin_pipe)
      : pid_(-1), group_(-1), stdin_fd_(-1) {
    int pipefd[2] = {-1, -1};
    if (stdin_pipe && pipe(pipefd) != 0) {
      return;
    }
    // Flush first: the child gets a copy of any unwritten output, and
    // freopen() in the child would print that copy a second time.
    std::cout.flush();
    std::fflush(stdout);
    pid_ = fork();
    if (pid_ == 0) {
      setpgid(0, 0);
      signal(SIGPIPE, SIG_DFL);
      if (stdin_pipe) {
        dup2(pipefd[0], 0);
        close(pipefd[0]);
        close(pipefd[1]);
      } else if (!freopen("/dev/null", "r", stdin)) {
        _exit(126);
      }
      if (!freopen(out.c_str(), "w", stdout) || !freopen(err.c_str(), "w", stderr)) {
        _exit(126);
      }
      std::string flag = "--config=" + config;
      execl(BJ_MULTI_PATH, BJ_MULTI_PATH, flag.c_str(), (char *)nullptr);
      _exit(127);
    }
    setpgid(pid_, pid_);
    group_ = pid_;
    if (stdin_pipe) {
      close(pipefd[0]);
      stdin_fd_ = pipefd[1];
    }
  }

  ~Multi() {
    if (stdin_fd_ >= 0) {
      close(stdin_fd_);
    }
    if (pid_ > 0) {
      kill(-pid_, SIGKILL);
      waitpid(pid_, nullptr, 0);
    }
  }

  bool started() const { return pid_ > 0; }

  // The process group of bj_multi and its children. Stays valid after
  // bj_multi has been waited for.
  pid_t group() const { return group_; }

  // Ignores errors, since the process may already have exited.
  void SendLine(const std::string &s) {
    if (stdin_fd_ < 0) {
      return;
    }
    std::string line = s + "\n";
    ssize_t n = write(stdin_fd_, line.data(), line.size());
    (void)n;
  }

  // Waits up to timeout_ms. Returns true and sets code if the process exited.
  bool Wait(int timeout_ms, int &code) {
    if (pid_ <= 0) {
      return false;
    }
    for (int t = 0; t <= timeout_ms; t += 50) {
      int st;
      if (waitpid(pid_, &st, WNOHANG) == pid_) {
        code = WIFEXITED(st) ? WEXITSTATUS(st) : -1;
        pid_ = -1;
        return true;
      }
      usleep(50000);
    }
    return false;
  }

private:
  pid_t pid_;
  pid_t group_;
  int stdin_fd_;
};

// One started binary (bj_game, bj_player or bj_cli) in its own process group,
// with stdout and stderr sent to files. The group is killed when this object
// is destroyed, so no process outlives a test.
class Proc {
public:
  Proc(const std::string &path, const std::vector<std::string> &args, const std::string &out,
       const std::string &err, bool stdin_pipe)
      : pid_(-1), stdin_fd_(-1) {
    int pipefd[2] = {-1, -1};
    if (stdin_pipe && pipe(pipefd) != 0) {
      return;
    }
    std::cout.flush();
    std::fflush(stdout);
    pid_ = fork();
    if (pid_ == 0) {
      setpgid(0, 0);
      signal(SIGPIPE, SIG_DFL);
      if (stdin_pipe) {
        dup2(pipefd[0], 0);
        close(pipefd[0]);
        close(pipefd[1]);
      } else if (!freopen("/dev/null", "r", stdin)) {
        _exit(126);
      }
      if (!freopen(out.c_str(), "w", stdout) || !freopen(err.c_str(), "w", stderr)) {
        _exit(126);
      }
      std::vector<char *> argv;
      argv.push_back(const_cast<char *>(path.c_str()));
      for (size_t i = 0; i < args.size(); ++i) {
        argv.push_back(const_cast<char *>(args[i].c_str()));
      }
      argv.push_back(nullptr);
      execv(path.c_str(), argv.data());
      _exit(127);
    }
    setpgid(pid_, pid_);
    if (stdin_pipe) {
      close(pipefd[0]);
      stdin_fd_ = pipefd[1];
    }
  }

  ~Proc() {
    if (stdin_fd_ >= 0) {
      close(stdin_fd_);
    }
    if (pid_ > 0) {
      kill(-pid_, SIGKILL);
      waitpid(pid_, nullptr, 0);
    }
  }

  Proc(const Proc &) = delete;
  Proc &operator=(const Proc &) = delete;

  bool started() const { return pid_ > 0; }

  // True while the process has not exited. Reaps it if it has.
  bool Alive() {
    if (pid_ <= 0) {
      return false;
    }
    int st;
    if (waitpid(pid_, &st, WNOHANG) == pid_) {
      pid_ = -1;
      return false;
    }
    return true;
  }

  // Ignores errors, since the process may already have exited.
  void SendLine(const std::string &s) {
    if (stdin_fd_ < 0) {
      return;
    }
    std::string line = s + "\n";
    ssize_t n = write(stdin_fd_, line.data(), line.size());
    (void)n;
  }

  // Waits up to timeout_ms. Returns true and sets code if the process exited.
  bool Wait(int timeout_ms, int &code) {
    if (pid_ <= 0) {
      return false;
    }
    for (int t = 0; t <= timeout_ms; t += 50) {
      int st;
      if (waitpid(pid_, &st, WNOHANG) == pid_) {
        code = WIFEXITED(st) ? WEXITSTATUS(st) : -1;
        pid_ = -1;
        return true;
      }
      usleep(50000);
    }
    return false;
  }

private:
  pid_t pid_;
  int stdin_fd_;
};

// Kills every process in the group and reaps nothing (they are not our
// children once bj_multi has gone). Safe to call when the group is empty.
inline void KillGroup(pid_t group) {
  if (group > 0) {
    kill(-group, SIGKILL);
  }
}

// Waits until no process is left in the group, up to timeout_ms.
inline bool WaitGroupGone(pid_t group, int timeout_ms) {
  if (group <= 0) {
    return true;
  }
  for (int t = 0; t <= timeout_ms; t += 10) {
    if (kill(-group, 0) != 0 && errno == ESRCH) {
      return true;
    }
    usleep(10000);
  }
  return false;
}

// Waits until the file contains text, up to timeout_ms.
inline bool WaitForText(const std::string &path, const std::string &text, int timeout_ms) {
  for (int t = 0; t <= timeout_ms; t += 10) {
    if (ReadFile(path).find(text) != std::string::npos) {
      return true;
    }
    usleep(10000);
  }
  return false;
}

inline int CountOccurrences(const std::string &haystack, const std::string &needle) {
  int n = 0;
  for (size_t pos = haystack.find(needle); pos != std::string::npos; pos = haystack.find(needle, pos + needle.size())) {
    ++n;
  }
  return n;
}

// Waits until every path exists, up to timeout_ms.
inline bool WaitForFiles(const std::vector<std::string> &paths, int timeout_ms) {
  for (int t = 0; t <= timeout_ms; t += 50) {
    bool all = true;
    for (size_t i = 0; i < paths.size(); ++i) {
      all = all && FileExists(paths[i]);
    }
    if (all) {
      return true;
    }
    usleep(50000);
  }
  return false;
}

} // namespace testutil
