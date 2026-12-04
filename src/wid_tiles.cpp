//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_main.hpp"
#include "my_tex.hpp"
#include "my_tile.hpp"
#include "my_types.hpp"
#include "my_wid_tiles.hpp"

#include <cstdio>
#include <map>
#include <string>
#include <utility>

static int                                       wid_tiles_init_done;
static std::map< std::string, class WidTiles * > wid_tiles_all;

[[nodiscard]] auto wid_tiles_init() -> bool
{
  TRACE();
  wid_tiles_init_done = 1;

  return true;
}

static void wid_tiles_destroy() { TRACE(); }

void wid_tiles_fini()
{
  TRACE();
  if (wid_tiles_init_done != 0) {
    wid_tiles_init_done = 0;

    auto iter = wid_tiles_all.begin();

    while (iter != wid_tiles_all.end()) {
      wid_tiles_destroy();
      delete iter->second;
      iter = wid_tiles_all.erase(iter);
    }
  }
}

[[nodiscard]] auto wid_tiles_load(const std::string &name, float scale) -> wid_tilesp
{
  TRACE();
  auto *t = wid_tiles_find(name);

  if (t != nullptr) {
    return t;
  }

  if (name.empty()) {
    CROAK("no name for wid_tiles");
    return nullptr;
  }

  t = new class WidTiles();

  auto result = wid_tiles_all.insert(std::make_pair(name, t));

  if (! result.second) {
    CROAK("wid_tiles_all insert name [%s] failed", name.c_str());
  }

  //
  // Room for a long name plus "_right" and the tile number. A truncated name would fail the tile lookup.
  //
  char tmp[ 128 ];

  snprintf(tmp, SIZEOF(tmp) - 1, "%s_tl", name.c_str());
  Tilep a_tile = tile_find(tmp);
  if (a_tile == nullptr) [[unlikely]] {
    CROAK("did not find wid %s tile %s", name.c_str(), tmp);
  }

  Texp tex = tile_tex(a_tile);

  float const tile_w = tile_width(a_tile);
  float const tile_h = tile_height(a_tile);
  float const tex_w  = tex_get_width(tex);
  float const tex_h  = tex_get_height(tex);

  t->across = static_cast< int >(tex_w / tile_w);
  t->down   = static_cast< int >(tex_h / tile_h);

  //
  // The tile table is fixed size
  //
  if ((t->across < 2) || (t->down < 2) || (t->across > static_cast< int >(t->tile.size())) || (t->down > static_cast< int >(t->tile[ 0 ].size()))) {
    CROAK("wid %s tile grid %d x %d does not fit in %d x %d", name.c_str(), t->across, t->down, static_cast< int >(t->tile.size()),
          static_cast< int >(t->tile[ 0 ].size()));
  }
  t->tile_w = static_cast< int >(tile_w);
  t->tile_h = static_cast< int >(tile_h);
  t->scale  = scale;

  int i = 0;
  int j = 0;
  int c = 0;

  {
    c = 1;
    for (j = 1; j < t->down - 1; j++) {
      for (i = 1; i < t->across - 1; i++) {
        snprintf(tmp, SIZEOF(tmp) - 1, "%s_%d", name.c_str(), c);
        Tilep tile = tile_find(tmp);
        if (tile == nullptr) [[unlikely]] {
          CROAK("did not find wid %s tile %s", name.c_str(), tmp);
        }
        t->tile[ i ][ j ] = tile;
        c++;
      }
    }
  }

  {
    c = 1;
    for (i = 1; i < t->across - 1; i++) {
      j = 0;
      snprintf(tmp, SIZEOF(tmp) - 1, "%s_top%d", name.c_str(), c);
      Tilep tile = tile_find(tmp);
      if (tile == nullptr) [[unlikely]] {
        CROAK("did not find wid %s tile %s", name.c_str(), tmp);
      }

      t->tile[ i ][ j ] = tile;
      c++;
    }
  }

  {
    c = 1;
    for (i = 1; i < t->across - 1; i++) {
      j = t->down - 1;
      ;
      snprintf(tmp, SIZEOF(tmp) - 1, "%s_bot%d", name.c_str(), c);
      Tilep tile = tile_find(tmp);
      if (tile == nullptr) [[unlikely]] {
        CROAK("did not find wid %s tile %s", name.c_str(), tmp);
      }

      t->tile[ i ][ j ] = tile;
      c++;
    }
  }

  {
    c = 1;
    for (j = 1; j < t->down - 1; j++) {
      i = 0;
      snprintf(tmp, SIZEOF(tmp) - 1, "%s_left%d", name.c_str(), c);
      Tilep tile = tile_find(tmp);
      if (tile == nullptr) [[unlikely]] {
        CROAK("did not find wid %s tile %s", name.c_str(), tmp);
      }

      t->tile[ i ][ j ] = tile;
      c++;
    }
  }

  {
    c = 1;
    for (j = 1; j < t->down - 1; j++) {
      i = t->across - 1;
      snprintf(tmp, SIZEOF(tmp) - 1, "%s_right%d", name.c_str(), c);
      Tilep tile = tile_find(tmp);
      if (tile == nullptr) [[unlikely]] {
        CROAK("did not find wid %s tile %s", name.c_str(), tmp);
      }

      t->tile[ i ][ j ] = tile;
      c++;
    }
  }

  {
    i = 0;
    j = 0;
    snprintf(tmp, SIZEOF(tmp) - 1, "%s_tl", name.c_str());
    auto *tile = tile_find(tmp);
    if (tile == nullptr) [[unlikely]] {
      CROAK("did not find wid %s tile %s", name.c_str(), tmp);
    }

    t->tile[ i ][ j ] = tile;
  }

  {
    i = 0;
    j = t->down - 1;
    snprintf(tmp, SIZEOF(tmp) - 1, "%s_bl", name.c_str());
    auto *tile = tile_find(tmp);
    if (tile == nullptr) [[unlikely]] {
      CROAK("did not find wid %s tile %s", name.c_str(), tmp);
    }

    t->tile[ i ][ j ] = tile;
  }

  {
    i = t->across - 1;
    j = 0;
    snprintf(tmp, SIZEOF(tmp) - 1, "%s_tr", name.c_str());
    auto *tile = tile_find(tmp);
    if (tile == nullptr) [[unlikely]] {
      CROAK("did not find wid %s tile %s", name.c_str(), tmp);
    }

    t->tile[ i ][ j ] = tile;
  }

  {
    i = t->across - 1;
    j = t->down - 1;
    snprintf(tmp, SIZEOF(tmp) - 1, "%s_br", name.c_str());
    auto *tile = tile_find(tmp);
    if (tile == nullptr) [[unlikely]] {
      CROAK("did not find wid %s tile %s", name.c_str(), tmp);
    }

    t->tile[ i ][ j ] = tile;
  }

  return t;
}

[[nodiscard]] auto wid_tiles_find(const std::string &file) -> wid_tilesp
{
  TRACE();
  if (file.empty()) {
    CROAK("no filename given for wid_tiles find");
  }

  auto result = wid_tiles_all.find(file);
  if (result == wid_tiles_all.end()) {
    return nullptr;
  }

  return result->second;
}
