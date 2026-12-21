//
// Copyright goblinhack@gmail.com
//

#ifndef MY_BPOINT_HPP
#define MY_BPOINT_HPP

#include "my_math.hpp"

#include <math.h>

using bpoint = struct MyBpoint {
public:
  int8_t x;
  int8_t y;

  MyBpoint() = default;

  //
  // Map coordinates are deliberately stored as int8_t. Accept ints here so that the
  // narrowing is explicit and done in one place, rather than at every call site.
  //
  constexpr MyBpoint(int bx, int by) : x(static_cast< int8_t >(bx)), y(static_cast< int8_t >(by)) {}

  void operator+=(MyBpoint const &b);
  void operator-=(MyBpoint const &b);
  void operator*=(int8_t b);
  void operator/=(int8_t b);
  void unit();

  [[nodiscard]] auto length() const -> float;
};

auto operator<(bpoint const &a, bpoint const &b) -> bool; // Needed for std::map
auto operator==(bpoint const &a, bpoint const &b) -> bool;
auto operator+(bpoint const &a, bpoint const &b) -> bpoint;
auto operator-(bpoint const &a, bpoint const &b) -> bpoint;
auto operator*(bpoint const &a, int8_t b) -> bpoint;
auto operator/(bpoint const &a, int8_t b) -> bpoint;

static inline auto make_bpoint(const bpoint &f) -> bpoint { return bpoint(f.x, f.y); }
static inline auto make_bpoint(bpoint &f) -> bpoint { return bpoint(f.x, f.y); }
static inline auto make_bpoint(int8_t x, int8_t y) -> bpoint { return bpoint(x, y); }

static inline auto sort_distance(const bpoint &a, const bpoint &b) -> int { return SORT_DISTANCE_f(a.x, a.y, b.x, b.y); }

static inline auto distance(const bpoint &a, const bpoint &b) -> float { return DISTANCE_f(static_cast< float >(a.x), static_cast< float >(a.y), static_cast< float >(b.x), static_cast< float >(b.y)); }

auto adjacent_vert_or_horiz(const bpoint &a, const bpoint &b) -> bool;
auto unit(const bpoint &p) -> bpoint;
auto adjacent(const bpoint &a, const bpoint &b) -> bool;
auto adjacent_diagonal(const bpoint &a, const bpoint &b) -> bool;

#endif // MY_BPOINT_HPP
