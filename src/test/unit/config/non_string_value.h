#pragma once

#include "config/launcher_config.h"
#include "test/config_test_util.h"
#include "test/test.h"
#include <map>
#include <string>

class LauncherConfigNonStringValueTest : public Test {
public:
  std::string getName() const override {
    return "LauncherConfigNonStringValue";
  }

  bool run() override {
    testutil::TempDir dir("non_string");
    std::string path = dir.file("config.json");
    testutil::WriteFile(path, testutil::BuildConfig(dir.path(), "", "", "Game.GAME_LOG_LEVEL"));

    std::map<std::string, std::string> out;
    std::string error;
    if (LoadLauncherConfig(path, out, error)) {
      return false;
    }
    return error.find("Game.GAME_LOG_LEVEL") != std::string::npos;
  }
};
