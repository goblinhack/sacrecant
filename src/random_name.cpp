//
// Copyright goblinhack@gmail.com
//

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

#include "my_random_name.hpp"

#ifdef USE_MORE_MODERN_RAND
#include <random>
std::minstd_rand simple_rand;
#endif

//
// Give up after this many tries, rather than looping forever if no pair of
// dictionary words can fit in the requested length.
//
static const int RANDOM_NAME_ATTEMPTS_MAX = 1000;

static auto random_name_clamp(std::string name, int len) -> std::string
{
  if ((len >= 0) && std::cmp_greater(name.size(), len)) {
    name.resize(static_cast< size_t >(len));
  }
  return name;
}

[[nodiscard]] auto os_random_name(int len) -> std::string
{
  std::string name;

  for (int attempt = 0; attempt < RANDOM_NAME_ATTEMPTS_MAX; attempt++) {
    std::string const d1(os_rand_dict1_name());
    std::string const d2(os_rand_dict2_name());
    name = d1 + d2;
    if (! std::cmp_greater(name.size(), len)) {
      return name;
    }
  }

  return random_name_clamp(name, len);
}

[[nodiscard]] auto os_random_name_from_hash(uint32_t h, int len) -> std::string
{
  std::string name;

  for (int attempt = 0; attempt < RANDOM_NAME_ATTEMPTS_MAX; attempt++) {
    std::string const d1(os_rand_dict1_name(h));
    std::string const d2(os_rand_dict2_name(h));
    name = d1 + d2;
    if (! std::cmp_greater(name.size(), len)) {
      return name;
    }

    //
    // The names are a pure function of the hash, so retrying with the same hash would
    // loop forever. Step the hash deterministically (an LCG) and try again.
    //
    h = (h * 1664525U) + 1013904223U;
  }

  return random_name_clamp(name, len);
}

// https://stackoverflow.com/questions/7666509/hash-function-for-string
static auto hash(const char *s) -> uint32_t
{
  uint32_t hash = 5381;
  uint8_t  c    = 0; // unsigned, so the hash is the same on platforms where char is signed or unsigned

  while ((c = static_cast< uint8_t >(*s++)) != 0) {
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
  }

  return hash;
}

[[nodiscard]] auto string_to_hash(const std::string &str) -> uint32_t
{
#ifdef FANCY_BUT_GIVES_DIFFERENT_RESULTS_ON_DIFFERENT_PLATFORMS
  return static_cast< uint32_t >(std::hash< std::string > {}(str));
#else
  return hash(str.c_str());
#endif
}
