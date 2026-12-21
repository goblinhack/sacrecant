//
// Copyright goblinhack@gmail.com
//

#ifndef MY_FONT_HPP
#define MY_FONT_HPP

#include "my_tile.hpp"
#include <array>

extern Fontp font_ui;

#define FONT_CHAR_MIN (static_cast< int >(' '))

//
// Extra characters beyond the ascii range
//
enum {
  FONT_CHAR_CURSOR = (static_cast< int >('~') + 1),
  FONT_CHAR_SHIFT,
  FONT_DOUBLE_EXCLAM,
  FONT_CHAR_BLOCK,
  FONT_CHAR_POINTER,
  FONT_CHAR_DOT,
  FONT_CHAR_FOUR_DOTS,
  FONT_CHAR_ARIES,
  FONT_CHAR_DIAMOND,
  FONT_CHAR_FLIPPED_V,
  FONT_CHAR_ESZETT,
  jONT_CHAR_ANKH,
  FONT_CHAR_MUSIC_NOTE,
  FONT_CHAR_CIRCLE,
  FONT_CHAR_LIGHTNING_BOLT,
  FONT_CHAR_FILLED_CIRCLE,
  FONT_CHAR_NEUTER,
  FONT_CHAR_U_ACUTE,
  FONT_CHAR_CURRENCY,
  FONT_CHAR_UP_ARROW,
  FONT_CHAR_DOWN_ARROW,
  FONT_CHAR_LEFT_ARROW,
  FONT_CHAR_RIGHT_ARROW,
  FONT_CHAR_OMEGA,
  FONT_CHAR_LAMBDA,
  FONT_CHAR_MAX,
};

#define FONT_TILENAME_CURSOR_STR  "1.95"
#define FONT_TILENAME_SHIFT_STR   "1.96"
#define FONT_TILENAME_UNKNOWN_STR "1.97"
#define FONT_TILENAME_BLOCK_STR   "1.98"
#define FONT_TILENAME_POINTER_STR "1.100"

auto font_fini() -> void;
auto font_reset(Gamep g) -> void;

[[nodiscard]] auto font_init(Gamep g) -> bool;
[[nodiscard]] auto font_find(const std::string &file) -> Fontp;

class Font
{
public:
  Font()  = default;
  ~Font() = default;
  std::array< int, FONT_CHAR_MAX + 1 >   u_to_c {};
  std::array< Tilep, FONT_CHAR_MAX + 1 > cache {};
  int                                    tile_index {};
  auto                                   font_get_tile(int u) -> Tilep;
};
#endif
