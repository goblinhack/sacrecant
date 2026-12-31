//
// Copyright goblinhack@gmail.com
//

#ifndef MY_THING_HPP
#define MY_THING_HPP

#include "my_bpoint.hpp"
#include "my_color.hpp"
#include "my_dmap.hpp"
#include "my_fov_map.hpp"
#include "my_fpoint.hpp"
#include "my_game_defs.hpp"
#include "my_gl.hpp"
#include "my_spoint.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <string>
#include <vector>

enum { MY_ITERS_MAX = 4 };

//
// NOTE: some places assume 32 bit pairs of things for creating 64 bit hashes
// e.g. thing_collision_handle_done_already
//
using ThingIdPacked = union {
  struct {
    uint32_t val : 32;
  } __attribute__((__packed__)) a;
  struct {
    uint32_t entropy            : THING_ENTROPY_BITS;
    uint32_t per_level_thing_id : THING_PER_LEVEL_THING_ID_BITS;
    uint32_t level_arr_idx      : THING_LEVEL_ID_BITS;
  } __attribute__((__packed__)) b;
  struct {
    uint32_t entropy   : THING_ENTROPY_BITS;
    uint32_t arr_index : THING_ARR_INDEX_BITS;
  } __attribute__((__packed__)) c;
};

//
// Essentially equates to the max number of monsters+light sources per level
//
#define THING_EXT_ID_MAX  (LEVEL_ARR_IDX_MAX * THING_EXT_ID_PER_LEVEL_MAX)  // The size of thing_ext
#define THING_DMAP_ID_MAX (LEVEL_ARR_IDX_MAX * THING_DMAP_ID_PER_LEVEL_MAX) // The size of thing_dmap

#define THING_MOVE_PATH_MAX MAP_WIDTH // Player/monster move paths (max size uint8_t)
#define THING_INVENTORY_MAX 26        // due to a-z keys
#define THING_SPELLBOOK_MAX 20        // due to 0-9 and ^0-^9 keys

#define THING_MINION_MAX   10
#define THING_FOLLOWER_MAX 10
#define THING_ATTACKER_MAX 4

/* begin shell marker1 */
/* shell printf "#define THING_HOOK_MAX " */
/* shell find . -name "*.cpp" | xargs grep "tp_flag_set(tp, is_hook);" | wc -l */
#define THING_HOOK_MAX 32
/* end shell marker1 */

//
// Enough for one beam_weapon weapon or many projectiles.
//
#define THING_MISSILE_MAX (THING_BEAM_WEAPON_TILES_MAX * 3)

enum {
  TEXT_INCLUDE_OWNER   = 1 << 0,
  TEXT_EXCLUDE_DEATH   = 1 << 1,
  TEXT_EXCLUDE_BURNING = 1 << 2,
  TEXT_A_OR_AN         = 1 << 3,
  TEXT_APOSTROPHIZE    = 1 << 4,
  TEXT_PLURALIZE       = 1 << 5,
};

using ThingTextFlags = uint8_t;

//
// Player state
//
#define PLAYER_STATE_ENUM(list_macro)                                                                                                           \
  CLANG_FORMAT_INDENT()                                                    /* dummy line for clang indentation fixup */                         \
  list_macro(PLAYER_STATE_INIT, "INIT"),                                   /* newline */                                                        \
      list_macro(PLAYER_STATE_DEAD, "DEAD"),                               /* newline */                                                        \
      list_macro(PLAYER_STATE_NORMAL, "NORMAL"),                           /* newline */                                                        \
      list_macro(PLAYER_STATE_PATH_REQUESTED, "PATH-REQUESTED"),           /* newline */                                                        \
      list_macro(PLAYER_STATE_MOVE_CONFIRM_REQUESTED, "MOVE-CONFIRM-REQ"), /* newline */                                                        \
      list_macro(PLAYER_STATE_FOLLOWING_PATH, "FOLLOWING-PATH"),           /* newline */

ENUM_DEF_H(PLAYER_STATE_ENUM, PlayerStateType)

//
// Monst state
//
#define MONST_STATE_ENUM(list_macro)                                                                                                            \
  CLANG_FORMAT_INDENT()                           /* dummy line for clang indentation fixup */                                                  \
  list_macro(MONST_STATE_INIT, "INIT"),           /* newline */                                                                                 \
      list_macro(MONST_STATE_DEAD, "DEAD"),       /* newline */                                                                                 \
      list_macro(MONST_STATE_NORMAL, "NORMAL"),   /* newline */                                                                                 \
      list_macro(MONST_STATE_CHASING, "CHASING"), /* newline */                                                                                 \
      list_macro(MONST_STATE_WANDER, "WANDER"),   /* newline */

ENUM_DEF_H(MONST_STATE_ENUM, MonstState)

//
// Spell container
//
using ThingSpell = struct ThingSpell {
  //
  // The spell
  //
  Thingp spell {};
  //
  // Which spell sub option?
  //
  std::string option_name;
  //
  // Where to target the spell
  //
  bpoint target {};
  //
  // Optional
  //
  bool target_set {};
};

//
// Some kind of event that befalls a thing. Usually an attack
//
using ThingEvent = struct ThingEvent {
  //
  // What happened?
  //
  std::string reason;
  //
  // What type of event/attack?
  //
  ThingEventType event_type = THING_EVENT_NONE;
  //
  // How much damage, if this is an attack?
  //
  int damage {};
  //
  // Whodunnit?
  //
  Thingp source = nullptr;
  //
  // Optional, might be set when the thing chooses an attack
  //
  TpSpecialAttack special_attack = {};
  //
  // For casting spells
  //
  ThingSpell spell_info {};
  //
  // Some data we want to pass to the thing on spawn.
  //
  uint8_t missile_index {};
  //
  // Additional attack information
  //
  bool temperature_damage {};
  //
  // For fire that causes heat damage
  //
  bool nested_damage {};
  //
  // Critical hit attack
  //
  bool crit {};
  bool fumble {};
};

//
// Minions
//
using ThingMinion = struct ThingMinion {
  ThingId minion_id;
};

//
// Per mob minions
//
using ThingMinions = struct ThingMinions {
  ThingMinion minion[ THING_MINION_MAX ];
  int8_t      count;
};

//
// Followers
//
using ThingFollower = struct ThingFollower {
  ThingId follower_id;
};

//
// Per leader followers
//
using ThingFollowers = struct ThingFollowers {
  ThingFollower follower[ THING_FOLLOWER_MAX ];
  int8_t        count;
};

//
// Attackers
//
using ThingAttacker = struct ThingAttacker {
  ThingId attacker_id;
};

//
// Who attacked me?
//
using ThingAttackers = struct ThingAttackers {
  ThingAttacker attacker[ THING_ATTACKER_MAX ];
  int8_t        count;
};

//
// Buffs
//
using ThingHook = struct ThingHook {
  ThingId hook_id;
};

//
// Per monster/player hooks
//
using ThingHooks = struct ThingHooks {
  ThingHook hook[ THING_HOOK_MAX ];
  int8_t    count;
};

//
// Missiles
//
using ThingMissile = struct ThingMissile {
  ThingId missile_id;
};

//
// Per monster/player projectiles and beams fired
//
using ThingMissiles = struct ThingMissiles {
  ThingMissile missile[ THING_MISSILE_MAX ];
  int8_t       count;
};

//
// Inventory items
//
using ThingSlot = struct ThingSlot {
  ThingId thing_id;
  //
  // How many of this identical item are there?
  //
  int8_t count;
};

//
// Per thing inventory memory
//
using ThingInventory = struct ThingInventory {
  //
  // This is the max any player or monster can carry
  //
  ThingSlot slots[ THING_INVENTORY_MAX ];
};

//
// Per thing spell memory
//
using ThingSpellBook = struct ThingSpellBook {
  //
  // This is the max any player or monster can carry
  //
  ThingSlot slots[ THING_INVENTORY_MAX ];
};

//
// Per thing dmap memory
//
using ThingDmap = struct ThingDmap {
  uint8_t in_use : 1;
  //
  // Can be per mob memory of the preferred target, usually the player.
  //
  Dmap dmap;
};

//
// Used in monster targeting
//
using ThingTarget = struct ThingTarget {
  //
  // This is what the target *was*. It might have died in the interim.
  //
  ThingId id;
  //
  // This is where the target *was*. It might have moved in the interim.
  //
  bpoint  target_at;
  float   score;
  uint8_t is_set;
  uint8_t is_fleeing;
};

//
// Who attacked me?
//
using ThingClosestAttacker = struct ThingClosestAttacker {
  //
  // The closest attacker
  //
  Thingp attacker {};
  float  attacker_dist {};
  bpoint attacker_at {};
};

using ThingEscape = struct ThingEscape {
  //
  // Higher values are preferred
  //
  float best_distance {};
};

//
// Monster AI control
//
using ThingAi = struct ThingAi {
  bool wander {};
  bool prefer_older {};
  bool prefer_closer {};
  bool prefer_closer_to_leader {};
  //
  // Used in fleeing
  //
  ThingClosestAttacker closest {};
  ThingEscape          escape {};
  bool                 is_fleeing {};
};

