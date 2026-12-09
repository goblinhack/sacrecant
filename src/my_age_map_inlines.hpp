//
// Copyright goblinhack@gmail.com
//

#ifndef MY_AGE_MAP_INLINES_HPP
#define MY_AGE_MAP_INLINES_HPP

#include "my_age_map.hpp"
#include "my_callstack.hpp"

static inline void age_map_incr(AgeMap *age, const uint8_t x, const uint8_t y, const uint8_t val)
{
  TRACE_DEBUG();

  if (val != 0U) {
    //
    // Saturate rather than wrap, else a tile seen 256 times is treated as never seen.
    //
    const unsigned int sum = static_cast< unsigned int >(age->val[ x ][ y ]) + val;
    age->val[ x ][ y ]     = static_cast< uint8_t >(sum > 255U ? 255U : sum);
  } else {
    age->val[ x ][ y ] = val;
  }
}

static inline void age_map_set(AgeMap *age, const uint8_t x, const uint8_t y, const uint8_t val)
{
  TRACE_DEBUG();

  age->val[ x ][ y ] = val;
}

[[nodiscard]] static inline auto age_map_get(const AgeMap *age, const uint8_t x, const uint8_t y) -> uint8_t
{
  TRACE_DEBUG();

  return age->val[ x ][ y ];
}

#endif // MY_AGE_MAP_INLINES_HPP
