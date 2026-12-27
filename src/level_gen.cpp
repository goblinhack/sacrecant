//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_cave.hpp"
#include "my_charmap.hpp"
#include "my_dice_rolls.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_level_ext.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_ptrcheck.hpp"
#include "my_random.hpp"
#include "my_string.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <array>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <initializer_list>
#include <map>
#include <mutex>
#include <print>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

static std::mutex level_gen_mutex;

//
// How many times to try creating a single level
//
static const int MAX_LEVEL_GEN_TRIES_FOR_SAME_SEED = 1000000;

//
// How many times to try adding a room
//
static const int MAX_LEVEL_GEN_TRIES_CREATE_ROOM = 2000;

//
// How many times to try adding the first room
//
static const int MAX_LEVEL_GEN_TRIES_CREATE_FIRST_ROOM = 200;

//
// How many times to try placing a random room next to a door
//
static const int MAX_LEVEL_GEN_ROOM_PLACE_TRIES = 500;

//
// After this length, corridors become bridges
//
static const int MAX_LEVEL_GEN_MIN_BRIDGE_LEN        = 3;
static const int MAX_LEVEL_GEN_MIN_BRIDGE_LEN_CHANCE = 30;

//
// Per level minimums
//
static const int MAX_LEVEL_GEN_MIN_TREASURE_PER_LEVEL = 10;

//
// Monster limits
//
static const int MAX_LEVEL_GEN_MIN_MONST_PER_LEVEL              = 10;
static const int MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_1 = 12;
static const int MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_2 = 16;
static const int MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_3 = 20;
static const int MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_4 = 24;
static const int MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_5 = 32;
static const int MAX_LEVEL_GEN_MIN_MONST_PLACE_TRY              = 100;

//
// Mob limits
//
static const int MAX_LEVEL_GEN_MAX_MOB_PER_LEVEL = 4;

//
// When adding missing teleports
//
static const int MAX_LEVEL_GEN_PLACE_ADDITIONAL_TELEPORT_TRIES = 100;

//
// Secret rooms need keys
//
static const int MAX_LEVEL_GEN_PLACE_MISSING_KEY_TRIES = 1000;

//
// How many times to try to replace part of the dungeon
//
static const int MAX_LEVEL_GEN_FRAGMENT_TRIES = 200;

//
// The max amount of fragments to create
//
static const int MAX_LEVEL_GEN_FRAGMENTS = 1000;

//
// How far away the start and exit should be at a minimum
//
static const int MIN_LEVEL_EXIT_DISTANCE = MAP_SMALL_WIDTH / 4;

//
// How many rooms qualify as a dungeon. This increases with depth.
//
static const int MIN_LEVEL_ROOM_COUNT = 5;

//
// Cellular auto fill prob
//
static const int LEVEL_BLOB_GEN_FILL_PROB = 1200;

//
// Chance of creating a pool on a level
//
static const int LEVEL_BLOB_GEN_PROB = 80;

//
// Skip tiles near the edges
//
static const int LEVEL_GEN_BORDER_FOR_ITEM_PLACEMENT = 4;

//
// Chance of creating some doors for a room. We always add some doors, and then a chance of more.
//
static const int MAX_LEVEL_GEN_LOOK_FOR_ROOM_TRIES                 = 100;
static const int MAX_LEVEL_GEN_ADD_ROOM_WITH_DOOR_TRIES            = 1;
static const int MAX_LEVEL_GEN_ADD_ADDITIONAL_ROOM_WITH_DOOR_TRIES = 10;

//
// Chance of obscuring things
//
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_TELEPORTS   = 50;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_ITEMS       = 20;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_TRAPS       = 75;
static const int LEVEL_GEN_CHANCE_OF_RUBBLE_AROUND_TRAPS        = 5;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_KEYS        = 100;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_CHASMS      = 30;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_DOOR_LOCKED = 50;
static const int LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_DOOR_SECRET = 80;
static const int LEVEL_GEN_CHANCE_OF_RUBBLE_AROUND_DOOR_SECRET  = 10;
static const int LEVEL_GEN_CHANCE_OF_DOOR_LOCKED                = 30;
static const int LEVEL_GEN_CHANCE_OF_CENTRAL_BRIDGE             = 50;

//
// Chances of creating, tested in the following order, with the default being water
//
static const int LEVEL_BLOB_LAVA_GEN_PROB  = 0;
static const int LEVEL_BLOB_CHASM_GEN_PROB = 50;

class Cell;
class Room;
class LevelFixed;
class LevelGen;

class Cell
{
private:
public:
  Cell()  = default;
  ~Cell() = default;

  //
  // Room char
  //
  char c = CHARMAP_EMPTY;

  //
  // The room this cell was sourced from
  //
  class Room *room = {};
};

class LevelGen
{
private:
public:
  LevelGen() { info = {}; }
  ~LevelGen() = default;

  int map_width {MAP_SMALL_WIDTH};
  int map_height {MAP_SMALL_HEIGHT};

  //
  // Dump levels as generating them, enable via -debug
  //
  bool debug {};

  //
  // Level gen stats
  //
  LevelInfo info {};

  //
  // Level number
  //
  LevelArrIdx level_arr_idx {};

  //
  // The number of rooms to aim for for a given depth.
  //
  int min_room_count {};
  int max_room_count {};

  //
  // The starting room
  //
  class Room *room_entrance = {};

  //
  // The exiting room
  //
  class Room *room_exit = {};

  //
  // Used to make sure we place each room uniquely per level
  //
  std::unordered_map< class Room *, bool > rooms_placed;

  //
  // Which doors we expanded off of.
  //
  std::map< bpoint, bool > doors_walked;

  //
  // All level doors.
  //
  std::vector< bpoint > doors_not_explored;

  //
  // Rooms that can reach each other via a door.
  //
  std::map< std::pair< class Room *, class Room * >, bool > rooms_connected;

  //
  // Additional adjacent rooms connected from the first pass
  //
  int rooms_adj_connected = {};

  //
  // Only one exit per level
  //
  bool has_placed_ROOM_TYPE_EXIT = {};

  //
  // We've placed a secret room and need a key room
  //
  bool has_placed_ROOM_TYPE_DOOR_LOCKED = {};
  bool has_placed_ROOM_TYPE_HAS_KEY     = {};

  //
  // We've placed a secret room
  //
  bool has_placed_ROOM_TYPE_DOOR_SECRET = {};

  //
  // Temporary for flood fill
  //
  bool walked[ MAP_WIDTH ][ MAP_HEIGHT ] = {};

  //
  // Level tiles and room info
  //
  Cell data[ MAP_WIDTH ][ MAP_HEIGHT ];

  Cave cave = {};
};

static void level_gen_dump(class LevelGen *lg, const char *msg);

class LevelGenAll
{
private:
public:
  LevelGenAll()  = default;
  ~LevelGenAll() = default;

  //
  // Statistics. Atomic, as levels are generated on several threads at once.
  //
  std::atomic< int > level_create_fail;
  std::atomic< int > level_place_first_room_fail;
  std::atomic< int > level_place_subsequent_room_fail;
  std::atomic< int > level_tried_to_place_existing_room_fail;
  std::atomic< int > level_find_door_fail_count;
  std::atomic< int > level_not_enough_rooms;
  std::atomic< int > level_no_exit_room;

  //
  // Fixed or proc gen levels
  //
  std::array< class LevelGen *, LEVEL_ARR_IDX_MAX > levels_generated = {};

  std::array< bool, LEVEL_ARR_IDX_MAX > is_treasure_level  = {};
  std::array< int, LEVEL_ARR_IDX_MAX >  treasure_level_idx = {};
};

using RoomType = enum RoomType_ {
  ROOM_TYPE_ENTRANCE,
#define ROOM_TYPE_FIRST ROOM_TYPE_ENTRANCE
  ROOM_TYPE_NORMAL,
  ROOM_TYPE_EXIT,
  ROOM_TYPE_LOCKED,
  ROOM_TYPE_SECRET,
  ROOM_TYPE_HAS_KEY,
  ROOM_TYPE_MAX
};

class Room
{
private:
public:
  Room() = default;
  ~Room() { MYFREE(data); }

  //
  // Globally unique
  //
  int id = {};

  //
  // Chance of appearing
  //
  int chance = {CHANCE_NORMAL};

  //
  // Start room?
  //
  RoomType room_type = ROOM_TYPE_NORMAL;

  //
  // Room size
  //
  int width  = {};
  int height = {};

  //
  // e.g. ROOM_FLAG_CHECK_EXITS
  //
  uint32_t flags = {};

  //
  // Room data
  //
  char *data = {};

  //
  // For keeping track of source location
  //
  const char *file = {};
  int         line = {};

  //
  // All doors in the room
  //
  // These are room coordinates, not map coordinates
  //
  std::vector< bpoint > doors;

  //
  // Points adjacent to doors
  //
  // These are room coordinates, not map coordinates
  //
  std::vector< bpoint > door_adjacent_tile;

  //
  // Used in checking reachability
  //
  bool walked[ MAP_WIDTH ][ MAP_HEIGHT ]      = {};
  bool traversable[ MAP_WIDTH ][ MAP_HEIGHT ] = {};
};

static int                         room_no;
static std::vector< class Room * > room_all[ ROOM_TYPE_MAX ];

class LevelFixed
{
private:
public:
  LevelFixed() = default;
  ~LevelFixed() { MYFREE(data); }

  //
  // Globally unique
  //
  int id = {};

  //
  // Chance of appearing
  //
  int chance = {CHANCE_NORMAL};

  //
  // Level size before creation
  //
  int width  = {};
  int height = {};

  //
  // Boss level etc...
  //
  LevelType level_type {LEVEL_TYPE_NORMAL};

  //
  // Level data
  //
  char *data = {};

  //
  // For keeping track of source location
  //
  const char *file = {};
  int         line = {};

  LevelGenOverrides overrides;

  //
  // User alias for level. Must be unique.
  //
  std::string alias;
};

static int                                                   level_fixed_no;
static std::vector< class LevelFixed * >                     level_fixed_all[ LEVEL_TYPE_ENUM_MAX ];
static std::unordered_map< std::string, class LevelFixed * > level_alias_all;

class FragmentAlt
{
private:
public:
  FragmentAlt() = default;
  ~FragmentAlt() { MYFREE(data); }

  //
  // Globally unique
  //
  int id = {};

  //
  // Chance of appearing
  //
  int chance = {CHANCE_NORMAL};

  //
  // Used to filter the room types this fragment can be appled to
  //
  uint32_t room_flags = {NO_FLAGS};

  //
  // FragmentAlt size
  //
  int width  = {};
  int height = {};

  //
  // FragmentAlt data
  //
  char *data = {};

  //
  // For keeping track of source location
  //
  const char *file = {};
  int         line = {};
};

static int                                fragment_alt_no;
static std::vector< class FragmentAlt * > fragment_alts_all;
static std::vector< class FragmentAlt * > fragment_alts_curr;

class Fragment
{
private:
public:
  Fragment() = default;
  ~Fragment() { MYFREE(data); }

  //
  // Globally unique
  //
  int id = {};

  //
  // Chance of appearing
  //
  int chance = {CHANCE_NORMAL};

  //
  // Fragment size
  //
  int width  = {};
  int height = {};

  //
  // Fragment data
  //
  char *data = {};

  //
  // For keeping track of source location
  //
  const char *file = {};
  int         line = {};

  //
  // Alternatives for this fragment
  //
  std::vector< class FragmentAlt * > fragment_alts;
};

static void room_dump_con(class Room *r);

static int                             fragment_no;
static std::vector< class Fragment * > fragments_all;
static std::vector< class Fragment * > fragments_curr;

//
// A tile we can cross with difficulty?
//
[[nodiscard]] static auto level_char_is_hazard(char c) -> bool
{
  switch (c) {
    case CHARMAP_CHASM :      return true;
    case CHARMAP_CHASM_50 :   return true;
    case CHARMAP_DEEP_WATER : return true;
    case CHARMAP_LAVA :       return true;
  }
  return false;
}

//
// Has to be a tile you could walk or swim on
//
// Need to include chasms as we use this in pathing entrance to exit and that might involve a jump
//
[[nodiscard]] static auto level_char_is_traversable(char c) -> bool
{
  switch (c) {
    case CHARMAP_BARREL :        return true;
    case CHARMAP_BRAZIER :       return true;
    case CHARMAP_BRIDGE :        return true;
    case CHARMAP_CHASM :         return true;
    case CHARMAP_CHASM_50 :      return true;
    case CHARMAP_CORRIDOR :      return true;
    case CHARMAP_DEEP_WATER :    return true;
    case CHARMAP_DIRT :          return true;
    case CHARMAP_DOOR_LOCKED :   return true;
    case CHARMAP_DOOR_SECRET :   return true;
    case CHARMAP_MAGIC_WALL :    return true;
    case CHARMAP_DOOR_UNLOCKED : return true;
    case CHARMAP_ENTRANCE :      return true;
    case CHARMAP_EXIT :          return true;
    case CHARMAP_FIRE :          return true;
    case CHARMAP_FLOOR :         return true;
    case CHARMAP_FLOOR_50 :      return true;
    case CHARMAP_FOLIAGE :       return true;
    case CHARMAP_FUNGUS :        return true;
    case CHARMAP_GRASS :         return true;
    case CHARMAP_JOIN :          return true;
    case CHARMAP_KEY :           return true;
    case CHARMAP_LAVA :          return true;
    case CHARMAP_OBSIDIAN :      return true;
    case CHARMAP_MOB1 :          return true;
    case CHARMAP_MOB2 :          return true;
    case CHARMAP_MONST1 :        return true;
    case CHARMAP_MONST2 :        return true;
    case CHARMAP_RUBBLE :        return true;
    case CHARMAP_SPIDERWEB :     return true;
    case CHARMAP_REEDS :         return true;
    case CHARMAP_SMOKE :         return true;
    case CHARMAP_STEAM :         return true;
    case CHARMAP_TELEPORT :      return true;
    case CHARMAP_TRAP :          return true;
    case CHARMAP_TREASURE :      return true;
    case CHARMAP_WATER :         return true;
    case CHARMAP_WEAPON :        return true;
    case CHARMAP_TEMPLE :        return true;
    case CHARMAP_SPELL_STONE :   return true;
  }
  return false;
}

[[nodiscard]] static auto level_char_is_replaceable_by_walls(LevelGen *lg, int x, int y, char c) -> bool
{
  if (lg->data[ x ][ y ].room != nullptr) {
    return false;
  }

  switch (c) {
    case CHARMAP_EMPTY :   return true;
    case CHARMAP_FOLIAGE : return true;
    case CHARMAP_FUNGUS :  return true;
    case CHARMAP_GRASS :   return true;
    case CHARMAP_JOIN :    return true;
    case CHARMAP_WATER :   return true;
  }
  return false;
}

//
// A tile we don't want to replace with fragments?
//
[[nodiscard]] static auto level_char_is_tile_blocked_for_fragments(char c) -> bool
{
  switch (c) {
    case CHARMAP_BORDER :        return true;
    case CHARMAP_BRIDGE :        return true;
    case CHARMAP_DOOR_LOCKED :   return true;
    case CHARMAP_DOOR_SECRET :   return true;
    case CHARMAP_MAGIC_WALL :    return true;
    case CHARMAP_DOOR_UNLOCKED : return true;
    case CHARMAP_ENTRANCE :      return true;
    case CHARMAP_EXIT :          return true;
    case CHARMAP_KEY :           return true;
    case CHARMAP_TELEPORT :      return true;
    case CHARMAP_TRAP :          return true;
    case CHARMAP_VAULT :         return true;
    case CHARMAP_TEMPLE :        return true;
    case CHARMAP_SPELL_STONE :   return true;
  }
  return false;
}

//
// Read a room char
//
static auto room_char(class Room *r, int x, int y) -> char
{
  if ((x < 0)) [[unlikely]] {
    return CHARMAP_EMPTY;
  }
  if ((y < 0)) [[unlikely]] {
    return CHARMAP_EMPTY;
  }
  if ((x >= r->width)) [[unlikely]] {
    return CHARMAP_EMPTY;
  }
  if ((y >= r->height)) [[unlikely]] {
    return CHARMAP_EMPTY;
  }

  return r->data[ (y * r->width) + x ];
}

//
// Scan the room now it is created, for any things of interest
//
static void room_scan(class Room *r)
{
  TRACE();

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      auto c = room_char(r, x, y);

      if (c == CHARMAP_JOIN) {
        bpoint const p(x, y);
        r->doors.push_back(p);

        //
        // Look for tiles next to the door. We will use these to check if room placement works
        //
        if (room_char(r, x - 1, y) != CHARMAP_EMPTY) {
          r->door_adjacent_tile.emplace_back(x - 1, y);
        }
        if (room_char(r, x + 1, y) != CHARMAP_EMPTY) {
          r->door_adjacent_tile.emplace_back(x + 1, y);
        }
        if (room_char(r, x, y - 1) != CHARMAP_EMPTY) {
          r->door_adjacent_tile.emplace_back(x, y - 1);
        }
        if (room_char(r, x, y + 1) != CHARMAP_EMPTY) {
          r->door_adjacent_tile.emplace_back(x, y + 1);
        }
      }
    }
  }
}

//
// How the player can get around a room. CHASM_50 and FLOOR_50 are assumed to turn out badly, and
// empty space may become a chasm, so none of these can be relied upon to stand on.
//
static const int ROOM_CHECK_JUMP_DISTANCE = 3; // the lowest jump distance of any player class

//
// Cannot be walked into, nor jumped over
//
[[nodiscard]] static auto room_char_is_solid_cannot_be_walked_into_nor_jumped_over(char c) -> bool
{
  switch (c) {
    case CHARMAP_WALL :               return true;
    case CHARMAP_WALL_DO_NOT_REMOVE : return true;
    case CHARMAP_PILLAR :             return true;
    case CHARMAP_ROCK :               return true;
    case CHARMAP_BORDER :             return true;
    case CHARMAP_VAULT :              return true;
    default :                         return false;
  }
}

//
// Can be opened and walked through, but not jumped over
//
[[nodiscard]] static auto room_char_is_door(char c) -> bool
{
  switch (c) {
    case CHARMAP_DOOR_LOCKED :   return true;
    case CHARMAP_DOOR_UNLOCKED : return true;
    case CHARMAP_DOOR_SECRET :   return false; // It is a door, but we can land on these tiles
    case CHARMAP_MAGIC_WALL :    return true;
    default :                    return false;
  }
}

//
// Can only be crossed by jumping
//
[[nodiscard]] static auto room_char_is_gap(char c) -> bool
{
  TRACE_DEBUG();
  return level_char_is_hazard(c) || (c == CHARMAP_FLOOR_50) || (c == CHARMAP_EMPTY);
}

//
// A tile we can traverse
//
[[nodiscard]] static auto room_char_is_walkable(char c) -> bool
{
  TRACE_DEBUG();

  switch (c) {
    case CHARMAP_DEEP_WATER : return true;
    case CHARMAP_WATER :      return true;
    default :                 break;
  }

  return ! room_char_is_solid_cannot_be_walked_into_nor_jumped_over(c) && ! room_char_is_gap(c);
}

//
// A tile we can land on
//
[[nodiscard]] static auto room_char_is_landable(char c) -> bool
{
  TRACE_DEBUG();

  switch (c) {
    case CHARMAP_BRIDGE :      return true;
    case CHARMAP_CORRIDOR :    return true;
    case CHARMAP_DEEP_WATER :  return true;
    case CHARMAP_DIRT :        return true;
    case CHARMAP_ENTRANCE :    return true;
    case CHARMAP_EXIT :        return true;
    case CHARMAP_FIRE :        return true;
    case CHARMAP_FOLIAGE :     return true;
    case CHARMAP_FUNGUS :      return true;
    case CHARMAP_GRASS :       return true;
    case CHARMAP_KEY :         return true;
    case CHARMAP_OBSIDIAN :    return true;
    case CHARMAP_REEDS :       return true;
    case CHARMAP_SMOKE :       return true;
    case CHARMAP_SPELL_STONE : return true;
    case CHARMAP_SPIDERWEB :   return true;
    case CHARMAP_STEAM :       return true;
    case CHARMAP_TRAP :        return true;
    case CHARMAP_TREASURE :    return true;
    case CHARMAP_WATER :       return true;
    case CHARMAP_WEAPON :      return true;
    case CHARMAP_DOOR_SECRET : return true; // We can land on secret doors
    case CHARMAP_BARREL :      return false;
    case CHARMAP_BRAZIER :     return false;
    case CHARMAP_RUBBLE :      return false;
    default :                  return room_char_is_walkable(c) && ! room_char_is_door(c);
  }
}

//
// Same line walk as draw_line(), which rejects room edge co-ordinates so cannot be used here
//
[[nodiscard]] static auto room_jump_is_clear(class Room *r, bpoint from, bpoint to) -> bool
{
  int x = from.x;
  int y = from.y;

  int const dx = abs(to.x - x);
  int const dy = -abs(to.y - y);
  int const sx = x < to.x ? 1 : -1;
  int const sy = y < to.y ? 1 : -1;

  int err = dx + dy;

  while ((x != to.x) || (y != to.y)) {
    int const e2 = 2 * err;

    if (e2 >= dy) {
      err += dy;
      x += sx;
    }

    if (e2 <= dx) {
      err += dx;
      y += sy;
    }

    auto const c = room_char(r, x, y);
    if (room_char_is_solid_cannot_be_walked_into_nor_jumped_over(c) || room_char_is_door(c)) {
      return false;
    }
  }

  return true;
}