//
// Per thing extended memory
//
using ThingExt = struct ThingExt {
  uint8_t in_use : 1;
  //
  // How much noise the thing (player) is generating. Only really used for the player for the noise dmap.
  //
  int8_t _noise;
  //
  // Consider monster (a) threshold 3 and monster (b) threshold 7
  //
  // This is when each monster can detect a sound:
  //
  // source of sound
  //       |
  //       v
  //       @  0  1  2  3  4  5  6  7  8  9
  //                   a  a  a  a  a  a  a
  //                               b  b  b
  //
  int8_t _hearing_threshold;
  //
  // Vision in tiles.
  //
  int8_t _distance_vision;
  //
  // Distance from mob
  //
  int8_t _distance_minion_from_mob_max;
  //
  // Distance from leader
  //
  int8_t _distance_follower_from_leader_max;
  //
  // Jump distance in tiles.
  //
  int8_t _distance_jump;
  //
  // Throw distance in tiles.
  //
  int8_t _distance_throw;
  //
  // Some monsters like to hang back.
  //
  int8_t _distance_avoid_target;
  //
  // Limit the number of attacks in a single tick.
  //
  uint8_t _attack_count_per_tick;
  //
  // How many minions this mob can spawn
  //
  uint8_t _minion_max;
  //
  // How many followers this leader can spawn
  //
  uint8_t _follower_count_max;
  //
  // Spell related
  //
  uint8_t _spell_mana_cost;
  uint8_t _spell_radius;
  uint8_t _spell_radius_max;
  uint8_t _spell_range;
  uint8_t _spell_range_max;
  uint8_t _spell_cost;
  //
  // How many projectiles this thing can spawn
  //
  uint8_t _missile_count_max;
  //
  // How many keys are carried
  //
  uint8_t _keys_carried;
  //
  // Accumulates and holds the amount of time we've been lunging.
  //
  uint8_t _lunge_ms;
  uint8_t _recoil_ms;
  //
  // Where we're lunging
  //
  ThingDirType lunge_dir;
  ThingDirType recoil_dir;
  //
  // Last tile we attacked
  //
  bpoint _attacked_at;
  //
  // What we're chasing currently. Might be the player or some random tile.
  //
  ThingTarget _monst_target;
  //
  // Unused for player.
  //
  MonstState _monst_state;
  //
  // All minions for this mob
  //
  ThingMinions minions;
  //
  // All minions for this mob
  //
  ThingFollowers followers;
  //
  // All minions for this mob
  //
  ThingAttackers attackers;
  //
  // All projectiles currently en-route
  //
  ThingMissiles missiles;
  //
  // All hooks active for this thing
  //
  ThingHooks hooks;
  //
  // What we have ever seen
  //
  FovMap has_seen;
  //
  // What we can currently see
  //
  FovMap can_see;
  //
  // What we're carrying
  //
  ThingInventory inventory;
  //
  // Spells we can cast
  //
  ThingSpellBook spellbook;
  //
  // What weapon, ring etc. worn
  //
  ThingId worn_id[ WORN_TYPE_ENUM_MAX ];
  //
  // For hooks. This is the order of selection.
  //
  uint16_t hook_sort_order;
  //
  // For mobs that pause during spawning
  //
  int16_t _dormant; // can be decremented, so signed is safer
  int16_t _dormant_max;
  //
  // How long to stay dead
  //
  int16_t _ticks_to_stay_dead; // can be decremented, so signed is safer
  int16_t _ticks_to_stay_dead_initial;
  //
  // Stamina of the item.
  //
  int16_t _stamina;
  int16_t _stamina_max;
  //
  // Magical mana for spell casting
  //
  int16_t _mana_max;
  int16_t _mana;
  //
  // Sacrificial points for spell purchase
  //
  int16_t _sac_points;
  //
  // How much score from killing?
  //
  int16_t _score_value;
  //
  // Wand/stave charges
  //
  int16_t _charge_count;
  //
  // Avoid drop carry loops
  //
  uint32_t tick_dropped;
  //
  // If owned, by whom
  //
  ThingId owner_id;
  //
  // If a mob spawned me, whom
  //
  ThingId mob_id;
  //
  // If a follower spawned me, whom
  //
  ThingId leader_id;
  //
  // If fired, by whom
  //
  ThingId fired_by_id;
  //
  // If buffed, attached to who
  //
  ThingId hook_owner_id;
  //
  // For player and mobs
  //
  ThingDmapId dmap_id;
  //
  // Statistics
  //
  uint8_t _stat[ THING_STAT_ENUM_MAX ];
  //
  // Holds the path as we or the monster walk it
  //
  struct {
    bpoint  points[ THING_MOVE_PATH_MAX ];
    uint8_t size      : 7;
    uint8_t confirmed : 1;
  } move_path;
};

//
// Player specific memory
//
using ThingPlayer = struct ThingPlayer {
  //
  // Player score
  //
  uint32_t score;
  //
  // Defeated monster count
  //
  uint32_t defeated[ TP_ID_MAX ];
  //
  // Attacked by monster count
  //
  uint32_t attacked_by[ TP_ID_MAX ];
  //
  // For hiscores
  //
  uint8_t levels_completed;
  //
  // To keep track of powerups
  //
  uint8_t level_completed[ LEVEL_ARR_IDX_MAX ];
  //
  // Used to avoid lighting the same tile multiple times.
  //
  FovMap is_lit;
};

using TpTile = struct TpTile {
  //////////////////////////////////////////////////////////////
  // No c++ types can be used here, to allow easy level replay
  //
  // Why C types only ? For large data structures it is visibly
  // faster to malloc and memset versus default construction.
  //////////////////////////////////////////////////////////////

  uint16_t      tp_id;
  ThingAnimType anim_type;
  AnimIndex     anim_index;
} __attribute__((__packed__));

using Thing = struct Thing {
  //////////////////////////////////////////////////////////////
  // No c++ types can be used here, to allow easy level replay
  //
  // Why C types only ? For large data structures it is visibly
  // faster to malloc and memset versus default construction.
  //////////////////////////////////////////////////////////////

  //////////////////////////////////////////////////////////////
  // Template ID. MUST BE FIRST AS WE memset the Thing after this.
  uint16_t tp_id;
  // Template ID. MUST BE FIRST AS WE memset the Thing after this.
  //////////////////////////////////////////////////////////////

  //
  // Direction
  //
  ThingDirType dir;
  //
  // For event processing. Lower is better. Player is 0
  //
  ThingPriorityType _priority;
  //
  // Idle etc...
  //
  ThingAnimType anim_type;
  //
  // Which level am I on?
  //
  LevelArrIdx level_arr_idx;
  //
  // The current tiles[] index for this object
  //
  AnimIndex anim_index;
  //
  // Decrements each frame. Increments if hit.
  //
  uint8_t _is_hit;
  //
  // Decrements each frame. Increments if hidden.
  //
  uint8_t _is_hidden;
  //
  // Decrements each frame. Resets if still too hot when we reach zero.
  //
  uint8_t _is_hot;
  //
  // Damage can be capped per tick to a limit so we don't kill a player in one go
  //
  uint8_t _damage_this_tick;
  //
  // Used in lava, water etc...
  //
  uint8_t _submerged_pct;
  //
  // Used to only tick things once per loop, even if they move slot
  //
  uint8_t iter[ MY_ITERS_MAX ];
  //
  // Current tile.
  //
  TileIndex tile_index;
  //
  // Move speed, with 100 being player.
  //
  uint16_t _speed;
  //
  // This is the amount move moving (the speed above) we can do per tick.
  //
  // If we are 200 and the player is 100, then we get 2 moves per tick.
  //
  // If we are 50 then we get to move every other tick.
  //
  // Each tick, this amount is incremented by the speed value until it
  // is >= the player's speed. At which point the monst can move.
  //
  int16_t _move_remaining; // can be decremented, so signed is safer
  //
  // Count down until the next animation frame should start
  //
  int16_t anim_ms_remaining; // can be decremented, so signed is safer
  //
  // Temperature in celsius.
  //
  int16_t _temperature; // can be decremented, so signed is safer
  //
  // Lifespan remaining in ticks
  //
  int16_t _lifespan; // can be decremented, so signed is safer
  int16_t _lifespan_initial;
  //
  // How long this thing has lived
  //
  int16_t _age; // can be decremented, so signed is safer
  //
  // Health of the item.
  //
  int16_t _health;
  int16_t _health_max;
  //
  // Accumulates and holds the amount of time we've been falling.
  //
  uint16_t _fall_ms;
  //
  // The current radius of this light source, in pixels. Zero means use the default. This is reduced
  // when the light flickers.
  //
  uint16_t light_radius_in_pixels;
  //
  // Weight in grams. Impacts things like grass being crushed.
  //
  uint32_t _weight;
  //
  // Current game tick this thing has completed
  //
  uint32_t tick;
  //
  // Used to keep track if we have ran the temperature checks yet this tick.
  //
  uint32_t tick_temperature;
  ts_t     tick_temperature_last_change;
  //
  // When this poor thing died.
  //
  uint32_t tick_dead;
  //
  // Avoid fast teleport loops
  // Ensure only one event per tick
  //
  uint32_t tick_event;
  //
  // When this light source last flickered
  //
  ts_t last_flicker;
  //
  // Unique ID with some entropy built in
  //
  ThingId id;
  //
  // If this is a thing that is tied to other things, e.g. a bridge tile then
  // they all share this id; which is the id of the first thing in the group
  //
  ThingId group_id;
  //
  // For player and monsters
  //
  ThingExtId ext_id;
  //
  // Previous map coordinates used for interpolation when moving. Changes when
  // the move finishes.
  //
  bpoint _moving_from;
  //
  // Last location we were pushed onto the map.
  //
  bpoint last_pushed_at;
  //
  // Interpolated coordinates in pixels. This is measured in terms of TILE_WIDTH, TILE_HEIGHT,
  // not literal in screen pixels.
  //
  spoint _curr_pix_at;
  //
  // Angle of movement. Also used when falling.
  //
  f16 angle;
  //
  // Increases per tick and when it reaches 1, allows the thing to move
  //
  float thing_dt; // Cannot use f16 as gcc versus clang sometimes differ in test runs
  //
  // Map coordinates. This is the slot the thing is at when rounded.
  //
  // However some things like missiles can be at fractional positions.
  //
  fpoint _at;
  //
  // Used so often, we cache it
  //
  uint8_t _is_player : 1;
  //
  // Snuffed it.
  //
  uint8_t _is_dead : 1;
  //
  // Completed the game
  //
  uint8_t _is_game_over : 1;
  //
  // Was set fire to.
  //
  uint8_t _is_burning : 1;
  //
  // Snuffed it and is a corpse.
  //
  uint8_t _is_corpse : 1;
  //
  // If a thing has died and leaves no corpse, schedule it to be removed from the game.
  //
  uint8_t _is_scheduled_for_cleanup : 1;
  //
  // Thing is on the level's work list
  //
  uint8_t _is_scheduled_for_worklist : 1;
  //
  // If you've fallen through a chasm twice, more damage.
  //
  uint8_t _is_falling_continues : 1;
  //
  // Zzz
  //
  uint8_t _is_sleeping : 1;
  //
  // For doors, so we do not need keys forever
  //
  uint8_t _is_unlocked : 1;
  //
  // For doors, chests etc...
  //
  uint8_t _is_open : 1;
  //
  // When inside dungeon cleaners
  //
  uint8_t _is_engulfed : 1;
  //
  // E.g. in a spiderweb
  //
  uint8_t _is_ensnared : 1;
  //
  // Is being carried
  //
  uint8_t _is_carried : 1;
  //
  // Is being worn
  //
  uint8_t _is_worn : 1;
  //
  // Pushed onto the map?
  //
  uint8_t _is_on_map : 1;
  //
  // Currently moving between tiles. The thing is already at the destination.
  //
  uint8_t _is_moving : 1;
  //
  // Temporary flag set when a thing is newly spawned.
  //
  uint8_t _is_spawned : 1;
  //
  // Currently teleporting between tiles. The thing is already at the destination.
  //
  uint8_t _is_teleporting : 1;
  //
  // Currently jumping between tiles. The thing is already at the destination.
  //
  uint8_t _is_jumping : 1;
  //
  // Being thrown
  //
  uint8_t _is_thrown            : 1;
  uint8_t _is_thrown_processing : 1;
  //
  // The type of wall
  //
  uint8_t _variant : 5;
};

