#pragma once

#include "config/launcher_config.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <map>
#include <string>

class LauncherConfigMissingSectionTest : public Test {
public:
  std::string getName() const override {
    return "LauncherConfigMissingSection";
  }

  bool run() override {
    testutil::TempDir dir("missing_section");
    std::string path = dir.file("config.json");
    testutil::WriteFile(path, testutil::BuildConfig(dir.path(), "", "CLI"));

    std::map<std::string, std::string> out;
    std::string error;
    if (LoadLauncherConfig(path, out, error)) {
      return false;
    }
    // Naming the section or its first missing key are both acceptable.
    return error.find("CLI") != std::string::npos;
  }
};
