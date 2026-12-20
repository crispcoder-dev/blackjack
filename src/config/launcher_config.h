#pragma once

#include "nlohmann/json.hpp"
#include <fstream>
#include <map>
#include <string>

namespace launcher_config_detail {

struct RequiredKey {
  const char *section;
  const char *key;
};

// Every key bj_multi needs, in the order they are checked.
const RequiredKey kRequiredKeys[] = {
    {"Game", "GAME_LOG_LEVEL"},
    {"Game", "GAME_LOG_PATH"},
    {"Game", "GAME_UNIX_SOCKET_PATH"},
    {"Player", "PLAYER_LOG_LEVEL"},
    {"Player", "PLAYER_LOG_PATH"},
    {"Player", "PLAYER_UNIX_SOCKET_PATH"},
    {"CLI", "CLI_LOG_LEVEL"},
    {"CLI", "CLI_LOG_PATH"},
    {"CLI", "CLI_UNIX_SOCKET_PATH"},
};

} // namespace launcher_config_detail

// Reads the launcher's JSON config (blackjack-config.json) into a flat map
// keyed "Section.KEY", for example "Game.GAME_LOG_LEVEL". Every key bj_multi
// needs must be present with a string value.
//
// Returns false and sets error when the file can't be read, the JSON is
// malformed, or a key is missing or not a string. The error names the path,
// the parse position (line and column), or the "Section.KEY" at fault.
inline bool LoadLauncherConfig(const std::string &path,
                               std::map<std::string, std::string> &out,
                               std::string &error) {
  std::ifstream file(path.c_str());
  if (!file.is_open()) {
    error = "cannot open config file: " + path;
    return false;
  }

  nlohmann::json root;
  try {
    root = nlohmann::json::parse(file);
  } catch (const nlohmann::json::parse_error &e) {
    error = path + ": " + e.what();
    return false;
  }

  if (!root.is_object()) {
    error = path + ": the top level must be a JSON object";
    return false;
  }

  std::map<std::string, std::string> values;
  for (const launcher_config_detail::RequiredKey &required : launcher_config_detail::kRequiredKeys) {
    const std::string name = std::string(required.section) + "." + required.key;

    nlohmann::json::const_iterator section = root.find(required.section);
    if (section == root.end() || !section->is_object()) {
      error = path + ": missing " + name;
      return false;
    }

    nlohmann::json::const_iterator value = section->find(required.key);
    if (value == section->end()) {
      error = path + ": missing " + name;
      return false;
    }
    if (!value->is_string()) {
      error = path + ": " + name + " must be a string";
      return false;
    }

    values[name] = value->get<std::string>();
  }

  out.swap(values);
  return true;
}
