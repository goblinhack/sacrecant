//
// Copyright goblinhack@gmail.com
//
#ifdef USE_LZ4
#define MALLOC_PAD
#else
#define MALLOC_PAD *2
#endif

#ifdef USE_LZ4
#include <lz4.h>
#else
#include "3rdparty/minilzo.hpp"
#endif
#include "my_callstack.hpp"
#include "my_hexdump.hpp"
#include "my_ptrcheck.hpp"
#include "my_sdl_proto.hpp"
#include "my_serialize.hpp"
#include "my_wid_popup.hpp"

#include <filesystem>
#include <unistd.h>

static WidPopup *wid_save;

extern bool game_headers_only;
bool        game_save_config_only;
int         GAME_SAVE_MARKER_EOL    = 123456;
int         GAME_SAVE_MARKER_CONFIG = 987654;

#define WRITE_MAGIC(m)                                                                                                                          \
  {                                                                                                                                             \
    uint32_t magic = m;                                                                                                                         \
    out << bits(magic);                                                                                                                         \
  }

auto operator<<(std::ostream &out, Bits< const SDL_Keysym & > const my) -> std::ostream &
{
  TRACE();

  out << bits(my.t.scancode);
  out << bits(my.t.sym);
  out << bits(my.t.mod);
  out << bits(my.t.unused);
  return out;
}

