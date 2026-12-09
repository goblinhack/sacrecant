//
// Copyright goblinhack@gmail.com
//

#include "my_math.hpp"
#include <cstdint>

[[nodiscard]] auto nextpoweroftwo(uint32_t val) -> uint32_t
{
  if (val == 0) {
    return 1;
  }

  val--;
  val = (val >> 1) | val;
  val = (val >> 2) | val;
  val = (val >> 4) | val;
  val = (val >> 8) | val;
  val = (val >> 16) | val;
  val++; // Val is now the next highest power of 2

  return val;
}
