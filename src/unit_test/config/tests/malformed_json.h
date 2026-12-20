#pragma once

#include "config/launcher_config.h"
#include "unit_test/config/config_test_util.h"
#include "unit_test/test.h"
#include <map>
#include <string>

class LauncherConfigMalformedJsonTest : public Test {
public:
  std::string getName() const override {
    return "LauncherConfigMalformedJson";
  }

  bool run() override {
    testutil::TempDir dir("malformed");
    std::string path = dir.file("config.json");
    testutil::WriteFile(path, "{ \"Game\": {");

    std::map<std::string, std::string> out;
    std::string error;
    if (LoadLauncherConfig(path, out, error)) {
      return false;
    }
    // The error should locate the problem in the file.
    return error.find("line") != std::string::npos &&
           error.find("column") != std::string::npos;
  }
};