auto operator<<(std::ostream &out, Bits< const Config & > const my) -> std::ostream &
{
  TRACE();

  out << bits(my.t.version);
  uint32_t serialized_size = sizeof(Config);
  out << bits(serialized_size);

  //
  // Save various structure offsets so we can check what we load looks sane
  //
  {
    uint32_t tmp = 0;
    tmp          = offsetof(Config, seed_name);
    out << bits(tmp);
    tmp = offsetof(Config, seed_num);
    out << bits(tmp);
    tmp = offsetof(Config, seed_source);
    out << bits(tmp);
    tmp = offsetof(Config, player_name);
    out << bits(tmp);
    tmp = offsetof(Config, aspect_ratio);
    out << bits(tmp);
    tmp = offsetof(Config, ui_term_height);
    out << bits(tmp);
    tmp = offsetof(Config, ui_term_width);
    out << bits(tmp);
    tmp = offsetof(Config, debug_mode);
    out << bits(tmp);
    tmp = offsetof(Config, fps_counter);
    out << bits(tmp);
    tmp = offsetof(Config, gfx_borderless);
    out << bits(tmp);
    tmp = offsetof(Config, gfx_fullscreen);
    out << bits(tmp);
    tmp = offsetof(Config, gfx_fullscreen_desktop);
    out << bits(tmp);
    tmp = offsetof(Config, gfx_vsync_enable);
    out << bits(tmp);
    tmp = offsetof(Config, mouse_wheel_lr_negated);
    out << bits(tmp);
    tmp = offsetof(Config, mouse_wheel_ud_negated);
    out << bits(tmp);
    tmp = offsetof(Config, config_ascii_mode);
    out << bits(tmp);
    tmp = offsetof(Config, config_font);
    out << bits(tmp);
    tmp = offsetof(Config, config_font_height);
    out << bits(tmp);
    tmp = offsetof(Config, config_font_width);
    out << bits(tmp);
    tmp = offsetof(Config, config_pix_height);
    out << bits(tmp);
    tmp = offsetof(Config, config_pix_width);
    out << bits(tmp);
    tmp = offsetof(Config, map_fbo_height);
    out << bits(tmp);
    tmp = offsetof(Config, map_fbo_width);
    out << bits(tmp);
    tmp = offsetof(Config, window_pix_height);
    out << bits(tmp);
    tmp = offsetof(Config, window_pix_width);
    out << bits(tmp);
    tmp = offsetof(Config, tiles_visible_across);
    out << bits(tmp);
    tmp = offsetof(Config, tiles_visible_down);
    out << bits(tmp);
    tmp = offsetof(Config, ascii_pix_height);
    out << bits(tmp);
    tmp = offsetof(Config, ascii_pix_width);
    out << bits(tmp);
    tmp = offsetof(Config, music_volume);
    out << bits(tmp);
    tmp = offsetof(Config, sdl_delay);
    out << bits(tmp);
    tmp = offsetof(Config, sound_volume);
    out << bits(tmp);
    tmp = offsetof(Config, key_wait);
    out << bits(tmp);
    tmp = offsetof(Config, key_console);
    out << bits(tmp);
    tmp = offsetof(Config, key_help);
    out << bits(tmp);
    tmp = offsetof(Config, key_load);
    out << bits(tmp);
    tmp = offsetof(Config, key_move_down);
    out << bits(tmp);
    tmp = offsetof(Config, key_move_left);
    out << bits(tmp);
    tmp = offsetof(Config, key_move_right);
    out << bits(tmp);
    tmp = offsetof(Config, key_move_up);
    out << bits(tmp);
    tmp = offsetof(Config, key_quit);
    out << bits(tmp);
    tmp = offsetof(Config, key_save);
    out << bits(tmp);
    tmp = offsetof(Config, key_screenshot);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused1);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused2);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused3);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused4);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused5);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused6);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused7);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused8);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused9);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused10);
    out << bits(tmp);
    tmp = offsetof(Config, key_unused11);
    out << bits(tmp);
    tmp = offsetof(Config, key_cast);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell1);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell2);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell3);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell4);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell5);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell6);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell7);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell8);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell9);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell10);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell11);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell12);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell13);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell14);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell15);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell16);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell17);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell18);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell19);
    out << bits(tmp);
    tmp = offsetof(Config, key_spell20);
    out << bits(tmp);
    tmp = offsetof(Config, key_abort);
    out << bits(tmp);
    tmp = offsetof(Config, key_throw);
    out << bits(tmp);
    tmp = offsetof(Config, key_fire);
    out << bits(tmp);
    tmp = offsetof(Config, key_inventory);
    out << bits(tmp);
    tmp = offsetof(Config, key_learn);
    out << bits(tmp);
    tmp = offsetof(Config, key_jump);
    out << bits(tmp);
    tmp = offsetof(Config, key_ascend);
    out << bits(tmp);
    tmp = offsetof(Config, key_descend);
    out << bits(tmp);
    tmp = offsetof(Config, key_zoom_in);
    out << bits(tmp);
    tmp = offsetof(Config, key_zoom_toggle);
    out << bits(tmp);
    tmp = offsetof(Config, key_ascii_toggle);
    out << bits(tmp);
    tmp = offsetof(Config, zoom);
    out << bits(tmp);
    tmp = offsetof(Config, zoom_default);
    out << bits(tmp);
    tmp = offsetof(Config, zoom_old);
    out << bits(tmp);
    tmp = offsetof(Config, zoom_set);
    out << bits(tmp);
    tmp = offsetof(Config, hiscores);
    out << bits(tmp);
  }

  if (my.t.seed_source == SEED_SOURCE_COMMAND_LINE) {
    std::string nothing;
    out << bits(nothing);
  } else if (my.t.seed_name == TEST_SEED) {
    std::string nothing;
    out << bits(nothing);
  } else {
    out << bits(my.t.seed_name);
  }
  out << bits(my.t.seed_num);

  WRITE_MAGIC(CONFIG_MAGIC_1);

  out << bits(my.t.seed_source);
  out << bits(my.t.player_name);

  WRITE_MAGIC(CONFIG_MAGIC_2);

  out << bits(my.t.config_ascii_mode);
  out << bits(my.t.config_font);
  out << bits(my.t.config_font_height);
  out << bits(my.t.config_font_width);
  out << bits(my.t.config_pix_height);
  out << bits(my.t.config_pix_width);
  out << bits(my.t.debug_mode);
  out << bits(my.t.fps_counter);

  WRITE_MAGIC(CONFIG_MAGIC_3);

  out << bits(my.t.gfx_borderless);
  out << bits(my.t.gfx_fullscreen);
  out << bits(my.t.gfx_fullscreen_desktop);
  out << bits(my.t.gfx_vsync_enable);

  WRITE_MAGIC(CONFIG_MAGIC_4);

  out << bits(my.t.key_wait);
  out << bits(my.t.key_console);
  out << bits(my.t.key_help);
  out << bits(my.t.key_load);
  out << bits(my.t.key_move_down);
  out << bits(my.t.key_move_left);
  out << bits(my.t.key_move_right);
  out << bits(my.t.key_move_up);
  out << bits(my.t.key_quit);
  out << bits(my.t.key_save);
  out << bits(my.t.key_screenshot);

  WRITE_MAGIC(CONFIG_MAGIC_5);

  out << bits(my.t.key_unused1);
  out << bits(my.t.key_unused2);
  out << bits(my.t.key_unused3);
  out << bits(my.t.key_unused4);
  out << bits(my.t.key_unused5);
  out << bits(my.t.key_unused6);
  out << bits(my.t.key_unused7);
  out << bits(my.t.key_unused8);
  out << bits(my.t.key_unused9);
  out << bits(my.t.key_unused10);
  out << bits(my.t.key_unused11);
  out << bits(my.t.key_cast);
  out << bits(my.t.key_spell1);
  out << bits(my.t.key_spell2);
  out << bits(my.t.key_spell3);
  out << bits(my.t.key_spell4);
  out << bits(my.t.key_spell5);
  out << bits(my.t.key_spell6);
  out << bits(my.t.key_spell7);
  out << bits(my.t.key_spell8);
  out << bits(my.t.key_spell9);
  out << bits(my.t.key_spell10);
  out << bits(my.t.key_spell11);
  out << bits(my.t.key_spell12);
  out << bits(my.t.key_spell13);
  out << bits(my.t.key_spell14);
  out << bits(my.t.key_spell15);
  out << bits(my.t.key_spell16);
  out << bits(my.t.key_spell17);
  out << bits(my.t.key_spell18);
  out << bits(my.t.key_spell19);
  out << bits(my.t.key_spell20);
  out << bits(my.t.key_abort);
  out << bits(my.t.key_throw);
  out << bits(my.t.key_fire);
  out << bits(my.t.key_inventory);
  out << bits(my.t.key_learn);
  out << bits(my.t.key_jump);
  out << bits(my.t.key_ascend);
  out << bits(my.t.key_descend);
  out << bits(my.t.key_zoom_in);
  out << bits(my.t.key_zoom_toggle);
  out << bits(my.t.key_ascii_toggle);

  WRITE_MAGIC(CONFIG_MAGIC_6);

  out << bits(my.t.zoom);
  out << bits(my.t.zoom_default);
  out << bits(my.t.zoom_old);
  out << bits(my.t.zoom_set);
  out << bits(my.t.mouse_wheel_lr_negated);
  out << bits(my.t.mouse_wheel_ud_negated);
  out << bits(my.t.music_volume);
  out << bits(my.t.sdl_delay);
  out << bits(my.t.sound_volume);

  out << bits(my.t.hiscores);

  auto eol = GAME_SAVE_MARKER_CONFIG;
  out << bits(eol);

  return out;
}