//
// Mark all the tiles the player can reach, by walking or jumping, from the given tile
//
static void room_flood_from(class Room *r, bpoint start, std::vector< uint8_t > &seen)
{
  seen.assign((size_t) (r->width * r->height), 0);

  std::vector< bpoint > todo;
  auto                  visit = [ & ](int x, int y) -> void {
    auto &was_seen = seen[ (size_t) ((y * r->width) + x) ];
    if (was_seen == 0U) {
      was_seen = 1U;
      todo.emplace_back(x, y);
    }
  };

  visit(start.x, start.y);

  while (! todo.empty()) {
    bpoint const at = todo.back();
    todo.pop_back();
    auto const here = room_char(r, at.x, at.y);

    //
    // Teleports lead to one another
    //
    if (here == CHARMAP_TELEPORT) {
      for (int y = 0; y < r->height; y++) {
        for (int x = 0; x < r->width; x++) {
          if (room_char(r, x, y) == CHARMAP_TELEPORT) {
            visit(x, y);
          }
        }
      }
    }

    for (int dy = -ROOM_CHECK_JUMP_DISTANCE; dy <= ROOM_CHECK_JUMP_DISTANCE; dy++) {
      for (int dx = -ROOM_CHECK_JUMP_DISTANCE; dx <= ROOM_CHECK_JUMP_DISTANCE; dx++) {
        int const x = at.x + dx;
        int const y = at.y + dy;

        if ((x < 0) || (y < 0) || (x >= r->width) || (y >= r->height)) {
          continue;
        }

        if ((abs(dx) <= 1) && (abs(dy) <= 1)) {
          //
          // Walk. A diagonal step cannot squeeze between two solid tiles.
          //
          if (! room_char_is_walkable(room_char(r, x, y))) {
            continue;
          }
          if ((dx != 0) && (dy != 0) && room_char_is_solid_cannot_be_walked_into_nor_jumped_over(room_char(r, x, at.y))
              && room_char_is_solid_cannot_be_walked_into_nor_jumped_over(room_char(r, at.x, y))) {
            continue;
          }
          visit(x, y);
          continue;
        }

        //
        // Jump. Distances are rounded down, as in thing_jump_truncate()
        //
        if ((dx * dx) + (dy * dy) >= (ROOM_CHECK_JUMP_DISTANCE + 1) * (ROOM_CHECK_JUMP_DISTANCE + 1)) {
          continue;
        }

        if (room_char_is_landable(room_char(r, x, y)) && room_jump_is_clear(r, at, bpoint(x, y))) {
          visit(x, y);
        }
      }
    }
  }
}

//
// Check that the player can get from every join to every other join, and that no part of the room is
// cut off
//
static void room_check_is_traversable(class Room *r)
{
  TRACE();

  std::vector< bpoint > joins;
  std::vector< bpoint > teleports;

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      switch (room_char(r, x, y)) {
        case CHARMAP_TELEPORT : teleports.emplace_back(x, y); break;
        case CHARMAP_JOIN :     joins.emplace_back(x, y); break;
      }
    }
  }

  std::vector< uint8_t > seen;
  std::vector< uint8_t > reached((size_t) (r->width * r->height), 0);

  //
  // Flood fill from room joins
  //
  for (auto const &from : joins) {
    room_flood_from(r, from, seen);

    for (size_t i = 0; i < seen.size(); i++) {
      reached[ i ] |= seen[ i ];
    }

    for (auto const &to : joins) {
      if (seen[ (size_t) ((to.y * r->width) + to.x) ] == 0U) {
        con("room has no route from join %d,%d to join %d,%d in room @ %s:%d", from.x, from.y, to.x, to.y, r->file, r->line);
        room_dump_con(r);
        return;
      }
    }
  }

  //
  // Flood fill from teleports
  //
  for (auto const &from : teleports) {
    room_flood_from(r, from, seen);

    for (size_t i = 0; i < seen.size(); i++) {
      reached[ i ] |= seen[ i ];
    }
  }

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      if (room_char_is_landable(room_char(r, x, y)) && (reached[ (size_t) ((y * r->width) + x) ] == 0U)) {

        //
        // Dump reachability
        //
        for (int ry = 0; ry < r->height; ry++) {
          std::string tmp;
          for (int rx = 0; rx < r->width; rx++) {
            if (reached[ (size_t) ((ry * r->width) + rx) ] != 0U) {
              tmp += ".";
            } else {
              tmp += " ";
            }
          }
          con("reachability: [%s]", tmp.c_str());
        }

        con("-");
        con("room has unreachable tile '%c' at %d,%d in room @ %s:%d", room_char(r, x, y), x, y, r->file, r->line);
        room_dump_con(r);
        return;
      }
    }
  }
}

//
// Rotate the current room clockwise and put that into a new room
//
static auto room_rotate(class Room *r) -> class Room *
{
  TRACE();

  auto *n = new Room();
  room_all[ r->room_type ].push_back(n);

  n->id        = room_no++;
  n->chance    = r->chance;
  n->room_type = r->room_type;
  n->file      = r->file;
  n->line      = r->line;
  n->width     = r->height;
  n->height    = r->width;
  n->flags     = r->flags;
  n->data      = (char *) (MYZALLOC(r->width * r->height, "room data"));

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      int const nx                    = n->width - y - 1;
      int const ny                    = x;
      n->data[ (ny * n->width) + nx ] = r->data[ (y * r->width) + x ];
    }
  }

  room_scan(n);

  return n;
}

//
// Flip the current room horizontally and put that into a new room
//
static auto room_flip_horiz(class Room *r) -> class Room *
{
  TRACE();

  auto *n = new Room();
  room_all[ r->room_type ].push_back(n);

  n->id        = room_no++;
  n->chance    = r->chance;
  n->room_type = r->room_type;
  n->file      = r->file;
  n->line      = r->line;
  n->width     = r->width;
  n->height    = r->height;
  n->flags     = r->flags;
  n->data      = (char *) (MYZALLOC(r->width * r->height, "room data"));

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      int const nx                    = r->width - x - 1;
      int const ny                    = y;
      n->data[ (ny * r->width) + nx ] = r->data[ (y * r->width) + x ];
    }
  }

  room_scan(n);

  return n;
}

//
// Has to be a tile you could walk or swim on
//
// Need to include chasms as we use this in pathing entrance to exit and that might involve a jump
//
[[nodiscard]] static auto room_tile_is_traversable(class Room *r, int x, int y) -> bool
{
  auto c = r->data[ (y * r->width) + x ];
  return level_char_is_traversable(c);
}

//
// Has to be a tile you could walk or swim on
//
[[nodiscard]] static auto level_gen_tile_is_traversable(class LevelGen *lg, int x, int y) -> bool
{
  return level_char_is_traversable(lg->data[ x ][ y ].c);
}

//
// Add a room and copies with all possible rotations
//
void room_add(Gamep g, int chance, int room_flags, const char *file, int line, ...)
{
  TRACE();

  va_list ap = {};

  int room_width  = 0;
  int room_height = 0;

  //
  // Ensure not too many of certain tiles
  //
  int exit_count     = 0;
  int entrance_count = 0;

  //
  // We scan the room to work out the room type
  //
  RoomType room_type = ROOM_TYPE_NORMAL;

  //
  // First scan, get width and height
  //
  va_start(ap, line);

  for (;;) {
    const char *room_line = va_arg(ap, const char *);
    if (room_line == nullptr) {
      break;
    }

    int const this_line_width = (int) (strlen(room_line));

    if (room_width == 0) {
      //
      // Get the room width
      //
      room_width = this_line_width;
    } else {
      //
      // Check width is constant
      //
      if (room_width != this_line_width) {
        CROAK("room has inconsistent width in room @ %s:%d", file, line);
        return;
      }
    }

    //
    // Check the room contents are known characters
    //
    for (auto i = 0; i < room_width; i++) {
      switch (room_line[ i ]) {
        case CHARMAP_BARREL :             break;
        case CHARMAP_BRAZIER :            break;
        case CHARMAP_BRIDGE :             break;
        case CHARMAP_CHASM :              break;
        case CHARMAP_CHASM_50 :           break;
        case CHARMAP_CORRIDOR :           break;
        case CHARMAP_DEEP_WATER :         break;
        case CHARMAP_DOOR_LOCKED :        break;
        case CHARMAP_DOOR_SECRET :        break;
        case CHARMAP_MAGIC_WALL :         break;
        case CHARMAP_DOOR_UNLOCKED :      break;
        case CHARMAP_EMPTY :              break;
        case CHARMAP_FLOOR :              break;
        case CHARMAP_FLOOR_50 :           break;
        case CHARMAP_FOLIAGE :            break;
        case CHARMAP_FUNGUS :             break;
        case CHARMAP_REEDS :              break;
        case CHARMAP_GRASS :              break;
        case CHARMAP_JOIN :               break;
        case CHARMAP_KEY :                break;
        case CHARMAP_LAVA :               break;
        case CHARMAP_OBSIDIAN :           break;
        case CHARMAP_MOB1 :               break;
        case CHARMAP_MOB2 :               break;
        case CHARMAP_MONST1 :             break;
        case CHARMAP_MONST2 :             break;
        case CHARMAP_PILLAR :             break;
        case CHARMAP_RUBBLE :             break;
        case CHARMAP_SPIDERWEB :          break;
        case CHARMAP_TELEPORT :           break;
        case CHARMAP_TRAP :               break;
        case CHARMAP_TREASURE :           break;
        case CHARMAP_WALL :               break;
        case CHARMAP_WALL_DO_NOT_REMOVE : break;
        case CHARMAP_VAULT :              break;
        case CHARMAP_WATER :              break;
        case CHARMAP_ROCK :               break;
        case CHARMAP_DIRT :               break;
        case CHARMAP_FIRE :               break;
        case CHARMAP_TEMPLE :             break;
        case CHARMAP_SPELL_STONE :        break;
        case CHARMAP_EXIT :
          if ((exit_count++) != 0) {
            CROAK("room has too many exits in room @ %s:%d", file, line);
            return;
          }
          room_type = ROOM_TYPE_EXIT;
          break;
        case CHARMAP_ENTRANCE :
          if ((entrance_count++) != 0) {
            CROAK("room has too many entrances in room @ %s:%d", file, line);
            return;
          }
          room_type = ROOM_TYPE_ENTRANCE;
          break;
        default : CROAK("room has unknown char [%c] in room @ %s:%d", room_line[ i ], file, line); return;
      }
    }

    room_height++;
  }

  va_end(ap);

  //
  // Special room types
  //
  if ((room_flags & ROOM_FLAG_SECRET) != 0) {
    room_type = ROOM_TYPE_SECRET;
  } else if ((room_flags & ROOM_FLAG_LOCKED) != 0) {
    room_type = ROOM_TYPE_LOCKED;
  } else if ((room_flags & ROOM_FLAG_HAS_KEY) != 0) {
    room_type = ROOM_TYPE_HAS_KEY;
  }

  //
  // Check the room sizes
  //
  if (room_width == 0) {
    CROAK("room has no width in room @ %s:%d", file, line);
    return;
  }
  if (room_height == 0) {
    CROAK("room has no height in room @ %s:%d", file, line);
    return;
  }
  if (room_width > MAP_SMALL_WIDTH) {
    CROAK("room is too wide in room @ %s:%d", file, line);
    return;
  }
  if (room_height > MAP_SMALL_HEIGHT) {
    CROAK("room is too tall in room @ %s:%d", file, line);
    return;
  }

  //
  // Allocate space for the room
  //
  auto *r = new Room();
  room_all[ room_type ].push_back(r);

  r->id        = room_no++;
  r->chance    = chance;
  r->room_type = room_type;
  r->file      = file;
  r->line      = line;
  r->width     = room_width;
  r->height    = room_height;
  r->flags     = (uint32_t) (room_flags);
  r->data      = (char *) (MYZALLOC(room_width * room_height, "room data"));

  //
  // Keep track of exits so we can sanity check the edges of the room
  //
  bool has_exit_up {};
  bool has_exit_down {};
  bool has_exit_left {};
  bool has_exit_right {};

  //
  // Now read the room again
  //
  va_start(ap, line);

  for (int y = 0; y < r->height; y++) {
    const char *room_line = va_arg(ap, char *);
    for (int x = 0; x < r->width; x++) {
      auto c = room_line[ x ];

      //
      // Keep track of exits
      //
      if (c == CHARMAP_JOIN) {
        if (y == 0) {
          has_exit_up = true;
        }
        if (y == r->height - 1) {
          has_exit_down = true;
        }
        if (x == 0) {
          has_exit_left = true;
        }
        if (x == r->width - 1) {
          has_exit_right = true;
        }
      }

      r->data[ (y * r->width) + x ] = room_line[ x ];
    }
  }

  va_end(ap);

  if (! has_exit_up && ! has_exit_down && ! has_exit_left && ! has_exit_right) {
    CROAK("room has no exits @ %s:%d", file, line);
    return;
  }

  //
  // Sanity check on exits that we have no tiles in the same column or row
  // as an exit; it makes it harder to join rooms together
  //
  IF_DEBUG
  {
    if ((room_flags & ROOM_FLAG_CHECK_EXITS) != 0) {
      for (int y = 0; y < r->height; y++) {
        for (int x = 0; x < r->width; x++) {
          auto c = r->data[ (y * r->width) + x ];
          if (c == CHARMAP_JOIN) {
            if ((x == 0) && (y == 0)) {
              CROAK("room has corner exit @ %s:%d", file, line);
            }
            if ((x == 0) && (y == r->height - 1)) {
              CROAK("room has corner exit @ %s:%d", file, line);
            }
            if ((x == r->width - 1) && (y == 0)) {
              CROAK("room has corner exit @ %s:%d", file, line);
            }
            if ((x == r->width - 1) && (y == r->height - 1)) {
              CROAK("room has corner exit @ %s:%d", file, line);
            }
            if (x == 0) {
              if (! room_tile_is_traversable(r, x + 1, y)) {
                CROAK("room has left exit but adjacent tile is not traversable @ %s:%d", file, line);
              }
            }
            if (x == r->width - 1) {
              if (! room_tile_is_traversable(r, r->width - 2, y)) {
                CROAK("room has right exit but adjacent tile is not traversable @ %s:%d", file, line);
              }
            }
            if (y == 0) {
              if (! room_tile_is_traversable(r, x, y + 1)) {
                CROAK("room has up exit but adjacent tile is not traversable @ %s:%d", file, line);
              }
            }
            if (y == r->height - 1) {
              if (! room_tile_is_traversable(r, x, r->height - 2)) {
                CROAK("room has down exit but adjacent tile is not traversable @ %s:%d", file, line);
              }
            }
          } else if (c != CHARMAP_EMPTY) {
            //
            // Exclude corners
            //
            if ((x == 0) && (y == 0)) {
              continue;
            }
            if ((x == 0) && (y == r->height - 1)) {
              continue;
            }
            if ((x == r->width - 1) && (y == 0)) {
              continue;
            }
            if ((x == r->width - 1) && (y == r->height - 1)) {
              continue;
            }

            if ((y == 0) && has_exit_up) {
              CROAK("room has exit up and tiles in same row @ %s:%d", file, line);
              return;
            }
            if ((y == r->height - 1) && has_exit_down) {
              CROAK("room has exit down and tiles in same row @ %s:%d", file, line);
              return;
            }
            if ((x == 0) && has_exit_left) {
              CROAK("room has exit left and tiles in same column @ %s:%d", file, line);
              return;
            }
            if ((x == r->width - 1) && has_exit_right) {
              CROAK("room has exit right and tiles in same column @ %s:%d", file, line);
              return;
            }
          }
        }
      }
    }

    //
    // Check if the room is traversable
    //
    room_check_is_traversable(r);
  }

  //
  // Make alternate rooms
  //
  room_rotate(room_rotate(room_rotate(r)));
  room_rotate(room_rotate(room_rotate(room_flip_horiz(r))));

  room_scan(r);
}

//
// Get a random room.
//
static auto room_random_get(RoomType room_type) -> class Room *
{
  TRACE();

  if (room_all[ room_type ].empty()) {
    CROAK("no rooms of type %d", room_type);
  }

  //
  // Rooms with less than the normal chance are usually passed over when drawn
  //
  for (;;) {
    auto *r = room_all[ room_type ][ (size_t) (PCG_RANDOM_RANGE(0, (int) room_all[ room_type ].size())) ];
    if ((r->chance >= CHANCE_NORMAL) || (PCG_RANDOM_RANGE(0, CHANCE_NORMAL) < r->chance)) {
      return r;
    }
  }
}

//
// Dump a room
//
static void room_dump_con(class Room *r)
{
  TRACE();

  level_gen_mutex.lock();
  DBG("LEVELGEN: room %d @ %s:%d", r->id, r->file, r->line);
  TRACE_INDENT();

  for (int y = 0; y < r->height; y++) {
    std::string tmp;
    for (int x = 0; x < r->width; x++) {
      tmp += r->data[ (y * r->width) + x ];
    }
    con("[%s]", tmp.c_str());
  }

  con("-");
  level_gen_mutex.unlock();
}

//
// Dump a room
//
static void room_dump(class Room *r)
{
  TRACE();

  level_gen_mutex.lock();
  DBG("LEVELGEN: room %d @ %s:%d", r->id, r->file, r->line);
  TRACE_INDENT();

  for (int y = 0; y < r->height; y++) {
    std::string tmp;
    for (int x = 0; x < r->width; x++) {
      tmp += r->data[ (y * r->width) + x ];
    }
    DBG("[%s]", tmp.c_str());
  }

  DBG("-");
  level_gen_mutex.unlock();
}

//
// Dump all rooms
//
// NOLINTBEGIN
void rooms_dump(Gamep g)
// NOLINTEND
{
  TRACE();

  for (auto room_type = (int) (ROOM_TYPE_FIRST); room_type < (int) (ROOM_TYPE_MAX); room_type++) {
    for (auto *r : room_all[ room_type ]) {
      room_dump(r);
    }
  }
}

//
// Can we place a room here on the level?
//
[[nodiscard]] static auto room_can_place_char_at(LevelGen *lg, class Room *r, bpoint at, int rx, int ry) -> bool
{
  //
  // Check we have something to place here.
  //
  char const room_c = r->data[ (ry * r->width) + rx ];
  if ((room_c == CHARMAP_EMPTY)) [[unlikely]] {
    return true;
  }

  //
  // Where we're placing tiles
  //
  bpoint const p(rx + at.x, ry + at.y);

  //
  // We need one tile of edge around rooms.
  //
  if ((p.x <= 0)) [[unlikely]] {
    return false;
  }
  if ((p.x >= lg->map_width - 1)) [[unlikely]] {
    return false;
  }
  if ((p.y <= 0)) [[unlikely]] {
    return false;
  }
  if ((p.y >= lg->map_height - 1)) [[unlikely]] {
    return false;
  }

  //
  // Special door handling
  //
  if ((room_c == CHARMAP_JOIN)) [[unlikely]] {
    //
    // Doors can overlap.
    //
    if (lg->data[ p.x ][ p.y ].c == CHARMAP_JOIN) {
      return true;
    }
  }

  if (compiler_unused) {
    level_gen_dump(lg, "room place");
    room_dump(r);
  }

  //
  // Check all adjacent tiles for an adjacent room
  //
  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {

      if ((dx == 0) && (dy == 0)) {
        //
        // Check no room is here
        //
        if (lg->data[ p.x ][ p.y ].room != nullptr) {
          return false;
        }
      } else {
        //
        // Allow certain tiles, like water to be adjacent. This way a room can be created
        // right at the water edge.
        //
        switch (lg->data[ p.x + dx ][ p.y + dy ].c) {
          case CHARMAP_WATER :
          case CHARMAP_DEEP_WATER :
          case CHARMAP_LAVA :
          case CHARMAP_OBSIDIAN :
          case CHARMAP_CHASM :
          case CHARMAP_JOIN :
          case CHARMAP_BRIDGE :
          case CHARMAP_EMPTY :      break;
          default :                 return false;
        }
      }
    }
  }

  //
  // Can place here
  //
  return true;
}

//
// Can we place a room here on the level?
//
[[nodiscard]] static auto room_can_place_at(class LevelGen *lg, class Room *r, bpoint at) -> bool
{
  TRACE_DEBUG();

  //
  // Optimization, check edge tiles first
  //
  for (auto p : r->door_adjacent_tile) {
    if (! room_can_place_char_at(lg, r, at, p.x, p.y)) {
      return false;
    }
  }

  //
  // Check the room is clear to be placed here.
  //
  // Also check 1 adjoining tile
  //
  for (int ry = 0; ry < r->height; ry++) {
    for (int rx = 0; rx < r->width; rx++) {
      if (! room_can_place_char_at(lg, r, at, rx, ry)) {
        return false;
      }
    }
  }

  //
  // Can place here
  //
  return true;
}

//
// Place a room on the level
//
static void room_place_at(LevelGen *lg, class Room *r, bpoint at)
{
  TRACE_DEBUG();

  if (lg->debug) [[unlikely]] {
    if (r->file != nullptr) {
      DBG("LEVELGEN: place room %s:%d", r->file, r->line);
    }
  }

  //
  // The room should be clear to place at this point
  //
  for (int ry = 0; ry < r->height; ry++) {
    for (int rx = 0; rx < r->width; rx++) {
      //
      // Check we have something to place here.
      //
      char room_c = r->data[ (ry * r->width) + rx ];
      if (room_c == CHARMAP_EMPTY) {
        continue;
      }

      //
      // Check if we need to modify tiles when placing
      //
      switch (room_c) {
        case CHARMAP_CHASM_50 :
          if (d100() > 50) {
            room_c = CHARMAP_FLOOR;
          } else {
            room_c = CHARMAP_CHASM;
          }
          break;
        case CHARMAP_FLOOR_50 :
          if (d100() > 50) {
            room_c = CHARMAP_EMPTY;
          } else {
            room_c = CHARMAP_FLOOR;
          }
          break;
        default : break;
      }

      if (room_c == CHARMAP_EMPTY) {
        continue;
      }

      //
      // Where we're placing tiles
      //
      bpoint const p(rx + at.x, ry + at.y);

      if (room_c == CHARMAP_ENTRANCE) {
        lg->info.entrance_at.x = p.x;
        lg->info.entrance_at.y = p.y;
      }
      if (room_c == CHARMAP_EXIT) {
        lg->info.exit_at.x = p.x;
        lg->info.exit_at.y = p.y;
      }

      class Cell *cell = &lg->data[ p.x ][ p.y ];
      cell->c          = room_c;
      cell->room       = r;
    }
  }

  lg->rooms_placed[ r ] = true;
  lg->info.room_count   = (int) (lg->rooms_placed.size());
}

