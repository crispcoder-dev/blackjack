#pragma once

#include <functional>
#include <string>

/**
 * Decides whether a message body is the one a test expects.
 *
 * A plain string means an exact match, so expect(peer, kind, "25") only
 * accepts the body "25" and expect(peer, kind) only accepts an empty body.
 * Anything looser has to be asked for by name: anyBody(), bodyContains()
 * or bodyMatching().
 */
class BodyMatcher {
public:
  BodyMatcher(const std::string &exact) : description_(quote(exact)) {
    matches_ = [exact](const std::string &body) { return body == exact; };
  }

  BodyMatcher(const char *exact) : BodyMatcher(std::string(exact)) {}

  BodyMatcher(const std::string &description, const std::function<bool(const std::string &)> &matches)
      : description_(description), matches_(matches) {}

  bool matches(const std::string &body) const {
    return matches_(body);
  }

  /**
   * How the expectation reads in a failure report.
   */
  const std::string &describe() const {
    return description_;
  }

  /**
   * Quotes a body for a report: newlines are escaped and long bodies are cut.
   */
  static std::string quote(const std::string &body) {
    const size_t max_length = 200;
    std::string quoted = "'";
    for (size_t i = 0; i < body.size(); i++) {
      if (i == max_length) {
        quoted += "...";
        break;
      }
      if (body[i] == '\n') {
        quoted += "\\n";
      } else {
        quoted += body[i];
      }
    }
    quoted += "'";
    return quoted;
  }

private:
  std::string description_;
  std::function<bool(const std::string &)> matches_;
};

/**
 * Accepts any body. Use it where the body is deliberately not checked.
 */
inline BodyMatcher anyBody() {
  return BodyMatcher("any body", [](const std::string &) { return true; });
}

/**
 * Accepts a body that contains text.
 */
inline BodyMatcher bodyContains(const std::string &text) {
  return BodyMatcher("a body containing " + BodyMatcher::quote(text),
                     [text](const std::string &body) { return body.find(text) != std::string::npos; });
}

/**
 * Accepts a body for which matches returns true. The description is what a
 * failure report prints as the expectation, e.g. "a table with a player 20".
 */
inline BodyMatcher bodyMatching(const std::string &description,
                                const std::function<bool(const std::string &)> &matches) {
  return BodyMatcher(description, matches);
}
