//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_main.hpp"
#include "../../my_sound.hpp"
#include "../../my_thing.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

static Tilep door_unlocked_idle_damaged;
static Tilep door_unlocked_open_damaged;

static auto tp_door_unlocked_description_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  if (thing_is_open(me)) {
    return "open door";
  }
  if (thing_is_dead(me)) {
    return "broken door";
  }
  if (thing_health(g, v, l, me) < thing_health_max(g, v, l, me)) {
    return "damaged unlocked door";
  }
  return "unlocked door";
}

static auto tp_door_unlocked_at_display_get_tile_info(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null) -> Tilep
{
  TRACE();

  if (t_maybe_null == nullptr) {
    return nullptr;
  }

  Tilep alt_tile = nullptr;
  if (thing_is_open(t_maybe_null)) {
    alt_tile = door_unlocked_open_damaged;
  } else {
    alt_tile = door_unlocked_idle_damaged;
  }

  if (thing_health(g, v, l, t_maybe_null) < thing_health_max(g, v, l, t_maybe_null)) {
    return alt_tile;
  }

  return nullptr;
}

[[nodiscard]] static auto tp_door_unlocked_mouse_down(Gamep g, Levelsp v, Levelp l, Thingp me, int x, int y, int button) -> bool
{
  THING_DBG(g, v, l, me, "%s", __FUNCTION__);
  TRACE_INDENT();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  if (thing_is_dead(player)) {
    return false;
  }

  if (distance(thing_at(g, v, l, me), thing_at(g, v, l, player)) <= 1) {
    if (thing_is_open(me)) {
      (void) thing_close(g, v, l, me, player /* opener */);
    } else {
      (void) thing_open(g, v, l, me, player /* opener */);
    }

    return true;
  }

  return false;
}

[[nodiscard]] static auto tp_door_unlocked_on_open_request(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp opener) -> bool
{
  THING_DBG(g, v, l, me, "%s", __FUNCTION__);
  TRACE_INDENT();

  if (thing_health(g, v, l, me) < thing_health_max(g, v, l, me)) {
    if (thing_is_player(opener)) {
      topcon("The unlocked door is damaged and won't open!");
    }
    return false;
  }

  if (thing_is_hot(me) != 0) {
    if (thing_is_player(opener)) {
      topcon("The unlocked door is too hot to touch!");
    }
    return false;
  }

  if (thing_is_player(opener)) {
    topcon("The unlocked door opens.");

    thing_is_unlocked_set(g, v, l, me);
  }

  thing_sound_play(g, v, l, me, "door_open");

  if (thing_is_player(opener)) {
    (void) thing_noise_incr(g, v, l, me, THING_NOISE_DOOR_OPEN);
  }

  return true;
}

[[nodiscard]] static auto tp_door_unlocked_on_close_request(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp opener) -> bool
{
  THING_DBG(g, v, l, me, "%s", __FUNCTION__);
  TRACE_INDENT();

  thing_sound_play(g, v, l, me, "door_open");

  (void) thing_noise_incr(g, v, l, me, THING_NOISE_DOOR_OPEN);

  //
  // Door slam attack
  //
  if (thing_is_player(opener)) {
    auto door_at = thing_at(g, v, l, me);
    if (level_is_attackable_by_player(g, v, l, door_at)) {
      if (level_alive_is_monst(g, v, l, door_at)) {
        auto event_type = THING_EVENT_MELEE_DAMAGE;
        auto damage     = thing_damage_calculate(g, v, l, me, event_type);

        ThingEvent e {
            .reason     = "door slam", //
            .event_type = event_type,  //
            .damage     = damage,      //
            .source     = opener,      //
        };

        if (thing_attack_at(g, v, l, me, door_at, &e)) {
          //
          // Door slam noise
          //
          topcon("You slam the door on the monster!");
        } else {
          topcon("You slam the door!");
        }
      } else {
        topcon("You slam the door!");
      }
    }

    (void) thing_noise_incr(g, v, l, me, THING_NOISE_DOOR_SLAM);
    return true;
  }

  if (thing_is_player(opener)) {
    topcon("The locked door closes.");
  }

  return true;
}

static void tp_door_unlocked_on_death(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  auto *player = thing_player(g);
  if (player != nullptr) {
    auto at = thing_at(g, v, l, player);
    if (thing_on_same_level_as_player(g, v, me)) {
      if (thing_vision_can_see_tile(g, v, l, player, at)) {
        topcon("The door breaks!");
      } else {
        topcon("You hear a door break!");
      }
    } else {
      topcon("You hear a very distant door break!");
    }
  }
}