//
// Clean up rooms
//
void rooms_fini(Gamep g)
{
  TRACE();

  for (auto room_type = (int) (ROOM_TYPE_FIRST); room_type < (int) (ROOM_TYPE_MAX); room_type++) {
    for (auto *r : room_all[ room_type ]) {
      delete r;
    }
  }
}

//
// Read a fragment_alt char
//
[[nodiscard]] auto fragment_alt_char(class FragmentAlt *r, int x, int y) -> char
{
  if (x < 0) {
    return CHARMAP_EMPTY;
  }
  if (y < 0) {
    return CHARMAP_EMPTY;
  }
  if (x >= r->width) {
    return CHARMAP_EMPTY;
  }
  if (y >= r->height) {
    return CHARMAP_EMPTY;
  }

  return r->data[ (y * r->width) + x ];
}

//
// Rotate the current fragment_alt clockwise and put that into a new fragment_alt
//
static auto fragment_alt_rotate(class FragmentAlt *r) -> class FragmentAlt *
{
  TRACE();

  auto *n = new FragmentAlt();
  fragment_alts_all.push_back(n);
  fragment_alts_curr.push_back(n);

  n->id         = fragment_alt_no++;
  n->chance     = r->chance;
  n->room_flags = r->room_flags;
  n->file       = r->file;
  n->line       = r->line;
  n->width      = r->height;
  n->height     = r->width;
  n->data       = (char *) (MYZALLOC(r->width * r->height, "fragment_alt data"));

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      int const nx                    = n->width - y - 1;
      int const ny                    = x;
      n->data[ (ny * n->width) + nx ] = r->data[ (y * r->width) + x ];
    }
  }

  return n;
}

//
// Flip the current fragment_alt horizontally and put that into a new fragment_alt
//
static auto fragment_alt_flip_horiz(class FragmentAlt *r) -> class FragmentAlt *
{
  TRACE();

  auto *n = new FragmentAlt();
  fragment_alts_all.push_back(n);
  fragment_alts_curr.push_back(n);

  n->id         = fragment_alt_no++;
  n->chance     = r->chance;
  n->room_flags = r->room_flags;
  n->file       = r->file;
  n->line       = r->line;
  n->width      = r->width;
  n->height     = r->height;
  n->data       = (char *) (MYZALLOC(r->width * r->height, "fragment_alt data"));

  for (int y = 0; y < r->height; y++) {
    for (int x = 0; x < r->width; x++) {
      int const nx                    = r->width - x - 1;
      int const ny                    = y;
      n->data[ (ny * r->width) + nx ] = r->data[ (y * r->width) + x ];
    }
  }

  return n;
}

//
// Sanity check that the alternates just built line up with the fragments they will be attached to.
// Each alt is built in the same order as the fragment variants (original, 3 rotations, flip and
// its 3 rotations), so alt[i] must be the same size as fragment[i]. A mismatch would not crash,
// as reads are bounds checked, but the alt would be silently placed wrongly or truncated.
//
static void fragment_alt_check_matches_fragments(const char *file, int line)
{
  if (fragments_curr.empty()) {
    CROAK("fragment_alt has no preceding fragment_add in fragment_alt @ %s:%d", file, line);
  }

  if (fragment_alts_curr.size() != fragments_curr.size()) {
    CROAK("fragment_alt has %d variants but its fragment has %d in fragment_alt @ %s:%d", (int) (fragment_alts_curr.size()),
          (int) (fragments_curr.size()), file, line);
  }

  for (size_t i = 0; i < fragments_curr.size(); i++) {
    const auto *f = fragments_curr[ i ];
    const auto *a = fragment_alts_curr[ i ];

    if ((f->width != a->width) || (f->height != a->height)) {
      CROAK("fragment_alt is %dx%d but fragment is %dx%d (variant %d) in fragment_alt @ %s:%d, fragment @ %s:%d", a->width, a->height, f->width,
            f->height, (int) (i), file, line, f->file, f->line);
    }
  }
}

//
// Add a fragment_alt and copies with all possible rotations
//
[[nodiscard]] auto fragment_alt_add(Gamep g, int chance, uint32_t room_flags, const char *file, int line, ...) -> bool
{
  TRACE();

  va_list ap                  = {};
  int     fragment_alt_width  = 0;
  int     fragment_alt_height = 0;

  //
  // First scan, get width and height
  //
  va_start(ap, line);

  for (;;) {
    const char *fragment_alt_line = va_arg(ap, const char *);
    if (fragment_alt_line == nullptr) {
      break;
    }

    int const this_line_width = (int) (strlen(fragment_alt_line));

    if (fragment_alt_width == 0) {
      //
      // Get the fragment_alt width
      //
      fragment_alt_width = this_line_width;
    } else {
      //
      // Check width is constant
      //
      if (fragment_alt_width != this_line_width) {
        CROAK("fragment_alt has inconsistent width in fragment_alt @ %s:%d", file, line);
        return false;
      }
    }

    //
    // Check the fragment_alt contents are known characters
    //
    for (auto i = 0; i < fragment_alt_width; i++) {
      switch (fragment_alt_line[ i ]) {
        case CHARMAP_BARREL :             break;
        case CHARMAP_BRAZIER :            break;
        case CHARMAP_BRIDGE :             break;
        case CHARMAP_CHASM :              break;
        case CHARMAP_CHASM_50 :           break;
        case CHARMAP_CORRIDOR :           break;
        case CHARMAP_DEEP_WATER :         break;
        case CHARMAP_DOOR_LOCKED :        break;
        case CHARMAP_DOOR_SECRET :        break;
        case CHARMAP_MAGIC_WALL :         break;
        case CHARMAP_DOOR_UNLOCKED :      break;
        case CHARMAP_EMPTY :              break;
        case CHARMAP_ENTRANCE :           break;
        case CHARMAP_EXIT :               break;
        case CHARMAP_FLOOR :              break;
        case CHARMAP_DIRT :               break;
        case CHARMAP_FLOOR_50 :           break;
        case CHARMAP_FOLIAGE :            break;
        case CHARMAP_FUNGUS :             break;
        case CHARMAP_REEDS :              break;
        case CHARMAP_GRASS :              break;
        case CHARMAP_JOIN :               break;
        case CHARMAP_KEY :                break;
        case CHARMAP_LAVA :               break;
        case CHARMAP_OBSIDIAN :           break;
        case CHARMAP_MOB1 :               break;
        case CHARMAP_MOB2 :               break;
        case CHARMAP_MONST1 :             break;
        case CHARMAP_MONST2 :             break;
        case CHARMAP_PILLAR :             break;
        case CHARMAP_RUBBLE :             break;
        case CHARMAP_SPIDERWEB :          break;
        case CHARMAP_TELEPORT :           break;
        case CHARMAP_TRAP :               break;
        case CHARMAP_TREASURE :           break;
        case CHARMAP_WALL :               break;
        case CHARMAP_WALL_DO_NOT_REMOVE : break;
        case CHARMAP_VAULT :              break;
        case CHARMAP_WATER :              break;
        case CHARMAP_FIRE :               break;
        case CHARMAP_ROCK :               break;
        default :                         CROAK("fragment_alt has unknown char [%c] in fragment_alt @ %s:%d", fragment_alt_line[ i ], file, line); return false;
      }
    }

    fragment_alt_height++;
  }

  va_end(ap);

  //
  // Check the fragment_alt sizes
  //
  if (fragment_alt_width == 0) {
    CROAK("fragment_alt has no width in fragment_alt @ %s:%d", file, line);
    return false;
  }
  if (fragment_alt_height == 0) {
    CROAK("fragment_alt has no height in fragment_alt @ %s:%d", file, line);
    return false;
  }
  if (fragment_alt_width > MAP_SMALL_WIDTH) {
    CROAK("fragment_alt is too wide in fragment_alt @ %s:%d", file, line);
    return false;
  }
  if (fragment_alt_height > MAP_SMALL_HEIGHT) {
    CROAK("fragment_alt is too tall in fragment_alt @ %s:%d", file, line);
    return false;
  }

  //
  // Allocate space for the fragment_alt
  //
  auto *f = new FragmentAlt();
  fragment_alts_all.push_back(f);

  fragment_alts_curr.clear();
  fragment_alts_curr.push_back(f);

  f->id         = fragment_alt_no++;
  f->chance     = chance;
  f->room_flags = room_flags;
  f->file       = file;
  f->line       = line;
  f->width      = fragment_alt_width;
  f->height     = fragment_alt_height;
  f->data       = (char *) (MYZALLOC(fragment_alt_width * fragment_alt_height, "fragment_alt data"));

  //
  // Now read the fragment_alt again
  //
  va_start(ap, line);

  for (int y = 0; y < f->height; y++) {
    const char *fragment_alt_line = va_arg(ap, char *);
    for (int x = 0; x < f->width; x++) {
      auto c = fragment_alt_line[ x ];

      f->data[ (y * f->width) + x ] = c;
    }
  }

  va_end(ap);

  //
  // Make alternate fragment_alts
  //
  fragment_alt_rotate(fragment_alt_rotate(fragment_alt_rotate(f)));
  fragment_alt_rotate(fragment_alt_rotate(fragment_alt_rotate(fragment_alt_flip_horiz(f))));

  //
  // Catch authoring mistakes at load time
  //
  fragment_alt_check_matches_fragments(file, line);

  //
  // Push the alternatives onto the end of each fragment
  //
  int i = 0;
  for (auto *c : fragments_curr) {
    c->fragment_alts.push_back(fragment_alts_curr[ (size_t) (i++) ]);
  }

  return true;
}

//
// Get a random alt fragment.
//
[[nodiscard]] auto fragment_alt_random_get(Gamep g, Fragment *f, bpoint /*at*/) -> class FragmentAlt *
{
  TRACE();

  //
  // PCG_RANDOM_RANGE(0, 0) yields 0, so indexing an empty vector would be a null deref below
  //
  if (f->fragment_alts.empty()) {
    return nullptr;
  }

  auto roll  = d10000();
  int  tries = 0;
  while (tries++ < MAX_LEVEL_GEN_FRAGMENT_TRIES) {
    auto *a = f->fragment_alts[ (size_t) (PCG_RANDOM_RANGE(0, (int) f->fragment_alts.size())) ];

    if (roll < a->chance) {
      return a;
    }
  }
  return nullptr;
}

