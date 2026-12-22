//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_color_defs.hpp"
#include "my_game.hpp"
#include "my_gl.hpp"
#include "my_main.hpp" // NOLINT
#include "my_random.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <cstdint>

static ts_t wid_transition_window_created_ms;
static Widp wid_transition_window;

static void wid_transition_destroy(Gamep g)
{
  if (wid_transition_window == nullptr) {
    return;
  }

  con("Intro transition menu: destroy");
  TRACE();

  wid_destroy(g, &wid_transition_window);
  wid_transition_window_created_ms = 0;
}

static void wid_transition_display(Gamep g)
{
  TRACE();

  color const fg = WHITE;

  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  auto       w = (float) (game_window_pix_width_get(g));
  auto const h = (float) (game_window_pix_height_get(g));

  auto *tile = tile_find_mand("transition");

  //
  // Just sometimes, we have the silly spinning logo
  //
  if (OS_RANDOM_RANGE(0, 1000) > 0) {
    auto *player = thing_player(g);
    if (player != nullptr) {
      auto *tp          = thing_tp(player);
      auto *player_tile = tp_tiles_get(tp, player->anim_type, player->anim_index);
      //
      // The player may have no tile for this animation. Keep the transition tile rather than crash.
      //
      if (player_tile != nullptr) {
        tile = player_tile;
      }
    }
  }

  auto const tw = (float) (tile_width(tile));
  auto const th = (float) (tile_height(tile));

  w = (h * tw) / th;

  spoint tl(0, 0);
  spoint br((int) (w), (int) (h));

  auto center = (int) (((float) (game_window_pix_width_get(g)) - w) / 2);
  tl.x += (short) center;
  br.x += (short) center;

  const int   duration_total = 2000;
  float const zoomed         = ((float) (user_visible_time_ms() - wid_transition_window_created_ms)) / (float) (duration_total);

  int const zoom_w_amount = (int) (zoomed * w);

  tl.x += (short) zoom_w_amount;
  br.x -= (short) zoom_w_amount;

  if (tl.x > br.x) {
    wid_transition_destroy(g);
    return;
  }

  float const new_width  = br.x - tl.x;
  float const new_height = (new_width / tw) * th;

  tl.y = (short) ((int) (h / 2) - (int) (new_height / 2));
  br.y = (short) ((int) (h / 2) + (int) (new_height / 2));

  if ((tl.x > br.x) || (tl.y > br.y)) {
    wid_transition_destroy(g);
    return;
  }

  spoint mid;
  mid.x = (short) (game_window_pix_width_get(g) / 2);
  mid.y = (short) (game_window_pix_height_get(g) / 2);

  blit_flush();
  gl_matrix_push();
  gl_matrix_translate(mid.x, mid.y, 0);
  float const ang = zoomed * 1000;
  gl_matrix_rotate(ang, 0.0F, 0.0F, 1.0F);
  gl_matrix_translate(-mid.x, -mid.y, 0);
  tile_blit(tile, tl, br, fg);
  blit_flush();
  gl_matrix_pop();

  if (game_time_have_x_ms_passed_since(duration_total, (ts_t) (wid_transition_window_created_ms))) {
    wid_transition_destroy(g);
  }
}

static void wid_transition_tick(Gamep g, Widp w)
{
  TRACE();

  wid_transition_display(g);
}

void wid_transition_select(Gamep g)
{
  if (wid_transition_window_created_ms != 0U) {
    return;
  }

  wid_transition_window_created_ms = user_visible_time_ms();

  con("Intro transition menu: select");
  TRACE();

  wid_transition_window = wid_new_window(g, "transition");

  spoint const tl(0, 0);
  spoint const br(TERM_WIDTH, TERM_HEIGHT);

  wid_set_shape_none(wid_transition_window);
  wid_set_pos(wid_transition_window, tl, br);
  wid_set_on_post_tick(wid_transition_window, wid_transition_tick);
}
