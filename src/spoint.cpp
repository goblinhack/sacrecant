//
// Copyright goblinhack@gmail.com
//

#include "my_spoint.hpp"

#include <cmath>

auto operator<(spoint const &a, spoint const &b) -> bool { return (a.x < b.x) || (a.x == b.x && a.y < b.y); }
auto operator+(spoint const &a, spoint const &b) -> spoint { return spoint(a.x + b.x, a.y + b.y); }
auto operator-(spoint const &a, spoint const &b) -> spoint { return spoint(a.x - b.x, a.y - b.y); }
auto operator*(spoint const &a, short b) -> spoint { return spoint(a.x * b, a.y * b); }
auto operator/(spoint const &a, short b) -> spoint { return spoint(a.x / b, a.y / b); }
auto operator==(spoint const &a, spoint const &b) -> bool { return (a.x == b.x) && (a.y == b.y); }

void spoint::operator+=(spoint const &b)
{
  x += b.x;
  y += b.y;
}

void spoint::operator-=(spoint const &b)
{
  x -= b.x;
  y -= b.y;
}

void spoint::operator*=(short b)
{
  x *= b;
  y *= b;
}

void spoint::operator/=(short b)
{
  x /= b;
  y /= b;
}

auto spoint::length() const -> float { return (static_cast< float >(sqrt((x * x) + (y * y)))); }

void spoint::unit()
{
  short const len = static_cast< short >(sqrt((x * x) + (y * y)));
  if (len == 0) {
    return; // avoid divide by zero for the zero vector
  }
  x /= len;
  y /= len;
}