//
// Get a random alt fragment.
//
static auto fragment_alt_random_get(LevelGen *lg, Fragment *f, bpoint at) -> class FragmentAlt *
{
  TRACE();

  auto *r = lg->data[ at.x ][ at.y ].room;
  if (f->fragment_alts.empty()) {
    return nullptr;
  }

  auto roll  = d10000();
  int  tries = 0;
  while (tries++ < MAX_LEVEL_GEN_FRAGMENT_TRIES) {
    auto *a = f->fragment_alts[ (size_t) (PCG_RANDOM_RANGE(0, (int) f->fragment_alts.size())) ];

    bool skip = false;

    if (r != nullptr) {
      switch (r->room_type) {
        case ROOM_TYPE_ENTRANCE :
          if ((a->room_flags & ROOM_FLAG_ENTRANCE) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_NORMAL :
          if ((a->room_flags & ROOM_FLAG_NORMAL) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_EXIT :
          if ((a->room_flags & ROOM_FLAG_EXIT) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_LOCKED :
          if ((a->room_flags & ROOM_FLAG_LOCKED) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_SECRET :
          if ((a->room_flags & ROOM_FLAG_SECRET) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_HAS_KEY :
          if ((a->room_flags & ROOM_FLAG_HAS_KEY) == 0U) {
            skip = true;
          }
          break;
        case ROOM_TYPE_MAX : break;
      }
    }

    if (skip) {
      continue;
    }

    if (roll < a->chance) {
      return a;
    }
  }
  return nullptr;
}

//
// Dump a fragment_alt
//
static void fragment_alt_dump(class FragmentAlt *f)
{
  TRACE();

  level_gen_mutex.lock();
  DBG("LEVELGEN: FragmentAlt %d @ %s:%d", f->id, f->file, f->line);
  TRACE_INDENT();

  for (int y = 0; y < f->height; y++) {
    std::string tmp;
    for (int x = 0; x < f->width; x++) {
      tmp += f->data[ (y * f->width) + x ];
    }
    DBG("[%s]", tmp.c_str());
  }

  DBG("-");
  level_gen_mutex.unlock();
}

//
// Dump all fragment_alts
//
// NOLINTBEGIN
void fragment_alts_dump(Gamep g)
// NOLINTEND
{
  TRACE();

  for (auto *f : fragment_alts_all) {
    fragment_alt_dump(f);
  }
}

//
// Clean up fragment_alts
//
void fragment_alts_fini(Gamep g)
{
  TRACE();

  for (auto *f : fragment_alts_all) {
    delete f;
  }
}

[[nodiscard]] auto fragment_width(class Fragment *f) -> int { return f->width; }

[[nodiscard]] auto fragment_height(class Fragment *f) -> int { return f->height; }

//
// Read a fragment char
//
[[nodiscard]] auto fragment_char(class Fragment *f, int x, int y) -> char { return f->data[ (y * f->width) + x ]; }

//
// Rotate the current fragment clockwise and put that into a new fragment
//
static auto fragment_rotate(class Fragment *f) -> class Fragment *
{
  TRACE();

  auto *n = new Fragment();
  fragments_all.push_back(n);
  fragments_curr.push_back(n);

  n->id     = fragment_no++;
  n->chance = f->chance;
  n->file   = f->file;
  n->line   = f->line;
  n->width  = f->height;
  n->height = f->width;
  n->data   = (char *) (MYZALLOC(f->width * f->height, "fragment data"));

  for (int y = 0; y < f->height; y++) {
    for (int x = 0; x < f->width; x++) {
      int const nx                    = n->width - y - 1;
      int const ny                    = x;
      n->data[ (ny * n->width) + nx ] = f->data[ (y * f->width) + x ];
    }
  }

  return n;
}

//
// Flip the current fragment horizontally and put that into a new fragment
//
static auto fragment_flip_horiz(class Fragment *f) -> class Fragment *
{
  TRACE();

  auto *n = new Fragment();
  fragments_all.push_back(n);
  fragments_curr.push_back(n);

  n->id     = fragment_no++;
  n->chance = f->chance;
  n->file   = f->file;
  n->line   = f->line;
  n->width  = f->width;
  n->height = f->height;
  n->data   = (char *) (MYZALLOC(f->width * f->height, "fragment data"));

  for (int y = 0; y < f->height; y++) {
    for (int x = 0; x < f->width; x++) {
      int const nx                    = f->width - x - 1;
      int const ny                    = y;
      n->data[ (ny * f->width) + nx ] = f->data[ (y * f->width) + x ];
    }
  }

  return n;
}

//
// Add a fragment and copies with all possible rotations
//
[[nodiscard]] auto fragment_add(Gamep g, int chance, const char *file, int line, ...) -> bool
{
  TRACE();

  va_list ap              = {};
  int     fragment_width  = 0;
  int     fragment_height = 0;

  //
  // First scan, get width and height
  //
  va_start(ap, line);

  for (;;) {
    const char *fragment_line = va_arg(ap, const char *);
    if (fragment_line == nullptr) {
      break;
    }

    int const this_line_width = (int) (strlen(fragment_line));

    if (fragment_width == 0) {
      //
      // Get the fragment width
      //
      fragment_width = this_line_width;
    } else {
      //
      // Check width is constant
      //
      if (fragment_width != this_line_width) {
        CROAK("fragment has inconsistent width in fragment @ %s:%d", file, line);
        return false;
      }
    }

    //
    // Check the fragment contents are known characters
    //
    for (auto i = 0; i < fragment_width; i++) {
      switch (fragment_line[ i ]) {
        case CHARMAP_BARREL :             break;
        case CHARMAP_BRAZIER :            break;
        case CHARMAP_BRIDGE :             break;
        case CHARMAP_CHASM :              break;
        case CHARMAP_CHASM_50 :           break;
        case CHARMAP_DIRT :               break;
        case CHARMAP_CORRIDOR :           break;
        case CHARMAP_DEEP_WATER :         break;
        case CHARMAP_DOOR_LOCKED :        break;
        case CHARMAP_DOOR_SECRET :        break;
        case CHARMAP_MAGIC_WALL :         break;
        case CHARMAP_DOOR_UNLOCKED :      break;
        case CHARMAP_EMPTY :              break;
        case CHARMAP_ENTRANCE :           break;
        case CHARMAP_EXIT :               break;
        case CHARMAP_FLOOR :              break;
        case CHARMAP_FLOOR_50 :           break;
        case CHARMAP_FOLIAGE :            break;
        case CHARMAP_FUNGUS :             break;
        case CHARMAP_REEDS :              break;
        case CHARMAP_GRASS :              break;
        case CHARMAP_JOIN :               break;
        case CHARMAP_KEY :                break;
        case CHARMAP_LAVA :               break;
        case CHARMAP_OBSIDIAN :           break;
        case CHARMAP_MOB1 :               break;
        case CHARMAP_MOB2 :               break;
        case CHARMAP_MONST1 :             break;
        case CHARMAP_MONST2 :             break;
        case CHARMAP_PILLAR :             break;
        case CHARMAP_RUBBLE :             break;
        case CHARMAP_SPIDERWEB :          break;
        case CHARMAP_TELEPORT :           break;
        case CHARMAP_TRAP :               break;
        case CHARMAP_TREASURE :           break;
        case CHARMAP_WALL :               break;
        case CHARMAP_WALL_DO_NOT_REMOVE : break;
        case CHARMAP_VAULT :              break;
        case CHARMAP_WATER :              break;
        case CHARMAP_WILDCARD :           break;
        case CHARMAP_ROCK :               break;
        case CHARMAP_FIRE :               break;
        default :                         CROAK("fragment has unknown char [%c] in fragment @ %s:%d", fragment_line[ i ], file, line); return false;
      }
    }

    fragment_height++;
  }

  va_end(ap);

  //
  // Check the fragment sizes
  //
  if (fragment_width == 0) {
    CROAK("fragment has no width in fragment @ %s:%d", file, line);
    return false;
  }
  if (fragment_height == 0) {
    CROAK("fragment has no height in fragment @ %s:%d", file, line);
    return false;
  }
  if (fragment_width > MAP_SMALL_WIDTH) {
    CROAK("fragment is too wide in fragment @ %s:%d", file, line);
    return false;
  }
  if (fragment_height > MAP_SMALL_HEIGHT) {
    CROAK("fragment is too tall in fragment @ %s:%d", file, line);
    return false;
  }

  //
  // Allocate space for the fragment
  //
  auto *f = new Fragment();
  fragments_all.push_back(f);

  fragments_curr.clear();
  fragments_curr.push_back(f);

  f->id     = fragment_no++;
  f->chance = chance;
  f->file   = file;
  f->line   = line;
  f->width  = fragment_width;
  f->height = fragment_height;
  f->data   = (char *) (MYZALLOC(fragment_width * fragment_height, "fragment data"));

  //
  // Now read the fragment again
  //
  va_start(ap, line);

  for (int y = 0; y < f->height; y++) {
    const char *fragment_line = va_arg(ap, char *);
    for (int x = 0; x < f->width; x++) {
      auto c = fragment_line[ x ];

      f->data[ (y * f->width) + x ] = c;
    }
  }

  va_end(ap);

  //
  // Make alternate fragments
  //
  fragment_rotate(fragment_rotate(fragment_rotate(f)));
  fragment_rotate(fragment_rotate(fragment_rotate(fragment_flip_horiz(f))));

  return true;
}

//
// Get a random fragment.
//
[[nodiscard]] auto fragment_random_get(Gamep g) -> class Fragment *
{
  TRACE();

  if (fragments_all.empty()) {
    CROAK("no fragments");
  }

  auto roll  = d10000();
  int  tries = 0;
  while (tries++ < MAX_LEVEL_GEN_FRAGMENT_TRIES) {
    auto *f = fragments_all[ (size_t) (PCG_RANDOM_RANGE(0, (int) fragments_all.size())) ];
    if (roll < f->chance) {
      return f;
    }
  }
  return nullptr;
}

//
// Dump a fragment
//
static void fragment_dump(class Fragment *f)
{
  TRACE();

  level_gen_mutex.lock();
  DBG("LEVELGEN: fragment %d @ %s:%d", f->id, f->file, f->line);
  TRACE_INDENT();

  for (int y = 0; y < f->height; y++) {
    std::string tmp;
    for (int x = 0; x < f->width; x++) {
      tmp += f->data[ (y * f->width) + x ];
    }
    DBG("[%s]", tmp.c_str());
  }

  DBG("-");
  level_gen_mutex.unlock();
}

//
// Dump all fragments
//
// NOLINTBEGIN
void fragments_dump(Gamep g)
// NOLINTEND
{
  TRACE();

  for (auto *f : fragments_all) {
    fragment_dump(f);
  }
}

//
// Can we match a fragment against the location
//
[[nodiscard]] static auto fragment_match(LevelGen *lg, class Fragment *f, bpoint at) -> bool
{
  for (short ry = 0; ry < f->height; ry++) {
    for (short rx = 0; rx < f->width; rx++) {
      bpoint const p(rx + at.x, ry + at.y);

      auto c          = fragment_char(f, rx, ry);
      auto existing_c = lg->data[ p.x ][ p.y ].c;

      if (c == CHARMAP_WILDCARD) [[unlikely]] {
        if (level_char_is_tile_blocked_for_fragments(existing_c)) {
          return false;
        }
        continue;
      }

      if (c != existing_c) {
        return false;
      }
    }
  }

  //
  // Match
  //
  return true;
}

//
// Place the fragment
//
static auto fragment_put(LevelGen *lg, class Fragment *f, bpoint at) -> FragmentAlt *
{
  TRACE();

  if (f->fragment_alts.empty()) {
    fragment_dump(f);
    CROAK("no alternative fragments for fragment");
    return nullptr;
  }

  auto *a = fragment_alt_random_get(lg, f, at);
  if (a == nullptr) {
    return nullptr;
  }

  for (int ry = 0; ry < f->height; ry++) {
    for (int rx = 0; rx < f->width; rx++) {

      auto c = fragment_alt_char(a, rx, ry);
      if (c == CHARMAP_EMPTY) {
        continue;
      }

      bpoint const p(rx + at.x, ry + at.y);

      if ((p.x <= 0)) [[unlikely]] {
        continue;
      }
      if ((p.x >= lg->map_width - 1)) [[unlikely]] {
        continue;
      }
      if ((p.y <= 0)) [[unlikely]] {
        continue;
      }
      if ((p.y >= lg->map_height - 1)) [[unlikely]] {
        continue;
      }

      lg->data[ p.x ][ p.y ].c = c;
    }
  }

  return a;
}

//
// Map positions of each tile char, in row major order
//
using LevelGenCharIndex = std::array< std::vector< bpoint >, 256 >;

static void level_gen_char_index_build(LevelGen *lg, LevelGenCharIndex &index)
{
  for (auto &i : index) {
    i.clear();
  }

  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      index[ (uint8_t) (lg->data[ x ][ y ].c) ].emplace_back(x, y);
    }
  }
}

//
// Find all places the fragment matches, in row major order. Rather than testing every map position, pick
// the fragment tile that is rarest on the map and only test the positions that line up with it.
//
static void fragment_find_matches(LevelGen *lg, class Fragment *f, const LevelGenCharIndex &index, std::vector< bpoint > &cands)
{
  cands.clear();

  const std::vector< bpoint > *anchors  = nullptr;
  int                          anchor_x = 0;
  int                          anchor_y = 0;

  for (int ry = 0; ry < f->height; ry++) {
    for (int rx = 0; rx < f->width; rx++) {
      auto const c = fragment_char(f, rx, ry);
      if (c == CHARMAP_WILDCARD) {
        continue;
      }

      auto const &positions = index[ (uint8_t) (c) ];
      if ((anchors == nullptr) || (positions.size() < anchors->size())) {
        anchors  = &positions;
        anchor_x = rx;
        anchor_y = ry;
      }
    }
  }

  if (anchors == nullptr) {
    //
    // All wildcards; test everywhere
    //
    for (int y = 0; y < lg->map_height - f->height; y++) {
      for (int x = 0; x < lg->map_width - f->width; x++) {
        bpoint const at(x, y);
        if (fragment_match(lg, f, at)) {
          cands.push_back(at);
        }
      }
    }
    return;
  }

  for (auto const &p : *anchors) {
    int const x = p.x - anchor_x;
    int const y = p.y - anchor_y;

    if ((x < 0) || (y < 0) || (x >= lg->map_width - f->width) || (y >= lg->map_height - f->height)) {
      continue;
    }

    bpoint const at(x, y);
    if (fragment_match(lg, f, at)) {
      cands.push_back(at);
    }
  }
}

//
// Add fragments if we find any matches
//
static void level_gen_add_fragments(Gamep g, class LevelGen *lg)
{
  TRACE();

  int                          tries = 0;
  std::set< class Fragment * > tried;
  std::vector< bpoint >        cands;

  LevelGenCharIndex index;
  bool              index_stale = true;

  while (tries++ < MAX_LEVEL_GEN_FRAGMENT_TRIES) {
    //
    // Get a new fragment
    //
    auto *f = fragment_random_get(g);
    if (f == nullptr) {
      return;
    }

    //
    // Don't try the same fragment more than once
    //
    if (tried.contains(f)) {
      continue;
    }

    tried.insert(f);

    //
    // Find places to put the fragment
    //
    if (index_stale) {
      level_gen_char_index_build(lg, index);
      index_stale = false;
    }

    fragment_find_matches(lg, f, index, cands);

    if (cands.empty()) {
      continue;
    }

    int place_frag_tries = 0;

    while (place_frag_tries++ < (int) (cands.size() * 2)) {
      auto  cand = cands[ PCG_RAND() % cands.size() ];
      auto *alt  = fragment_put(lg, f, cand);
      if (alt == nullptr) {
        continue;
      }

      index_stale = true;

      if (lg->debug) [[unlikely]] {
        auto fragment_name
            = std::format("placed another fragment {}:{} with {}:{} at {},{}", f->file, f->line, alt->file, alt->line, cand.x, cand.y);
        level_gen_dump(lg, fragment_name.c_str());
      }

      break;
    }

    //
    // Have we tried all fragments?
    //
    if (tried.size() == fragments_all.size()) {
      break;
    }

    if (lg->info.fragment_count++ >= MAX_LEVEL_GEN_FRAGMENTS) {
      return;
    }
  }
}

//
// Clean up fragments
//
void fragments_fini(Gamep g)
{
  TRACE();

  for (auto *f : fragments_all) {
    delete f;
  }
}

//
// Add a level
//
void level_fixed_add(Gamep g, int chance, LevelType level_type, const std::string &alias, const char *file, int line,
                     const LevelGenOverrides &overrides, int dummy, ...)
{
  TRACE();

  va_list ap = {};

  int level_width  = 0;
  int level_height = 0;

  //
  // Ensure not too many of certain tiles
  //
  int exit_count     = 0;
  int entrance_count = 0;

  //
  // First scan, get width and height
  //
  va_start(ap, dummy);

  for (;;) {
    const char *level_line = va_arg(ap, const char *);
    if (level_line == nullptr) {
      break;
    }

    int const this_line_width = (int) (strlen(level_line));

    if (level_width == 0) {
      //
      // Get the level width
      //
      level_width = this_line_width;
    } else {
      //
      // Check width is constant
      //
      if (level_width != this_line_width) {
        CROAK("level has inconsistent width in level @ %s:%d", file, line);
        return;
      }
    }

    //
    // Check the level contents are known characters
    //
    for (auto i = 0; i < level_width; i++) {
      auto c = level_line[ i ];
      switch (c) {
        case CHARMAP_BARREL :             break;
        case CHARMAP_BRAZIER :            break;
        case CHARMAP_BRIDGE :             break;
        case CHARMAP_CHASM :              break;
        case CHARMAP_CHASM_50 :           break;
        case CHARMAP_CORRIDOR :           break;
        case CHARMAP_DEEP_WATER :         break;
        case CHARMAP_DOOR_SECRET :        break;
        case CHARMAP_MAGIC_WALL :         break;
        case CHARMAP_DIRT :               break;
        case CHARMAP_DOOR_UNLOCKED :      break;
        case CHARMAP_DOOR_LOCKED :        break;
        case CHARMAP_EMPTY :              break;
        case CHARMAP_FLOOR :              break;
        case CHARMAP_FLOOR_50 :           break;
        case CHARMAP_FOLIAGE :            break;
        case CHARMAP_REEDS :              break;
        case CHARMAP_GRASS :              break;
        case CHARMAP_JOIN :               break;
        case CHARMAP_KEY :                break;
        case CHARMAP_LAVA :               break;
        case CHARMAP_OBSIDIAN :           break;
        case CHARMAP_MOB1 :               break;
        case CHARMAP_MOB2 :               break;
        case CHARMAP_MONST1 :             break;
        case CHARMAP_MONST2 :             break;
        case CHARMAP_PILLAR :             break;
        case CHARMAP_RUBBLE :             break;
        case CHARMAP_SPIDERWEB :          break;
        case CHARMAP_TELEPORT :           break;
        case CHARMAP_TRAP :               break;
        case CHARMAP_TREASURE :           break;
        case CHARMAP_WALL :               break;
        case CHARMAP_WALL_DO_NOT_REMOVE : break;
        case CHARMAP_VAULT :              break;
        case CHARMAP_WATER :              break;
        case CHARMAP_STEAM :              break;
        case CHARMAP_SMOKE :              break;
        case CHARMAP_ROCK :               break;
        case CHARMAP_FUNGUS :             break;
        case CHARMAP_BORDER :             break;
        case CHARMAP_TEMPLE :             break;
        case CHARMAP_SPELL_STONE :        break;
        case CHARMAP_FIRE :               break;
        case CHARMAP_EXIT :
          if ((exit_count++) != 0) {
            if (level_type == LEVEL_TYPE_NORMAL) {
              CROAK("level has too many exits in level @ %s:%d", file, line);
              return;
            }
          }
          break;
        case CHARMAP_ENTRANCE :
          if ((entrance_count++) != 0) {
            CROAK("level has too many entrances in level @ %s:%d", file, line);
            return;
          }
          break;
        default :
          if (! overrides.o.contains(c)) {
            CROAK("level has unknown char [%c] in level @ %s:%d", level_line[ i ], file, line);
            return;
          }
      }
    }

    level_height++;
  }

  va_end(ap);

  //
  // Check the level sizes
  //
  if (level_width == 0) {
    CROAK("level has no width in level @ %s:%d", file, line);
    return;
  }
  if (level_height == 0) {
    CROAK("level has no height in level @ %s:%d", file, line);
    return;
  }
  if (level_width > MAP_WIDTH) {
    CROAK("level is too wide in level @ %s:%d", file, line);
    return;
  }
  if (level_height > MAP_HEIGHT) {
    CROAK("level is too tall in level @ %s:%d", file, line);
    return;
  }

  //
  // Allocate space for the level
  //
  auto *lf = new LevelFixed();
  level_fixed_all[ level_type ].push_back(lf);

  if (level_alias_all.contains(alias)) {
    CROAK("level alias \"%s\" is in use already @ %s:%d", alias.c_str(), file, line);
    return;
  }

  level_alias_all[ alias ] = lf;

  lf->id         = level_fixed_no++;
  lf->chance     = chance;
  lf->level_type = level_type;
  lf->alias      = alias;
  lf->file       = file;
  lf->line       = line;
  lf->width      = level_width;
  lf->height     = level_height;
  lf->overrides  = overrides;
  lf->data       = (char *) (MYZALLOC(lf->width * lf->height, "level data"));

  //
  // Now read the level again
  //
  va_start(ap, dummy);

  for (int y = 0; y < lf->height; y++) {
    const char *level_line = va_arg(ap, char *);
    for (int x = 0; x < lf->width; x++) {
      auto c = level_line[ x ];

      lf->data[ (y * lf->width) + x ] = c;
    }
  }

  va_end(ap);

  if (exit_count == 0) {
    if (level_type != LEVEL_TYPE_TEST) {
      CROAK("level has no exits @ %s:%d", file, line);
    }
    return;
  }
}

//
// Clean up levels
//
void levels_fini(Gamep g)
{
  TRACE();

  for (auto level_type = (int) (LEVEL_TYPE_FIRST); level_type < (int) (LEVEL_TYPE_ENUM_MAX); level_type++) {
    for (auto *lf : level_fixed_all[ level_type ]) {
      delete lf;
    }
  }
}

//
// Get a random level.
//
static auto level_random_get(LevelType level_type) -> class LevelFixed *
{
  TRACE();

  if (level_fixed_all[ level_type ].empty()) {
    ERR("no levels of type %d", level_type);
    return nullptr;
  }

  return level_fixed_all[ level_type ][ (size_t) (PCG_RANDOM_RANGE(0, (int) level_fixed_all[ level_type ].size())) ];
}

//
// Get the nth level
//
static auto level_n_get(LevelType level_type, int n) -> class LevelFixed *
{
  TRACE();

  if (level_fixed_all[ level_type ].empty()) {
    ERR("no levels of type %d", level_type);
    return nullptr;
  }

  auto max = level_fixed_all[ level_type ].size();

  return level_fixed_all[ level_type ][ (size_t) (n) % max ];
}

//
// Get a random level.
//
static auto level_fixed_find_by_name(const std::string &alias, LevelArrIdx level_arr_idx) -> class LevelFixed *
{
  TRACE();

  //
  // Add the level number to allow specification of specific depths
  //
  auto alt = alias + "." + std::to_string((int) (level_arr_idx) + 1);
  if (level_alias_all.contains(alt)) {
    return level_alias_all[ alt ];
  }

  //
  // Fallback to the level name and use the same level of all depths
  //
  if (level_alias_all.contains(alias)) {
    return level_alias_all[ alias ];
  }

  return nullptr;
}

//
// Convert a level into a single string
//
static auto level_gen_string(class LevelGen *lg, class LevelFixed *lf) -> std::string
{
  TRACE();

  std::string out;

  if (lf == nullptr) {
    ERR("no fixed level provided");
    return "";
  }

  if (lf->data == nullptr) {
    ERR("no fixed level data provided");
    return "";
  }

  if (lg == nullptr) {
    ERR("no destination level provided");
    return "";
  }

  //
  // Useful to have the chars in the common LevelGen structure for things like
  // counting.
  //
  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      auto c = lf->data[ (y * lg->map_width) + x ];
      if (c == 0) {
        c = CHARMAP_CHASM;
      }
      lg->data[ x ][ y ].c = c;
      out += c;
    }
  }

  return out;
}

//
// Convert a level into a single string
//
static auto level_gen_string(class LevelGen *lg) -> std::string
{
  TRACE();

  std::string out;

  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      auto c = lg->data[ x ][ y ].c;
      if (c == 0) {
        c = CHARMAP_CHASM;
      }
      lg->data[ x ][ y ].c = c;
      out += c;
    }
  }

  return out;
}

//
// Dump a level
//
static void level_gen_dump(LevelGen *lg, const char *msg)
{
  TRACE();

  level_gen_mutex.lock();
  if (msg != nullptr) {
    DBG("LEVELGEN: level: idx: %u num: %u (%s)", lg->level_arr_idx, lg->level_arr_idx + 1, msg);
  } else {
    DBG("LEVELGEN: level: idx: %u num: %u", lg->level_arr_idx, lg->level_arr_idx + 1);
  }
  DBG("--------------");
  TRACE();

  DBG("LEVELGEN: seed base         : %u", lg->info.seed_base);
  DBG("LEVELGEN: seed level        : %u", lg->info.seed_num);
  DBG("LEVELGEN: room count        : %d", lg->info.room_count);
  DBG("LEVELGEN: fragment count    : %d", lg->info.fragment_count);
  DBG("LEVELGEN: treasure count    : %d", lg->info.treasure_count);
  DBG("LEVELGEN: monst count       : %d (group1:%d group2:%d)", lg->info.monst_count, lg->info.monst1_count, lg->info.monst2_count);
  DBG("LEVELGEN: mob count         : %d (group1:%d group2:%d)", lg->info.mob_count, lg->info.mob1_count, lg->info.mob2_count);
  DBG("LEVELGEN: teleport count    : %d", lg->info.teleport_count);
  DBG("LEVELGEN: locked door count : %d", lg->info.door_locked_count);
  DBG("LEVELGEN: key count         : %d", lg->info.key_count);

  for (int y = 0; y < lg->map_height; y++) {
    std::string tmp;
    for (int x = 0; x < lg->map_width; x++) {
      auto c = lg->data[ x ][ y ].c;
      tmp += c;
    }
    DBG("LEVELGEN: [%s]", tmp.c_str());
  }

  DBG("LEVELGEN: -");

  //
  // Sometimes useful to see walkable paths
  //
  if (lg->debug) [[unlikely]] {
    for (int y = 0; y < lg->map_height; y++) {
      std::string tmp;
      for (int x = 0; x < lg->map_width; x++) {
        auto c = lg->data[ x ][ y ].c;

        switch (lg->data[ x ][ y ].c) {
          case CHARMAP_CHASM :
          case CHARMAP_DOOR_LOCKED :
          case CHARMAP_DOOR_SECRET :
          case CHARMAP_MAGIC_WALL :
          case CHARMAP_DOOR_UNLOCKED :
          case CHARMAP_ENTRANCE :
          case CHARMAP_EXIT :
          case CHARMAP_JOIN :
          case CHARMAP_KEY :
          case CHARMAP_BRIDGE :
          case CHARMAP_LAVA :
          case CHARMAP_OBSIDIAN :
          case CHARMAP_WALL :
          case CHARMAP_WALL_DO_NOT_REMOVE :
          case CHARMAP_VAULT :
          case CHARMAP_EMPTY :              break;
          case CHARMAP_BARREL :
          case CHARMAP_BRAZIER :
          case CHARMAP_CORRIDOR :
          case CHARMAP_FLOOR :
          case CHARMAP_FOLIAGE :
          case CHARMAP_FUNGUS :
          case CHARMAP_GRASS :
          case CHARMAP_MOB1 :
          case CHARMAP_MOB2 :
          case CHARMAP_MONST1 :
          case CHARMAP_MONST2 :
          case CHARMAP_PILLAR :
          case CHARMAP_RUBBLE :
          case CHARMAP_SPIDERWEB :
          case CHARMAP_REEDS :
          case CHARMAP_TELEPORT :
          case CHARMAP_TRAP :
          case CHARMAP_TREASURE :
            if (lg->info.on_path_entrance_to_exit[ x ][ y ] != 0U) {
              c = '_';
            }
            break;
        }

        tmp += c;
      }
      DBG("LEVELGEN: [%s]", tmp.c_str());
    }

    DBG("LEVELGEN: -");

    for (int y = 0; y < lg->map_height; y++) {
      std::string tmp;
      for (int x = 0; x < lg->map_width; x++) {
        auto  c = lg->data[ x ][ y ].c;
        auto *r = lg->data[ x ][ y ].room;

        if (r != nullptr) {
          c = 'r';
        } else {
          c = ' ';
        }

        tmp += c;
      }
      DBG("LEVELGEN: [%s]", tmp.c_str());
    }
    DBG("LEVELGEN: -");
  }

  level_gen_mutex.unlock();
}

//
// Level stats
//
static void level_gen_stats_dump(LevelGenAll *lga)
{
  TRACE();

  DBG("LEVELGEN: level generation errors:");
  DBG("LEVELGEN: - create level fail:               %d", lga->level_create_fail.load());
  DBG("LEVELGEN: - place first room fail:           %d", lga->level_place_first_room_fail.load());
  DBG("LEVELGEN: - place subsequent room fail:      %d", lga->level_place_subsequent_room_fail.load());
  DBG("LEVELGEN: - find door to place room fail:    %d", lga->level_find_door_fail_count.load());
  DBG("LEVELGEN: - tried to place a duplicate room: %d", lga->level_tried_to_place_existing_room_fail.load());
  DBG("LEVELGEN: - not enough rooms generated:      %d", lga->level_not_enough_rooms.load());
  DBG("LEVELGEN: - no exit room generated:          %d", lga->level_no_exit_room.load());
}

//
// Update the list of all doors, and return a new unwalked door to use
//
[[nodiscard]] static auto level_gen_random_door_get(LevelGen *lg, bpoint *door_out, class Room **room_out) -> bool
{
  TRACE();

  lg->doors_not_explored.clear();

  //
  // Build a vector of all doors that have not been walked before
  //
  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      //
      // Filter to doors
      //
      if (lg->data[ x ][ y ].c != CHARMAP_JOIN) {
        continue;
      }

      bpoint const p(x, y);

      //
      // If this door is walked already, ignore it
      //
      if (lg->doors_walked.contains(p)) {
        continue;
      }

      //
      // Add to the candidates
      //
      lg->doors_not_explored.emplace_back(x, y);
    }
  }

  //
  // Did we find any new doors?
  //
  if (lg->doors_not_explored.empty()) {
    if (lg->debug) [[unlikely]] {
      DBG("LEVELGEN: no more doors");
    }
    return false;
  }

  //
  // Return a random door
  //
  *door_out = lg->doors_not_explored[ (size_t) (PCG_RANDOM_RANGE(0, (int) lg->doors_not_explored.size())) ];
  *room_out = lg->data[ door_out->x ][ door_out->y ].room;

  //
  // Don't try this door again
  //
  lg->doors_walked[ *door_out ] = true;

  if (*room_out == nullptr) {
    ERR("found a door with no room");
  }

  return true;
}

//
// Place a room of the given type at a specific door
//
[[nodiscard]] static auto level_gen_place_room_at_door_intersection(LevelGenAll *lga, LevelGen *lg, const bpoint door_other,
                                                                    const RoomType room_type) -> bool
{
  TRACE();

  //
  // Try multiple rooms with this door
  //
  int room_place_tries   = 0;
  int room_width_failed  = 0;
  int room_height_failed = 0;

  while (room_place_tries++ < MAX_LEVEL_GEN_ROOM_PLACE_TRIES) {
    //
    // Get a new room we have not placed before to try to place
    //
    auto *r = room_random_get(room_type);
    if (lg->rooms_placed.contains(r)) {
      lga->level_tried_to_place_existing_room_fail++;
      continue;
    }

    //
    // If a certain size failed, do not try that or bigger again
    //
    if (room_width_failed != 0) {
      if (r->width >= room_width_failed) {
        continue;
      }
      if (r->height >= room_height_failed) {
        continue;
      }
    }

    //
    // For each door in the room, can it be placed to connect to the door passed in?
    //
    for (auto d : r->doors) {
      //
      // Place at the D joining rooms e.g.:
      //
      //       ...
      //     D....
      //       ...
      //
      // ...   ...
      // ....D....
      // ...   ...
      //
      bpoint const door_intersection_at = door_other - d;
      if (! room_can_place_at(lg, r, door_intersection_at)) {
        continue;
      }

      //
      // Place the room
      //
      room_place_at(lg, r, door_intersection_at);

      //
      // Have placed an exit?
      //
      if (r->room_type == ROOM_TYPE_EXIT) {
        lg->has_placed_ROOM_TYPE_EXIT = true;
        lg->room_exit                 = r;
      }

      if (r->room_type == ROOM_TYPE_LOCKED) {
        lg->has_placed_ROOM_TYPE_DOOR_LOCKED = true;
      }

      if (r->room_type == ROOM_TYPE_SECRET) {
        lg->has_placed_ROOM_TYPE_DOOR_SECRET = true;
      }

      if (r->room_type == ROOM_TYPE_HAS_KEY) {
        lg->has_placed_ROOM_TYPE_HAS_KEY = true;
      }

      //
      // Success
      //
      return true;
    }

    lga->level_place_subsequent_room_fail++;
    room_width_failed  = r->width;
    room_height_failed = r->height;
  }

  //
  // Failed
  //
  return false;
}

