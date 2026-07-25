#include <algorithm>
#include <cstdint>
#include <openssl/rand.h>
#include <stdexcept>
#include <vector>

class OpenSSLRandom {
public:
  static void randomBytes(void *out, size_t len) {
    if (RAND_bytes(static_cast<unsigned char *>(out), (int)len) != 1) {
      throw std::runtime_error("OpenSSL RAND_bytes failed");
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

void shuffleFisherYates(std::vector<int> &cards, OpenSSLRandom &rng) {
  for (int i = (int)cards.size() - 1; i > 0; --i) {
    uint32_t j = rng.uniformIndex((uint32_t)i);
    std::swap(cards[(size_t)i], cards[(size_t)j]);
  }
}
