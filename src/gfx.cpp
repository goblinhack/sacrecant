//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_command.hpp" // NOLINT
#include "my_font.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_gfx.hpp"
#include "my_gl.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_sdl_proto.hpp"
#include "my_tile.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

void gfx_update(Gamep g)
{
  log("SDL: Update gfx config");
  TRACE_INDENT();

  //
  // Update the font, if it has changed
  //
  font_reset(g);

  //
  // Display ratio
  //
  game_aspect_ratio_set(g, static_cast< float >(game_window_pix_width_get(g)) / static_cast< float >(game_window_pix_height_get(g)));

  TERM_WIDTH  = game_ui_term_width_get(g);
  TERM_HEIGHT = game_ui_term_height_get(g);

  if (TERM_WIDTH == 0) {
    ERR("TERM_WIDTH is zero");
    return;
  }
  if (TERM_HEIGHT == 0) {
    ERR("TERM_HEIGHT is zero");
    return;
  }

  if (TERM_WIDTH > TERM_WIDTH_MAX) {
    log("SDL: - %d exceeded console max width: %d", TERM_WIDTH, TERM_WIDTH_MAX);
    TERM_WIDTH = TERM_WIDTH_MAX;
  }

  if (TERM_HEIGHT > TERM_HEIGHT_MAX) {
    log("SDL: - %d exceeded console max height: %d", TERM_HEIGHT, TERM_HEIGHT_MAX);
    TERM_HEIGHT = TERM_HEIGHT_MAX;
  }

  int  font_width        = UI_FONT_WIDTH;
  int  font_height       = UI_FONT_HEIGHT;
  auto font_aspect_ratio = static_cast< float >(font_height) / static_cast< float >(font_width);

  log("SDL: Window:");
  log("SDL: - window pixel size       : %dx%d", game_window_pix_width_get(g), game_window_pix_height_get(g));
  log("SDL: - aspect ratio            : %f", static_cast< double >(game_aspect_ratio_get(g)));

  if ((game_window_pix_width_get(g) == 0) || (game_window_pix_height_get(g) == 0)) {
    if (! g_skip_audio_and_gfx) {
      CROAK("no display detected");
    }
    return;
  }

  TERM_WIDTH  = TERM_WIDTH_DEF;
  TERM_HEIGHT = TERM_HEIGHT_DEF;

  int new_font_height = game_window_pix_height_get(g) / TERM_HEIGHT;
  if ((new_font_height & 1) != 0) {
    new_font_height++;
  }

  int new_font_width = static_cast< int >(static_cast< float >(new_font_height) / font_aspect_ratio);
  if ((new_font_width & 1) != 0) {
    new_font_width++;
  }

  TERM_WIDTH = game_window_pix_width_get(g) / new_font_width;

  log("SDL: Font");
  log("SDL: - pixel size              : %ux%u", font_width, font_height);
  log("SDL: - aspect ratio            : %f", static_cast< double >(font_aspect_ratio));
  log("SDL: - onscreen pixel size     : %ux%u", new_font_width, new_font_height);

  log("SDL: Terminal                    (try %ux%u min %ux%u max %ux%u font %ux%u) ", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
      TERM_WIDTH_MAX, TERM_HEIGHT_MAX, new_font_width, new_font_height);

  //
  // Adjust the font to fill the screen
  //
  while (new_font_height * TERM_HEIGHT < game_window_pix_height_get(g) - new_font_height) {
    TERM_HEIGHT++;
    log("SDL: Terminal is too short       (try %ux%u min %ux%u max %ux%u font %ux%u) ", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
        TERM_WIDTH_MAX, TERM_HEIGHT_MAX, new_font_width, new_font_height);
    if (TERM_HEIGHT > TERM_HEIGHT_MAX) {
      log("SDL: Terminal reached max height (try %ux%u min %ux%u max %ux%u font %ux%u)", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN,
          TERM_HEIGHT_MIN, TERM_WIDTH_MAX, TERM_HEIGHT_MAX, new_font_width, new_font_height);
      TERM_HEIGHT = TERM_HEIGHT_MAX;
      break;
    }
  }

  while (new_font_height * TERM_HEIGHT > game_window_pix_height_get(g)) {
    TERM_HEIGHT--;
    log("SDL: Terminal is too tall        (try %ux%u min %ux%u max %ux%u font %ux%u) ", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
        TERM_WIDTH_MAX, TERM_HEIGHT_MAX, new_font_width, new_font_height);
    if (TERM_HEIGHT > TERM_HEIGHT_DEF) {
      log("SDL: Terminal reached min height (try %ux%u min %ux%u max %ux%u font %ux%u)", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN,
          TERM_HEIGHT_MIN, TERM_WIDTH_MAX, TERM_HEIGHT_MAX, new_font_width, new_font_height);
      TERM_HEIGHT = TERM_HEIGHT_DEF;
      break;
    }
  }

  if (TERM_WIDTH > TERM_WIDTH_MAX) {
    log("SDL: Terminal (try %ux%u min %ux%u max %ux%u font %ux%u) > max width", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
        TERM_WIDTH_MAX, TERM_HEIGHT_MAX, font_width, font_height);
    TERM_WIDTH = TERM_WIDTH_MAX;
  }

  if (TERM_HEIGHT > TERM_HEIGHT_MAX) {
    log("SDL: Terminal (try %ux%u min %ux%u max %ux%u font %ux%u) > max height", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
        TERM_WIDTH_MAX, TERM_HEIGHT_MAX, font_width, font_height);
    TERM_HEIGHT = TERM_HEIGHT_MAX;
  }

  font_width  = new_font_width;
  font_height = new_font_height;

  log("SDL: Terminal final              (try %ux%u min %ux%u max %ux%u font %ux%u) ", TERM_WIDTH, TERM_HEIGHT, TERM_WIDTH_MIN, TERM_HEIGHT_MIN,
      TERM_WIDTH_MAX, TERM_HEIGHT_MAX, font_width, font_height);

  log("SDL: Final font");
  log("SDL: - pixel size              : %ux%u", font_width, font_height);
  log("SDL: - aspect ratio            : %f", static_cast< double >(font_aspect_ratio));
  log("SDL: - onscreen pixel size     : %ux%u", new_font_width, new_font_height);

  game_ascii_pix_width_set(g, font_width);
  game_ascii_pix_height_set(g, font_height);

  //
  // Work out the size of the game map
  //
  if (TILE_WIDTH == 0U) {
    ERR("TILE_WIDTH zero");
    return;
  }

  if (TILE_HEIGHT == 0U) {
    ERR("TILE_HEIGHT zero");
    return;
  }

  log("SDL: Map:");

  auto w = game_ascii_pix_width_get(g);
  auto h = game_ascii_pix_height_get(g);

  //
  // Partial screen
  //
  // int visible_map_tl_x = w * UI_LEFTBAR_WIDTH;
  // int visible_map_br_x = (TERM_WIDTH - UI_RIGHTBAR_WIDTH) * w;
  // int const visible_map_tl_y = h * UI_TOPCON_HEIGHT;
  // int const visible_map_br_y = (TERM_HEIGHT - 3) * h;
  //
  //
  //  Use the full screen instead
  //
  int const visible_map_tl_x = 0;
  int const visible_map_br_x = TERM_WIDTH * w;
  int const visible_map_tl_y = 0;
  int const visible_map_br_y = TERM_HEIGHT * h;

  int const map_w = visible_map_br_x - visible_map_tl_x;
  int const map_h = visible_map_br_y - visible_map_tl_y;

  int const max_fbo_w = static_cast< int >(TILE_WIDTH) * static_cast< int >(MAP_WIDTH);
  int const max_fbo_h = static_cast< int >(TILE_HEIGHT) * static_cast< int >(MAP_HEIGHT);

  double const map_w_h_ratio = static_cast< double >(map_w) / static_cast< double >(map_h);
  int          fbo_w         = TILE_WIDTH * game_tiles_visible_across_get(g);
  int          fbo_h         = static_cast< int >(ceil(static_cast< float >(fbo_w) / static_cast< float >(map_w_h_ratio)));

  fbo_w = std::min(fbo_w, max_fbo_w);
  fbo_h = std::min(fbo_h, max_fbo_h);

  game_visible_map_pix_set(g, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y);

  log("SDL: - map location            : (%d,%d) -> %d,%d", visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y);
  log("SDL: - map onscreen sz         : %dx%d", map_w, map_h);
  log("SDL: - map w to h ratio        : %g", map_w_h_ratio);
  log("SDL: - map pix sz              : %dx%d", fbo_w, fbo_h);
  log("SDL: - map max pix sz          : %dx%d", max_fbo_w, max_fbo_h);

  int zoom = game_map_zoom_get(g);
  if (zoom == 0) {
    game_map_zoom_set(g, game_map_zoom_def_get(g));
    zoom = game_map_zoom_get(g);
  }

  if (0 && game_map_zoom_is_full_map_visible(g)) {
    //
    // Zoomed out to see the entire map
    //
    game_map_fbo_width_set(g, max_fbo_w);
    game_map_fbo_height_set(g, max_fbo_h);

    //
    // Used in outlines.
    //
    game_map_single_pix_size_set(g, 1);
  } else {
    //
    // Zoomed in to see a portion of the map
    //
    game_map_fbo_width_set(g, map_w);
    game_map_fbo_height_set(g, map_h);

    //
    // Used in outlines.
    //
    game_map_single_pix_size_set(g, static_cast< int >(ceil(static_cast< float >(map_w) / static_cast< float >(fbo_w))));
  }

  //
  // The map within the game fbo. Use the height of the screen so the width is pixel perfect.
  //
  int const tiles_across = static_cast< int >(ceil(static_cast< float >(game_map_fbo_width_get(g)) / static_cast< float >(TILE_WIDTH * zoom)));
  int const tiles_down   = static_cast< int >(ceil(static_cast< float >(game_map_fbo_height_get(g)) / static_cast< float >(TILE_HEIGHT * zoom)));

  game_tiles_visible_across_set(g, tiles_across);
  game_tiles_visible_down_set(g, tiles_down);

  log("SDL: - game map fbo sz         : %dx%d", game_map_fbo_width_get(g), game_map_fbo_height_get(g));
  log("SDL: - map single pixel size   : %d", game_map_single_pix_size_get(g));

  log("SDL: FBO sizes:");

  FOR_ALL_FBO(fbo)
  {
    int fbo_tmp_w = 0;
    int fbo_tmp_h = 0;
    fbo_get_size(g, fbo, fbo_tmp_w, fbo_tmp_h);
    log("SDL: - %-50s : %ux%u pixels", FboEnum_to_string(fbo).c_str(), fbo_tmp_w, fbo_tmp_h);
  }

  log("SDL: Map");
  log("SDL: - zoom                    : %d", zoom);
  log("SDL: - size                    : %dx%d", MAP_WIDTH, MAP_HEIGHT);
  log("SDL: - tiles visible           : %dx%d", tiles_across, tiles_down);
  log("SDL: - tiles zoom              : %d", game_map_zoom_get(g));

  log("SDL: Updated gfx config");

  gl_init_fbo(g, FBO_FULL_SCREEN_LEVEL_BELOW);
  gl_init_fbo(g, FBO_FULL_SCREEN_LEVEL_CURR);
  gl_init_fbo(g, FBO_FULL_SCREEN_LEVEL_MERGED);
  gl_init_fbo(g, FBO_FULL_SCREEN_PREVIOUSLY_SEEN_TILES);
  gl_init_fbo(g, FBO_FULL_SCREEN_VISIBLE_TILES);
  gl_init_fbo(g, FBO_MAP_ASCII_BG);
  gl_init_fbo(g, FBO_MAP_ASCII_FG);
  gl_init_fbo(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG);
  gl_init_fbo(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG);
  gl_init_fbo(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA);
  gl_init_fbo(g, FBO_MAP_PIXELART_OVERLAY);
  gl_init_fbo(g, FBO_MAP_PIXELART_FG);
  gl_init_fbo(g, FBO_MAP_PIXELART_LAVA_OVERLAY);
  gl_init_fbo(g, FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES);
  gl_init_fbo(g, FBO_SPRITE1);
}

//
// User has entered a command, run it
//
[[nodiscard]] auto gfx_vsync_enable(Gamep g, class Tokens *tokens, void * /*context*/) -> uint8_t
{
  TRACE();

  char const *s = tokens->args[ 2 ];

  if ((s == nullptr) || (*s == '\0')) {
    gfx_vsync_enable_set(g);
  } else {
    if (strtol(s, nullptr, 10) != 0) {
      gfx_vsync_enable_set(g);
    } else {
      gfx_vsync_enable_unset(g);
    }
  }

  gfx_vsync_update(g);

  return 1U;
}

void gfx_vsync_update(Gamep g)
{
  TRACE();

  if (gfx_vsync_enable_get(g)) {
    log("SDL: Vsync enabled");
    SDL_GL_SetSwapInterval(1);
  } else {
    log("SDL: Vsync disabled");
    SDL_GL_SetSwapInterval(0);
  }
  GL_ERROR_CHECK();
}
