//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_dice_rolls.hpp"
#include "../../my_font.hpp"
#include "../../my_level_inlines.hpp"
#include "../../my_thing.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"
#include "../../my_wids.hpp"

static auto tp_chest_description_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  if (thing_is_open(me)) {
    return "open chest";
  }
  if (thing_is_dead(me)) {
    return "broken chest";
  }
  return "closed chest";
}

static auto tp_chest_detail_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  if (thing_is_open(me)) {
    return UI_INFO1_FMT_STR "An open chest.";
  }
  if (thing_is_dead(me)) {
    return UI_INFO1_FMT_STR "A broken chest.";
  }
  return UI_INFO1_FMT_STR "A closed chest. What wonders might it contain? Probably none.";
}

[[nodiscard]] static auto tp_chest_on_open_request(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp opener) -> bool
{
  TRACE();

  thing_sound_play(g, v, l, me, "chest_open");

  if (thing_is_player(opener)) {
    (void) thing_noise_incr(g, v, l, me, THING_NOISE_CHEST_OPEN);
  }

  std::vector< Thingp > items;

  auto nitems = 2;

  while (d100() < 20) {
    nitems++;
  }

  nitems = std::min(nitems, THING_INVENTORY_MAX);

  THING_DBG(g, v, l, me, "spawn items");
  TRACE_INDENT();

  for (auto i = 0; i < nitems; i++) {
    if (nitems > 100) {
      break;
    }

    auto tp = tp_find_random(g, v, l, is_treasure);
    if (tp_is_chest(tp)) {
      nitems++;
      continue;
    }

    auto item = thing_spawn(g, v, l, tp, thing_at(g, v, l, me));
    if (item) {
      //
      // Needed to stop auto collect
      //
      (void) thing_collision_handle_done_already(g, v, l, item, opener);

      items.push_back(item);
      thing_log(g, v, l, item, "spawned for chest");
    }
  }

  if (thing_is_player(opener)) {
    if (g_opt_tests) {
      (void) thing_carry(g, v, l, opener, items);
    } else {
      wid_collect_show(g, v, l, opener, items);
    }
  }

  return true;
}

static bool tp_chest_on_damage(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  if (d100() < 10) {
    return true;
  }

  if (thing_is_dead(me)) {
    if (e.source && thing_is_player(e.source)) {
      topcon("The broken treasure chest rattles!");
    }
    return true;
  }

  if (thing_is_open(me)) {
    if (e.source && thing_is_player(e.source)) {
      topcon("The open treasure chest rattles!");
    }
    return true;
  }

  if (thing_stat_success(g, v, l, me, THING_STAT_LUCK, TARGET_ROLL_CHEST_EXPLODE)) {
    if (e.source && thing_is_player(e.source)) {
      topcon("The treasure chest rattles violently!");
    }
    return true;
  }

  const std::initializer_list< bpoint > points = {
      bpoint(-1, -1), bpoint(1, -1), bpoint(0, -1), bpoint(-1, 0), bpoint(1, 0), bpoint(0, 0), bpoint(-1, 1), bpoint(1, 1), bpoint(0, 1),
  };

  auto at = thing_at(g, v, l, me);

  for (auto delta : points) {
    auto p = at + delta;
    if (! is_oob(p)) {
      if (level_is_obs_to_explosion(g, v, l, p) == nullptr) {
        if (! level_is_explosion_bool(g, v, l, p)) {
          (void) thing_spawn(g, v, l, tp_first(is_explosion), p);
        }
      }
    }
  }

  auto *player = thing_player(g);
  if (player != nullptr) {
    if (thing_on_same_level_as_player(g, v, me)) {
      if (thing_vision_can_see_tile(g, v, l, player, at)) {
        topcon(UI_WARN_FMT_STR "The treasure chest explodes! Must have had something volatile inside!");
      } else {
        topcon("You hear a distant treasure chest explode!");
      }
    } else {
      topcon("You hear a very muffled treasure chest like explosion!");
    }
  }

  return true; // allow the damage to be applied
}

[[nodiscard]] auto tp_load_chest() -> bool
{
  TRACE();

  auto *tp   = tp_load("chest"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  thing_description_set(tp, tp_chest_description_get);
  thing_detail_set(tp, tp_chest_detail_get);
  thing_on_damage_set(tp, tp_chest_on_damage);
  thing_on_open_request_set(tp, tp_chest_on_open_request);
  tp_chance_set(tp, THING_CHANCE_CONTINUE_TO_BURN, "1d2"); // fumble => intensify / keep burning / crit => stop burning
  tp_flag_set(tp, is_able_to_be_buffed);                   // e.g. to allow holding spell
  tp_flag_set(tp, is_able_to_be_invisible);
  tp_flag_set(tp, is_able_to_be_levitated);
  tp_flag_set(tp, is_able_to_be_teleported);
  tp_flag_set(tp, is_able_to_fall_sound);
  tp_flag_set(tp, is_able_to_fall);
  tp_flag_set(tp, is_animated);
  tp_flag_set(tp, is_attackable_by_player);
  tp_flag_set(tp, is_blit_hit_outline_w_black_inside);
  tp_flag_set(tp, is_blit_if_has_seen);
  tp_flag_set(tp, is_blit_on_ground);
  tp_flag_set(tp, is_blit_shown_in_chasms);
  tp_flag_set(tp, is_burnable); // is capable of being burned by fire
  tp_flag_set(tp, is_chest);
  tp_flag_set(tp, is_collectable); // for engulfers
  tp_flag_set(tp, is_collision_circle_large);
  tp_flag_set(tp, is_described_cursor);
  tp_flag_set(tp, is_flammable); // will continue to burn once on fire
  tp_flag_set(tp, is_item);      // for engulfers
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_openable);
  tp_flag_set(tp, is_physics_explosion);
  tp_flag_set(tp, is_physics_temperature);
  tp_flag_set(tp, is_physics_trap);
  tp_flag_set(tp, is_submergible); // is seen submerged when in water
  tp_flag_set(tp, is_tick_on_drop);
  tp_flag_set(tp, is_tickable);
  tp_flag_set(tp, is_treasure);
  tp_flag_set(tp, is_wood);
  tp_health_set(tp, "1d20");
  tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
  tp_name_a_or_an_set(tp, "a treasure chest");
  tp_name_apostrophize_set(tp, "treasure chests'");
  tp_name_long_set(tp, "treasure chest");
  tp_name_pluralize_set(tp, "treasure chests");
  tp_name_short_set(tp, "chest");
  tp_priority_set(tp, THING_PRIORITY_OBJECT);
  tp_rarity_set(tp, THING_RARITY_COMMON);
  tp_temperature_burns_at_set(tp, 100);  // celsius
  tp_temperature_damage_at_set(tp, 100); // celsius
  tp_temperature_initial_set(tp, 20);    // celsius
  tp_weight_set(tp, WEIGHT_VHEAVY);      // grams
  tp_z_depth_set(tp, MAP_Z_DEPTH_OBJ);
  // end sort marker1 }

  auto delay = 1000;

  for (auto frame = 0; frame < 1; frame++) {
    auto *tile = tile_find_mand(name + std::string(".closed.") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);

    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'(');

    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  for (auto frame = 0; frame < 1; frame++) {
    auto *tile = tile_find_mand(name + std::string(".open.") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);

    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'-');

    tp_tiles_push_back(tp, THING_ANIM_TYPE_OPEN, tile);
  }

  return true;
}