//
// Place a room of the given type at a random door
//
[[nodiscard]] static auto level_gen_create_another_room(LevelGenAll *lga, LevelGen *lg, RoomType room_type) -> bool
{
  TRACE();

  //
  // Find a random door that we have not walked before
  //
  bpoint      door_other = {};
  class Room *room_other = {}; // NOLINT
  if (! level_gen_random_door_get(lg, &door_other, &room_other)) {
    lga->level_find_door_fail_count++;
    return false;
  }

  //
  // If this door is too close, then switch to a normal room
  //
  if (room_type == ROOM_TYPE_EXIT) {
    bpoint const entrance(lg->info.entrance_at.x, lg->info.entrance_at.y);
    if (distance(door_other, entrance) < MIN_LEVEL_EXIT_DISTANCE) {
      room_type = ROOM_TYPE_NORMAL;
    }
  }

  //
  // Try multiple rooms with this door
  //
  if (level_gen_place_room_at_door_intersection(lga, lg, door_other, room_type)) {
    return true;
  }

  //
  // Try again
  //
  if (room_type == ROOM_TYPE_EXIT) {
    room_type = ROOM_TYPE_NORMAL;
    return level_gen_place_room_at_door_intersection(lga, lg, door_other, room_type);
  }

  return false;
}

//
// The first room has been placed. Place all the rest.
//
static void level_gen_create_remaining_rooms(LevelGenAll *lga, LevelGen *lg)
{
  TRACE();

  int        attempts                   = 0;
  bool const need_ROOM_TYPE_DOOR_LOCKED = d100() < LEVEL_GEN_CHANCE_OF_DOOR_LOCKED;

  //
  // Keep placing rooms until we hit the max allowed
  //
  while (std::cmp_less(lg->rooms_placed.size(), lg->max_room_count)) {
    if (lg->debug) [[unlikely]] {
      DBG("LEVELGEN: rooms placed %d (max %d) attempts %d doors-tried %d doors-not-tried %d", (int) (lg->rooms_placed.size()),
          lg->max_room_count, attempts, (int) (lg->doors_walked.size()), (int) (lg->doors_not_explored.size()));
    }

    //
    // Ensure we loop only so many times
    //
    if (attempts++ > MAX_LEVEL_GEN_TRIES_CREATE_ROOM) {
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: have tried enough times to place a room");
      }
      break;
    }

    //
    // Ran out of doors to try?
    //
    if (((int) (lg->doors_walked.size())) != 0) {
      if (lg->doors_not_explored.empty()) {
        if (lg->debug) [[unlikely]] {
          DBG("LEVELGEN: have tried all doors");
        }
        break;
      }
    }

    RoomType room_type = ROOM_TYPE_NORMAL;

    //
    // Special rooms? Keep trying to place until we can.
    //
    if (need_ROOM_TYPE_DOOR_LOCKED) {
      if (! lg->has_placed_ROOM_TYPE_DOOR_LOCKED) {
        if (d100() < 50) {
          room_type = ROOM_TYPE_LOCKED;
        }
      }

      if (lg->has_placed_ROOM_TYPE_DOOR_LOCKED) {
        if (! lg->has_placed_ROOM_TYPE_HAS_KEY) {
          room_type = ROOM_TYPE_HAS_KEY;
        }
      }
    }

    //
    // If we have not yet placed an exit room, should we?
    //
    if (! lg->has_placed_ROOM_TYPE_EXIT) {
      if (d100() < 50) {
        room_type = ROOM_TYPE_EXIT;
      } else if (std::cmp_greater(lg->rooms_placed.size(), lg->min_room_count)) {
        //
        // If we have the minimum rooms, then likely we're far enough away from
        // the start room now to try placing an exit room.
        //
        if (d100() < 50) {
          room_type = ROOM_TYPE_EXIT;
        }
      } else if (attempts > (MAX_LEVEL_GEN_TRIES_CREATE_ROOM / 2)) {
        //
        // If we're running out of room place attempts, try an exit room
        //
        if (d100() < 50) {
          room_type = ROOM_TYPE_EXIT;
        }
      }
    }

    if (lg->debug) [[unlikely]] {
      level_gen_dump(lg, "placed another room");
    }

    //
    // Create another room if possible
    //
    if (! level_gen_create_another_room(lga, lg, room_type)) {
      continue;
    }

    //
    // If we are out of doors to walk, no point in continuing.
    //
    if (lg->doors_not_explored.empty()) {
      return;
    }
  }
}

//
// Place the first room
//
[[nodiscard]] static auto level_gen_create_first_room(LevelGen *lg) -> bool
{
  TRACE();

  //
  // Choose a centralized random start point for the rooms
  //
  int const border = lg->map_width / 4;
  int       x      = 0;
  int       y      = 0;

  //
  // Start somewhere central
  //
  x = PCG_RANDOM_RANGE(border, lg->map_width - border);
  y = PCG_RANDOM_RANGE(border, lg->map_height - border);

  //
  // Centralize the first levels
  //
  if (lg->level_arr_idx <= LEVEL_GRID_ACROSS) {
    x = lg->map_width / 2;
    y = lg->map_height / 2;
  }

  //
  // Choose a random first room and place it
  //
  auto *r = lg->room_entrance = room_random_get(ROOM_TYPE_ENTRANCE);
  if (r == nullptr) {
    CROAK("failed to find start room");
    return false;
  }

  bpoint at(x, y);
  at.x = (int8_t) (at.x - (r->width / 2));
  at.y = (int8_t) (at.y - (r->height / 2));

  if (! room_can_place_at(lg, r, at)) {
    if (lg->level_arr_idx == 0U) {
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: failed to place first room at %d,%d", at.x, at.y);
        level_gen_dump(lg, "failed to place first room");
        room_dump(r);
      }
    }
    return false;
  }

  room_place_at(lg, r, at);

  //
  // Placed the first room
  //
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "placed first room");
  }

  return true;
}

static void cave_dump(class LevelGen *lg)
{
  uint8_t x = 0;
  uint8_t y = 0;

  std::print("+");
  for (x = 0; std::cmp_less(x, lg->map_width); x++) {
    std::print("-");
  }
  std::print("+");
  std::println("");

  for (y = 0; std::cmp_less(y, lg->map_height); y++) {
    std::print("|");
    for (x = 0; std::cmp_less(x, lg->map_width); x++) {
      if (lg->cave.curr[ x + MAP_LEVEL_CELLULAR_BORDER ][ y + MAP_LEVEL_CELLULAR_BORDER ] != 0U) {
        std::print("x");
      } else {
        std::print(" ");
      }
    }
    std::print("|");
    std::println("");
  }

  std::print("+");
  for (x = 0; std::cmp_less(x, lg->map_width); x++) {
    std::print("-");
  }
  std::print("+");
  std::println("");
}

//
// Place a single large pool of water/lava/chasm on the level
//
static void level_gen_single_large_blob_in_center(Gamep g, class LevelGen *lg, char c)
{
  uint8_t        x               = 0;
  uint8_t        y               = 0;
  uint32_t const fill_prob       = LEVEL_BLOB_GEN_FILL_PROB;
  int const      r1              = 10; // higher r1 gives a more rounded look
  int const      r2              = 4;  // larger r2 gives a smaller pool
  int const      map_generations = 3;

  //
  // Generate a cave
  //
  cave_create(g, &lg->cave, fill_prob, r1, r2, map_generations);

  //
  // Keep a single large blob for the lake
  //
  cave_generation_keep_largest_blob(g, &lg->cave);

  //
  // And put in the middle of the level
  //
  cave_generation_center_blob(g, &lg->cave);

  if (compiler_unused) {
    cave_dump(lg);
    level_gen_dump(lg, __FUNCTION__);
  }

  //
  // Add central bridges?
  //
  bool add_bridge_across {};
  bool add_bridge_down {};
  auto r      = d100();
  auto chance = LEVEL_GEN_CHANCE_OF_CENTRAL_BRIDGE / 2;

  if (c == CHARMAP_CHASM) {
    chance *= 2;
  }

  if (r < chance) {
    add_bridge_across = true;
  } else if (r > 100 - chance) {
    add_bridge_down = true;
  }

  for (x = 0; std::cmp_less(x, lg->map_width); x++) {
    for (y = 0; std::cmp_less(y, lg->map_height); y++) {
      if (lg->cave.curr[ x + MAP_LEVEL_CELLULAR_BORDER ][ y + MAP_LEVEL_CELLULAR_BORDER ] != 0U) {

        switch (lg->data[ x ][ y ].c) {
          case CHARMAP_BARREL :
          case CHARMAP_BRAZIER :
          case CHARMAP_BRIDGE :
          case CHARMAP_CHASM :
          case CHARMAP_CORRIDOR :
          case CHARMAP_DOOR_LOCKED :
          case CHARMAP_DOOR_SECRET :
          case CHARMAP_MAGIC_WALL :
          case CHARMAP_DOOR_UNLOCKED :
          case CHARMAP_ENTRANCE :
          case CHARMAP_EXIT :
          case CHARMAP_FLOOR :
          case CHARMAP_FOLIAGE :
          case CHARMAP_FUNGUS :
          case CHARMAP_REEDS :
          case CHARMAP_GRASS :
          case CHARMAP_JOIN :
          case CHARMAP_KEY :
          case CHARMAP_LAVA :
          case CHARMAP_OBSIDIAN :
          case CHARMAP_MOB1 :
          case CHARMAP_MOB2 :
          case CHARMAP_MONST1 :
          case CHARMAP_MONST2 :
          case CHARMAP_PILLAR :
          case CHARMAP_RUBBLE :
          case CHARMAP_SPIDERWEB :
          case CHARMAP_TELEPORT :
          case CHARMAP_TRAP :
          case CHARMAP_TREASURE :
          case CHARMAP_WALL :
          case CHARMAP_VAULT :
            //
            // No water / chasm etc...
            //
            break;
          case CHARMAP_EMPTY :
            //
            // Water / chasm / etc...
            //
            if (add_bridge_down && (x == lg->map_width / 2)) {
              lg->data[ x ][ y ].c = CHARMAP_BRIDGE;
            } else if (add_bridge_across && (y == lg->map_height / 2)) {
              lg->data[ x ][ y ].c = CHARMAP_BRIDGE;
            } else {
              lg->data[ x ][ y ].c = c;
            }
            break;
        }
      }
    }
  }
}

//
// Add grass or other blobby things
//
static void level_gen_blob(Gamep g, LevelGen *lg, char c)
{
  uint8_t        x               = 0;
  uint8_t        y               = 0;
  uint32_t const fill_prob       = LEVEL_BLOB_GEN_FILL_PROB;
  int const      r1              = 4; // higher r1 gives a more rounded look
  int const      r2              = 4; // larger r2 gives a smaller pool
  int const      map_generations = 3;

  //
  // Generate a cave
  //
  cave_create(g, &lg->cave, fill_prob, r1, r2, map_generations);

  if (compiler_unused) {
    if (lg->level_arr_idx == 0U) {
      cave_dump(lg);
    }
    level_gen_dump(lg, "cave gen");
  }

  for (x = 0; std::cmp_less(x, lg->map_width); x++) {
    for (y = 0; std::cmp_less(y, lg->map_height); y++) {
      if (lg->cave.curr[ x + MAP_LEVEL_CELLULAR_BORDER ][ y + MAP_LEVEL_CELLULAR_BORDER ] != 0U) {
        switch (lg->data[ x ][ y ].c) {
          case CHARMAP_BARREL :
          case CHARMAP_BRAZIER :
          case CHARMAP_BRIDGE :
          case CHARMAP_CHASM :
          case CHARMAP_CHASM_50 :
          case CHARMAP_CORRIDOR :
          case CHARMAP_DEEP_WATER :
          case CHARMAP_DOOR_LOCKED :
          case CHARMAP_DOOR_SECRET :
          case CHARMAP_DOOR_UNLOCKED :
          case CHARMAP_MAGIC_WALL :
          case CHARMAP_EMPTY :
          case CHARMAP_ENTRANCE :
          case CHARMAP_EXIT :
          case CHARMAP_FLOOR_50 :
          case CHARMAP_FOLIAGE :
          case CHARMAP_FUNGUS :
          case CHARMAP_REEDS :
          case CHARMAP_GRASS :
          case CHARMAP_JOIN :
          case CHARMAP_KEY :
          case CHARMAP_LAVA :
          case CHARMAP_OBSIDIAN :
          case CHARMAP_MOB1 :
          case CHARMAP_MOB2 :
          case CHARMAP_MONST1 :
          case CHARMAP_MONST2 :
          case CHARMAP_PILLAR :
          case CHARMAP_RUBBLE :
          case CHARMAP_SPIDERWEB :
          case CHARMAP_TELEPORT :
          case CHARMAP_TRAP :
          case CHARMAP_TREASURE :
          case CHARMAP_WALL :
          case CHARMAP_WALL_DO_NOT_REMOVE :
          case CHARMAP_VAULT :
          case CHARMAP_WILDCARD :
            //
            // No item
            //
            break;
          case CHARMAP_FLOOR :
          case CHARMAP_WATER :
          case CHARMAP_DIRT :
            if (c == CHARMAP_FOLIAGE) {
              //
              // Don't place obscuring foliage in the entrance room
              //
              if (! level_gen_is_room_entrance(g, lg, x, y)) {
                lg->data[ x ][ y ].c = c;
              }
            } else {
              lg->data[ x ][ y ].c = c;
            }
            break;
        }
      }
    }
  }
}

//
// Create rooms from the current seed
//
static auto level_gen_new_class(Gamep g, LevelArrIdx level_arr_idx, uint32_t attempt) -> class LevelGen *
{
  TRACE();

  auto *lg = new LevelGen();

  lg->info.seed_base = game_seed_num_get(g);

  //
  // Per thread seed that increments each time we fail. Hopefully this avoids dup levels.
  //
  uint32_t const seed = (lg->info.seed_base * 1001) + (uint32_t) ((level_arr_idx + 1) * LEVEL_ARR_IDX_MAX) + attempt;
  PCG_SRAND(seed);

  lg->info.seed_num = seed;
  lg->level_arr_idx = level_arr_idx;

  //
  // Do not change the dungeon size based on difficulty, else it's impossible to play different
  // characters on the same dungeon seed
  //
  if (d100() < 50) {
    lg->map_width  = MAP_SMALL_WIDTH;
    lg->map_height = MAP_SMALL_HEIGHT;
  } else if (d100() < 50) {
    lg->map_width  = MAP_MED_WIDTH;
    lg->map_height = MAP_MED_HEIGHT;
  } else {
    lg->map_width  = MAP_WIDTH;
    lg->map_height = MAP_HEIGHT;
  }

  lg->min_room_count = MIN_LEVEL_ROOM_COUNT + (level_arr_idx / 10);
  lg->max_room_count = lg->min_room_count + 20;
  lg->debug          = DEBUG2;

  return lg;
}

//
// Is this a special named level? or some kind of boss level?
//
[[nodiscard]] static auto level_gen_is_special_level(LevelGenAll *lga, LevelArrIdx level_arr_idx) -> bool
{
  TRACE();

  if (! g_level_opt.level_name.empty()) {
    //
    // Test level
    //
    return true;
  }

  if (level_type_is_boss_level(level_arr_idx)) {
    //
    // Boss level
    //
    return true;
  }

  if (lga->is_treasure_level[ level_arr_idx ]) {
    //
    // Treasure level
    //
    return true;
  }

  return false;
}

//
// Create rooms from the current seed
//
static auto level_proc_gen_create_rooms(Gamep g, LevelGenAll *lga, LevelArrIdx level_arr_idx) -> class LevelGen *
{
  TRACE();

  LevelGen *lg = {};

  bool add_blob {};
  bool add_blob_set {};

  for (int level_gen_tries = 0; level_gen_tries < MAX_LEVEL_GEN_TRIES_FOR_SAME_SEED; level_gen_tries++) {
    //
    // Start with a fresh level each try
    //
    delete lg;
    lg = level_gen_new_class(g, level_arr_idx, (uint32_t) (level_gen_tries));

    if (! add_blob_set) {
      add_blob     = d100() < LEVEL_BLOB_GEN_PROB;
      add_blob_set = true;
    }

    //
    // Add a blob of hazard in the center of the level
    //
    if (add_blob) {
      //
      // The blob type
      //
      auto blob_type_chance = d100();
      char blob_type        = CHARMAP_WATER;

      if (blob_type_chance < LEVEL_BLOB_LAVA_GEN_PROB + level_arr_idx) {
        blob_type = CHARMAP_LAVA;
      } else if (blob_type_chance < LEVEL_BLOB_CHASM_GEN_PROB) {
        blob_type = CHARMAP_CHASM;
      } else {
        blob_type = CHARMAP_WATER;
      }

      level_gen_single_large_blob_in_center(g, lg, blob_type);
    }

    //
    // Place the first room
    //
    bool first_room_placed = false;
    for (auto attempts = 0; attempts < MAX_LEVEL_GEN_TRIES_CREATE_FIRST_ROOM; attempts++) {
      if (level_gen_create_first_room(lg)) {
        first_room_placed = true;
        break;
      }
    }
    if (! first_room_placed) {
      lga->level_place_first_room_fail++;
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: failed to create room with seed: %s, no first room", game_seed_name_get(g));
      }
      continue;
    }

    //
    // Place the remaining rooms
    //
    level_gen_create_remaining_rooms(lga, lg);

    //
    // Check we have enough rooms. Add a few more for deeper levels.
    //
    if (std::cmp_less(lg->rooms_placed.size(), lg->min_room_count)) {
      lga->level_not_enough_rooms++;
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: failed to create room with seed: %s, not enough rooms", game_seed_name_get(g));
      }
      continue;
    }

    //
    // Check we have an exit room
    //
    if (! lg->has_placed_ROOM_TYPE_EXIT) {
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: failed to create room with seed: %s, no exit", game_seed_name_get(g));
      }
      lga->level_no_exit_room++;
      continue;
    }

    //
    // Add grass or other blobby features
    //
    level_gen_blob(g, lg, CHARMAP_GRASS);
    level_gen_blob(g, lg, CHARMAP_FOLIAGE);

    //
    // Success
    //
    return lg;
  }

  //
  // Read the debug flag before the level is freed.
  //
  auto const debug = (lg != nullptr) && lg->debug;

  delete lg;
  lg = nullptr;

  lga->level_create_fail++;

  if (debug) [[unlikely]] {
    DBG("LEVELGEN: failed to create room with seed: %s", game_seed_name_get(g));
  }

  return nullptr;
}

//
// Get rid of tiles that go nowhere
//
[[nodiscard]] static auto level_gen_trim_dead_tiles(class LevelGen *lg) -> bool
{
  TRACE();

  bool did_something = false;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_CORRIDOR :
        case CHARMAP_TRAP :
        case CHARMAP_DOOR_UNLOCKED :
        case CHARMAP_DOOR_LOCKED :
        case CHARMAP_JOIN :
          {
            //
            // Check the door/corridor goes from and to somewhere. Diagonals don't count.
            //
            int walkable_tile = 0;

            walkable_tile += level_gen_tile_is_traversable(lg, x - 1, y) ? 1 : 0;
            walkable_tile += level_gen_tile_is_traversable(lg, x + 1, y) ? 1 : 0;
            walkable_tile += level_gen_tile_is_traversable(lg, x, y - 1) ? 1 : 0;
            walkable_tile += level_gen_tile_is_traversable(lg, x, y + 1) ? 1 : 0;

            if (walkable_tile <= 1) {
              lg->data[ x ][ y ].c    = CHARMAP_EMPTY;
              lg->data[ x ][ y ].room = nullptr;
              did_something           = true;
            }
            break;
          }
        case CHARMAP_FLOOR :
          {
            //
            // Choose 3 not 4 nebs to make the rooms have fewer single random tiles
            // on the edges. Makes it look more formed.
            //
            int empty_tile = 0;

            empty_tile += (lg->data[ x - 1 ][ y ].c == CHARMAP_EMPTY) ? 1 : 0;
            empty_tile += (lg->data[ x + 1 ][ y ].c == CHARMAP_EMPTY) ? 1 : 0;
            empty_tile += (lg->data[ x ][ y - 1 ].c == CHARMAP_EMPTY) ? 1 : 0;
            empty_tile += (lg->data[ x ][ y + 1 ].c == CHARMAP_EMPTY) ? 1 : 0;

            if (empty_tile >= 3) {
              lg->data[ x ][ y ].c    = CHARMAP_EMPTY;
              lg->data[ x ][ y ].room = nullptr;
              did_something           = true;
            }
            break;
          }
      }
    }
  }
  return did_something;
}

//
// Keep track of which room is connected to another via a door
//
static void level_gen_scan_connected_rooms(class LevelGen *lg)
{
  TRACE();

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_JOIN :
          {
            {
              auto *room_a = lg->data[ x - 1 ][ y ].room;
              auto *room_b = lg->data[ x + 1 ][ y ].room;

              if ((room_a != nullptr) && (room_b != nullptr)) {
                if (room_a < room_b) {
                  std::pair< class Room *, class Room * > const conn(room_a, room_b);
                  lg->rooms_connected[ conn ] = true;
                } else {
                  std::pair< class Room *, class Room * > const conn(room_b, room_a);
                  lg->rooms_connected[ conn ] = true;
                }
              }
            }

            {
              auto *room_a = lg->data[ x ][ y + 1 ].room;
              auto *room_b = lg->data[ x ][ y - 1 ].room;

              if ((room_a != nullptr) && (room_b != nullptr)) {
                if (room_a < room_b) {
                  std::pair< class Room *, class Room * > const conn(room_a, room_b);
                  lg->rooms_connected[ conn ] = true;
                } else {
                  std::pair< class Room *, class Room * > const conn(room_b, room_a);
                  lg->rooms_connected[ conn ] = true;
                }
              }
            }

            break;
          }
      }
    }
  }
}

