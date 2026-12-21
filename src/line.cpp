//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_level_inlines.hpp"
#include "my_line.hpp"
#include "my_spoint.hpp"

#include <cmath>
#include <cstddef>
#include <vector>

[[nodiscard]] auto draw_line(const spoint s, const spoint e, size_t max_elems) -> std::vector< spoint >
{
  std::vector< spoint > out;

  short       x0 = s.x;
  short       y0 = s.y;
  short const x1 = e.x;
  short const y1 = e.y;

  short const dx  = static_cast< short >(abs(x1 - x0));
  short const sx  = x0 < x1 ? 1 : -1;
  short const dy  = static_cast< short >(-abs(y1 - y0));
  short const sy  = y0 < y1 ? 1 : -1;
  short       err = dx + dy;
  short       e2  = 0; /* error value e_xy */

  if (is_oob_or_border(s)) {
    return out;
  }

  if (is_oob_or_border(e)) {
    return out;
  }

  for (;;) { /* loop */
    out.push_back(spoint(x0, y0));

    if (max_elems > 0) {
      if (out.size() >= max_elems) {
        return out;
      }
    }

    if (x0 == x1 && y0 == y1) {
      break;
    }

    e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    } /* e_xy+e_x > 0 */
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    } /* e_xy+e_y < 0 */
  }
  return out;
}

[[nodiscard]] auto draw_line(const bpoint s, const bpoint e, size_t max_elems) -> std::vector< bpoint >
{
  std::vector< bpoint > out;

  short       x0 = s.x;
  short       y0 = s.y;
  short const x1 = e.x;
  short const y1 = e.y;

  //
  // Using 8 bit values here led to points going oob, so stick with short
  //
  short const dx  = static_cast< short >(abs(x1 - x0));
  short const sx  = x0 < x1 ? 1 : -1;
  short const dy  = static_cast< short >(-abs(y1 - y0));
  short const sy  = y0 < y1 ? 1 : -1;
  short       err = dx + dy;
  short       e2  = 0; /* error value e_xy */

  if (is_oob_or_border(s)) {
    return out;
  }

  if (is_oob_or_border(e)) {
    return out;
  }

  for (;;) { /* loop */
    out.push_back(bpoint(x0, y0));

    if (max_elems > 0) {
      if (out.size() >= max_elems) {
        return out;
      }
    }

    if (x0 == x1 && y0 == y1) {
      break;
    }

    e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    } /* e_xy+e_x > 0 */

    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    } /* e_xy+e_y < 0 */
  }
  return out;
}