auto operator<<(std::ostream &out, Bits< const class Game & > const my) -> std::ostream &
{
  TRACE();

  auto serialized_size = (uint32_t) (sizeof(Game));
  out << bits(my.t.version);
  out << bits(serialized_size);

  //
  // Save various structure sizes
  //
  serialized_size = (uint32_t) (sizeof(Thing));
  out << bits(serialized_size);
  serialized_size = (uint32_t) (sizeof(Level));
  out << bits(serialized_size);
  serialized_size = (uint32_t) (sizeof(Levels));
  out << bits(serialized_size);

  //
  // Save various structure offsets so we can check what we load looks sane
  //
  {
    uint32_t tmp = 0;
    //
    // Save Thing offsets
    //
    tmp = offsetof(Thing, tp_id);                        // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, dir);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, anim_index);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _priority);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _is_hit);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _is_hidden);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _is_hot);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, anim_type);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, level_arr_idx);                // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tile_index);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, anim_ms_remaining);            // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _speed);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _temperature);                 // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _damage_this_tick);            // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _lifespan);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _age);                         // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _submerged_pct);               // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _health);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _fall_ms);                     // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _weight);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tick);                         // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tick_temperature);             // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tick_temperature_last_change); // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, iter);                         // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tick_dead);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, tick_event);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, id);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, ext_id);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _curr_pix_at);                 // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _moving_from);                 // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, last_pushed_at);               // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, thing_dt);                     // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, angle);                        // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later
    tmp = offsetof(Thing, _at);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                    // all we're saving here is offsets for validation later

    //
    // ThingExt offsets
    //
    tmp = offsetof(ThingExt, _noise);                             // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _hearing_threshold);                 // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_vision);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_minion_from_mob_max);      // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_follower_from_leader_max); // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_jump);                     // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_throw);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _distance_avoid_target);             // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _attack_count_per_tick);             // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_mana_cost);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_radius);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_radius_max);                  // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_range);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_range_max);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _spell_cost);                        // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _attacked_at);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _monst_target);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _monst_state);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, minions);                            // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, missiles);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, hooks);                              // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, has_seen);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, can_see);                            // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, inventory);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, spellbook);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, worn_id);                            // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, hook_sort_order);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _stat);                              // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, move_path);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _ticks_to_stay_dormant);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _mana);                              // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _mana_max);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _sac_points);                        // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _stamina);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _stamina_max);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _score_value);                       // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _minion_max);                        // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _follower_count_max);                // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _lunge_ms);                          // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, owner_id);                           // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _missile_count_max);                 // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _keys_carried);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later
    tmp = offsetof(ThingExt, _charge_count);                      // all we're saving here is offsets for validation later
    out << bits(tmp);                                             // all we're saving here is offsets for validation later

    //
    // Save Level offsets
    //
    tmp = offsetof(Level, level_arr_idx);          // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, info);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, level_select_at);        // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, entrance);               // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, exit);                   // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, ts);                     // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, last_ts);                // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, tick_temperature);       // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, level_arr_idx_next);     // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, is_modified_tile);       // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, thing_id);               // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, tps);                    // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, player_has_walked_tile); // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
    tmp = offsetof(Level, debug);                  // all we're saving here is offsets for validation later
    out << bits(tmp);                              // all we're saving here is offsets for validation later
  }

  out << bits(my.t.save_slot);
  out << bits(my.t.save_meta);
  out << bits(my.t.save_file);
  out << bits(my.t.appdata);
  out << bits(my.t.saved_dir);

  if (! game_headers_only) {
    out.write(reinterpret_cast< const char * >(my.t.levels), sizeof(*my.t.levels));
  }

  return out;
}