//
// Add corridors between rooms that are not connected
// Shortest distance is 2, which is ". ."
//
static void level_gen_connect_adjacent_rooms_with_distance_and_chance(class LevelGen *lg, int dist, int chance)
{
  TRACE();

  const std::initializer_list< bpoint > directions = {bpoint(-1, 0), bpoint(1, 0), bpoint(0, -1), bpoint(0, 1)};

  for (int y = dist; y < lg->map_height - dist - 1; y++) {
    for (int x = dist; x < lg->map_width - dist - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_JOIN :
          {
            //
            // Decrease the chance of connecting leaf rooms so we don't get too many
            //
            if (d100() > chance) {
              continue;
            }

            for (auto direction : directions) {

              //
              // Bridge or corridor?
              //
              bool bridge_candidate = false;

              //
              // Check there is nothing in the way
              //
              bool has_clear_path = true;
              for (auto d = 1; d < dist; d++) {
                bpoint const adj(x + (direction.x * d), y + (direction.y * d));
                switch (lg->data[ adj.x ][ adj.y ].c) {
                  case CHARMAP_WATER :
                  case CHARMAP_DEEP_WATER :
                  case CHARMAP_CHASM :
                  case CHARMAP_LAVA :
                  case CHARMAP_OBSIDIAN :
                  case CHARMAP_EMPTY :      break;
                  default :                 has_clear_path = false; break;
                }
                if (! has_clear_path) {
                  break;
                }

                //
                // No bridges next to bridges
                //
                // Also only have a bridge if there is some hazard to cross
                //
                for (auto delta : directions) {
                  switch (lg->data[ adj.x + delta.x ][ adj.y + delta.y ].c) {
                    case CHARMAP_WATER :
                    case CHARMAP_DEEP_WATER :
                    case CHARMAP_CHASM : //
                      bridge_candidate = true;
                      break;
                    case CHARMAP_BRIDGE : //
                      has_clear_path = false;
                      break;
                    default : break;
                  }
                }
                if (! has_clear_path) {
                  break;
                }
              }

              if (! has_clear_path) {
                continue;
              }

              //
              // Check there is a room at the end of the blank space
              //
              bpoint const dest(x + (direction.x * dist), y + (direction.y * dist));
              if (lg->data[ dest.x ][ dest.y ].c != CHARMAP_FLOOR) {
                continue;
              }

              auto *room_a = lg->data[ x ][ y ].room;
              auto *room_b = lg->data[ dest.x ][ dest.y ].room;

              //
              // Check the two rooms at either end of the corridor are different.
              //
              if (room_a == room_b) {
                continue;
              }

              //
              // Both ends must belong to a room; the entrance checks below dereference them
              //
              if ((room_a == nullptr) || (room_b == nullptr)) {
                continue;
              }

              //
              // Keep connections to the start room minimal
              //
              if (room_a->room_type == ROOM_TYPE_ENTRANCE) {
                continue;
              }
              if (room_b->room_type == ROOM_TYPE_ENTRANCE) {
                continue;
              }

              std::pair< class Room *, class Room * > conn;
              if ((room_a != nullptr) && (room_b != nullptr)) {
                if (room_a < room_b) {
                  conn.first  = room_a;
                  conn.second = room_b;
                } else {
                  conn.first  = room_b;
                  conn.second = room_a;
                }
              }

              //
              // If the rooms are not connected, then join them via a corridor
              //
              if (! lg->rooms_connected.contains(conn)) {
                lg->rooms_adj_connected++;
                lg->rooms_connected[ conn ] = true;

                auto fill_char = CHARMAP_CORRIDOR;
                if (d100() < MAX_LEVEL_GEN_MIN_BRIDGE_LEN_CHANCE) {
                  fill_char = CHARMAP_BRIDGE;
                }

                for (auto d = 1; d < dist; d++) {
                  bpoint const adj(x + (direction.x * d), y + (direction.y * d));

                  if (bridge_candidate) {
                    lg->data[ adj.x ][ adj.y ].c = CHARMAP_BRIDGE;
                  } else {
                    if (dist > MAX_LEVEL_GEN_MIN_BRIDGE_LEN) {
                      lg->data[ adj.x ][ adj.y ].c = fill_char;
                    } else {
                      lg->data[ adj.x ][ adj.y ].c = CHARMAP_CORRIDOR;
                    }
                  }

                  lg->data[ adj.x ][ adj.y ].room = room_a;
                }
              }
            }

            break;
          }
      }
    }
  }
}

//
// Add corridors between rooms that are not connected
// Shortest distance is 2, which is ". ."
//
static void level_gen_connect_adjacent_rooms(class LevelGen *lg)
{
  TRACE();

  const std::initializer_list< std::pair< int, int > > dists = {
      std::pair(2 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(3 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(4 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(5 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(6 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(7 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(8 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(9 /* corridor length */, 80 /* percentage chance of occurring */),
      std::pair(10 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(11 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(12 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(13 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(14 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(15 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(16 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(17 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(18 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(19 /* corridor length */, 40 /* percentage chance of occurring */),
      std::pair(20 /* corridor length */, 40 /* percentage chance of occurring */),
  };
  for (auto d : dists) {
    level_gen_connect_adjacent_rooms_with_distance_and_chance(lg, d.first, d.second);
  }
}

//
// Make bridges dramatic by adding chasms around them
//
static void level_gen_add_chasms_around_bridges(class LevelGen *lg)
{
  TRACE();

  char const bridge_type = CHARMAP_CHASM;

  //
  // Create the bridge
  //
  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_BRIDGE :
          {
            if (lg->data[ x - 1 ][ y ].c == CHARMAP_EMPTY) {
              lg->data[ x - 1 ][ y ].c = bridge_type;
            }
            if (lg->data[ x + 1 ][ y ].c == CHARMAP_EMPTY) {
              lg->data[ x + 1 ][ y ].c = bridge_type;
            }
            if (lg->data[ x ][ y - 1 ].c == CHARMAP_EMPTY) {
              lg->data[ x ][ y - 1 ].c = bridge_type;
            }
            if (lg->data[ x ][ y + 1 ].c == CHARMAP_EMPTY) {
              lg->data[ x ][ y + 1 ].c = bridge_type;
            }
            break;
          }
      }
    }
  }
}

//
// Grow lakes, chasms etc...
//
static void level_gen_grow_hazards(class LevelGen *lg)
{
  TRACE();

  char changed[ MAP_WIDTH ][ MAP_HEIGHT ] = {};

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      switch (c) {
        case CHARMAP_CHASM :
        case CHARMAP_LAVA :
        case CHARMAP_WATER :
          if (d100() < 50) {
            continue;
          }

          if (lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x - 1 ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x - 1 ][ y + 1 ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x + 1 ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x + 1 ][ y + 1 ] = c;
            }
          }
          if (lg->data[ x - 1 ][ y ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x - 1 ][ y ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x + 1 ][ y ] = c;
            }
          }
          if (lg->data[ x ][ y - 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x ][ y + 1 ].c == CHARMAP_EMPTY) {
            if (d100() < 50) {
              changed[ x ][ y + 1 ] = c;
            }
          }
          break;
      }
    }
  }

  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      auto c = changed[ x ][ y ];
      if (c != 0) {
        lg->data[ x ][ y ].c = c;
      }
    }
  }
}

//
// Grow island of safety
//
static void level_gen_grow_islands(class LevelGen *lg)
{
  TRACE();

  char changed[ MAP_WIDTH ][ MAP_HEIGHT ] = {};

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      switch (c) {
        case CHARMAP_DIRT :

          if (lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x - 1 ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x - 1 ][ y + 1 ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x + 1 ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x + 1 ][ y + 1 ] = c;
            }
          }
          if (lg->data[ x - 1 ][ y ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x - 1 ][ y ] = c;
            }
          }
          if (lg->data[ x + 1 ][ y ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x + 1 ][ y ] = c;
            }
          }
          if (lg->data[ x ][ y - 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x ][ y - 1 ] = c;
            }
          }
          if (lg->data[ x ][ y + 1 ].c == CHARMAP_WATER) {
            if (d100() < 50) {
              changed[ x ][ y + 1 ] = c;
            }
          }
          break;
      }
    }
  }

  for (int y = 0; y < lg->map_height; y++) {
    for (int x = 0; x < lg->map_width; x++) {
      auto c = changed[ x ][ y ];
      if (c != 0) {
        lg->data[ x ][ y ].c = c;
      }
    }
  }
}

//
// Add islands of safety
//
static void level_gen_add_islands(class LevelGen *lg)
{
  TRACE();

  char changed[ MAP_WIDTH ][ MAP_HEIGHT ] = {};

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      switch (c) {
        case CHARMAP_CHASM :
        case CHARMAP_LAVA :
        case CHARMAP_WATER :
          if (d100() < 95) {
            continue;
          }

          if (/* top left  */ lg->data[ x - 1 ][ y - 1 ].c == c &&
              /* bot right */ lg->data[ x - 1 ][ y + 1 ].c == c &&
              /* top right */ lg->data[ x + 1 ][ y - 1 ].c == c &&
              /* bot right */ lg->data[ x + 1 ][ y + 1 ].c == c &&
              /* left      */ lg->data[ x - 1 ][ y ].c == c &&
              /* right     */ lg->data[ x + 1 ][ y ].c == c &&
              /* top       */ lg->data[ x ][ y - 1 ].c == c &&
              /* bot       */ lg->data[ x ][ y + 1 ].c == c) {
            changed[ x ][ y ] = CHARMAP_DIRT;
          }
          break;
      }
    }
  }

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = changed[ x ][ y ];
      if (c != 0) {
        lg->data[ x ][ y ].c = c;
      }
    }
  }
}

//
// Make bridges dramatic by adding chasms around them
//
static void level_gen_add_walls_around_rooms(class LevelGen *lg)
{
  TRACE();

  const std::initializer_list< bpoint > points = {
      bpoint(-1, -1), bpoint(1, -1), bpoint(0, -1), bpoint(-1, 0), bpoint(1, 0), bpoint(0, 0), bpoint(-1, 1), bpoint(1, 1), bpoint(0, 1),
  };

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      if (lg->data[ x ][ y ].room != nullptr) {
        for (auto delta : points) {
          auto X = x + delta.x;
          auto Y = y + delta.y;
          if (level_char_is_replaceable_by_walls(lg, X, Y, lg->data[ X ][ Y ].c)) {
            lg->data[ X ][ Y ].c = CHARMAP_WALL;
          }
        }
      }
    }
  }
}

//
// Is this tile in the entrance?
//
[[nodiscard]] auto level_gen_is_room_entrance(Gamep g, LevelGen *lg, int x, int y) -> bool
{
  TRACE();

  if (lg == nullptr) { // tests
    return false;
  }

  if (is_oob(x, y)) [[unlikely]] {
    return false;
  }

  auto *r = lg->data[ x ][ y ].room;
  return (r != nullptr) && (lg->room_entrance == r);
}

//
// Is this tile in the entrance?
//
[[nodiscard]] auto level_gen_is_room_entrance(Gamep g, LevelGen *lg, bpoint at) -> bool { return level_gen_is_room_entrance(g, lg, at.x, at.y); }

//
// Is this tile in the exit?
//
[[nodiscard]] auto level_gen_is_room_exit(Gamep g, LevelGen *lg, int x, int y) -> bool
{
  TRACE();

  if (lg == nullptr) { // tests
    return false;
  }

  if (is_oob(x, y)) [[unlikely]] {
    return false;
  }

  auto *r = lg->data[ x ][ y ].room;
  return (r != nullptr) && (lg->room_exit == r);
}

//
// Is this tile in the exit?
//
[[nodiscard]] auto level_gen_is_room_exit(Gamep g, LevelGen *lg, bpoint at) -> bool { return level_gen_is_room_exit(g, lg, at.x, at.y); }

//
// Is this room locked?
//
[[nodiscard]] auto level_gen_is_room_locked(Gamep g, LevelGen *lg, int x, int y) -> bool
{
  TRACE();

  if (lg == nullptr) { // tests
    return false;
  }

  if (is_oob(x, y)) [[unlikely]] {
    return false;
  }

  auto *r = lg->data[ x ][ y ].room;
  return (r != nullptr) && (r->room_type == ROOM_TYPE_LOCKED);
}

//
// Is this tile in the entrance?
//
[[nodiscard]] auto level_gen_is_room_locked(Gamep g, LevelGen *lg, bpoint at) -> bool { return level_gen_is_room_locked(g, lg, at.x, at.y); }

//
// Is this room secret?
//
[[nodiscard]] auto level_gen_is_room_secret(Gamep g, LevelGen *lg, int x, int y) -> bool
{
  TRACE();

  if (lg == nullptr) { // tests
    return false;
  }

  if (is_oob(x, y)) [[unlikely]] {
    return false;
  }

  auto *r = lg->data[ x ][ y ].room;
  return (r != nullptr) && (r->room_type == ROOM_TYPE_SECRET);
}

//
// Is this tile in the entrance?
//
[[nodiscard]] auto level_gen_is_room_secret(Gamep g, LevelGen *lg, bpoint at) -> bool { return level_gen_is_room_secret(g, lg, at.x, at.y); }

//
// Is this room has_key?
//
[[nodiscard]] auto level_gen_is_room_has_key(Gamep g, LevelGen *lg, int x, int y) -> bool
{
  TRACE();

  if (lg == nullptr) { // tests
    return false;
  }

  if (is_oob(x, y)) [[unlikely]] {
    return false;
  }

  auto *r = lg->data[ x ][ y ].room;
  return (r != nullptr) && (r->room_type == ROOM_TYPE_HAS_KEY);
}

//
// Hide secret doors
//
static void level_gen_add_foliage_around_secret_doors(Gamep g, class LevelGen *lg)
{
  TRACE();

  for (int y = 2; y < lg->map_height - 2; y++) {
    for (int x = 2; x < lg->map_width - 2; x++) {
      auto c = lg->data[ x ][ y ].c;
      switch (c) {
        case CHARMAP_WATER :
        case CHARMAP_DEEP_WATER :
        case CHARMAP_LAVA :
        case CHARMAP_OBSIDIAN :
        case CHARMAP_CHASM_50 :
        case CHARMAP_EMPTY :
        case CHARMAP_WALL :
        case CHARMAP_WALL_DO_NOT_REMOVE :
        case CHARMAP_BRAZIER :
        case CHARMAP_BRIDGE :
        case CHARMAP_CORRIDOR :
        case CHARMAP_ENTRANCE :
        case CHARMAP_EXIT :
        case CHARMAP_FLOOR :
        case CHARMAP_FLOOR_50 :
        case CHARMAP_FOLIAGE :
        case CHARMAP_FUNGUS :
        case CHARMAP_REEDS :
        case CHARMAP_GRASS :
        case CHARMAP_JOIN :
        case CHARMAP_MOB1 :
        case CHARMAP_MOB2 :
        case CHARMAP_DOOR_UNLOCKED :
        case CHARMAP_SPIDERWEB :
        case CHARMAP_MAGIC_WALL :
        case CHARMAP_MONST1 :
        case CHARMAP_MONST2 :             break;
        case CHARMAP_VAULT :
        case CHARMAP_DOOR_SECRET :
          for (int dy = -2; dy <= 2; dy++) {
            for (int dx = -2; dx <= 2; dx++) {
              auto X = x - dx;
              auto Y = y - dy;
              if (is_oob(X, Y)) {
                continue;
              }
              auto d = lg->data[ X ][ Y ].c;
              if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                if (d100() < LEVEL_GEN_CHANCE_OF_RUBBLE_AROUND_DOOR_SECRET) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_RUBBLE;
                }
                if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_DOOR_SECRET) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
        case CHARMAP_TRAP :
          for (int dy = -2; dy <= 2; dy++) {
            for (int dx = -2; dx <= 2; dx++) {
              auto X = x - dx;
              auto Y = y - dy;
              if (is_oob(X, Y)) {
                continue;
              }
              auto d = lg->data[ X ][ Y ].c;
              if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_TRAPS) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
                if (d100() < LEVEL_GEN_CHANCE_OF_RUBBLE_AROUND_TRAPS) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_RUBBLE;
                }
              }
            }
          }
          break;

        case CHARMAP_PILLAR :
        case CHARMAP_BARREL :
        case CHARMAP_TREASURE :
        case CHARMAP_RUBBLE :
          for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
              auto d = lg->data[ x - dx ][ y - dy ].c;
              if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_ITEMS) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
        case CHARMAP_DOOR_LOCKED :
          for (int dy = -2; dy <= 2; dy++) {
            for (int dx = -2; dx <= 2; dx++) {
              auto X = x - dx;
              auto Y = y - dy;
              if (is_oob(X, Y)) {
                continue;
              }
              auto d = lg->data[ X ][ Y ].c;
              if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_DOOR_LOCKED) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
        case CHARMAP_CHASM :
          //
          // No foliage in starting rooms. Makes it harder to see
          //
          if (level_gen_is_room_entrance(g, lg, x, y)) {
            continue;
          }

          for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
              auto d = lg->data[ x - dx ][ y - dy ].c;
              if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_CHASMS) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
        case CHARMAP_TELEPORT :
          for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
              auto d = lg->data[ x - dx ][ y - dy ].c;
              if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_TELEPORTS) {
                if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
        case CHARMAP_KEY :
          for (int dy = -2; dy <= 2; dy++) {
            for (int dx = -2; dx <= 2; dx++) {
              auto X = x - dx;
              auto Y = y - dy;
              if (is_oob(X, Y)) {
                continue;
              }
              auto d = lg->data[ X ][ Y ].c;
              if (d100() < LEVEL_GEN_CHANCE_OF_FOLIAGE_AROUND_KEYS) {
                if ((d == CHARMAP_EMPTY) || (d == CHARMAP_FLOOR)) {
                  lg->data[ x - dx ][ y - dy ].c = CHARMAP_FOLIAGE;
                }
              }
            }
          }
          break;
      }
    }
  }
}

//
// e.g. chasm next to water
//
[[nodiscard]] static auto level_gen_remove_water_conflicts(class LevelGen *lg) -> bool
{
  TRACE();

  bool did_something = false;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;
      if (c == CHARMAP_WATER) {
        if ((lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_LAVA) || lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y - 1 ].c = CHARMAP_OBSIDIAN;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_LAVA) || lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y + 1 ].c = CHARMAP_OBSIDIAN;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_LAVA) || lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y - 1 ].c = CHARMAP_OBSIDIAN;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_LAVA) || lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y + 1 ].c = CHARMAP_OBSIDIAN;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y ].c == CHARMAP_LAVA) || lg->data[ x - 1 ][ y ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y ].c = CHARMAP_OBSIDIAN;
          did_something            = true;
        }
        if ((lg->data[ x + 1 ][ y ].c == CHARMAP_LAVA) || lg->data[ x + 1 ][ y ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y ].c = CHARMAP_OBSIDIAN;
          did_something            = true;
        }
        if ((lg->data[ x ][ y - 1 ].c == CHARMAP_LAVA) || lg->data[ x ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x ][ y - 1 ].c = CHARMAP_OBSIDIAN;
          did_something            = true;
        }
        if ((lg->data[ x ][ y + 1 ].c == CHARMAP_LAVA) || lg->data[ x ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x ][ y + 1 ].c = CHARMAP_OBSIDIAN;
          did_something            = true;
        }
      }
    }
  }
  return did_something;
}

//
// e.g. chasm next to lava
//
[[nodiscard]] static auto level_gen_remove_lava_conflicts(class LevelGen *lg) -> bool
{
  TRACE();

  bool did_something = false;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;
      if (c == CHARMAP_LAVA) {
        if ((lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y - 1 ].c = CHARMAP_LAVA;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y + 1 ].c = CHARMAP_LAVA;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y - 1 ].c = CHARMAP_LAVA;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y + 1 ].c = CHARMAP_LAVA;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y ].c == CHARMAP_CHASM) {
          lg->data[ x - 1 ][ y ].c = CHARMAP_LAVA;
          did_something            = true;
        }
        if ((lg->data[ x + 1 ][ y ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y ].c == CHARMAP_CHASM) {
          lg->data[ x + 1 ][ y ].c = CHARMAP_LAVA;
          did_something            = true;
        }
        if ((lg->data[ x ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x ][ y - 1 ].c == CHARMAP_CHASM) {
          lg->data[ x ][ y - 1 ].c = CHARMAP_LAVA;
          did_something            = true;
        }
        if ((lg->data[ x ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x ][ y + 1 ].c == CHARMAP_CHASM) {
          lg->data[ x ][ y + 1 ].c = CHARMAP_LAVA;
          did_something            = true;
        }
      }
    }
  }
  return did_something;
}

//
// e.g. water next to chasm
//
[[nodiscard]] static auto level_gen_remove_chasm_conflicts(class LevelGen *lg) -> bool
{
  TRACE();

  bool did_something = false;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;
      if (c == CHARMAP_CHASM) {
        if ((lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_LAVA) {
          lg->data[ x - 1 ][ y - 1 ].c = CHARMAP_CHASM;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_LAVA) {
          lg->data[ x - 1 ][ y + 1 ].c = CHARMAP_CHASM;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_LAVA) {
          lg->data[ x + 1 ][ y - 1 ].c = CHARMAP_CHASM;
          did_something                = true;
        }
        if ((lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_LAVA) {
          lg->data[ x + 1 ][ y + 1 ].c = CHARMAP_CHASM;
          did_something                = true;
        }
        if ((lg->data[ x - 1 ][ y ].c == CHARMAP_WATER) || lg->data[ x - 1 ][ y ].c == CHARMAP_LAVA) {
          lg->data[ x - 1 ][ y ].c = CHARMAP_CHASM;
          did_something            = true;
        }
        if ((lg->data[ x + 1 ][ y ].c == CHARMAP_WATER) || lg->data[ x + 1 ][ y ].c == CHARMAP_LAVA) {
          lg->data[ x + 1 ][ y ].c = CHARMAP_CHASM;
          did_something            = true;
        }
        if ((lg->data[ x ][ y - 1 ].c == CHARMAP_WATER) || lg->data[ x ][ y - 1 ].c == CHARMAP_LAVA) {
          lg->data[ x ][ y - 1 ].c = CHARMAP_CHASM;
          did_something            = true;
        }
        if ((lg->data[ x ][ y + 1 ].c == CHARMAP_WATER) || lg->data[ x ][ y + 1 ].c == CHARMAP_LAVA) {
          lg->data[ x ][ y + 1 ].c = CHARMAP_CHASM;
          did_something            = true;
        }
      }
    }
  }
  return did_something;
}

