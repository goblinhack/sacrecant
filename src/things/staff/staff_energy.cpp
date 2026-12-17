//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_level.hpp"
#include "../../my_level_inlines.hpp"
#include "../../my_main.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

static auto tp_staff_energy_description_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return "staff of energy";
}

static auto tp_staff_energy_detail_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return                                                                                                                        //
      UI_INFO1_FMT_STR "A brilliantly lit staff. White sparks drip from it.\n"                                                  //
      UI_INFO2_FMT_STR "Tip: staves fire a single blast at a time, unavoidable by monsters.\n"                                  //
      UI_INFO3_FMT_STR "Tip: blast can pass through multiple monsters, so aim to create a conga line of death.\n"               //
      UI_INFO4_FMT_STR "Info: staves are more powerful than wands, but have fewer charges and are worn with a move penalty.\n"; //
}

static void tp_staff_energy_spawn_explosion(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  THING_DBG(g, v, l, me, "on death, explode");
  TRACE_INDENT();

  const std::initializer_list< bpoint > points = {
      bpoint(-1, -1), bpoint(1, -1), bpoint(0, -1), bpoint(-1, 0), bpoint(1, 0), bpoint(0, 0), bpoint(-1, 1), bpoint(1, 1), bpoint(0, 1),
  };

  auto at = thing_at(g, v, l, me);

  for (auto delta : points) {
    auto p = at + delta;
    THING_DBG(g, v, l, me, "on death, explode %d,%d", p.x, p.y);
    if (! is_oob(p)) {
      THING_DBG(g, v, l, me, "on death, explode %d,%d ok", p.x, p.y);
      if (level_is_obs_to_explosion(g, v, l, p) == nullptr) {
        THING_DBG(g, v, l, me, "on death, explode %d,%d ok2", p.x, p.y);
        if (! level_is_explosion_bool(g, v, l, p)) {
          THING_DBG(g, v, l, me, "on death, explode %d,%d ok3", p.x, p.y);
          (void) thing_spawn(g, v, l, tp_first(is_explosion), p);
        }
      }
    }
  }

  auto *player = thing_player(g);
  if (player != nullptr) {
    if (thing_on_same_level_as_player(g, v, me)) {
      if (thing_vision_can_see_tile(g, v, l, player, at)) {
        topcon(UI_IMPORTANT_FMT_STR "The staff of energy explodes!" UI_RESET_FMT);
      } else {
        topcon(UI_WARN_FMT_STR "You hear a distant explosion!" UI_RESET_FMT);
      }
    } else {
      topcon("You hear a very muffled explosion!");
    }
  }
}

static void tp_staff_energy_on_death(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  THING_DBG(g, v, l, me, "on death");
  TRACE_INDENT();

  auto at = thing_at(g, v, l, me);

  if (level_is_water_shallow_bool(g, v, l, at) || level_is_water_deep_bool(g, v, l, at)) {
    //
    // No explosion
    //
  } else {
    //
    // Boom
    //
    tp_staff_energy_spawn_explosion(g, v, l, me);
  }
}

[[nodiscard]] static auto tp_staff_energy_on_use_weapon_request(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp user) -> Tpp
{
  TRACE();

  Tpp             what {};
  TpSpecialAttack d;

  if (thing_special_attack_get_random(g, v, l, me, nullptr, d)) {
    if (! d.what.empty()) {
      what = tp_find_mand(d.what);
    }
  }

  if (user && thing_is_player(user)) {
    (void) thing_noise_incr(g, v, l, user, THING_NOISE_STAFF);
  }

  return what;
}