[[nodiscard]] auto tp_load_door_unlocked() -> bool
{
  TRACE();

  auto *tp   = tp_load("door_unlocked"); // keep as string for scripts
  auto  name = tp_name(tp);
  // begin sort marker1 {
  thing_description_set(tp, tp_door_unlocked_description_get);
  thing_display_get_tile_info_set(tp, tp_door_unlocked_at_display_get_tile_info);
  thing_mouse_down_set(tp, tp_door_unlocked_mouse_down);
  thing_on_close_request_set(tp, tp_door_unlocked_on_close_request);
  thing_on_death_set(tp, tp_door_unlocked_on_death);
  thing_on_open_request_set(tp, tp_door_unlocked_on_open_request);
  tp_chance_set(tp, THING_CHANCE_CONTINUE_TO_BURN, "1d2"); // fumble => intensify / keep burning / crit => stop burning
  tp_chance_set(tp, THING_CHANCE_START_BURNING, "1d2");    // fumble => flames spread to you
  tp_damage_set(tp, THING_EVENT_MELEE_DAMAGE, "1d4");
  tp_distance_light_penetration_pixels_set(tp, TILE_WIDTH / 2);
  tp_flag_set(tp, is_animated);
  tp_flag_set(tp, is_blit_if_has_seen);
  tp_flag_set(tp, is_blit_on_ground);
  tp_flag_set(tp, is_blit_shown_in_chasms);
  tp_flag_set(tp, is_burnable); // is capable of being burned by fire
  tp_flag_set(tp, is_collision_square);
  tp_flag_set(tp, is_combustible); // will continue to burn once on fire
  tp_flag_set(tp, is_described_cursor);
  tp_flag_set(tp, is_door_unlocked);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_obs_to_beam);
  tp_flag_set(tp, is_obs_to_cursor_path);
  tp_flag_set(tp, is_obs_to_falling_onto);
  tp_flag_set(tp, is_obs_to_gas);
  tp_flag_set(tp, is_obs_to_jumping_onto);
  tp_flag_set(tp, is_obs_to_jumping_over);
  tp_flag_set(tp, is_obs_to_movement);
  tp_flag_set(tp, is_obs_to_spawning);
  tp_flag_set(tp, is_obs_to_teleporting_onto);
  tp_flag_set(tp, is_obs_to_throwing_onto);
  tp_flag_set(tp, is_obs_to_vision);
  tp_flag_set(tp, is_one_per_tile);
  tp_flag_set(tp, is_openable);
  tp_flag_set(tp, is_physics_explosion);
  tp_flag_set(tp, is_physics_temperature);
  tp_flag_set(tp, is_submergible);
  tp_flag_set(tp, is_tickable);
  tp_flag_set(tp, is_wood);
  tp_health_set(tp, "200");
  tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
  tp_name_a_or_an_set(tp, "an unlocked door");
  tp_name_apostrophize_set(tp, "unlocked doors'");
  tp_name_long_set(tp, "unlocked door");
  tp_name_pluralize_set(tp, "unlocked doors");
  tp_name_short_set(tp, "unlocked door");
  tp_priority_set(tp, THING_PRIORITY_OBJECT);
  tp_temperature_burns_at_set(tp, 100);  // celsius
  tp_temperature_damage_at_set(tp, 100); // celsius
  tp_temperature_initial_set(tp, 20);    // celsius
  tp_weight_set(tp, WEIGHT_HEAVY);       // grams
  tp_z_depth_set(tp, MAP_Z_DEPTH_OBJ);
  // end sort marker1 }

  auto delay = 500;

  for (auto frame = 0; frame < 2; frame++) {
    auto *tile = tile_find_mand(name + std::string(".idle.") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);
    tile_ascii_fg_char_set(tile, L'D');
    tile_ascii_fg_color_set(tile, BLACK);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  auto *tile = tile_find_mand("door_unlocked.open.0");
  tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
  tile_ascii_fg_char_set(tile, L'D');
  tile_ascii_fg_color_set(tile, BLACK);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GREEN);
  tile_ascii_bg_color_darken_set(tile, true);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_OPEN, tile);

  tile = door_unlocked_idle_damaged = tile_find_mand("door_unlocked.idle.damaged");
  tile_ascii_fg_char_set(tile, L'D');
  tile_ascii_fg_color_set(tile, BLACK);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, RED);
  tile_ascii_bg_color_darken_set(tile, true);
  tile_size_set(door_unlocked_idle_damaged, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);

  tile = door_unlocked_open_damaged = tile_find_mand("door_unlocked.open.damaged");
  tile_ascii_fg_char_set(tile, L'D');
  tile_ascii_fg_color_set(tile, BLACK);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, RED);
  tile_ascii_bg_color_darken_set(tile, true);
  tile_size_set(door_unlocked_open_damaged, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);

  return true;
}