//
// Remove tiles that do not go together, like water next to lava
//
static void level_gen_remove_conflicting_tiles(class LevelGen *lg)
{
  TRACE();

  while (level_gen_remove_water_conflicts(lg)) {
    ;
  }
  while (level_gen_remove_lava_conflicts(lg)) {
    ;
  }
  while (level_gen_remove_chasm_conflicts(lg)) {
    ;
  }
}

//
// Change water to deep water if possible
//
static void level_gen_create_water_deep(class LevelGen *lg)
{
  TRACE();

  char changed[ MAP_WIDTH ][ MAP_HEIGHT ] = {};

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      switch (c) {
        case CHARMAP_WATER :
          if (d100() < 10) {
            continue;
          }

          if (/* top left  */ lg->data[ x - 1 ][ y - 1 ].c == c &&
              /* bot right */ lg->data[ x - 1 ][ y + 1 ].c == c &&
              /* top right */ lg->data[ x + 1 ][ y - 1 ].c == c &&
              /* bot right */ lg->data[ x + 1 ][ y + 1 ].c == c &&
              /* left      */ lg->data[ x - 1 ][ y ].c == c &&
              /* right     */ lg->data[ x + 1 ][ y ].c == c &&
              /* top       */ lg->data[ x ][ y - 1 ].c == c &&
              /* bot       */ lg->data[ x ][ y + 1 ].c == c) {
            changed[ x ][ y ] = CHARMAP_DEEP_WATER;
          }
          break;
      }
    }
  }

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = changed[ x ][ y ];
      if (c != 0) {
        lg->data[ x ][ y ].c = c;
      }
    }
  }
}

//
// See what's on the level
//
static void level_gen_count_items(class LevelGen *lg)
{
  TRACE();

  lg->info.monst_count       = 0;
  lg->info.monst1_count      = 0;
  lg->info.monst2_count      = 0;
  lg->info.mob_count         = 0;
  lg->info.mob1_count        = 0;
  lg->info.mob2_count        = 0;
  lg->info.treasure_count    = 0;
  lg->info.teleport_count    = 0;
  lg->info.door_locked_count = 0;
  lg->info.key_count         = 0;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      switch (c) {
        case CHARMAP_MONST1 :
          lg->info.monst_count++;
          lg->info.monst1_count++;
          break;
        case CHARMAP_MONST2 :
          lg->info.monst_count++;
          lg->info.monst2_count++;
          break;
        case CHARMAP_MOB1 :
          lg->info.mob_count++;
          lg->info.mob1_count++;
          break;
        case CHARMAP_MOB2 :
          lg->info.mob_count++;
          lg->info.mob2_count++;
          break;
        case CHARMAP_TREASURE : //
          lg->info.treasure_count++;
          break;
        case CHARMAP_TELEPORT :
          //
          // Must have > 1 teleport
          //
          lg->info.teleport_count++;
          break;
        case CHARMAP_DOOR_LOCKED :
          //
          // Must have > 1 key
          //
          lg->info.door_locked_count++;
          break;
        case CHARMAP_KEY :
          //
          // Must have > 1 key
          //
          lg->info.key_count++;
          break;
      }
    }
  }
}

//
// Try to add some more content
//
static void level_gen_add_missing_monsts_and_treasure(LevelGen *lg, int nmonst, int ntreasure)
{
  TRACE();

  auto border = LEVEL_GEN_BORDER_FOR_ITEM_PLACEMENT;

  //
  // Place all the monsters we can
  //
  while (nmonst-- > 0) {
    auto x = PCG_RANDOM_RANGE(border, lg->map_width - border);
    auto y = PCG_RANDOM_RANGE(border, lg->map_height - border);
    auto c = lg->data[ x ][ y ].c;

    switch (c) {
      case CHARMAP_FLOOR :
        auto *r = lg->data[ x ][ y ].room;
        if ((r != nullptr) && (lg->room_entrance == r)) {
          continue;
        }

        if (d100() < 90) {
          lg->data[ x ][ y ].c = CHARMAP_MONST1;
        } else {
          lg->data[ x ][ y ].c = CHARMAP_MONST2;
        }
        lg->info.monst_count++;
    }
  }

  //
  // Place all the treasure we can
  //
  while (ntreasure-- > 0) {
    auto x = PCG_RANDOM_RANGE(border, lg->map_width - border);
    auto y = PCG_RANDOM_RANGE(border, lg->map_height - border);
    auto c = lg->data[ x ][ y ].c;

    switch (c) {
      case CHARMAP_FLOOR :
        auto *r = lg->data[ x ][ y ].room;
        if ((r != nullptr) && (lg->room_entrance == r)) {
          continue;
        }

        lg->data[ x ][ y ].c = CHARMAP_TREASURE;
        lg->info.treasure_count++;
    }
  }
}

//
// For locked doors, need to add a corresponding key
//
static void level_gen_add_missing_keys_do(class LevelGen *lg)
{
  TRACE();

  auto border = LEVEL_GEN_BORDER_FOR_ITEM_PLACEMENT;

  //
  // First try to place the key in an ordinary room, i.e. not the entrance, exit or the locked
  // room itself (the key must be findable without opening its own door). If that fails, place
  // it on any floor tile, as a locked door with no key at all would be worse.
  //
  for (auto strict : {true, false}) {
    auto tries = MAX_LEVEL_GEN_PLACE_MISSING_KEY_TRIES;

    while (tries-- > 0) {
      auto kx = PCG_RANDOM_RANGE(border, lg->map_width - border);
      auto ky = PCG_RANDOM_RANGE(border, lg->map_height - border);

      if (lg->data[ kx ][ ky ].c != CHARMAP_FLOOR) {
        continue;
      }

      if (strict) {
        auto *r = lg->data[ kx ][ ky ].room;
        if ((r != nullptr) && ((r->flags & ROOM_FLAG_LOCKED) != 0U)) {
          continue;
        }
        if ((r != nullptr) && (lg->room_entrance == r)) {
          continue;
        }
        if ((r != nullptr) && (lg->room_exit == r)) {
          continue;
        }
      }

      lg->data[ kx ][ ky ].c = CHARMAP_KEY;
      return;
    }
  }
}

//
// For secret doors, need to add a corresponding key
//
static void level_gen_add_missing_keys(class LevelGen *lg)
{
  TRACE();

  int tries = lg->info.door_locked_count;
  tries -= lg->info.key_count;

  while (tries-- > 0) {
    level_gen_add_missing_keys_do(lg);
  }
}

//
// Find the quadrant with the most of this thing and remove one from that quadrant.
// This helps to keep the level balanced.
//
[[nodiscard]] static auto level_gen_remove_thing_balanced_by_grid(class LevelGen *lg, char what) -> bool
{
  TRACE();

  std::vector< bpoint > cands[ 4 ];
  size_t                max_quadrant = 0;
  size_t                max_count    = 0;

  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;
      if (c != what) {
        continue;
      }

      //
      // Four distinct quadrants, 0..3
      //
      int const qx = (x * 2) / lg->map_width;
      int const qy = (y * 2) / lg->map_height;
      int const q  = qx + (qy * 2);

      cands[ q ].emplace_back(x, y);

      //
      // Track the quadrant with the most things in it (compare counts, not the quadrant index)
      //
      if (cands[ q ].size() > max_count) {
        max_count    = cands[ q ].size();
        max_quadrant = (size_t) (q);
      }
    }
  }

  const auto &most_cands = cands[ max_quadrant ];
  if (most_cands.empty()) {
    return false;
  }

  auto cand                      = most_cands[ PCG_RAND() % most_cands.size() ];
  lg->data[ cand.x ][ cand.y ].c = CHARMAP_FLOOR;
  return true;
}

//
// For secret doors, need to add a corresponding key
//
static void level_gen_remove_additional_keys(class LevelGen *lg)
{
  TRACE();

  int tries = lg->info.key_count;
  tries -= lg->info.door_locked_count;

  while (tries-- > 0) {
    (void) level_gen_remove_thing_balanced_by_grid(lg, CHARMAP_KEY);
  }
}

[[nodiscard]] static auto level_gen_max_monsters_per_level(Gamep g) -> int
{
  TRACE();

  switch (game_difficulty_get(g)) {
    case THING_DIFFICULTY_EASY_1 : //
      return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_1;
    case THING_DIFFICULTY_2 : //
      return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_2;
    case THING_DIFFICULTY_3 : //
      return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_3;
    case THING_DIFFICULTY_4 : //
      return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_4;
    case THING_DIFFICULTY_HARDEST_5 : //
      return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_5;
    case THING_DIFFICULTY_ENUM_MAX : CROAK("unhandled game difficulty");
  }
  return MAX_LEVEL_GEN_MAX_MONST_PER_LEVEL_DIFFICULTY_1;
}

//
// Too many monsters?
//
static void level_gen_remove_additional_monsts(Gamep g, class LevelGen *lg)
{
  TRACE();

  auto max_monsts = level_gen_max_monsters_per_level(g);

  {
    int tries = lg->info.monst_count - max_monsts;
    while (tries-- > 0) {
      if (level_gen_remove_thing_balanced_by_grid(lg, CHARMAP_MONST1)) {
        lg->info.monst_count--;
      }
    }
  }

  {
    int tries = lg->info.monst_count - max_monsts;
    while (tries-- > 0) {
      (void) level_gen_remove_thing_balanced_by_grid(lg, CHARMAP_MONST2);
    }
  }
}

//
// Too many mobs?
//
static void level_gen_remove_additional_mobs(class LevelGen *lg)
{
  TRACE();

  {
    int tries = lg->info.mob_count - MAX_LEVEL_GEN_MAX_MOB_PER_LEVEL;
    while (tries-- > 0) {
      if (level_gen_remove_thing_balanced_by_grid(lg, CHARMAP_MOB1)) {
        lg->info.mob_count--;
      }
    }
  }

  {
    int tries = lg->info.mob_count - MAX_LEVEL_GEN_MAX_MOB_PER_LEVEL;
    while (tries-- > 0) {
      (void) level_gen_remove_thing_balanced_by_grid(lg, CHARMAP_MOB2);
    }
  }
}

//
// Try to add some more content
//
static void level_gen_add_missing_monsts_and_treasure(class LevelGen *lg)
{
  TRACE();

  auto tries = MAX_LEVEL_GEN_MIN_MONST_PLACE_TRY;
  while (tries-- > 0) {
    int const need_monsts   = MAX_LEVEL_GEN_MIN_MONST_PER_LEVEL - lg->info.monst_count;
    int const need_treasure = MAX_LEVEL_GEN_MIN_TREASURE_PER_LEVEL - lg->info.treasure_count;

    if ((need_monsts > 0) || (need_treasure > 0)) {
      level_gen_add_missing_monsts_and_treasure(lg, need_monsts, need_treasure);
    }
  }
}

//
// Try to add a telport on the main path
//
[[nodiscard]] static auto level_gen_add_missing_teleport_do(class LevelGen *lg, const std::vector< bpoint > &cands) -> bool
{
  TRACE();

  //
  // Place an additional teleport
  //
  auto tries = MAX_LEVEL_GEN_PLACE_ADDITIONAL_TELEPORT_TRIES;
  while (tries-- > 0) {
    auto  cand = cands[ PCG_RAND() % cands.size() ];
    auto  x    = cand.x;
    auto  y    = cand.y;
    auto *r    = lg->data[ x ][ y ].room;

    if ((r != nullptr) && (lg->room_entrance == r)) {
      continue;
    }
    if ((r != nullptr) && (lg->room_exit == r)) {
      continue;
    }
    if (lg->info.on_path_entrance_to_exit[ x ][ y ] == 0U) {
      continue;
    }

    lg->data[ x ][ y ].c = CHARMAP_TELEPORT;
    return true;
  }

  return false;
}

//
// Try to add some additional teleports if needed
//
static void level_gen_add_missing_teleports(class LevelGen *lg)
{
  TRACE();

  if (lg->info.teleport_count == 0) {
    return;
  }

  std::vector< bpoint > cands;
  int                   reachable_teleports = 0;

  //
  // Find floor tiles with floor space around them, candidates for placing items
  //
  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      auto c = lg->data[ x ][ y ].c;

      //
      // Only place telports on tiles between the entrance and exit
      //
      if (lg->info.on_path_entrance_to_exit[ x ][ y ] == 0U) {
        continue;
      }

      switch (c) {
        case CHARMAP_TELEPORT :
          //
          // We need at least one teleport in a reachable room
          //
          reachable_teleports++;
          break;
        case CHARMAP_FLOOR :
          if (/* top left  */ lg->data[ x - 1 ][ y - 1 ].c == CHARMAP_FLOOR &&
              /* bot right */ lg->data[ x - 1 ][ y + 1 ].c == CHARMAP_FLOOR &&
              /* top right */ lg->data[ x + 1 ][ y - 1 ].c == CHARMAP_FLOOR &&
              /* bot right */ lg->data[ x + 1 ][ y + 1 ].c == CHARMAP_FLOOR &&
              /* left      */ lg->data[ x - 1 ][ y ].c == CHARMAP_FLOOR &&
              /* right     */ lg->data[ x + 1 ][ y ].c == CHARMAP_FLOOR &&
              /* top       */ lg->data[ x ][ y - 1 ].c == CHARMAP_FLOOR &&
              /* bot       */ lg->data[ x ][ y + 1 ].c == CHARMAP_FLOOR) {
            cands.emplace_back(x, y);
          }
          break;
      }
    }
  }

  if (cands.empty()) {
    //
    // Try again, but less restrictive
    //
    for (int y = 1; y < lg->map_height - 1; y++) {
      for (int x = 1; x < lg->map_width - 1; x++) {
        auto c = lg->data[ x ][ y ].c;

        //
        // Only place telports on tiles between the entrance and exit
        //
        if (lg->info.on_path_entrance_to_exit[ x ][ y ] == 0U) {
          continue;
        }

        switch (c) {
          case CHARMAP_FLOOR :
            if (/* left      */ lg->data[ x - 1 ][ y ].c == CHARMAP_FLOOR &&
                /* right     */ lg->data[ x + 1 ][ y ].c == CHARMAP_FLOOR &&
                /* top       */ lg->data[ x ][ y - 1 ].c == CHARMAP_FLOOR &&
                /* bot       */ lg->data[ x ][ y + 1 ].c == CHARMAP_FLOOR) {
              cands.emplace_back(x, y);
            }
            break;
        }
      }
    }

    if (cands.empty()) {
      //
      // Try again, but even less restrictive
      //
      for (int y = 1; y < lg->map_height - 1; y++) {
        for (int x = 1; x < lg->map_width - 1; x++) {
          auto c = lg->data[ x ][ y ].c;

          //
          // Only place telports on tiles between the entrance and exit
          //
          if (lg->info.on_path_entrance_to_exit[ x ][ y ] == 0U) {
            continue;
          }

          switch (c) {
            case CHARMAP_FLOOR : cands.emplace_back(x, y); break;
          }
        }
      }

      if (cands.empty()) {
        return;
      }
    }
  }

  if (lg->debug) [[unlikely]] {
    DBG("LEVELGEN: teleport count:      %d", lg->info.teleport_count);
    DBG("LEVELGEN: reachable teleports: %d", reachable_teleports);
    DBG("LEVELGEN: teleport cands:      %d", (int) (cands.size()));
  }

  //
  // Place an additional teleport
  //
  if ((lg->info.teleport_count > 0) || (reachable_teleports == 0)) {
    auto tries = MAX_LEVEL_GEN_PLACE_ADDITIONAL_TELEPORT_TRIES;
    while (tries-- > 0) {
      if (level_gen_add_missing_teleport_do(lg, cands)) {
        if (lg->debug) [[unlikely]] {
          DBG("LEVELGEN: added missing reachable teleport");
        }
        return;
      }
    }
  }

  auto tries = MAX_LEVEL_GEN_PLACE_ADDITIONAL_TELEPORT_TRIES;
  while (tries-- > 0) {
    if (level_gen_add_missing_teleport_do(lg, cands)) {
      if (lg->debug) [[unlikely]] {
        DBG("LEVELGEN: added additional teleport");
      }
      return;
    }
  }
}

//
// Look for a single room we can add doors at the exits from it
//
static void level_gen_add_doors_do(class LevelGen *lg)
{
  TRACE();

  class Room const *r     = nullptr;
  bool              found = false;

  //
  // Find a random room.
  //
  auto tries = MAX_LEVEL_GEN_LOOK_FOR_ROOM_TRIES;
  while (tries-- > 0) {
    auto border = LEVEL_GEN_BORDER_FOR_ITEM_PLACEMENT;
    auto x      = PCG_RANDOM_RANGE(border, lg->map_width - border);
    auto y      = PCG_RANDOM_RANGE(border, lg->map_height - border);
    r           = lg->data[ x ][ y ].room;

    if (r == nullptr) {
      continue;
    }
    if ((r->flags & ROOM_FLAG_LOCKED) != 0U) {
      continue;
    }
    if ((r->flags & ROOM_FLAG_SECRET) != 0U) {
      continue;
    }
    if (lg->room_entrance == r) {
      continue;
    }
    if (lg->room_exit == r) {
      continue;
    }
    found = true;
    break;
  }

  //
  // If every try was rejected, r is whatever the last (unsuitable or null) pick was. Do not add doors to it.
  //
  if (! found) {
    return;
  }

  //
  // Look for the tiles for this room.
  //
  for (auto y = 1; y < lg->map_height - 1; y++) {
    for (auto x = 1; x < lg->map_width - 1; x++) {
      auto *other_room = lg->data[ x ][ y ].room;
      if (other_room != r) {
        continue;
      }

      //
      // Only look for join tiles adjacent to some walkable tiles.
      //
      // Rooms which have been extended with corridors are not easily
      // enclosed in doors now.
      //
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_FLOOR :
        case CHARMAP_DIRT :
        case CHARMAP_GRASS :
        case CHARMAP_FOLIAGE :
        case CHARMAP_REEDS :
          for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
              switch (lg->data[ x + dx ][ y + dy ].c) {
                case CHARMAP_CORRIDOR :
                case CHARMAP_BRIDGE :   return;
              }
            }
          }
      }
    }
  }

  const std::initializer_list< bpoint > directions = {bpoint(-1, 0), bpoint(1, 0), bpoint(0, -1), bpoint(0, 1)};

  //
  // Look for the tiles for this room.
  //
  // Only look for join tiles adjacent to some walkable tiles.
  //
  for (auto y = 1; y < lg->map_height - 1; y++) {
    for (auto x = 1; x < lg->map_width - 1; x++) {
      auto *this_room = lg->data[ x ][ y ].room;
      if (this_room == r) {
        //
        // If this tile is traversable and there is a join tile next to it, and there is a different
        // room on the other end of the join tile, then add an unlocked door
        //
        if (level_char_is_traversable(lg->data[ x ][ y ].c)) {
          bool needed_door = {};
          bool got_door    = {};

          for (auto d : directions) {
            switch (lg->data[ x + d.x ][ y + d.y ].c) {
              case CHARMAP_JOIN :
                needed_door = true;

                auto *adj_room = lg->data[ x + (d.x * 2) ][ y + (d.y * 2) ].room;
                if (adj_room != nullptr) {
                  if (adj_room != this_room) {
                    lg->data[ x + d.x ][ y + d.y ].c = CHARMAP_DOOR_UNLOCKED;
                    got_door                         = true;
                    break;
                  }
                }
            }
          }

          //
          // If we needed a door but could not place one, place a chasm instead
          //
          if (needed_door && ! got_door) {
            for (auto d : directions) {
              switch (lg->data[ x + d.x ][ y + d.y ].c) {
                case CHARMAP_JOIN : lg->data[ x + d.x ][ y + d.y ].c = CHARMAP_CHASM; break;
              }
            }
          }
        }
      }
    }
  }
}

//
// Chance of creating some doors for a room. We always add some doors, and then a chance of more.
//
static void level_gen_add_doors(class LevelGen *lg)
{
  TRACE();

  int tries = 0;

  while (tries++ < MAX_LEVEL_GEN_ADD_ROOM_WITH_DOOR_TRIES) {
    level_gen_add_doors_do(lg);
  }

  while (d100() < MAX_LEVEL_GEN_ADD_ADDITIONAL_ROOM_WITH_DOOR_TRIES) {
    level_gen_add_doors_do(lg);
  }
}

//
// Remove doors that are right next to each other
//
static void level_gen_remove_doors_next_to_each_other(class LevelGen *lg)
{
  TRACE();

  for (auto y = 1; y < lg->map_height - 1; y++) {
    for (auto x = 1; x < lg->map_width - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_DOOR_UNLOCKED :
          if (lg->data[ x - 1 ][ y ].c == CHARMAP_DOOR_UNLOCKED) {
            lg->data[ x - 1 ][ y ].c = CHARMAP_CORRIDOR;
          }
          if (lg->data[ x + 1 ][ y ].c == CHARMAP_DOOR_UNLOCKED) {
            lg->data[ x + 1 ][ y ].c = CHARMAP_CORRIDOR;
          }
          if (lg->data[ x ][ y - 1 ].c == CHARMAP_DOOR_UNLOCKED) {
            lg->data[ x ][ y - 1 ].c = CHARMAP_CORRIDOR;
          }
          if (lg->data[ x ][ y + 1 ].c == CHARMAP_DOOR_UNLOCKED) {
            lg->data[ x ][ y + 1 ].c = CHARMAP_CORRIDOR;
          }
      }
    }
  }
}

//
// Recursive flood fill walkable tiles from the start
//
static void level_gen_mark_tiles_on_path_entrance_to_exit(Gamep g, class LevelGenAll *lga, LevelGen *lg, int x, int y)
{
  //
  // Already walked?
  //
  if (lg->walked[ x ][ y ]) {
    return;
  }
  lg->walked[ x ][ y ] = true;

  //
  // Mark this tile as on the main path
  //
  lg->info.on_path_entrance_to_exit[ x ][ y ] = level_gen_tile_is_traversable(lg, x, y) ? 1 : 0;
  if (lg->info.on_path_entrance_to_exit[ x ][ y ] == 0U) {
    return;
  }

  if (x > 0) {
    level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg, x - 1, y);
  }
  if (x < lg->map_width - 1) {
    level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg, x + 1, y);
  }
  if (y > 0) {
    level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg, x, y - 1);
  }
  if (y < lg->map_height - 1) {
    level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg, x, y + 1);
  }
}

