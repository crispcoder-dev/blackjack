#pragma once

#include "test/config_test_util.h"
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <dirent.h>
#include <fcntl.h>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace testutil {

// One started binary in its own process group, with stdout and stderr sent to
// files. The group is killed when this object is destroyed, so no process
// outlives a test. The kernel also kills the process if the test program dies
// without running destructors (a ctest timeout, Ctrl+C).
class Proc {
public:
  Proc(const std::string &path, const std::vector<std::string> &args, const std::string &out,
       const std::string &err, bool stdin_pipe)
      : pid_(-1), group_(-1), stdin_fd_(-1) {
    // O_CLOEXEC keeps the write end out of every process started later, so
    // closing it here is seen as end of input by the reader.
    int pipefd[2] = { -1, -1 };
    if (stdin_pipe && pipe2(pipefd, O_CLOEXEC) != 0) {
      return;
    }
    // Flush first: the child gets a copy of any unwritten output, and
    // freopen() in the child would print that copy a second time.
    std::cout.flush();
    std::fflush(stdout);
    const pid_t parent = getpid();
    pid_ = fork();
    if (pid_ == 0) {
      // Die with the test program. The setting survives exec. If the parent
      // died before the call, no signal is sent, so check for that.
      prctl(PR_SET_PDEATHSIG, SIGKILL);
      if (getppid() != parent) {
        _exit(125);
      }
      setpgid(0, 0);
      signal(SIGPIPE, SIG_DFL);
      if (stdin_pipe) {
        dup2(pipefd[0], 0); // the copy on fd 0 is not close-on-exec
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
    if (pid_ > 0) {
      setpgid(pid_, pid_);
      group_ = pid_;
    }
    if (stdin_pipe) {
      close(pipefd[0]);
      if (pid_ > 0) {
        stdin_fd_ = pipefd[1];
      } else {
        close(pipefd[1]);
      }
    }
  }

  ~Proc() {
    if (stdin_fd_ >= 0) {
      close(stdin_fd_);
    }
    // The group can outlive the process: bj_multi's children are in its
    // group, and Wait() may already have reaped bj_multi itself.
    if (group_ > 0) {
      kill(-group_, SIGKILL);
    }
    if (pid_ > 0) {
      waitpid(pid_, nullptr, 0);
    }
  }

  Proc(const Proc &) = delete;
  Proc &operator=(const Proc &) = delete;

  bool started() const {
    return group_ > 0;
  }

  // The process group of this process and its children. Stays valid after
  // the process has been waited for.
  pid_t group() const {
    return group_;
  }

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

  // Waits up to timeout_ms. Returns true and sets code if the process ended:
  // its exit code, or minus the signal number if a signal killed it.
  bool Wait(int timeout_ms, int &code) {
    if (pid_ <= 0) {
      return false;
    }
    for (int t = 0;; t += kPollMs) {
      int st;
      if (waitpid(pid_, &st, WNOHANG) == pid_) {
        if (WIFEXITED(st)) {
          code = WEXITSTATUS(st);
        } else if (WIFSIGNALED(st)) {
          code = -WTERMSIG(st);
        } else {
          code = -1;
        }
        pid_ = -1;
        return true;
      }
      if (t >= timeout_ms) {
        return false;
      }
      usleep(kPollMs * 1000);
    }
  }

  // Sends line every 50 ms until the process ends, up to timeout_ms. For
  // input the process may drop, such as a line the CLI reads before its
  // prompt is active. Returns true and sets code as Wait() does.
  bool SendLineUntilExit(const std::string &line, int timeout_ms, int &code) {
    for (int t = 0; t <= timeout_ms; t += 50) {
      SendLine(line);
      if (Wait(50, code)) {
        return true;
      }
    }
    return false;
  }

private:
  static const int kPollMs = 10;

  pid_t pid_;
  pid_t group_;
  int stdin_fd_;
};

// A started bj_multi. Its children (bj_game, bj_player, bj_cli) are in its
// process group.
class Multi : public Proc {
public:
  Multi(const std::string &config, const std::string &out, const std::string &err, bool stdin_pipe)
      : Proc(BJ_MULTI_PATH, std::vector<std::string>(1, "--config=" + config), out, err, stdin_pipe) {}
};

// Kills every process in the group and reaps nothing (they are not our
// children once bj_multi has gone). Safe to call when the group is empty.
inline void KillGroup(pid_t group) {
  if (group > 0) {
    kill(-group, SIGKILL);
  }
}

// True if the group has a member that is still running. A member that has
// exited but has not been reaped yet (a zombie) does not count: it holds no
// socket or file, and where nothing reaps orphans it would stay for good.
inline bool GroupHasLiveMember(pid_t group) {
  if (kill(-group, 0) != 0 && errno == ESRCH) {
    return false;
  }
  DIR *proc = opendir("/proc");
  if (!proc) {
    return true;
  }
  bool live = false;
  while (struct dirent *entry = readdir(proc)) {
    const std::string name = entry->d_name;
    if (name.find_first_not_of("0123456789") != std::string::npos) {
      continue;
    }
    // /proc/<pid>/stat is "pid (name) state ppid pgrp ...". The name can
    // hold spaces and brackets, so read from the last ")".
    const std::string stat = ReadFile("/proc/" + name + "/stat");
    const size_t close_paren = stat.rfind(')');
    if (close_paren == std::string::npos) {
      continue; // the process went away while we were reading
    }
    std::istringstream fields(stat.substr(close_paren + 1));
    char state = 0;
    long ppid = 0; // read only to reach the next field
    long pgrp = 0;
    if ((fields >> state >> ppid >> pgrp) && pgrp == group && state != 'Z') {
      live = true;
      break;
    }
  }
  closedir(proc);
  return live;
}

// Waits until no running process is left in the group, up to timeout_ms.
inline bool WaitGroupGone(pid_t group, int timeout_ms) {
  if (group <= 0) {
    return true;
  }
  for (int t = 0; t <= timeout_ms; t += 10) {
    if (!GroupHasLiveMember(group)) {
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
  for (int t = 0; t <= timeout_ms; t += 10) {
    bool all = true;
    for (size_t i = 0; i < paths.size(); ++i) {
      all = all && FileExists(paths[i]);
    }
    if (all) {
      return true;
    }
    usleep(10000);
  }
  return false;
}

} // namespace testutil
