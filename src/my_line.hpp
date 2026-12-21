//
// Copyright goblinhack@gmail.com
//

#ifndef MY_LINE_HPP
#define MY_LINE_HPP

#include "my_bpoint.hpp"
#include "my_spoint.hpp"

#include <vector>

[[nodiscard]] auto draw_line(spoint s, spoint e, size_t max_elems = static_cast< size_t >(-1)) -> std::vector< spoint >;
[[nodiscard]] auto draw_line(bpoint s, bpoint e, size_t max_elems = static_cast< size_t >(-1)) -> std::vector< bpoint >;

#endif