auto Game::save(const std::string &file_to_save) -> bool
{
  log("GAME: save: %s", file_to_save.c_str());
  TRACE_INDENT();

  //
  // Not sure why I needed this
  //
  bool const need_larger_src_buffer = false;

  if (! game_headers_only) {
    wid_progress_bar(this, "Serializing...", 0.2F);
  }

  //
  // Serialize into a buffer that is reserved up front. The data is hundreds of megabytes, and letting a
  // stringstream grow to that size copies it over and over.
  //
  struct StringAppendBuf : std::streambuf {
    std::string data;

    //
    // Writes count characters to the output sequence from the character array
    //
    auto xsputn(const char *p, std::streamsize n) -> std::streamsize override
    {
      data.append(p, (size_t) (n));
      return n;
    }
    //
    // Appends the character c to the put area of the buffer, reallocating if possible.
    // if c == EOF, does nothing.
    //
    auto overflow(int_type ch) -> int_type override
    {
      if (! traits_type::eq_int_type(ch, traits_type::eof())) {
        data.push_back(traits_type::to_char_type(ch));
      }
      return traits_type::not_eof(ch);
    }
  } buf;

  if (levels != nullptr) {
    buf.data.reserve(sizeof(*levels) + (16 * 1024 * 1024));
  }

  std::ostream s(&buf);

  const class Game &c = *this;
  s << bits(c);

  //
  // Get the pre compress buffer
  //
  if (! game_headers_only) {
    wid_progress_bar(this, "Stringifying...", 0.4F);
  }

  //
  // Move the buffer out of the stream rather than copying it; it can be over a gigabyte
  //
  // For example, using bug.str() here involves a copy
  //
  auto data     = std::move(buf.data);
  long src_size = (long) (data.size());

  void *src = nullptr;
  if (need_larger_src_buffer) {
    if (! game_headers_only) {
      wid_progress_bar(this, "Allocating src buffer...", 0.5F);
    }

    src = malloc((size_t) (src_size) MALLOC_PAD);
    if (src == nullptr) {
      CROAK("malloc %d failed", (int) (src_size));
    }
  }

  if (! game_headers_only) {
    wid_progress_bar(this, "Allocating dst buffer...", 0.6F);
  }

#ifdef USE_LZ4
  //
  // The output buffer must be large enough for incompressible data
  //
  long const dst_capacity = LZ4_compressBound((int) (src_size));
#else
  long const dst_capacity = src_size;
#endif
  auto *dst = malloc((size_t) (dst_capacity) MALLOC_PAD);
  if (dst == nullptr) {
    CROAK("malloc %d failed", (int) (dst_capacity));
  }

  if (need_larger_src_buffer) {
    if (! game_headers_only) {
      wid_progress_bar(this, "Copying data...", 0.7F);
    }

    memcpy(src, data.c_str(), (size_t) (src_size));
  } else {
    src = const_cast< void * >((const void *) (data.c_str()));
  }

  if (compiler_unused) {
    IF_DEBUG3
    { //
      std::cout << "before compression ";
      hexdump((const uint8_t *) (src), (size_t) (src_size));
    }
  }

#ifndef USE_LZ4
  if (lzo_init() != LZO_E_OK) {
    ERR("LZO init fail: Enable '-DLZO_DEBUG' for diagnostics)");
  }
#endif

  if (! game_headers_only) {
    wid_progress_bar(this, "Compressing...", 0.8F);
  }

  auto start    = user_visible_time_ms();
  long dst_size = 0;

#ifdef USE_LZ4
  const auto *which = "LZ4";
  dst_size          = LZ4_compress_default(static_cast< const char * >(src), (char *) (dst), (int) (src_size), (int) (dst_capacity));
  if (dst_size != 0)
#else
  auto which  = "LZ0";
  auto wrkmem = malloc(LZO1X_1_MEM_COMPRESS);
  if (! wrkmem) {
    CROAK("malloc %ld failed", (long) (LZO1X_1_MEM_COMPRESS));
  }

  lzo_uint new_len = dst_size;
  long     r       = lzo1x_1_compress((lzo_bytep) src, src_size, (lzo_bytep) dst, &new_len, wrkmem);
  dst_size         = new_len;
  if (r == LZO_E_OK)
#endif

  {
    log("%s compressed %ld Mb (%ld bytes) -> %ld Mb (%ld bytes) took %u ms",
        which,                    //
        src_size / (1024 * 1024), //
        src_size,                 //
        dst_size / (1024 * 1024), //
        dst_size,                 //
        user_visible_time_ms() - start);
  } else {
    ERR("%s compressed failed %ld Mb (%ld bytes) -> %ld Mb (%ld error code) took %u ms",
        which,                             //
        (long) (src_size) / (1024 * 1024), //
        src_size,                          //
        (long) (dst_size) / (1024 * 1024), //
        dst_size,                          //
        user_visible_time_ms() - start);
    if (need_larger_src_buffer) {
      free(src);
    }
    free(dst);
#ifndef USE_LZ4
    free(wrkmem);
#endif
    wid_progress_bar_destroy(this);
    return false;
  }

  //
  // Dump the post compress buffer
  //
  if (compiler_unused) {
    IF_DEBUG3
    { //
      std::cout << "after compression ";
      hexdump((const uint8_t *) (dst), (size_t) (dst_size));
    }
  }

  if (! game_headers_only) {
    wid_progress_bar(this, "Writing...", 0.9F);
  }

  //
  // Save the post compress buffer
  //
  //
  // Write to a temporary file and only replace the real save once it is complete. That way a crash or a
  // full disk part way through cannot destroy the previous good save.
  //
  const std::string tmp_file = file_to_save + ".tmp";

  auto *ofile = fopen(tmp_file.c_str(), "wb");
  if (ofile == nullptr) {
    ERR("failed to open '%s' for writing save file: %s", tmp_file.c_str(), strerror(errno));
    if (need_larger_src_buffer) {
      free(src);
    }
    free(dst);
#ifndef USE_LZ4
    free(wrkmem);
#endif
    wid_progress_bar_destroy(this);
    return false;
  }

  log("GAME: opened: %s for writing", tmp_file.c_str());

  //
  // Check the writes, else a full disk gives a truncated save that is reported as saved.
  //
  bool write_ok
      = (fwrite(reinterpret_cast< char * >(&src_size), sizeof(src_size), 1, ofile) == 1) && (fwrite(dst, (size_t) (dst_size), 1, ofile) == 1);
  if (fclose(ofile) != 0) {
    write_ok = false;
  }

  if (! write_ok) {
    ERR("failed to write save file '%s': %s", tmp_file.c_str(), strerror(errno));
    (void) remove(tmp_file.c_str()); // do not leave a truncated file around; the previous save is untouched
    if (need_larger_src_buffer) {
      free(src);
    }
    free(dst);
#ifndef USE_LZ4
    free(wrkmem);
#endif
    wid_progress_bar_destroy(this);
    return false;
  }

  if (need_larger_src_buffer) {
    free(src);
  }
  free(dst);

#ifndef USE_LZ4
  free(wrkmem);
#endif

  //
  // Atomically replace the old save, if any, with the new one.
  //
  std::error_code rename_ec;
  std::filesystem::rename(tmp_file, file_to_save, rename_ec);
  if (rename_ec) {
    ERR("failed to move save file '%s' to '%s': %s", tmp_file.c_str(), file_to_save.c_str(), rename_ec.message().c_str());
    (void) remove(tmp_file.c_str());
    wid_progress_bar_destroy(this);
    return false;
  }

  log("GAME: wrote: %s", file_to_save.c_str());

  if (! game_headers_only) {
    wid_progress_bar(this, "Saved", 1.0F);
  }

  wid_progress_bar_destroy(this);

  return true;
}

