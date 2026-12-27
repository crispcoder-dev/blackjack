#pragma once

#include "bjlogger.h"
#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <sys/random.h>
#include <sys/types.h>
#include <vector>

// Random numbers from the Linux kernel's CSPRNG, read with getrandom(2).
class SecureRandom {
public:
  // Signature of getrandom(2). Tests pass a fake; the default is the kernel call.
  typedef ssize_t (*RandomSource)(void *buf, size_t len, unsigned int flags);

  static void randomBytes(void *out, size_t len, RandomSource source = ::getrandom) {
    unsigned char *p = static_cast<unsigned char *>(out);
    while (len > 0) {
      // Flags 0: block until the kernel pool is initialised, then read from it.
      ssize_t n = source(p, len, 0);
      if (n < 0) {
        int err = errno;
        if (err == EINTR) {
          continue;
        }
        logger.LOG(bjlogger::ERROR, std::string("SecureRandom: getrandom failed: ") + std::strerror(err));
        throw std::runtime_error("getrandom failed");
      }
      p += n;
      len -= static_cast<size_t>(n);
    }
  }

  // Uniform integer in [0, upperInclusive]
  uint32_t uniformIndex(uint32_t upperInclusive) {
    uint32_t n = upperInclusive + 1; // range size

    // Rejection sampling to remove modulo bias.
    // We accept x where x < limit, where limit is the largest multiple of n <= UINT32_MAX+1.
    uint64_t limit = (uint64_t(UINT32_MAX) + 1ULL) - ((uint64_t(UINT32_MAX) + 1ULL) % n);

    while (true) {
      uint32_t x;
      randomBytes(&x, sizeof(x));
      if (uint64_t(x) < limit) {
        return x % n;
      }
    }
  }
};

inline void shuffleFisherYates(std::vector<int> &cards, SecureRandom &rng) {
  for (int i = (int)cards.size() - 1; i > 0; --i) {
    uint32_t j = rng.uniformIndex((uint32_t)i);
    std::swap(cards[(size_t)i], cards[(size_t)j]);
  }
}