//
// Recursive flood fill walkable tiles from the start
//
static void level_gen_mark_tiles_on_path_entrance_to_exit(Gamep g, class LevelGenAll *lga, class LevelGen *lg)
{
  TRACE();

  memset(lg->walked, 0, SIZEOF(lg->walked));
  memset(lg->info.on_path_entrance_to_exit, 0, SIZEOF(lg->info.on_path_entrance_to_exit));
  level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg, lg->info.entrance_at.x, lg->info.entrance_at.y);
}

//
// Can this bridge extension reach something useful?
//
[[nodiscard]] static auto level_gen_extend_bridge_direction_check(LevelGen *lg, int x, int y, int lr, int ud) -> bool
{
  for (;;) {
    x += lr;
    y += ud;

    if (is_oob(x, y)) [[unlikely]] {
      return false;
    }

    if (lg->info.on_path_entrance_to_exit[ x ][ y ] != 0U) {
      return true;
    }
  }
}

//
// Extend a bridge left, right, up down
//
static void level_gen_extend_bridges_do(Gamep g, class LevelGenAll *lga, LevelGen *lg, int x, int y, int lr, int ud)
{
  if (is_oob(x, y)) [[unlikely]] {
    return;
  }

  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "extend bridge");
  }

  //
  // Already walked?
  //
  if (lg->walked[ x ][ y ]) {
    return;
  }
  lg->walked[ x ][ y ] = true;

  //
  // Keep going until we reach a tile on the main path
  //
  if (lg->info.on_path_entrance_to_exit[ x ][ y ] != 0U) {
    return;
  }

  switch (lg->data[ x ][ y ].c) {
    case CHARMAP_CHASM_50 :           break;
    case CHARMAP_CORRIDOR :           break;
    case CHARMAP_DEEP_WATER :         break;
    case CHARMAP_FLOOR :              break;
    case CHARMAP_FLOOR_50 :           break;
    case CHARMAP_JOIN :               break;
    case CHARMAP_KEY :                break;
    case CHARMAP_MOB1 :               break;
    case CHARMAP_MOB2 :               break;
    case CHARMAP_MONST1 :             break;
    case CHARMAP_MONST2 :             break;
    case CHARMAP_PILLAR :             break;
    case CHARMAP_TELEPORT :           break;
    case CHARMAP_TRAP :               break;
    case CHARMAP_FIRE :               break;
    case CHARMAP_EXIT :               break;
    case CHARMAP_MAGIC_WALL :         break;
    case CHARMAP_ENTRANCE :           break;
    case CHARMAP_DOOR_LOCKED :        break;
    case CHARMAP_DOOR_SECRET :        break;
    case CHARMAP_DOOR_UNLOCKED :      break;
    case CHARMAP_BARREL :             break;
    case CHARMAP_BRAZIER :            break;
    case CHARMAP_VAULT :              break;
    case CHARMAP_WALL :               break;
    case CHARMAP_WALL_DO_NOT_REMOVE : break;
    case CHARMAP_SPIDERWEB :          break;
    case CHARMAP_TREASURE :           break;
    case CHARMAP_GRASS :
    case CHARMAP_RUBBLE :
    case CHARMAP_FOLIAGE :
    case CHARMAP_FUNGUS :
    case CHARMAP_REEDS :
    case CHARMAP_WATER :
    case CHARMAP_OBSIDIAN :
    case CHARMAP_LAVA :
    case CHARMAP_BRIDGE :
    case CHARMAP_CHASM :
    case CHARMAP_EMPTY :

      if (lg->data[ x ][ y ].c != CHARMAP_BRIDGE) {
        lg->data[ x ][ y ].c = CHARMAP_CORRIDOR;
      }

      //
      // Only keep going if there is room in the direction of travel
      //
      if (lr > 0) {
        if (x <= lg->map_width - 3) {
          level_gen_extend_bridges_do(g, lga, lg, x + 1, y, lr, ud);
        }
      } else if (lr < 0) {
        if (x >= 3) {
          level_gen_extend_bridges_do(g, lga, lg, x - 1, y, lr, ud);
        }
      }

      if (ud > 0) {
        if (y <= lg->map_height - 3) {
          level_gen_extend_bridges_do(g, lga, lg, x, y + 1, lr, ud);
        }
      } else if (ud < 0) {
        if (y >= 3) {
          level_gen_extend_bridges_do(g, lga, lg, x, y - 1, lr, ud);
        }
      }
      break;
  }
}

//
// Extend bridges that go nowhere - as long as they can go somewhere
//
static void level_gen_extend_bridges(Gamep g, class LevelGenAll *lga, LevelGen *lg, int x, int y, int lr, int ud)
{
  TRACE();

  if (! level_gen_extend_bridge_direction_check(lg, x, y, lr, ud)) {
    return;
  }

  //
  // Start at the next tile along, as the direction check does. Starting at x,y marks it as walked, so
  // the call for the opposite direction from the same tile then returned at once and a bridge was only
  // ever extended to the right or downwards.
  //
  level_gen_extend_bridges_do(g, lga, lg, x + lr, y + ud, lr, ud);
}

//
// Extend bridges that go nowhere
//
static void level_gen_extend_bridges(Gamep g, class LevelGenAll *lga, class LevelGen *lg)
{
  TRACE();

  memset(lg->walked, 0, SIZEOF(lg->walked));

  //
  // Find bridge tiles not on the main path
  //
  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      if (lg->walked[ x ][ y ]) {
        continue;
      }

      if (lg->data[ x ][ y ].c != CHARMAP_BRIDGE) {
        continue;
      }

      if (lg->info.on_path_entrance_to_exit[ x ][ y ] != 0U) {
        continue;
      }

      //
      // Get the bridge direction
      //
      bool const lr = (lg->data[ x - 1 ][ y ].c == CHARMAP_BRIDGE) || //
                      (lg->data[ x + 1 ][ y ].c == CHARMAP_BRIDGE);

      bool const ud = (lg->data[ x ][ y - 1 ].c == CHARMAP_BRIDGE) || //
                      (lg->data[ x ][ y + 1 ].c == CHARMAP_BRIDGE);

      if (lr && ud) {
        continue;
      }

      if (lr) {
        level_gen_extend_bridges(g, lga, lg, x, y, 1, 0);
        level_gen_extend_bridges(g, lga, lg, x, y, -1, 0);
      }

      if (ud) {
        level_gen_extend_bridges(g, lga, lg, x, y, 0, 1);
        level_gen_extend_bridges(g, lga, lg, x, y, 0, -1);
      }
    }
  }
}

//
// Convert the level into a string and then populate all the things onto the
// real level, assign tiles etc...
//
[[nodiscard]] static auto level_gen_populate_for_fixed_or_proc_gen_level(Gamep g, class LevelGenAll *lga, class LevelGen *lg) -> bool
{
  TRACE();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    ERR("no levels created");
    return false;
  }

  auto *level = game_level_get(g, v, lg->level_arr_idx);
  level_init(g, v, level, lg->level_arr_idx);

  //
  // Create a string holding all the level chars
  //
  std::string       level_string;
  LevelFixed       *fixed_level = nullptr;
  LevelGenOverrides overrides   = no_overrides;
  auto              level_type  = level_type_from_arr_idx(lg->level_arr_idx);

  if (! g_level_opt.level_name.empty()) {
    //
    // Test level
    //
    fixed_level = level_fixed_find_by_name(g_level_opt.level_name, lg->level_arr_idx);
    if (fixed_level == nullptr) {
      //
      // Unknown level
      //
      ERR("no fixed level \"%s\" created", g_level_opt.level_name.c_str());
      return false;
    }

    level_type     = fixed_level->level_type;
    lg->map_width  = fixed_level->width;
    lg->map_height = fixed_level->height;

    level_string = level_gen_string(lg, fixed_level);
    overrides    = fixed_level->overrides;

  } else if (level_type != LEVEL_TYPE_NORMAL) {
    //
    // Boss level
    //
    fixed_level = level_random_get(level_type);
    if (fixed_level == nullptr) {
      ERR("no fixed boss level \"%s\" level %u created", LevelType_to_string(level_type).c_str(), lg->level_arr_idx);
      return false;
    }

    level_type     = fixed_level->level_type;
    lg->map_width  = fixed_level->width;
    lg->map_height = fixed_level->height;

    level_string = level_gen_string(lg, fixed_level);
    overrides    = fixed_level->overrides;
  } else if (lga->is_treasure_level[ lg->level_arr_idx ]) {
    //
    // Treasure level
    //
    switch (level_to_biome(g, lg->level_arr_idx)) {
      case BIOME_DUNGEON :    level_type = LEVEL_TYPE_TREASURE1; break;
      case BIOME_BOGLAND :    level_type = LEVEL_TYPE_TREASURE2; break;
      case BIOME_NETHERVOID : level_type = LEVEL_TYPE_TREASURE3; break;
      case BIOME_GRAVEYARD :  level_type = LEVEL_TYPE_TREASURE4; break;
      case BIOME_UNDERHELL :  level_type = LEVEL_TYPE_TREASURE5; break;
      case BIOME_NONE :       [[fallthrough]];
      case BIOME_ENUM_MAX :   level_type = LEVEL_TYPE_TREASURE1; break;
    }

    auto which = lg->info.seed_base + (uint32_t) (lga->treasure_level_idx[ lg->level_arr_idx ]);

    fixed_level = level_n_get(level_type, (int) (which));
    if (fixed_level == nullptr) {
      ERR("no treasure boss level \"%s\" level %u created", LevelType_to_string(level_type).c_str(), lg->level_arr_idx);
      return false;
    }

    level_type     = fixed_level->level_type;
    lg->map_width  = fixed_level->width;
    lg->map_height = fixed_level->height;

    level_string = level_gen_string(lg, fixed_level);
    overrides    = fixed_level->overrides;
  } else {
    //
    // Procedurally generated level
    //
    level_string = level_gen_string(lg);
    level_type   = LEVEL_TYPE_NORMAL;
  }

  if (level_string.empty()) {
    return false;
  }

  //
  // Final count
  //
  level_gen_count_items(lg);

  //
  // Copy useful level stats for use in level_populate
  //
  level->info = lg->info;

  //
  // Save the fixed level name. Might be useful.
  //
  if (fixed_level != nullptr) {
    level->is_fixed_level = true;
    string_copy(level->info.name, fixed_level->alias);
  }

  //
  // Keep track if this is a treasure level
  //
  level->is_treasure_level = lga->is_treasure_level[ lg->level_arr_idx ];
  level->level_type        = level_type;

  //
  // Create things
  //
  if (! level_populate(g, v, level, lg, lg->map_width, lg->map_height, level_string.c_str(), overrides)) {
    return false;
  }

  //
  // Dump the level to the per thread output log file
  //
  if (lg->debug) {
    level_gen_dump(lg, "level populate");
  }

  //
  // Create joined up tiles
  //
  level_assign_tiles(g, v, level);

  //
  // Create paths to all objects needed
  //
  level_dmap(g, v, level);

  return true;
}

//
// Flood the walkable areas
//
static void level_gen_test_flood(class LevelGen *lg)
{
  TRACE();

  //
  // Find floor tiles with floor space around them, candidates for placing items
  //
  for (int y = 1; y < lg->map_height - 1; y++) {
    for (int x = 1; x < lg->map_width - 1; x++) {
      switch (lg->data[ x ][ y ].c) {
        case CHARMAP_ENTRANCE :
        case CHARMAP_EXIT :     break;
        default :
          //
          // Only place telports on tiles between the entrance and exit
          //
          if (lg->info.on_path_entrance_to_exit[ x ][ y ] != 0U) {
            lg->data[ x ][ y ].c = CHARMAP_CORRIDOR;
          }
          break;
      }
    }
  }
}

//
// Create a level from the current game seed
//
static auto level_gen_create_proc_gen_level(Gamep g, class LevelGenAll *lga, LevelArrIdx level_arr_idx) -> class LevelGen *
{
  TRACE();

  LevelGen *lg = level_proc_gen_create_rooms(g, lga, level_arr_idx);
  if (lg == nullptr) {
    return lg;
  }

  //
  // Get rid of tiles that go nowhere
  //
  while (level_gen_trim_dead_tiles(lg)) {}

  //
  // Keep track of which room is connected to another via a door
  //
  level_gen_scan_connected_rooms(lg);

  //
  // Add corridors between rooms that are not connected
  //
  level_gen_connect_adjacent_rooms(lg);

  //
  // Make bridges dramatic by adding chasms around them
  //
  level_gen_add_chasms_around_bridges(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "add chasms around bridges");
  }

  //
  // Add islands of safety
  //
  level_gen_add_islands(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "add islands");
  }

  //
  // Grow lakes, chasms etc...
  //
  level_gen_grow_hazards(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "grow hazards");
  }

  //
  // Make islands bigger
  //
  level_gen_grow_islands(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "grown islands");
  }

  //
  // Add some doors
  //
  level_gen_add_doors(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "added doors");
  }

  //
  // Remove some doors!
  //
  level_gen_remove_doors_next_to_each_other(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "remove doors next to each other");
  }

  //
  // Add fragments before we add walls
  //
  level_gen_add_fragments(g, lg);

  //
  // Add walls
  //
  level_gen_add_walls_around_rooms(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "add walls around rooms");
  }

  //
  // And add again after, in case some can now match
  //
  level_gen_add_fragments(g, lg);

  //
  // Add walls again in case a fragment extended the room
  //
  level_gen_add_walls_around_rooms(lg);

  //
  // Remove tiles that do not go together, like water next to lava
  //
  level_gen_remove_conflicting_tiles(lg);

  //
  // Create deep water
  //
  level_gen_create_water_deep(lg);

  //
  // Mark walk-able tiles prior to adding content; as we want to check teleports are on the main path
  //
  level_gen_mark_tiles_on_path_entrance_to_exit(g, lga, lg);

  //
  // Extend dead end bridges
  //
  level_gen_extend_bridges(g, lga, lg);

  //
  // See how much we generated
  //
  level_gen_count_items(lg);

  //
  // If not enough monsters, add some randomly
  //
  level_gen_add_missing_monsts_and_treasure(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "added missing monst and treasure");
  }

  //
  // Secret doors need keys
  //
  level_gen_add_missing_keys(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "added missing keys");
  }

  //
  // If not enough teleports
  //
  level_gen_add_missing_teleports(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "added missing teleports");
  }

  //
  // Count the keys
  //
  level_gen_count_items(lg);

  //
  // If too many keys, remove some
  //
  level_gen_remove_additional_keys(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "remove additional keys");
  }

  //
  // If too many monsters, remove some
  //
  level_gen_remove_additional_monsts(g, lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "remove additional monsts");
  }

  level_gen_remove_additional_mobs(lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "remove additional mobs");
  }

  //
  // Hide doors
  //
  level_gen_add_foliage_around_secret_doors(g, lg);
  if (lg->debug) [[unlikely]] {
    level_gen_dump(lg, "add foliage around secret doors");
  }

  //
  // Show walkable areas
  //
  if (compiler_unused) {
    level_gen_test_flood(lg);
  }

  return lg;
}

//
// Create a level (fixed or proc gen) and store in the array of levels
//
static void level_gen_create_fixed_or_proc_gen_level(Gamep g, LevelGenAll *lga, LevelArrIdx level_arr_idx)
{
  TRACE();

  //
  // Per thread stdout name
  //
#ifndef WEB_BUILD
  g_thread_id = level_arr_idx + 1;
#endif

  if (level_arr_idx >= LEVEL_ARR_IDX_LEVEL_SELECT) {
    CROAK("this will exceed the number of level bits");
  }

//
// We need to create the log files now, even if empty, as if we get a crash we will
// not be able to call fopen during the segv signal
//
#ifndef WEB_BUILD
  (void) redirect_stdout();
  (void) redirect_stderr();
#endif

  do {
    auto *v = game_levels_get(g);
    if (v == nullptr) [[unlikely]] {
      if (! g_level_opt.level_name.empty()) {
        ERR("no levels generate for level %s", g_level_opt.level_name.c_str());
      } else {
        ERR("no levels generate for level num %u", level_arr_idx);
      }
      break;
    }

    LevelGen *lg = nullptr;

    if (level_gen_is_special_level(lga, level_arr_idx)) {
      //
      // Fixed level of some kind
      //
      lg = level_gen_new_class(g, level_arr_idx, 0);
    } else {
      //
      // Procedurally generated levels
      //
      lg = level_gen_create_proc_gen_level(g, lga, level_arr_idx);
    }

    //
    // Check it was created
    //
    if (lg == nullptr) {
      if (! g_level_opt.level_name.empty()) {
        ERR("no level generated for level %s", g_level_opt.level_name.c_str());
      } else {
        ERR("no level generated for level num %u", level_arr_idx);
      }
      break;
    }

    //
    // Populate the map with things from the level created
    //
    TRACE();
    if (! level_gen_populate_for_fixed_or_proc_gen_level(g, lga, lg)) {
      if (! g_level_opt.level_name.empty()) {
        ERR("no level created for level %s", g_level_opt.level_name.c_str());
      } else {
        ERR("no level created for level num %u", level_arr_idx);
      }
      break;
    }

    //
    // Final check it worked
    //
    lga->levels_generated[ level_arr_idx ] = lg;

    TRACE();
    auto *level = game_level_get(g, v, level_arr_idx);
    if (level == nullptr) {
      if (! g_level_opt.level_name.empty()) {
        ERR("no level populated for level %s", g_level_opt.level_name.c_str());
      } else {
        ERR("no level populated for level num %u", level_arr_idx);
      }
    }
  } while (false);

#ifndef WEB_BUILD
  close_stdout();
  close_stderr();
#endif
}

//
// Create lots of levels
//
void level_gen_create_levels(Gamep g, Levelsp v)
{
  LevelGenAll *lga {};
  LevelSelect *s           = &v->level_select;
  int const    max_threads = s->level_count;

  lga = new LevelGenAll();

  //
  // Establish some random treasure levels
  //
  for (auto treasure_level_idx = 0, level_arr_idx = 0; level_arr_idx < (int) lga->is_treasure_level.size(); level_arr_idx++) {
    if (level_type_is_boss_level((LevelArrIdx) (level_arr_idx))) {
      continue;
    }

    if (level_arr_idx > 5) {
      if (d100() < 10) {
        lga->is_treasure_level[ (size_t) (level_arr_idx) ]  = true;
        lga->treasure_level_idx[ (size_t) (level_arr_idx) ] = treasure_level_idx++;
      }
    }
  }

  //
  // We keep one level free for the grid level
  //
  auto start = user_visible_time_ms();
  DBG("LEVELGEN: level generation (max %u)", s->level_count);
  TRACE_INDENT();

#if defined(WEB_BUILD) && ! defined(__EMSCRIPTEN_PTHREADS__)
  v->is_generating_levels = true;
  for (auto level_arr_idx = 0; level_arr_idx < max_threads; level_arr_idx++) {
    level_gen_create_fixed_or_proc_gen_level(g, lga, (LevelArrIdx) level_arr_idx);
  }
  v->is_generating_levels = false;
#elifdef __EMSCRIPTEN_PTHREADS__
  //
  // The browser cannot start a new worker while the main thread is blocked in join(), so never use more
  // threads than were created up front (PTHREAD_POOL_SIZE); the main thread does a share of the work.
  //
  std::atomic< int > next {0};
  auto               work = [ & ]() -> void {
    for (int i = next++; i < max_threads; i = next++) {
      level_gen_create_fixed_or_proc_gen_level(g, lga, (LevelArrIdx) i);
    }
  };

  v->is_generating_levels = true;
  std::vector< std::thread > threads;
  for (unsigned n = 1; n < std::thread::hardware_concurrency(); n++) {
    threads.emplace_back(work);
  }
  work();
  for (auto &t : threads) {
    t.join();
  }
  v->is_generating_levels = false;
#else
  std::vector< std::thread > threads;

  threads.reserve((size_t) (max_threads));
  for (auto level_arr_idx = 0; level_arr_idx < max_threads; level_arr_idx++) {
    threads.emplace_back(level_gen_create_fixed_or_proc_gen_level, g, lga, level_arr_idx);
  }

  v->is_generating_levels = true;
  for (auto level_arr_idx = 0; level_arr_idx < max_threads; level_arr_idx++) {
    threads[ (size_t) (level_arr_idx) ].join();
  }
  v->is_generating_levels = false;
#endif

  for (auto level_arr_idx = 0; level_arr_idx < max_threads; level_arr_idx++) {
    auto *lg = lga->levels_generated[ (size_t) (level_arr_idx) ];
    if (lg != nullptr) {
      IF_DEBUG2 { level_gen_dump(lg, "created levels"); }
      delete (lg);
    }
  }

  s->create_time = user_visible_time_ms() - start;
  log("LEVELGEN: level generation completed, took %u ms", s->create_time);
  TRACE_INDENT();

  level_gen_stats_dump(lga);

  delete lga;
}

void level_gen_test(Gamep g)
{
  TRACE();

  for (auto seed = 0U; seed < LEVEL_TEST_MAX; seed++) {
    game_seed_set(g, seed);

    //
    // Allocate space for the levels
    //
    auto *v = levels_memory_alloc(g);
    (void) game_levels_set(g, v);

    //
    // Generate the maximum number of levels
    //
    LevelSelect *s = &v->level_select;
    s->level_count = LEVEL_ARR_IDX_BOSS_5 + 1;

    //
    // Create the levels
    //
    level_gen_create_levels(g, v);
    if (AN_ERROR_OCCURRED()) {
      CROAK("failed");
    }

    game_debug_info(g);

    con("Created %u levels for dungeon seed %u (took %u ms)", s->level_count, seed, s->create_time);
    con("------------------------------------------------------");
    TRACE_INDENT();

    //
    // Free the levels memory
    //
    levels_destroy(g, v);
    if (AN_ERROR_OCCURRED()) {
      CROAK("failed");
    }
  }
}