auto game_save(Gamep g, const std::string &file_to_save) -> bool
{
  log("GAME: save: %s", file_to_save.c_str());

  return g->save(file_to_save);
}

auto Game::save(int slot) -> bool
{
  log("GAME: save slot: %d", slot);
  TRACE_INDENT();

  if (slot < 0) {
    return false;
  }

  if (slot >= UI_MAX_SAVE_SLOTS) {
    return false;
  }

  //
  // Describe this save for the save and load menus. This was only set when the config was loaded, so every
  // save showed when the game was started, not when it was saved.
  //
  save_meta.clear();
  if (! config.seed_name.empty()) {
    save_meta = "seed " + config.seed_name + ", ";
  }
  save_meta += string_timestamp();

  auto this_save_file = saved_dir + "saved-slot-info-" + std::to_string(slot);

  log("GAME: saving: %s", this_save_file.c_str());
  game_headers_only = true;
  auto const info_saved = save(this_save_file);
  game_headers_only = false;

  this_save_file = saved_dir + "saved-slot-" + std::to_string(slot);

  log("GAME: saving: %s", this_save_file.c_str());
  auto ret = save(this_save_file) && info_saved;

  if (ret) {
    con("Saved the game to '%s'", this_save_file.c_str());
  } else {
    topcon(UI_WARN_FMT_STR "Failed to save the game." UI_RESET_FMT);
  }

  return ret;
}

