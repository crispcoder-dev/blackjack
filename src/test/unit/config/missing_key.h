#pragma once

#include "config/launcher_config.h"
#include "test/config_test_util.h"
#include "test/test.h"
#include <map>
#include <string>

class LauncherConfigMissingKeyTest : public Test {
public:
  std::string getName() const override {
    return "LauncherConfigMissingKey";
  }

  bool run() override {
    testutil::TempDir dir("missing_key");
    std::string path = dir.file("config.json");
    testutil::WriteFile(path, testutil::BuildConfig(dir.path(), "Player.PLAYER_LOG_PATH"));

    std::map<std::string, std::string> out;
    std::string error;
    if (LoadLauncherConfig(path, out, error)) {
      return false;
    }
    return error.find("Player.PLAYER_LOG_PATH") != std::string::npos;
  }
};
