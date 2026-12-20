#pragma once

#include "integration_tests/process_helpers.h"
#include "unit_test/test.h"
#include <string>
#include <vector>

// A valid config with log and socket paths inside a temp dir: the children
// must start with those paths, and bj_multi must exit 0 after the CLI quits.
class MultiValidConfigStartsChildrenTest : public Test {
public:
  std::string getName() const override {
    return "MultiValidConfigStartsChildren";
  }

  bool run() override {
    testutil::TempDir dir("valid");
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::vector<std::string> expect;
    expect.push_back(dir.file("game.log"));
    expect.push_back(dir.file("player.log"));
    expect.push_back(dir.file("cli.log"));
    expect.push_back(dir.file("g.sock"));
    expect.push_back(dir.file("p.sock"));
    dir.file("c.sock"); // tracked for cleanup only
    testutil::WriteFile(cfg, testutil::BuildConfig(dir.path()));

    testutil::Multi multi(cfg, out, err, true);
    if (!multi.started()) {
      return false;
    }
    if (!testutil::WaitForFiles(expect, 5000)) {
      return false;
    }

    // The CLI drops input sent before its prompt is active, so send "q"
    // again until the process exits or the deadline passes.
    int code = -1;
    for (int attempt = 0; attempt < 10; ++attempt) {
      multi.SendLine("q");
      if (multi.Wait(1000, code)) {
        return code == 0;
      }
    }
    return false;
  }
};
