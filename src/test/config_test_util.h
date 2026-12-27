#pragma once

#include <cerrno>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

namespace testutil {

// A temp directory under the repo's tmp/ (relative path, so unix socket paths
// stay short). Only files handed out through file() are deleted, using
// unlink(), and then the directory is removed with rmdir(). If anything else
// is left in the directory, rmdir() fails and the directory is left alone.
class TempDir {
public:
  explicit TempDir(const std::string &suffix) {
    mkdir("tmp", 0700); // ok if it already exists
    path_ = "tmp/it_" + std::to_string(getpid()) + "_" + suffix;
    removeTracked(); // clear leftovers from a crashed earlier run with this pid
    mkdir(path_.c_str(), 0700);
  }

  ~TempDir() { removeTracked(); }

  const std::string &path() const { return path_; }

  // Returns path_/name and remembers it for cleanup.
  std::string file(const std::string &name) {
    names_.push_back(name);
    return path_ + "/" + name;
  }

private:
  void removeTracked() {
    for (size_t i = 0; i < names_.size(); ++i) {
      unlink((path_ + "/" + names_[i]).c_str());
    }
    rmdir(path_.c_str()); // fails quietly if not empty
  }

  std::string path_;
  std::vector<std::string> names_;
};

inline bool FileExists(const std::string &p) {
  struct stat st;
  return stat(p.c_str(), &st) == 0;
}

inline void WriteFile(const std::string &p, const std::string &text) {
  std::ofstream f(p.c_str());
  f << text;
}

inline std::string ReadFile(const std::string &p) {
  std::ifstream f(p.c_str());
  std::stringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

// Builds a launcher config as JSON text. All values are strings, and log and
// socket paths are inside dir.
//   omit_key:       "Section.KEY" to leave out, or "".
//   omit_section:   section name to leave out entirely, or "".
//   non_string_key: "Section.KEY" whose value becomes the number 3, or "".
inline std::string BuildConfig(const std::string &dir,
                               const std::string &omit_key = "",
                               const std::string &omit_section = "",
                               const std::string &non_string_key = "") {
  struct Entry {
    const char *section;
    const char *key;
    std::string value;
  };
  const Entry entries[] = {
    {"Game", "GAME_LOG_LEVEL", "INFO"},
    {"Game", "GAME_LOG_PATH", dir + "/game.log"},
    {"Game", "GAME_UNIX_SOCKET_PATH", dir + "/g.sock"},
    {"Player", "PLAYER_LOG_LEVEL", "INFO"},
    {"Player", "PLAYER_LOG_PATH", dir + "/player.log"},
    {"Player", "PLAYER_UNIX_SOCKET_PATH", dir + "/p.sock"},
    {"CLI", "CLI_LOG_LEVEL", "INFO"},
    {"CLI", "CLI_LOG_PATH", dir + "/cli.log"},
    {"CLI", "CLI_UNIX_SOCKET_PATH", dir + "/c.sock"},
  };
  const char *sections[] = {"Game", "Player", "CLI"};

  std::string out = "{";
  bool first_section = true;
  for (size_t s = 0; s < 3; ++s) {
    std::string section = sections[s];
    if (section == omit_section) {
      continue;
    }
    if (!first_section) {
      out += ",";
    }
    first_section = false;
    out += "\"" + section + "\":{";
    bool first_key = true;
    for (size_t i = 0; i < 9; ++i) {
      if (section != entries[i].section) {
        continue;
      }
      std::string full = section + "." + entries[i].key;
      if (full == omit_key) {
        continue;
      }
      if (!first_key) {
        out += ",";
      }
      first_key = false;
      out += std::string("\"") + entries[i].key + "\":";
      out += (full == non_string_key) ? std::string("3") : "\"" + entries[i].value + "\"";
    }
    out += "}";
  }
  out += "}";
  return out;
}

} // namespace testutil