auto Game::save_snapshot() -> bool
{
  log("GAME: save snapshot");
  TRACE_INDENT();

  //
  // Describe this save for the save and load menus. This was only set when the config was loaded, so every
  // save showed when the game was started, not when it was saved.
  //
  save_meta.clear();
  if (! config.seed_name.empty()) {
    save_meta = "seed " + config.seed_name + ", ";
  }
  save_meta += string_timestamp();

  auto this_save_file = saved_dir + "saved-snapshot-info";

  log("GAME: saving: %s", this_save_file.c_str());
  game_headers_only = true;
  save(this_save_file);
  game_headers_only = false; // else the snapshot itself has no level data, and later loads see this flag too

  this_save_file = saved_dir + "saved-snapshot";

  log("GAME: saving: %s", this_save_file.c_str());
  auto ret = save(this_save_file);

  con("%%fg=green$Autosaved.%%fg=reset$");
  return ret;
}

auto Game::save_config() -> bool
{
  log("GAME: save config");
  TRACE_INDENT();

  game_config_dump(game);

  //
  // Stops clang tidy adding const for this function
  //
  this->compiler_non_const_hack = true;

  //
  // Write to a temporary file and only then replace the real config, so a crash or a full disk cannot
  // leave a truncated config behind.
  //
  auto write_config = [](const std::string &filename) -> bool {
    const std::string tmp_file = filename + ".tmp";

    std::ofstream out(tmp_file, std::ios::binary);
    if (! out) {
      return false;
    }

    const Config &c = game->config;
    out << bits(c);
    out.close();

    std::error_code ec;
    if (out) {
      std::filesystem::rename(tmp_file, filename, ec);
    }

    if (! out || ec) {
      (void) remove(tmp_file.c_str());
      return false;
    }

    return true;
  };

  auto filename = saved_dir + "config";
  con("Saving config to '%s'", filename.c_str());
  if (write_config(filename)) {
    con("Saved config to '%s'", filename.c_str());
    return true;
  }

  const auto *filename_fallback = "config";
  con("Saving config to fallback '%s'", filename_fallback);
  if (write_config(filename_fallback)) {
    con("Saved config to fallback '%s'", filename_fallback);
    return true;
  }

  ERR("failed to write '%s' or '%s': %s", filename.c_str(), filename_fallback, strerror(errno));
  return false;
}