// begin sort marker1 {
[[nodiscard]] auto astar_solve(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint src, bpoint dst) -> std::vector< bpoint >;
[[nodiscard]] auto level_vision_blocker_at(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at) -> bool;
[[nodiscard]] auto monst_state_to_string(MonstState state) -> std::string;
[[nodiscard]] auto monst_state(Gamep g, Levelsp v, Levelp l, Thingp me) -> MonstState;
[[nodiscard]] auto player_check_if_target_needs_jump_confirm(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto player_check_if_target_needs_move_confirm(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto player_fire(Gamep g, Levelsp v, Levelp l, int dx, int dy, Tpp fire_what = nullptr, bpoint target = bpoint(0, 0)) -> bool;
[[nodiscard]] auto player_jump(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto player_mouse_down(Gamep, Levelsp, Levelp, int x, int y, uint32_t button) -> bool;
[[nodiscard]] auto player_move_request(Gamep g, bool up, bool down, bool left, bool right, bool fire) -> bool;
[[nodiscard]] auto player_move_to_next(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto player_move_to(Gamep g, Levelsp v, Levelp l, bpoint to) -> bool;
[[nodiscard]] auto stat_is_arcana(ThingStatType stat) -> bool;
[[nodiscard]] auto stat_to_mod_string(int val) -> const std::string;
[[nodiscard]] auto stat_to_mod(int val) -> int;
[[nodiscard]] auto stat_to_name_long(ThingStatType stat) -> const std::string;
[[nodiscard]] auto stat_to_name_short(ThingStatType stat) -> const std::string;
[[nodiscard]] auto stat_to_opposing_stat(ThingStatType stat) -> ThingStatType;
[[nodiscard]] auto thing_age_decr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_age_incr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_age_set(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int;
[[nodiscard]] auto thing_age(Thingp t) -> int;
[[nodiscard]] auto thing_alloc(Gamep g, Levelsp v, Levelp l, Tpp tp, bpoint p) -> Thingp;
[[nodiscard]] auto thing_and_tp_get_at_safe(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot, Tpp *out) -> Thingp;
[[nodiscard]] auto thing_and_tp_get_at(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot, Tpp *out) -> Thingp;
[[nodiscard]] auto thing_assess_landing_spot(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_at_no_owner(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint;
[[nodiscard]] auto thing_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint;
[[nodiscard]] auto thing_attack_at(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target, ThingEvent *e = nullptr) -> bool;
[[nodiscard]] auto thing_attack_count_per_tick_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_attack_count_per_tick_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_attack_count_per_tick_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_attack_count_per_tick(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_attack_poison(Gamep g, Levelsp v, Levelp l, Thingp it) -> bool;
[[nodiscard]] auto thing_attack_proximity_check(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target, ThingEvent *e = nullptr) -> bool;
[[nodiscard]] auto thing_attack_thing(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp victim, ThingEvent *e_in = nullptr) -> bool;
[[nodiscard]] auto thing_attacked_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint;
[[nodiscard]] auto thing_attacker_add(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp new_attacker) -> bool;
[[nodiscard]] auto thing_attacker_count_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_auto_wear_try(Gamep g, Levelsp v, Levelp l, Thingp owner, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_beam_weapon_fire_at(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what, bpoint target, fpoint offset = {}) -> bool;
[[nodiscard]] auto thing_beam_weapon_fire_at(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what, fpoint target, fpoint offset = {}) -> bool;
[[nodiscard]] auto thing_can_move_to_ai(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_attempt_by_engulfing(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_attempt_by_opening(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_attempt_by_shoving(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_attempt(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_diagonal_is_blocked(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_can_move_to_possible(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to, bool from_astar = false) -> bool;
[[nodiscard]] auto thing_carry(Gamep g, Levelsp v, Levelp l, Thingp collector, const std::initializer_list< std::string > &items) -> bool;
[[nodiscard]] auto thing_carry(Gamep g, Levelsp v, Levelp l, Thingp collector, const std::vector< Thingp > &items) -> bool;
[[nodiscard]] auto thing_carry(Gamep g, Levelsp v, Levelp l, Thingp collector, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_charge_count_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_charge_count_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_charge_count_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_charge_count(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_close(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp closer) -> bool;
[[nodiscard]] auto thing_collect_key(Gamep g, Levelsp v, Levelp l, Thingp owner, Thingp it) -> bool;
[[nodiscard]] auto thing_collect_spell_stone(Gamep g, Levelsp v, Levelp l, Thingp owner, Thingp it) -> bool;
[[nodiscard]] auto thing_collision_handle_done_already(Gamep g, Levelsp v, Levelp l, Thingp obstacle, Thingp me) -> bool;
[[nodiscard]] auto thing_collision_radius(Thingp t) -> float;
[[nodiscard]] auto thing_corpse_allowed(Gamep g, Levelsp v, Levelp l, Thingp t) -> bool;
[[nodiscard]] auto thing_crit_roll(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_crush(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp crusher) -> bool;
[[nodiscard]] auto thing_damage_calculate(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType event_type) -> int;
[[nodiscard]] auto thing_damage_max(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType event_type) -> int;
[[nodiscard]] auto thing_damage_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_damage_this_tick_decr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_damage_this_tick_incr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_damage_this_tick_set(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int;
[[nodiscard]] auto thing_damage_this_tick(Thingp t) -> int;
[[nodiscard]] auto thing_damage_types(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::vector< ThingEventType >;
[[nodiscard]] auto thing_debug(Gamep g, Levelsp v, Levelp l, Thingp t, uint32_t iter_index) -> bool;
[[nodiscard]] auto thing_dir_from_delta(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> ThingDirType;
[[nodiscard]] auto thing_dir_from_delta(Gamep g, Levelsp v, Levelp l, Thingp me, const fpoint &to) -> ThingDirType;
[[nodiscard]] auto thing_dir_from_delta(Gamep g, Levelsp v, Levelp l, Thingp me, int dx, int dy) -> ThingDirType;
[[nodiscard]] auto thing_distance_avoid_target_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_avoid_target_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_avoid_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_avoid_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_follower_from_leader_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_follower_from_leader_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_jump_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_jump_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_jump_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_jump_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_jump(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_minion_from_mob_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_minion_from_mob_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_throw_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_throw_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_throw_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_throw_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_throw(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_distance_vision_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_vision_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_distance_vision_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_distance_vision(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_dormant_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_dormant_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_dormant_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_dormant_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_dormant_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_dormant_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_dormant_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_dormant(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_drop_all(Gamep g, Levelsp v, Levelp l, Thingp user, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_drop(Gamep g, Levelsp v, Levelp l, Thingp user, Thingp item, ThingEvent &e, bool forced = false) -> bool;
[[nodiscard]] auto thing_eat(Gamep g, Levelsp v, Levelp l, Thingp user, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_engulfer(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_ensnare(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp ensnarer) -> bool;
[[nodiscard]] auto thing_ensnarer(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_find_non_inline(Gamep g, Levelsp v, ThingId id) -> Thingp;
[[nodiscard]] auto thing_fire_at(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp item, Tpp fire_what, const bpoint &target) -> bool;
[[nodiscard]] auto thing_follower_can_move_to_possible(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto thing_follower_choose_target_near_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_follower_choose_target_near_mob(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_follower_count_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_follower_count_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_follower_count_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_follower_count_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_follower_detach_me_from_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_follower_detach_me_from_mob(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_follower_get_leader_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *;
[[nodiscard]] auto thing_follower_get_mob_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *;
[[nodiscard]] auto thing_follower_leader_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_follower_mob_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_follower_top_leader_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_followers_have_same_leader(Gamep g, Levelsp v, Levelp l, Thingp a, Thingp b) -> Thingp;
[[nodiscard]] auto thing_fumble_roll(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_get_at_safe(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot) -> Thingp;
[[nodiscard]] auto thing_get_attacker(Gamep g, Levelsp v, Levelp l, ThingEvent &e) -> Thingp;
[[nodiscard]] auto thing_get_attacker(Gamep g, Levelsp v, Levelp l, Thingp /*attacker*/) -> Thingp;
[[nodiscard]] auto thing_get_direction_grid(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint;
[[nodiscard]] auto thing_get_direction(Gamep g, Levelsp v, Levelp l, Thingp me) -> fpoint;
[[nodiscard]] auto thing_get_direction(ThingDirType dir) -> bpoint;
[[nodiscard]] auto thing_get_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *;
[[nodiscard]] auto thing_get(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot) -> Thingp;
[[nodiscard]] auto thing_health_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_health_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_health_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_health_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_health_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_health_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_health_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_health(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_hearing_threshold_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_hearing_threshold_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_hearing_threshold_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_hearing_threshold(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_hook_add(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what) -> Thingp;
[[nodiscard]] auto thing_hook_detach_all(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_hook_detach_me_from_owner(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_hook_kill_all(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_hook_owner_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_init(Gamep g, Levelsp v, Levelp l, Tpp tp, const bpoint &at) -> Thingp;
[[nodiscard]] auto thing_init(Gamep g, Levelsp v, Levelp l, Tpp tp, const fpoint &real_at) -> Thingp;
[[nodiscard]] auto thing_inventory_add(Gamep g, Levelsp v, Levelp l, Thingp new_item, Thingp owner) -> bool;
[[nodiscard]] auto thing_inventory_get_item_count(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp owner) -> int;
[[nodiscard]] auto thing_inventory_get_item_count(Gamep g, Levelsp v, Levelp l, Thingp owner) -> int;
[[nodiscard]] auto thing_inventory_is_empty(Gamep g, Levelsp v, Levelp l, Thingp owner) -> bool;
[[nodiscard]] auto thing_inventory_item_mergeable(Gamep g, Levelsp v, Levelp l, Thingp a, Thingp b) -> bool;
[[nodiscard]] auto thing_inventory_remove(Gamep g, Levelsp v, Levelp l, Thingp drop_item, Thingp owner) -> bool;
[[nodiscard]] auto thing_invisible(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_be_a_leader(Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_be_buffed(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_be_engulfed(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_be_ensnared(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_be_teleported(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_breathe(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_cast_spells(Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_collect_items(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_collect_keys(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_collect_spell_stones(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_crush_grass(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_drop_all_items_on_death(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_eat_food(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_eat_items(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_eat_treasure(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_engulf(Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_ensnare(Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_fall_normally(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_fall_repeatedly(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_fall_sound(Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_fall(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_fire_weapons(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_flee(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_heal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_jump_attack(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_jump_land_then_pounce(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_jump(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_lunge(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_move_diagonally(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_move(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_open_things(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_recoil(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_resurrect(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_see_invisible(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_see_through_walls(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_shove(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_able_to_teleport_safely(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_throw(Thingp t) -> bool;
[[nodiscard]] auto thing_is_able_to_wear_items(Thingp t) -> bool;
[[nodiscard]] auto thing_is_active_when_carried(Thingp t) -> bool;
[[nodiscard]] auto thing_is_active_when_worn(Thingp t) -> bool;
[[nodiscard]] auto thing_is_always_hit(Thingp t) -> bool;
[[nodiscard]] auto thing_is_always_hot(Thingp me) -> bool;
[[nodiscard]] auto thing_is_amphibious(Thingp t) -> bool;
[[nodiscard]] auto thing_is_animated_can_hflip(Thingp t) -> bool;
[[nodiscard]] auto thing_is_animated_no_dir(Thingp t) -> bool;
[[nodiscard]] auto thing_is_animated_sync_first(Thingp t) -> bool;
[[nodiscard]] auto thing_is_animated(Thingp t) -> bool;
[[nodiscard]] auto thing_is_argusul(Thingp t) -> bool;
[[nodiscard]] auto thing_is_attackable_by_monst(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp victim) -> bool;
[[nodiscard]] auto thing_is_attackable_by_player(Thingp me) -> bool;
[[nodiscard]] auto thing_is_auto_wear(Thingp t) -> bool;
[[nodiscard]] auto thing_is_barrel(Thingp t) -> bool;
[[nodiscard]] auto thing_is_bat_minion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_bat(Thingp t) -> bool;
[[nodiscard]] auto thing_is_beam_weapon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_biome_bogland(Thingp t) -> bool;
[[nodiscard]] auto thing_is_biome_dungeon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_biome_graveyard(Thingp t) -> bool;
[[nodiscard]] auto thing_is_biome_nethervoid(Thingp t) -> bool;
[[nodiscard]] auto thing_is_biome_underhell(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blasted_when_dead(Thingp me) -> bool;
[[nodiscard]] auto thing_is_blit_bg(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_centered(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_flush_per_line(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_hit_outline_w_black_inside(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_hit_outline_w_invis_inside(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_hit_solid_white(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_if_has_seen(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_obscures(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_on_ground(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_outlined(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_per_pixel_lighting(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_shown_in_chasms(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_shown_in_overlay(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_square_outlined(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_when_obscured_faded(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blit_when_obscured_outline(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blocker_engulfed(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_blocker_ensnared(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_blocker_falling(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_blocker_falling(Thingp t) -> bool;
[[nodiscard]] auto thing_is_blocker_movement(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_blocker_teleport(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_blocker_trap_activation(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_boost(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boots(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss1(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss2(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss3(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss4(Thingp t) -> bool;
[[nodiscard]] auto thing_is_boss5(Thingp t) -> bool;
[[nodiscard]] auto thing_is_brazier(Thingp t) -> bool;
[[nodiscard]] auto thing_is_bridge(Thingp t) -> bool;
[[nodiscard]] auto thing_is_broken_on_death(Thingp me) -> bool;
[[nodiscard]] auto thing_is_buff(Thingp t) -> bool;
[[nodiscard]] auto thing_is_burnable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_burning(Thingp me) -> bool;
[[nodiscard]] auto thing_is_cannibal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_carried_unset(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp owner, ThingEvent & /*e*/) -> bool;
[[nodiscard]] auto thing_is_carried(Thingp t) -> bool;
[[nodiscard]] auto thing_is_chasm(Thingp t) -> bool;
[[nodiscard]] auto thing_is_chest(Thingp t) -> bool;
[[nodiscard]] auto thing_is_chocolate(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collectable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_circle_large(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_circle_small(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_detection_enabled(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_hit_all_on_tile(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_hit_first_on_tile(Thingp t) -> bool;
[[nodiscard]] auto thing_is_collision_square(Thingp t) -> bool;
[[nodiscard]] auto thing_is_combustible(Thingp t) -> bool;
[[nodiscard]] auto thing_is_corpse_on_death(Thingp t) -> bool;
[[nodiscard]] auto thing_is_corpse(Thingp t) -> bool;
[[nodiscard]] auto thing_is_critical_to_dungeon_design(Thingp t) -> bool;
[[nodiscard]] auto thing_is_critical_to_gameplay(Thingp t) -> bool;
[[nodiscard]] auto thing_is_crushable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_cursed(Thingp t) -> bool;
[[nodiscard]] auto thing_is_cursor_path_hazard(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_cursor_path_jump_over(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_cursor_path_none(Thingp t) -> bool;
[[nodiscard]] auto thing_is_cursor_path_warning(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_cursor_path(Thingp t) -> bool;
[[nodiscard]] auto thing_is_cursor(Thingp t) -> bool;
[[nodiscard]] auto thing_is_damage_capped(Thingp t) -> bool;
[[nodiscard]] auto thing_is_dead_on_collision(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dead_on_falling(Thingp t) -> bool;
[[nodiscard]] auto thing_is_dead_on_shoving(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dead_when_discharged(Thingp me) -> bool;
[[nodiscard]] auto thing_is_debuff(Thingp t) -> bool;
[[nodiscard]] auto thing_is_described_cursor(Thingp t) -> bool;
[[nodiscard]] auto thing_is_described_when_killed(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_bl(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_br(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_down(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_left(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_right(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_tl(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_tr(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dir_up(Thingp me) -> bool;
[[nodiscard]] auto thing_is_dmap(Gamep g, Levelsp v, Levelp l, Thingp t) -> bool;
[[nodiscard]] auto thing_is_door_locked(Thingp t) -> bool;
[[nodiscard]] auto thing_is_door_secret(Thingp t) -> bool;
[[nodiscard]] auto thing_is_door_unlocked(Thingp t) -> bool;
[[nodiscard]] auto thing_is_droppable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_dumb_ai(Thingp t) -> bool;
[[nodiscard]] auto thing_is_dungeon_entrance(Thingp t) -> bool;
[[nodiscard]] auto thing_is_edible(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_attack(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_blood(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_enthrall(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_holding(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_orange_explosion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_protection(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_ripple(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_sparks(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_teleport(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect_white_explosion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_effect(Thingp t) -> bool;
[[nodiscard]] auto thing_is_engulfed_try_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_ensnared_try_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_enthralled(Thingp t) -> bool;
[[nodiscard]] auto thing_is_entrance(Thingp t) -> bool;
[[nodiscard]] auto thing_is_ethereal(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_exit_closed(Thingp t) -> bool;
[[nodiscard]] auto thing_is_exit(Thingp t) -> bool;
[[nodiscard]] auto thing_is_explosion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_extinguished_on_death(Thingp me) -> bool;
[[nodiscard]] auto thing_is_falling_continues(Thingp me) -> bool;
[[nodiscard]] auto thing_is_falling_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_is_fire_magical(Thingp t) -> bool;
[[nodiscard]] auto thing_is_fire_normal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_fire_spready(Thingp t) -> bool;
[[nodiscard]] auto thing_is_fish(Thingp t) -> bool;
[[nodiscard]] auto thing_is_flammable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_flat(Thingp t) -> bool;
[[nodiscard]] auto thing_is_flying(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_follower(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_fungus(Thingp t) -> bool;
[[nodiscard]] auto thing_is_game_over(Thingp player) -> bool;
[[nodiscard]] auto thing_is_gas_death(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gas_explosive(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gas_life(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gas(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gaseous(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gelatinous(Thingp t) -> bool;
[[nodiscard]] auto thing_is_glass(Thingp t) -> bool;
[[nodiscard]] auto thing_is_gold(Thingp t) -> bool;
[[nodiscard]] auto thing_is_grass(Thingp t) -> bool;
[[nodiscard]] auto thing_is_grouped_thing(Thingp t) -> bool;
[[nodiscard]] auto thing_is_haunt(Thingp t) -> bool;
[[nodiscard]] auto thing_is_hit_decr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_is_hit_incr(Gamep g, Levelsp v, Levelp l, Thingp t, int val = 1) -> int;
[[nodiscard]] auto thing_is_hook(Thingp t) -> bool;
[[nodiscard]] auto thing_is_hot_check(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_immune_to(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType val) -> bool;
[[nodiscard]] auto thing_is_indestructible(Thingp t) -> bool;
[[nodiscard]] auto thing_is_insectoid(Thingp t) -> bool;
[[nodiscard]] auto thing_is_intelligent(Thingp t) -> bool;
[[nodiscard]] auto thing_is_internal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_inventory_item(Thingp t) -> bool;
[[nodiscard]] auto thing_is_invisible(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_item_mergeable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_item(Thingp t) -> bool;
[[nodiscard]] auto thing_is_key(Thingp t) -> bool;
[[nodiscard]] auto thing_is_kobalos(Thingp t) -> bool;
[[nodiscard]] auto thing_is_leader_kill_all_on_death(Thingp t) -> bool;
[[nodiscard]] auto thing_is_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_leather(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_boss_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_closed_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_curr_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_final_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_locked_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_next_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_open_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_select_bg(Thingp t) -> bool;
[[nodiscard]] auto thing_is_level_treasure_icon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_levitating(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_light_flicker(Thingp t) -> bool;
[[nodiscard]] auto thing_is_loggable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_lucky(Thingp t) -> bool;
[[nodiscard]] auto thing_is_magic_wall(Thingp t) -> bool;
[[nodiscard]] auto thing_is_mantisman(Thingp t) -> bool;
[[nodiscard]] auto thing_is_meat_eater(Thingp t) -> bool;
[[nodiscard]] auto thing_is_meat(Thingp t) -> bool;
[[nodiscard]] auto thing_is_meltable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_memory_ext(Thingp t) -> bool;
[[nodiscard]] auto thing_is_metal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_minion(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_mob_kill_all_on_death(Thingp me) -> bool;
[[nodiscard]] auto thing_is_mob(Thingp t) -> bool;
[[nodiscard]] auto thing_is_mob1(Thingp t) -> bool;
[[nodiscard]] auto thing_is_mob2(Thingp t) -> bool;
[[nodiscard]] auto thing_is_monst_overlap_allowed(Thingp t) -> bool;
[[nodiscard]] auto thing_is_monst(Thingp me) -> bool;
[[nodiscard]] auto thing_is_monst1(Thingp me) -> bool;
[[nodiscard]] auto thing_is_monst2(Thingp me) -> bool;
[[nodiscard]] auto thing_is_multi_tile(Thingp t) -> bool;
[[nodiscard]] auto thing_is_myopic(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_needs_move_confirm(Thingp me) -> bool;
[[nodiscard]] auto thing_is_noisy(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_beam(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_cursor_path(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst = nullptr) -> bool;
[[nodiscard]] auto thing_is_obs_to_ethereal(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_explosion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_falling_onto(Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_fire(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_gas(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_hearing(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_onto(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_onto(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_out_of(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_out_of(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_over(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool;
[[nodiscard]] auto thing_is_obs_to_jumping_over(Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_movement(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst = nullptr) -> bool;
[[nodiscard]] auto thing_is_obs_to_paths(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst = nullptr) -> bool;
[[nodiscard]] auto thing_is_obs_to_spawning(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_teleporting_onto(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_obs_to_throwing_onto(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_throwing_over(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_to_wall_walker(Thingp t) -> bool;
[[nodiscard]] auto thing_is_obs_when_dead(Thingp me) -> bool;
[[nodiscard]] auto thing_is_obsidian(Thingp t) -> bool;
[[nodiscard]] auto thing_is_on_map(Thingp t) -> bool;
[[nodiscard]] auto thing_is_one_per_tile(Thingp t) -> bool;
[[nodiscard]] auto thing_is_open_try_set(Gamep g, Levelsp v, Levelp l, Thingp t, Thingp opener, bool val = true) -> bool;
[[nodiscard]] auto thing_is_open_try_unset(Gamep g, Levelsp v, Levelp l, Thingp t, Thingp closer) -> bool;
[[nodiscard]] auto thing_is_openable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_phantom(Thingp t) -> bool;
[[nodiscard]] auto thing_is_physics_explosion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_physics_trap(Thingp t) -> bool;
[[nodiscard]] auto thing_is_physics_water(Thingp t) -> bool;
[[nodiscard]] auto thing_is_pillar(Thingp t) -> bool;
[[nodiscard]] auto thing_is_plant(Thingp t) -> bool;
[[nodiscard]] auto thing_is_potion(Thingp t) -> bool;
[[nodiscard]] auto thing_is_projectile(Thingp t) -> bool;
[[nodiscard]] auto thing_is_prone_to(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType val) -> bool;
[[nodiscard]] auto thing_is_removable_on_err(Thingp me) -> bool;
[[nodiscard]] auto thing_is_removable_when_dead_on_err(Thingp me) -> bool;
[[nodiscard]] auto thing_is_resistant_to(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType val) -> bool;
[[nodiscard]] auto thing_is_ring(Thingp t) -> bool;
[[nodiscard]] auto thing_is_rock(Thingp t) -> bool;
[[nodiscard]] auto thing_is_rubble(Thingp t) -> bool;
[[nodiscard]] auto thing_is_sacrifice(Thingp t) -> bool;
[[nodiscard]] auto thing_is_scheduled_for_cleanup(Thingp me) -> bool;
[[nodiscard]] auto thing_is_scheduled_for_worklist(Thingp me) -> bool;
[[nodiscard]] auto thing_is_shovable(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_shown_health(Thingp me) -> bool;
[[nodiscard]] auto thing_is_shown_noise(Thingp t) -> bool;
[[nodiscard]] auto thing_is_shown_spell_radius(Thingp me) -> bool;
[[nodiscard]] auto thing_is_shown_stamina(Thingp me) -> bool;
[[nodiscard]] auto thing_is_skeleton(Thingp t) -> bool;
[[nodiscard]] auto thing_is_skullferno(Thingp t) -> bool;
[[nodiscard]] auto thing_is_sleeping(Thingp me) -> bool;
[[nodiscard]] auto thing_is_slime(Thingp t) -> bool;
[[nodiscard]] auto thing_is_smoke(Thingp t) -> bool;
[[nodiscard]] auto thing_is_soft_landing(Thingp t) -> bool;
[[nodiscard]] auto thing_is_spell_stone(Thingp t) -> bool;
[[nodiscard]] auto thing_is_spell(Thingp me) -> bool;
[[nodiscard]] auto thing_is_spider_baby(Thingp t) -> bool;
[[nodiscard]] auto thing_is_spider_giant(Thingp t) -> bool;
[[nodiscard]] auto thing_is_spider(Thingp t) -> bool;
[[nodiscard]] auto thing_is_spiderweb(Thingp t) -> bool;
[[nodiscard]] auto thing_is_staff(Thingp t) -> bool;
[[nodiscard]] auto thing_is_stealthy(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_steam(Thingp t) -> bool;
[[nodiscard]] auto thing_is_stone(Thingp t) -> bool;
[[nodiscard]] auto thing_is_submerged(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_submergible(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_teleport_hazard(Thingp t) -> bool;
[[nodiscard]] auto thing_is_teleport(Thingp me) -> bool;
[[nodiscard]] auto thing_is_teleporting(Thingp me) -> bool;
[[nodiscard]] auto thing_is_temple(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tentacle(Thingp t) -> bool;
[[nodiscard]] auto thing_is_throwable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_end_delay(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_on_drop(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_on_eaten(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_on_strip(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_on_use(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tick_on_worn(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tickable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tiled(Thingp t) -> bool;
[[nodiscard]] auto thing_is_tireless(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_transfers_immunity(Thingp t) -> bool;
[[nodiscard]] auto thing_is_trap(Thingp t) -> bool;
[[nodiscard]] auto thing_is_treasure(Thingp t) -> bool;
[[nodiscard]] auto thing_is_undead(Thingp me) -> bool;
[[nodiscard]] auto thing_is_unlocked(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unlucky(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused1(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused10(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused11(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused12(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused13(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused14(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused15(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused16(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused17(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused18(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused183(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused19(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused2(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused20(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused21(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused22(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused23(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused24(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused25(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused26(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused27(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused28(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused29(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused3(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused30(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused31(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused32(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused33(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused34(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused35(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused36(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused37(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused38(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused39(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused4(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused40(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused41(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused42(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused43(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused44(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused45(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused46(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused47(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused48(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused49(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused5(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused50(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused51(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused52(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused53(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused54(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused55(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused56(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused57(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused58(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused59(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused6(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused60(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused61(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused62(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused63(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused64(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused65(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused66(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused67(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused68(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused69(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused7(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused70(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused71(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused72(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused73(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused74(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused75(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused76(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused77(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused8(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused83(Thingp t) -> bool;
[[nodiscard]] auto thing_is_unused9(Thingp t) -> bool;
[[nodiscard]] auto thing_is_upgradable(Gamep g, Levelsp v, Levelp l, Thingp me, TpSpellUpgrade u) -> bool;
[[nodiscard]] auto thing_is_upgradable(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_usable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_vault(Thingp t) -> bool;
[[nodiscard]] auto thing_is_venomous(Thingp t) -> bool;
[[nodiscard]] auto thing_is_vision_180_degrees(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_vision_360_degrees(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_wait_on_anim(Thingp t) -> bool;
[[nodiscard]] auto thing_is_wait_on_dead_anim(Thingp me) -> bool;
[[nodiscard]] auto thing_is_wall_walker_pass_through(Thingp t) -> bool;
[[nodiscard]] auto thing_is_wall_walker(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_wand(Thingp t) -> bool;
[[nodiscard]] auto thing_is_water_bound(Thingp t) -> bool;
[[nodiscard]] auto thing_is_water_common(Thingp t) -> bool;
[[nodiscard]] auto thing_is_water_deep(Thingp t) -> bool;
[[nodiscard]] auto thing_is_water_dweller(Thingp t) -> bool;
[[nodiscard]] auto thing_is_weapon(Thingp t) -> bool;
[[nodiscard]] auto thing_is_weaponless_on_spawn(Thingp t) -> bool;
[[nodiscard]] auto thing_is_wearable(Thingp t) -> bool;
[[nodiscard]] auto thing_is_wood(Thingp t) -> bool;
[[nodiscard]] auto thing_is_wooden_leg(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_is_worn_try_set(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp owner, bool val = true) -> bool;
[[nodiscard]] auto thing_is_worn_try_unset(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp owner) -> bool;
[[nodiscard]] auto thing_is_worn(Thingp t) -> bool;
[[nodiscard]] auto thing_jump_attack_pct_chance(Thingp me) -> int;
[[nodiscard]] auto thing_jump_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint orig_target, bpoint to, bool warn = true) -> bool;
[[nodiscard]] auto thing_jump_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to, bool warn = true) -> bool;
[[nodiscard]] auto thing_keys_carried_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_keys_carried_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_keys_carried_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_keys_carried(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_leader_adopt(Gamep g, Levelsp v, Levelp l, Thingp leader, Thingp new_follower) -> bool;
[[nodiscard]] auto thing_leader_detach_all(Gamep g, Levelsp v, Levelp l, Thingp leader) -> bool;
[[nodiscard]] auto thing_leader_detach_follower(Gamep g, Levelsp v, Levelp l, Thingp leader, Thingp follower) -> bool;
[[nodiscard]] auto thing_leader_follower_count_get(Gamep g, Levelsp v, Levelp l, Thingp leader) -> int;
[[nodiscard]] auto thing_leader_kill_all_followers(Gamep g, Levelsp v, Levelp l, Thingp leader, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_leader_spawn_a_follower_at(Gamep g, Levelsp v, Levelp l, Thingp leader, Tpp tp_follower, const bpoint &at) -> Thingp;
[[nodiscard]] auto thing_leader_spawn_a_follower(Gamep g, Levelsp v, Levelp l, Thingp leader, Tpp tp_follower) -> Thingp;
[[nodiscard]] auto thing_level(Gamep g, Levelsp v, Thingp t) -> Levelp;
[[nodiscard]] auto thing_levitate(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_lifespan_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_lifespan_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_lifespan_initial_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_lifespan_initial_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_lifespan_initial_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_lifespan_initial(Thingp me) -> int;
[[nodiscard]] auto thing_lifespan_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_lifespan(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_lunge(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto thing_mana_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_mana_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_mana_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_mana_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_mana_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_mana_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_mana_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_mana(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_melee(Thingp t) -> int;
[[nodiscard]] auto thing_minion_can_move_to_possible(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto thing_minion_choose_target_near_mob(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_minion_detach_me_from_mob(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_minion_get_mob_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *;
[[nodiscard]] auto thing_minion_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_minion_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_minion_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_minion_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_minion_mob_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_missile_count_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_missile_count_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_missile_count_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_missile_count_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_missile_detach_all_fired(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_missile_detach_me_from_firer(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_missile_fired_by_count_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_missile_fired_by_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_missile_get_delta_from_dt(Gamep g, Levelsp v, Levelp l, Thingp me, float dt) -> fpoint;
[[nodiscard]] auto thing_missile_get_direction(Gamep g, Levelsp v, Levelp l, Thingp me) -> fpoint;
[[nodiscard]] auto thing_mob_detach_all(Gamep g, Levelsp v, Levelp l, Thingp mob) -> bool;
[[nodiscard]] auto thing_mob_detach_minion(Gamep g, Levelsp v, Levelp l, Thingp mob, Thingp minion) -> bool;
[[nodiscard]] auto thing_mob_kill_all_minions(Gamep g, Levelsp v, Levelp l, Thingp mob, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_mob_minion_count_get(Gamep g, Levelsp v, Levelp l, Thingp mob) -> int;
[[nodiscard]] auto thing_mob_spawn_a_minion_at(Gamep g, Levelsp v, Levelp l, Thingp mob, Tpp tp_minion, const bpoint &at) -> Thingp;
[[nodiscard]] auto thing_mob_spawn_a_minion(Gamep g, Levelsp v, Levelp l, Thingp mob, Tpp tp_minion) -> Thingp;
[[nodiscard]] auto thing_monst_ai_assess_tile(Gamep g, Levelsp v, Levelp l, Thingp me, ThingTarget &target, ThingAi &opt) -> bool;
[[nodiscard]] auto thing_monst_ai_target_find(Gamep g, Levelsp v, Levelp l, Thingp me, ThingAi &opt) -> bool;
[[nodiscard]] auto thing_monst_move_try(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_monst_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> ThingTarget;
[[nodiscard]] auto thing_move_path_apply(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool;
[[nodiscard]] auto thing_move_path_confirmed(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool;
[[nodiscard]] auto thing_move_path_identical(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool;
[[nodiscard]] auto thing_move_path_peek(Gamep g, Levelsp v, Levelp l, Thingp me, bool &move_confirmed, bpoint &out) -> bool;
[[nodiscard]] auto thing_move_path_peek(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool;
[[nodiscard]] auto thing_move_path_pop(Gamep g, Levelsp v, Levelp l, Thingp me, bool &move_confirmed, bpoint &out) -> bool;
[[nodiscard]] auto thing_move_path_pop(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool;
[[nodiscard]] auto thing_move_path_size(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_move_path_target(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool;
[[nodiscard]] auto thing_move_remaining_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_move_remaining_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_move_remaining_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_move_remaining(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_move_to_next(Gamep, Levelsp, Levelp, Thingp) -> bool;
[[nodiscard]] auto thing_move_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_moving_from(Thingp me) -> bpoint;
[[nodiscard]] auto thing_name_a_or_an(Thingp t) -> std::string;
[[nodiscard]] auto thing_name_a_or_an(Thingp, ThingTextFlags) -> std::string;
[[nodiscard]] auto thing_name_apostrophize_the(Gamep g, Levelsp v, Levelp l, Thingp t) -> std::string;
[[nodiscard]] auto thing_name_apostrophize_The(Gamep g, Levelsp v, Levelp l, Thingp t) -> std::string;
[[nodiscard]] auto thing_name_apostrophize(Gamep g, Levelsp v, Levelp l, Thingp t) -> std::string;
[[nodiscard]] auto thing_name_long_the(Gamep g, Levelsp v, Levelp l, Thingp t, ThingTextFlags flags = 0) -> std::string;
[[nodiscard]] auto thing_name_long_The(Gamep g, Levelsp v, Levelp l, Thingp t, ThingTextFlags flags = 0) -> std::string;
[[nodiscard]] auto thing_name_long(Gamep g, Levelsp v, Levelp l, Thingp t, ThingTextFlags flags = 0) -> std::string;
[[nodiscard]] auto thing_name_pluralize_the(Gamep g, Levelsp v, Levelp l, Thingp t) -> std::string;
[[nodiscard]] auto thing_name_pluralize(Gamep g, Levelsp v, Levelp l, Thingp t) -> std::string;
[[nodiscard]] auto thing_name_short_the(Gamep g, Levelsp v, Levelp l, Thingp t, ThingTextFlags flags = 0) -> std::string;
[[nodiscard]] auto thing_name_short(Gamep g, Levelsp v, Levelp l, Thingp t, ThingTextFlags flags = 0) -> std::string;
[[nodiscard]] auto thing_noise_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_noise_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_noise_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_noise(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_on_same_level_as_player(Gamep g, Levelsp v, Thingp t) -> bool;
[[nodiscard]] auto thing_open(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp opener) -> bool;
[[nodiscard]] auto thing_owner_of(Gamep g, Levelsp v, Levelp l, Thingp t) -> Thingp;
[[nodiscard]] auto thing_owner(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp;
[[nodiscard]] auto thing_path_cost(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &path) -> int;
[[nodiscard]] auto thing_player_level(Gamep g) -> Levelp;
[[nodiscard]] auto thing_player_mouse_down(Gamep g, Levelsp v, Levelp l, int x, int y, uint32_t button) -> bool;
[[nodiscard]] auto thing_player_spawn(Gamep g, Levelsp v, Levelp l, Tpp tp, bpoint at) -> bool;
[[nodiscard]] auto thing_player_struct(Gamep g) -> ThingPlayerp;
[[nodiscard]] auto thing_player(Gamep g) -> Thingp;
[[nodiscard]] auto thing_pop_additional(Gamep g, Levelsp v, Levelp l, Thingp t, bpoint at) -> bool;
[[nodiscard]] auto thing_pop(Gamep g, Levelsp v, Thingp t) -> bool;
[[nodiscard]] auto thing_priority_set(Gamep g, Levelsp v, Levelp l, Thingp t, ThingPriorityType val) -> ThingPriorityType;
[[nodiscard]] auto thing_priority(Thingp t) -> ThingPriorityType;
[[nodiscard]] auto thing_proj_launch_at(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what, bpoint target, fpoint offset = {}) -> bool;
[[nodiscard]] auto thing_proj_launch_at(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what, fpoint target, fpoint offset = {}) -> bool;
[[nodiscard]] auto thing_push_additional(Gamep g, Levelsp v, Levelp l, Thingp t, bpoint at) -> bool;
[[nodiscard]] auto thing_push(Gamep g, Levelsp v, Levelp l, Thingp t) -> bool;
[[nodiscard]] auto thing_real_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> fpoint;
[[nodiscard]] auto thing_recoil(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool;
[[nodiscard]] auto thing_resurrect(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_sac_points_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_sac_points_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_sac_points_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_sac_points(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_score_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_score_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_score_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_score_value_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_score_value_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_score_value_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_score_value(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_score(Gamep g, Thingp me) -> int;
[[nodiscard]] auto thing_shove_handle(Gamep g, Levelsp v, Levelp l, Thingp shover, bpoint at) -> bool;
[[nodiscard]] auto thing_shove_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_spawn_missile(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp tp_projectile, ThingEvent *e = {}) -> Thingp;
[[nodiscard]] auto thing_spawn_missile(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp what, fpoint target, ThingEvent *e = {}) -> Thingp;
[[nodiscard]] auto thing_spawn(Gamep g, Levelsp v, Levelp l, Tpp tp, const bpoint &at, ThingEvent * /*e*/ = {}) -> Thingp;
[[nodiscard]] auto thing_spawn(Gamep g, Levelsp v, Levelp l, Tpp tp, const fpoint &at, ThingEvent * /*e*/ = {}) -> Thingp;
[[nodiscard]] auto thing_spawn(Gamep g, Levelsp v, Levelp l, Tpp tp, Thingp spawner, ThingEvent * /*e*/ = {}) -> Thingp;
[[nodiscard]] auto thing_special_attack_get_all(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::vector< TpSpecialAttack >;
[[nodiscard]] auto thing_special_attack_get_random(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp it, TpSpecialAttack &out) -> bool;
[[nodiscard]] auto thing_speed_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_speed_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_speed_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_speed(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_arcana(Gamep g, Levelsp v, Levelp l, Thingp me) -> ThingStatType;
[[nodiscard]] auto thing_spell_cast_target(Gamep g, Levelsp v, Levelp l, ThingEventp e) -> bool;
[[nodiscard]] auto thing_spell_cast(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, const std::string &option_name = "") -> bool;
[[nodiscard]] auto thing_spell_cost_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_cost_for(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user) -> int;
[[nodiscard]] auto thing_spell_cost_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_cost_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_cost(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_mana_cost_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_mana_cost_for(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user) -> int;
[[nodiscard]] auto thing_spell_mana_cost_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_mana_cost_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_mana_cost(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_radius_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_radius_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_radius_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_radius_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_radius_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_radius_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_radius_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_radius(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_range_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_range_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_range_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_range_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_spell_range_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_range_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spell_range_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_spell_range(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_spellbook_add(Gamep g, Levelsp v, Levelp l, Thingp new_spell, Thingp owner) -> bool;
[[nodiscard]] auto thing_spellbook_get_spell_count(Gamep g, Levelsp v, Levelp l, Thingp owner) -> int;
[[nodiscard]] auto thing_spellbook_get_spell_count(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp owner) -> int;
[[nodiscard]] auto thing_spellbook_get_spell_n(Gamep g, Levelsp v, Levelp l, Thingp owner, int index) -> Thingp;
[[nodiscard]] auto thing_spellbook_is_empty(Gamep g, Levelsp v, Levelp l, Thingp owner) -> bool;
[[nodiscard]] auto thing_spellbook_is_learned_spell(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp owner) -> bool;
[[nodiscard]] auto thing_spellbook_remove(Gamep g, Levelsp v, Levelp l, Thingp drop_spell, Thingp owner) -> bool;
[[nodiscard]] auto thing_stamina_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_stamina_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_stamina_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_stamina_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_stamina_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_stamina_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_stamina_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_stamina(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_stat_long_string(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat) -> std::string;
[[nodiscard]] auto thing_stat_mod_string(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat) -> std::string;
[[nodiscard]] auto thing_stat_mod(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat) -> int;
[[nodiscard]] auto thing_stat_set(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat, uint8_t val) -> uint8_t;
[[nodiscard]] auto thing_stat_string(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat) -> std::string;
[[nodiscard]] auto thing_stat_success(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat, int target_roll, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_stat_success(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat, int target_roll) -> bool;
[[nodiscard]] auto thing_stat(Gamep g, Levelsp v, Levelp l, Thingp me, ThingStatType stat) -> int;
[[nodiscard]] auto thing_strip_item(Gamep g, Levelsp v, Levelp l, Thingp owner, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_strip_slot(Gamep g, Levelsp v, Levelp l, Thingp me, WornType w, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_submerged_pct_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_submerged_pct_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_submerged_pct_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_teleport_handle(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_teleport_random(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool;
[[nodiscard]] auto thing_temperature_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_temperature_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_temperature_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_temperature(Thingp me) -> int;
[[nodiscard]] auto thing_throw_to(Gamep g, Levelsp v, Levelp l, Thingp thrower, Thingp item, bpoint to) -> bool;
[[nodiscard]] auto thing_ticks_to_stay_dead_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_initial_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_initial_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val = 1) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_initial_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_initial(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int;
[[nodiscard]] auto thing_ticks_to_stay_dead(Gamep g, Levelsp v, Levelp l, Thingp me) -> int;
[[nodiscard]] auto thing_unengulf(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp engulfer) -> bool;
[[nodiscard]] auto thing_unensnare(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp ensnarer) -> bool;
[[nodiscard]] auto thing_use(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_variant_set(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int;
[[nodiscard]] auto thing_variant(Thingp t) -> int;
[[nodiscard]] auto thing_vision_blocker(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp it) -> bool;
[[nodiscard]] auto thing_vision_can_hear_tile(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint p) -> bool;
[[nodiscard]] auto thing_vision_can_see_tile(Gamep g, Levelsp v, Levelp l, Thingp t, bpoint p) -> bool;
[[nodiscard]] auto thing_warp_to(Gamep g, Levelsp v, Levelp new_level, Thingp me, bpoint to) -> bool;
[[nodiscard]] auto thing_wear_item(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp item, ThingEvent &e, WornType) -> bool;
[[nodiscard]] auto thing_wear_item(Gamep g, Levelsp v, Levelp l, Thingp owner, Thingp item, ThingEvent &e) -> bool;
[[nodiscard]] auto thing_weight_set(Gamep g, Levelsp v, Levelp l, Thingp t, uint32_t val) -> int;
[[nodiscard]] auto thing_weight(Thingp t) -> int;
[[nodiscard]] auto thing_worn_get(Gamep g, Levelsp v, Levelp l, Thingp owner, WornType /*w*/) -> Thingp;
[[nodiscard]] auto to_death_reason_string(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e) -> std::string;
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, const ThingTarget &s) -> std::string;
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, ThingEvent &e) -> std::string;
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, ThingId me) -> std::string;
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string;
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Thingp me) -> std::string;
[[nodiscard]] auto tp_damage_types(Tpp tp) -> std::vector< ThingEventType >;
[[nodiscard]] auto tp_vision_blocker(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp it) -> bool;
[[nodiscard]] auto wid_get_thing_context(Gamep g, Levelsp v, Widp w, int which) -> Thingp;
[[nodiscard]] auto wid_get_tp_context(Gamep g, Widp w, int which) -> Tpp;
[[nodiscard]] auto wid_thing_info_detail(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_thing_info_immunity(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent, int width) -> bool;
[[nodiscard]] auto wid_thing_info_keys(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_thing_info_name(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_thing_info_resistance(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent, int width) -> bool;
[[nodiscard]] auto wid_thing_info_score(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_thing_info_special_damage(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_thing_info_spell_radius_bar(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp tp, WidPopup *parent, int width) -> bool;
[[nodiscard]] auto wid_thing_info_stamina_bar(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp tp, WidPopup *parent, int width) -> bool;
[[nodiscard]] auto wid_tp_info_damage(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
[[nodiscard]] auto wid_tp_info_icon(Gamep g, Tpp me, WidPopup *parent) -> bool;
[[nodiscard]] auto wid_tp_info_special_attacks(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
[[nodiscard]] auto wid_tp_info_spell_cost(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
[[nodiscard]] auto wid_tp_info_spell_mana_cost(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
[[nodiscard]] auto wid_tp_info_spell_options(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
[[nodiscard]] auto wid_tp_info_spell_upgrades(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width, bool title_allowed) -> bool;
// end sort marker1 }

[[nodiscard]] auto thing_is_carried_set(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp owner, ThingEvent & /*e*/, bool val, bool force)
    -> bool;

[[nodiscard]] auto thing_monst_ai_solve(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at, const bpoint &target)
    -> std::vector< bpoint >;

[[nodiscard]] auto thing_monst_ai_get_attack_cands(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target, ThingAi &opt,
                                                   ThingEvent *e = nullptr) -> std::vector< ThingTarget >;

// begin sort marker2 {
auto level_vision_calculate_all(Gamep g, Levelsp v, Levelp l) -> void;
auto monst_state_change(Gamep g, Levelsp v, Levelp l, Thingp me, MonstState new_state) -> void;
auto player_collision_handle(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto player_fell(Gamep g, Levelsp v, Levelp l, Levelp next_level, Thingp me) -> void;
auto player_map_center(Gamep, Levelsp, Levelp) -> void;
auto player_move_accum(Gamep g, Levelsp v, Levelp l, bool up, bool down, bool left, bool right, bool fire) -> void;
auto player_move_requests_reset(Gamep g, Levelsp v) -> void;
auto player_reached_entrance_do(Gamep g, Levelsp v, Levelp l) -> void;
auto player_reached_entrance(Gamep g, Levelsp v, Levelp l) -> void;
auto player_reached_exit_do(Gamep g, Levelsp v, Levelp l) -> void;
auto player_reached_exit(Gamep g, Levelsp v, Levelp l, Thingp player) -> void;
auto player_reached_temple_do(Gamep g, Levelsp v, Levelp l) -> void;
auto player_reached_temple(Gamep g, Levelsp v, Levelp l, Thingp player) -> void;
auto player_warp_to_specific_level(Gamep g, Levelsp v, Levelp l, LevelArrIdx level_num) -> void;
auto thing_anim_init(Gamep g, Levelsp v, Levelp l, Thingp t, ThingAnimType anim_type) -> void;
auto thing_anim_time_step(Gamep g, Levelsp v, Levelp l, Thingp t, Tpp tp, int time_step) -> void;
auto thing_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &val) -> void;
auto thing_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const fpoint &val) -> void;
auto thing_attacked_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &val) -> void;
auto thing_blit_text(Gamep g, Levelsp v, Levelp l, spoint tl, spoint br, std::string const &text, color fg, bool outline) -> void;
auto thing_can_see_dump(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_chasm_handle(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_collision_handle_interpolated(Gamep g, Levelsp v, Levelp l, Thingp me, fpoint old_at) -> void;
auto thing_collision_handle_reset() -> void;
auto thing_collision_handle(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_continue_to_burn_check(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_damage_apply(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e) -> void;
auto thing_dead(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e) -> void;
auto thing_degroup(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_dir_bl_set(Thingp, uint8_t) -> void;
auto thing_dir_br_set(Thingp, uint8_t) -> void;
auto thing_dir_down_set(Thingp, uint8_t) -> void;
auto thing_dir_left_set(Thingp, uint8_t) -> void;
auto thing_dir_right_set(Thingp, uint8_t) -> void;
auto thing_dir_tl_set(Thingp, uint8_t) -> void;
auto thing_dir_tr_set(Thingp, uint8_t) -> void;
auto thing_dir_up_set(Thingp, uint8_t) -> void;
auto thing_dmap(Gamep g, Levelsp v, Levelp l, Thingp me, bool reverse = false) -> void;
auto thing_dump_missiles(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_enhance(Gamep g, Levelsp v, Levelp l, Thingp t, Tpp tp) -> void;
auto thing_explosion_handle(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at) -> void;
auto thing_fall_end_check(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_fall_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step) -> void;
auto thing_fall(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_fini(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_free(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_group_join(Gamep g, Levelsp v, Levelp l, Thingp t, Thingp group) -> void;
auto thing_group_leave(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_group_member_leave(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_has_seen_dump(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_hidden_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step) -> void;
auto thing_hit_time_step(Gamep g, Levelsp v, Levelp l, Thingp t, int time_step) -> void;
auto thing_hot_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step) -> void;
auto thing_interpolate(Gamep g, Levelsp v, Levelp l, Thingp me, float dt) -> void;
auto thing_inventory_dump(Gamep g, Levelsp v, Levelp l, Thingp owner) -> void;
auto thing_is_burning_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_burning_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_corpse_set(Gamep g, Levelsp v, Levelp l, Thingp t, bool val = true) -> void;
auto thing_is_corpse_unset(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_is_dead_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_dead_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_falling_continues_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_falling_continues_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_falling_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val) -> void;
auto thing_is_game_over_set(Gamep g, Levelsp v, Levelp l, Thingp player, bool val = true) -> void;
auto thing_is_game_over_unset(Gamep g, Levelsp v, Levelp l, Thingp player) -> void;
auto thing_is_hidden_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val) -> void;
auto thing_is_hit_set(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> void;
auto thing_is_hot_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val) -> void;
auto thing_is_jumping_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_jumping_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_lunging_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val) -> void;
auto thing_is_moving_set(Gamep g, Levelsp v, Levelp l, Thingp t, bool val = true) -> void;
auto thing_is_moving_unset(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_is_on_map_set(Gamep g, Levelsp v, Levelp l, Thingp t, bool val = true) -> void;
auto thing_is_on_map_unset(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_is_recoil_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val) -> void;
auto thing_is_scheduled_for_cleanup_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_scheduled_for_cleanup_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_scheduled_for_worklist_set(Thingp me, bool val = true) -> void;
auto thing_is_scheduled_for_worklist_unset(Thingp me) -> void;
auto thing_is_sleeping_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_sleeping_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_spawned_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_teleporting_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val = true) -> void;
auto thing_is_teleporting_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_is_thrown_set(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp thrower, bool val = true) -> void;
auto thing_is_thrown_unset(Gamep g, Levelsp v, Levelp l, Thingp item, Thingp thrower) -> void;
auto thing_is_unlocked_set(Gamep g, Levelsp v, Levelp l, Thingp t, bool val = true) -> void;
auto thing_is_unlocked_unset(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_leader_dump_followers(Gamep g, Levelsp v, Levelp l, Thingp leader) -> void;
auto thing_level_warp_to_entrance(Gamep g, Levelsp v, Levelp new_level, Thingp t) -> void;
auto thing_level_warp_to_exit(Gamep g, Levelsp v, Levelp new_level, Thingp t) -> void;
auto thing_lunge_end_check(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_lunge_modify_position(Gamep g, Levelsp v, Levelp l, Thingp me, spoint &tl, spoint &br) -> void;
auto thing_lunge_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step) -> void;
auto thing_melt(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_mob_dump_minions(Gamep g, Levelsp v, Levelp l, Thingp mob) -> void;
auto thing_monst_event_loop(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_monst_target_clear(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_monst_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at) -> void;
auto thing_monst_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, const ThingTarget &val) -> void;
auto thing_monst_tick(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_move_finish(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_move_path_confirm(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_move_path_reset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_moving_from_set(Thingp me, const bpoint &val) -> void;
auto thing_owner_set(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp owner) -> void;
auto thing_owner_unset(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_path_shorten(Gamep g, Levelsp v, Levelp l, Thingp t, std::vector< bpoint > &path) -> void;
auto thing_pix_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const spoint &val) -> void;
auto thing_pix_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, short x, short y) -> void;
auto thing_player_event_loop(Gamep g, Levelsp v, Levelp l) -> void;
auto thing_player_init(Gamep g) -> void;
auto thing_proj_move(Gamep g, Levelsp v, Levelp l, Thingp me, float dt) -> void;
auto thing_recoil_end_check(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_recoil_modify_position(Gamep g, Levelsp v, Levelp l, Thingp me, spoint &tl, spoint &br) -> void;
auto thing_recoil_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step) -> void;
auto thing_set_dir_from_delta(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &p) -> void;
auto thing_set_dir_from_delta(Gamep g, Levelsp v, Levelp l, Thingp me, int dx, int dy) -> void;
auto thing_set_dir_from_target(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &p) -> void;
auto thing_sound_play(Gamep g, Levelsp v, Levelp l, Thingp t, const std::string &alias) -> void;
auto thing_spellbook_dump(Gamep g, Levelsp v, Levelp l, Thingp owner) -> void;
auto thing_stats_dump(Gamep g, Levelsp v) -> void;
auto thing_submerged_update(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_temperature_damage_handle(Gamep g, Levelsp v, Levelp l, Thingp source, Thingp me, int n, ThingEvent /*e*/ = {}) -> void;
auto thing_temperature_handle(Gamep g, Levelsp v, Levelp l, Thingp source, Thingp me, int n) -> void;
auto thing_tick_begin(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_tick_end(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_tick_idle(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_trap_handle(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_update_pos(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_vision_calculate(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto thing_vision_reset(Gamep g, Levelsp v, Levelp l, Thingp t) -> void;
auto thing_water_handle(Gamep g, Levelsp v, Levelp l, Thingp me) -> void;
auto tp_collision_init(Tpp tp) -> void;
auto tp_display_init(Tpp tp) -> void;
auto tp_temperature_init(Tpp tp) -> void;
auto wid_set_thing_context(Gamep g, Levelsp v, Widp w, Thingp t) -> void;
auto wid_set_tp_context(Gamep g, Widp w, Tpp t) -> void;
auto wid_thing_info(Gamep g, Levelsp v, Levelp l, Thingp me, WidPopup *parent, int width, bool detail) -> void;
auto wid_tp_info(Gamep g, Levelsp v, Levelp l, Tpp me, WidPopup *parent, int width) -> void;
auto wid_unset_thing_context(Gamep g, Levelsp v, Widp w, Thingp t) -> void;
auto wid_unset_tp_context(Gamep g, Widp w, Tpp tp) -> void;
void level_botcon(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_con(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_dbg(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_err(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_log(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_tick_remove_thing_from_worklist(Thingp me);
void level_topcon(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void level_warn(Gamep g, Levelsp v, Levelp l, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void no_thing_ext_pointer();
void no_thing_player_pointer();
void no_thing_pointer();
void thing_alloc_free_fini(Gamep g);
void thing_botcon(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_con(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_croak(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_dbg(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_display_reset(Gamep g, Levelsp v, Levelp l);
void thing_err(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_err(Gamep g, Levelsp v, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void thing_is_follower_set(Gamep g, Levelsp v, Levelp l, Thingp me);
void thing_leader_dead(Gamep g, Levelsp v, Levelp l, Thingp leader, ThingEvent &e);
void thing_leader_followers_kill_if_too_far(Gamep g, Levelsp v, Levelp l, Thingp me);
void thing_leader_move_followers_offset(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint offset);
void thing_leader_warp_followers_to(Gamep g, Levelsp v, Levelp old_level, Levelp new_level, Thingp me, bpoint from, bpoint to);
void thing_log(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_log(Gamep g, Levelsp v, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 4, 5);
void thing_mob_dead(Gamep g, Levelsp v, Levelp l, Thingp mob, ThingEvent &e);
void thing_mob_minions_kill_if_too_far(Gamep g, Levelsp v, Levelp l, Thingp me);
void thing_mob_move_minions_offset(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint offset);
void thing_mob_warp_minions_to(Gamep g, Levelsp v, Levelp old_level, Levelp new_level, Thingp me, bpoint from, bpoint to);
void thing_move_path_dump(Gamep g, Levelsp v, Levelp l, Thingp me);
void thing_topcon(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
void thing_warn(Gamep g, Levelsp v, Levelp l, Thingp t, const char *fmt, ...) CHECK_FORMAT_STR(printf, 5, 6);
// end sort marker2 }

void thing_display_get_tile_info(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp_maybe_null, Thingp t_maybe_null, spoint &tl, spoint &br,
                                 uint16_t *tile_index);

void thing_display(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null, spoint tl, spoint br, TileIndex tile_index,
                   FboEnum fbo);

//
// NOTE: break will not work
//
#define FOR_ALL_MINION_SLOTS_NO_BREAK(_g_, _v_, _l_, _mob_, _minion_slot_, _minion_)                                                            \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_minion_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                                 \
      for (auto _minion_n_ = 0; _minion_n_ < THING_MINION_MAX; _minion_n_++)                                                                    \
        for (AUTO(_minion_slot_) = &_minion_ext_->minions.minion[ _minion_n_ ]; _minion_slot_; (_minion_slot_) = nullptr)                       \
          for (AUTO(_minion_) = thing_find_optional(g, v, (_minion_slot_)->minion_id), loop2 = reinterpret_cast< Thingp >(1);                   \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_MINIONS(_g_, _v_, _l_, _mob_, _minion_)                                                                                         \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_minion_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                                 \
      for (auto _minion_n_ = 0; _minion_n_ < THING_MINION_MAX; _minion_n_++)                                                                    \
        if (AUTO(_minion_slot_) = &_minion_ext_->minions.minion[ _minion_n_ ])                                                                  \
          if ((_minion_slot_)->minion_id)                                                                                                       \
            if (AUTO(_minion_) = thing_find_optional(g, v, _minion_slot_->minion_id))

//
// NOTE: break will not work
//
#define FOR_ALL_FOLLOWER_SLOTS_NO_BREAK(_g_, _v_, _l_, _mob_, _follower_slot_, _follower_)                                                      \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_follower_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                               \
      for (auto _follower_n_ = 0; _follower_n_ < THING_FOLLOWER_MAX; _follower_n_++)                                                            \
        for (AUTO(_follower_slot_) = &_follower_ext_->followers.follower[ _follower_n_ ]; _follower_slot_; (_follower_slot_) = nullptr)         \
          for (AUTO(_follower_) = thing_find_optional(g, v, (_follower_slot_)->follower_id), loop2 = reinterpret_cast< Thingp >(1);             \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_FOLLOWERS(_g_, _v_, _l_, _mob_, _follower_)                                                                                     \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_follower_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                               \
      for (auto _follower_n_ = 0; _follower_n_ < THING_FOLLOWER_MAX; _follower_n_++)                                                            \
        if (AUTO(_follower_slot_) = &_follower_ext_->followers.follower[ _follower_n_ ])                                                        \
          if ((_follower_slot_)->follower_id)                                                                                                   \
            if (AUTO(_follower_) = thing_find_optional(g, v, _follower_slot_->follower_id))

//
// NOTE: break will not work
//
#define FOR_ALL_ATTACKER_SLOTS_NO_BREAK(_g_, _v_, _l_, _mob_, _attacker_slot_, _attacker_)                                                      \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_attacker_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                               \
      for (auto _attacker_n_ = 0; _attacker_n_ < THING_ATTACKER_MAX; _attacker_n_++)                                                            \
        for (AUTO(_attacker_slot_) = &_attacker_ext_->attackers.attacker[ _attacker_n_ ]; _attacker_slot_; (_attacker_slot_) = nullptr)         \
          for (AUTO(_attacker_) = thing_find_optional(g, v, (_attacker_slot_)->attacker_id), loop2 = reinterpret_cast< Thingp >(1);             \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_ATTACKERS(_g_, _v_, _l_, _mob_, _attacker_)                                                                                     \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_attacker_ext_) = thing_ext_struct(_g_, _v_, _mob_))                                                                               \
      for (auto _attacker_n_ = 0; _attacker_n_ < THING_ATTACKER_MAX; _attacker_n_++)                                                            \
        if (AUTO(_attacker_slot_) = &_attacker_ext_->attackers.attacker[ _attacker_n_ ])                                                        \
          if ((_attacker_slot_)->attacker_id)                                                                                                   \
            if (AUTO(_attacker_) = thing_find_optional(g, v, _attacker_slot_->attacker_id))

//
// NOTE: break will not work
//
#define FOR_ALL_MISSILE_SLOTS_NO_BREAK(_g_, _v_, _l_, _owner_, _missile_slot_, _missile_)                                                       \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_MISSILE_MAX; _n_++)                                                                                        \
        for (AUTO(_missile_slot_) = &_ext_->missiles.missile[ _n_ ]; _missile_slot_; (_missile_slot_) = nullptr)                                \
          for (AUTO(_missile_) = thing_find_optional(g, v, (_missile_slot_)->missile_id), loop2 = reinterpret_cast< Thingp >(1);                \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_MISSILES(_g_, _v_, _l_, _owner_, _missile_)                                                                                     \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_MISSILE_MAX; _n_++)                                                                                        \
        if (AUTO(_missile_slot_) = &_ext_->missiles.missile[ _n_ ])                                                                             \
          if ((_missile_slot_)->missile_id)                                                                                                     \
            if (AUTO(_missile_) = thing_find_optional(g, v, _missile_slot_->missile_id))

//
// NOTE: break will not work
//
#define FOR_ALL_HOOKS_DUMP_NO_BREAK(_g_, _v_, _l_, _owner_, _hook_slot_, _hook_)                                                                \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        for (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ]; _hook_slot_; (_hook_slot_) = nullptr)                                               \
          log("owner: id %08" PRIX32 " slot: %d, hook id %08" PRIX32 "", (_owner_)->id, _n_, (_hook_slot_)->hook_id);

//
// NOTE: break will not work
//
#define FOR_ALL_HOOKS_SLOTS_NO_BREAK(_g_, _v_, _l_, _owner_, _hook_slot_, _hook_)                                                               \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        for (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ]; _hook_slot_; (_hook_slot_) = nullptr)                                               \
          for (AUTO(_hook_) = thing_find_optional(g, v, (_hook_slot_)->hook_id), loop2 = reinterpret_cast< Thingp >(1);                         \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_HOOKS(_g_, _v_, _l_, _owner_, _hook_)                                                                                           \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        if (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ])                                                                                      \
          if ((_hook_slot_)->hook_id)                                                                                                           \
            if (AUTO(_hook_) = thing_find_optional(g, v, _hook_slot_->hook_id))

#define FOR_ALL_BUFFS(_g_, _v_, _l_, _owner_, _hook_)                                                                                           \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        if (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ])                                                                                      \
          if (AUTO(_hook_) = thing_find_optional(g, v, _hook_slot_->hook_id))                                                                   \
            if ((_hook_slot_)->hook_id)                                                                                                         \
              if (thing_is_buff(_hook_))

#define FOR_ALL_DEBUFFS(_g_, _v_, _l_, _owner_, _hook_)                                                                                         \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        if (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ])                                                                                      \
          if ((_hook_slot_)->hook_id)                                                                                                           \
            if (AUTO(_hook_) = thing_find_optional(g, v, _hook_slot_->hook_id))                                                                 \
              if (thing_is_debuff(_hook_))

#define FOR_ALL_SACRIFICES(_g_, _v_, _l_, _owner_, _hook_)                                                                                      \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        if (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ])                                                                                      \
          if ((_hook_slot_)->hook_id)                                                                                                           \
            if (AUTO(_hook_) = thing_find_optional(g, v, _hook_slot_->hook_id))                                                                 \
              if (thing_is_sacrifice(_hook_))

#define FOR_ALL_BOOSTS(_g_, _v_, _l_, _owner_, _hook_)                                                                                          \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_HOOK_MAX; _n_++)                                                                                           \
        if (AUTO(_hook_slot_) = &_ext_->hooks.hook[ _n_ ])                                                                                      \
          if ((_hook_slot_)->hook_id)                                                                                                           \
            if (AUTO(_hook_) = thing_find_optional(g, v, _hook_slot_->hook_id))                                                                 \
              if (thing_is_boost(_hook_))

//
// NOTE: break will not work
//
#define FOR_ALL_INVENTORY_SLOTS_NO_BREAK(_g_, _v_, _l_, _owner_, _inv_slot_, _item_)                                                            \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    for (auto _ext_ = thing_ext_struct(_g_, _v_, _owner_); _ext_; _ext_ = nullptr)                                                              \
      for (auto _n_ = 0; _n_ < THING_INVENTORY_MAX; _n_++)                                                                                      \
        for (AUTO(_inv_slot_) = &_ext_->inventory.slots[ _n_ ]; _inv_slot_; (_inv_slot_) = nullptr)                                             \
          for (AUTO(_item_) = thing_find_optional(g, v, (_inv_slot_)->thing_id), loop2 = reinterpret_cast< Thingp >(1);                         \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_INVENTORY_ITEMS(_g_, _v_, _l_, _owner_, _item_)                                                                                 \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_INVENTORY_MAX; _n_++)                                                                                      \
        if (AUTO(_inv_slot_) = &_ext_->inventory.slots[ _n_ ])                                                                                  \
          if ((_inv_slot_)->thing_id)                                                                                                           \
            if (AUTO(_item_) = thing_find_optional(g, v, _inv_slot_->thing_id))

#define FOR_ALL_WORN_ITEMS(_g_, _v_, _l_, _owner_, _item_)                                                                                      \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_INVENTORY_MAX; _n_++)                                                                                      \
        if (AUTO(_inv_slot_) = &_ext_->inventory.slots[ _n_ ])                                                                                  \
          if ((_inv_slot_)->thing_id)                                                                                                           \
            if (AUTO(_item_) = thing_find_optional(g, v, _inv_slot_->thing_id))                                                                 \
              if (thing_is_worn(_item_))

#define FOR_ALL_ACTIVE_ITEMS(_g_, _v_, _l_, _owner_, _item_)                                                                                    \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_INVENTORY_MAX; _n_++)                                                                                      \
        if (AUTO(_inv_slot_) = &_ext_->inventory.slots[ _n_ ])                                                                                  \
          if ((_inv_slot_)->thing_id)                                                                                                           \
            if (AUTO(_item_) = thing_find_optional(g, v, _inv_slot_->thing_id))                                                                 \
              if ((thing_is_worn(_item_) && thing_is_active_when_worn(_item_)) || thing_is_active_when_carried(_item_) /* horseshoe */)

//
// NOTE: break will not work
//
#define FOR_ALL_SPELLBOOK_SLOTS_NO_BREAK(_g_, _v_, _l_, _owner_, _spell_slot_, _spell_)                                                         \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    for (auto _ext_ = thing_ext_struct(_g_, _v_, _owner_); _ext_; _ext_ = nullptr)                                                              \
      for (auto _n_ = 0; _n_ < THING_SPELLBOOK_MAX; _n_++)                                                                                      \
        for (AUTO(_spell_slot_) = &_ext_->spellbook.slots[ _n_ ]; _spell_slot_; (_spell_slot_) = nullptr)                                       \
          for (AUTO(_spell_) = thing_find_optional(g, v, (_spell_slot_)->thing_id), loop2 = reinterpret_cast< Thingp >(1);                      \
               loop2 == reinterpret_cast< Thingp >(1); loop2 = nullptr)

#define FOR_ALL_SPELLBOOK_SPELLS(_g_, _v_, _l_, _owner_, _spell_)                                                                               \
  if ((_g_) && (_v_) && (_l_))                                                                                                                  \
    if (AUTO(_ext_) = thing_ext_struct(_g_, _v_, _owner_))                                                                                      \
      for (auto _n_ = 0; _n_ < THING_SPELLBOOK_MAX; _n_++)                                                                                      \
        if (AUTO(_spell_slot_) = &_ext_->spellbook.slots[ _n_ ])                                                                                \
          if ((_spell_slot_)->thing_id)                                                                                                         \
            if (AUTO(_spell_) = thing_find_optional(g, v, _spell_slot_->thing_id))

#define THING_DBG IF_DEBUG thing_dbg
#define LEVEL_DBG IF_DEBUG level_dbg

#endif