[[nodiscard]] static auto tp_staff_energy_get_weapon_list(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::vector< Tpp >
{
  TRACE();

  std::vector< Tpp > out;

  for (auto i : thing_special_attack_get_all(g, v, l, me)) {
    auto tp = tp_find_opt(i.what);
    if (tp) {
      out.push_back(tp);
    }
  }

  return out;
}

[[nodiscard]] auto tp_load_staff_energy() -> bool
{
  TRACE();

  auto *tp   = tp_load("staff_energy"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  thing_description_set(tp, tp_staff_energy_description_get);
  thing_detail_set(tp, tp_staff_energy_detail_get);
  thing_get_weapon_list_set(tp, tp_staff_energy_get_weapon_list);
  thing_on_death_set(tp, tp_staff_energy_on_death);
  thing_on_use_weapon_request_set(tp, tp_staff_energy_on_use_weapon_request);
  tp_charge_count_set(tp, 1000);
  tp_flag_set(tp, is_able_to_be_buffed);
  tp_flag_set(tp, is_able_to_be_buffed); // e.g. to allow holding spell
  tp_flag_set(tp, is_able_to_be_invisible);
  tp_flag_set(tp, is_able_to_be_levitated);
  tp_flag_set(tp, is_able_to_be_teleported);
  tp_flag_set(tp, is_able_to_fall_sound);
  tp_flag_set(tp, is_able_to_fall);
  tp_flag_set(tp, is_animated);
  tp_flag_set(tp, is_auto_wear);
  tp_flag_set(tp, is_blit_centered);
  tp_flag_set(tp, is_blit_hit_outline_w_black_inside);
  tp_flag_set(tp, is_blit_if_has_seen);
  tp_flag_set(tp, is_blit_shown_in_chasms);
  tp_flag_set(tp, is_collectable);
  tp_flag_set(tp, is_collision_circle_small);
  tp_flag_set(tp, is_combustible); // will continue to burn once on light
  tp_flag_set(tp, is_dead_when_discharged);
  tp_flag_set(tp, is_described_cursor);
  tp_flag_set(tp, is_droppable);
  tp_flag_set(tp, is_inventory_item);
  tp_flag_set(tp, is_item);
  tp_flag_set(tp, is_light_flicker);
  tp_flag_set(tp, is_light_source, 2);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_physics_explosion);
  tp_flag_set(tp, is_physics_temperature);
  tp_flag_set(tp, is_physics_trap);
  tp_flag_set(tp, is_physics_water);
  tp_flag_set(tp, is_staff);
  tp_flag_set(tp, is_submergible); // is seen submerged when in water
  tp_flag_set(tp, is_throwable);
  tp_flag_set(tp, is_tick_on_drop);
  tp_flag_set(tp, is_tick_on_strip);
  tp_flag_set(tp, is_tick_on_worn);
  tp_flag_set(tp, is_tickable);
  tp_flag_set(tp, is_treasure);
  tp_flag_set(tp, is_weapon);
  tp_flag_set(tp, is_wood);
  tp_health_set(tp, "1d4+20");
  tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
  tp_light_color_set(tp, "red");
  tp_name_a_or_an_set(tp, "a staff of energy");
  tp_name_apostrophize_set(tp, "staff of energy's");
  tp_name_long_set(tp, "staff of energy");
  tp_name_pluralize_set(tp, "staves of energy");
  tp_name_short_set(tp, "staff of energy");
  tp_priority_set(tp, THING_PRIORITY_OBJECT);
  tp_rarity_set(tp, THING_RARITY_UNCOMMON);
  tp_temperature_burns_at_set(tp, 30);  // celsius
  tp_temperature_damage_at_set(tp, 30); // celsius
  tp_temperature_initial_set(tp, 20);   // celsius
  tp_weight_set(tp, WEIGHT_MEDIUM);     // grams
  tp_z_depth_set(tp, MAP_Z_DEPTH_OBJ);
  // end sort marker1 }

  tp_special_attack_add(tp,
                        TpSpecialAttack {
                            .type = "1",              //
                            .name = "beam weapon",    //
                            .what = "beam_of_energy", //
                        });
  auto delay = 20;

  for (auto frame = 0; frame < 2; frame++) {
    auto *tile = tile_find_mand(name + std::string(".") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);

    tile_ascii_fg_color_set(tile, CYAN);
    tile_ascii_fg_char_set(tile, L')');

    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  return true;
}