void wid_save_destroy(Gamep g)
{
  if (wid_save == nullptr) {
    return;
  }

  log("GAME: widget save destroy");
  TRACE_INDENT();

  delete wid_save;
  wid_save = nullptr;
  g->state_reset("widget save destroy");
}

static auto wid_save_key_up(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
{
  TRACE();

  if (sdlk_eq(*key, game->config.key_console)) {
    return false;
  }

  switch (key->mod) {
    case KMOD_LCTRL :
    case KMOD_RCTRL :
    default :
      switch (key->sym) {
        default :
          {
            auto c = wid_event_to_char(key);
            switch (c) {
              case '0' :
              case '1' :
              case '2' :
              case '3' :
              case '4' :
              case '5' :
              case '6' :
              case '7' :
              case '8' :
              case '9' :
                {
                  int const slot = c - '0';
                  if (slot == UI_MAX_SAVE_SLOTS - 1) {
                    (void) sound_play(g, "error"); // this slot is the snapshot, which only autosave writes
                  } else {
                    game->save(slot);
                    wid_save_destroy(game);
                  }
                  return true;
                }
              case 'b' :
              case 'B' :
#ifndef WEB_BUILD
              case SDLK_ESCAPE :
#endif
                {
                  log("GAME: save game cancelled");
                  TRACE_INDENT();
                  wid_save_destroy(game);
                  return true;
                }
            }
          }
      }
  }

  return true;
}

static auto wid_save_key_down(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
{
  TRACE();

  if (sdlk_eq(*key, game->config.key_console)) {
    (void) sound_play(g, "keypress");
    return false;
  }

  (void) sound_play(g, "keypress");
  return true;
}

static auto wid_save_mouse_down(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();

  auto slot = wid_get_int_context(w);
  game->save(slot);
  wid_save_destroy(game);
  return true;
}

static auto wid_save_cancel(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();

  wid_save_destroy(game);
  return true;
}

auto Game::save_select() -> bool
{
  log("GAME: save menu");
  TRACE_INDENT();

  if (wid_save != nullptr) {
    return false;
  }

  if (g_opt_robot) {
    game->save(0);
    return false;
  }

  int const    menu_height = UI_MAX_SAVE_SLOTS + 8;
  int const    menu_width  = UI_WID_POPUP_WIDTH_EXTRA_WIDE;
  spoint const outer_tl((TERM_WIDTH / 2) - (menu_width / 2), (TERM_HEIGHT / 2) - (menu_height / 2));
  spoint const outer_br((TERM_WIDTH / 2) + (menu_width / 2), (TERM_HEIGHT / 2) + (menu_height / 2));
  wid_save = new WidPopup(game, "game save", outer_tl, outer_br, nullptr, "", false, false);

  wid_set_on_key_up(wid_save->wid_popup_container, wid_save_key_up);
  wid_set_on_key_down(wid_save->wid_popup_container, wid_save_key_down);

  {
    auto *p = wid_save->wid_text_area->wid_text_area;
    auto *w = wid_new_back_button(game, p, "back");

    spoint const tl((menu_width / 2) - 4, menu_height - 4);
    spoint const br((menu_width / 2) + 3, menu_height - 2);

    wid_set_on_mouse_down(w, wid_save_cancel);
    wid_set_pos(w, tl, br);
  }

  game_headers_only = true;

  wid_save->log_empty_line(game);
  wid_save->log(game, "Choose a save slot.");

  int y_at = 3;
  for (auto slot = 0; slot < UI_MAX_SAVE_SLOTS; slot++) {
    Game tmp;
    auto tmp_file = saved_dir + "saved-slot-info-" + std::to_string(slot);

    if (slot == UI_MAX_SAVE_SLOTS - 1) {
      tmp_file = saved_dir + "saved-snapshot";
    }

    auto        *p = wid_save->wid_text_area->wid_text_area;
    auto        *w = wid_new_bar_button(game, p, "save slot");
    spoint const tl(0, y_at);
    spoint const br(menu_width - 2, y_at);

    std::string s = std::to_string(slot) + ": ";
    if (! load(tmp_file, tmp)) {
      if (slot == UI_MAX_SAVE_SLOTS - 1) {
        s += "<no snapshot>";
      } else {
        s += "<empty>";
      }
    } else {
      if (slot == UI_MAX_SAVE_SLOTS - 1) {
        s += "snapshot: " + tmp.save_meta;
      } else {
        s += tmp.save_meta;
      }
    }

    if (slot == UI_MAX_SAVE_SLOTS - 1) {
      //
      // Cannot save over
      //
    } else {
      wid_set_on_mouse_down(w, wid_save_mouse_down);
      wid_set_int_context(w, slot);
    }

    //
    // The text can include a seed or error text, and % starts a markup code in displayed text.
    //
    std::erase(s, '%');

    wid_set_pos(w, tl, br);
    wid_set_text(w, s);
    y_at++;
  }
  game_headers_only = false;
  wid_update(game, wid_save->wid_text_area->wid_text_area);

  state_change(STATE_SAVE_MENU, "save select");

  return true;
}

void wid_save_select(Gamep g) { g->save_select(); }
