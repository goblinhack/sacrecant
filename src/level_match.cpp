//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_test.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_types.hpp"

#include <cstring>
#include <string>

//
// Compare level contents
//
[[nodiscard]] static auto level_match_contents_do(Gamep g, Levelsp v, Levelp l, Testp t, int w, int h, const char *expected, bool quiet) -> bool
{
  TRACE();

  level_log(g, v, l, "match");
  TRACE_INDENT();

  std::string found = level_string(g, v, l, w, h);

  //
  // Do not read past the end of either string if a test passes the wrong dimensions or a short string.
  //
  auto const area = static_cast< size_t >(w) * static_cast< size_t >(h);
  if ((found.size() < area) || (strlen(expected) < area)) {
    if (! quiet) {
      level_err(g, v, l, "Level match: string size mismatch for %dx%d", w, h);
      TEST_CON(t, "Level match: string size mismatch");
    }
    return false;
  }

  for (int y = 0; y < h; y++) {
    std::string const line;

    for (int x = 0; x < w; x++) {
      auto offset = (w * y) + x;
      auto c      = found[ static_cast< size_t >(offset) ];
      auto e      = expected[ offset ];
      if (c != e) {
        if (! quiet) {
          con_newline();
          level_log(g, v, l, "Expected:");
          level_dump(g, v, l, w, h, expected);
          level_log(g, v, l, "Found:");
          level_dump(g, v, l, w, h);
          level_err(g, v, l, "Level contents not as expected");
          TEST_CON(t, "Level contents not as expected");
        }
        return false;
      }
    }
  }

  //
  // Check for stuff outside the level
  //
  for (int y = 0; y < MAP_HEIGHT; y++) {
    std::string const line;

    if (y < h) {
      continue;
    }

    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x < w) {
        continue;
      }
      bpoint p(x, y);

      FOR_ALL_THINGS_AT_UNSAFE(g, v, l, unused, p)
      {
        level_dump(g, v, l, MAP_WIDTH, MAP_HEIGHT);
        con_newline();
        TEST_CON(t, "Level contents found outside of test area");
        return false;
      }
    }
  }

  return true;
}

//
// Compare level contents with error
//
[[nodiscard]] auto level_match_contents(Gamep g, Levelsp v, Levelp l, Testp t, int w, int h, const char *expected) -> bool
{
  TRACE();

  return level_match_contents_do(g, v, l, t, w, h, expected, false);
}

//
// Compare level contents
//
[[nodiscard]] auto level_match_contents_quiet(Gamep g, Levelsp v, Levelp l, Testp t, int w, int h, const char *expected) -> bool
{
  TRACE();

  return level_match_contents_do(g, v, l, t, w, h, expected, true);
}
