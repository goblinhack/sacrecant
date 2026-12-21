//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_color_defs.hpp"
#include "my_font.hpp"
#include "my_fpoint.hpp"
#include "my_gl.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_ptrcheck.hpp"
#include "my_size.hpp"
#include "my_spoint.hpp"
#include "my_tex.hpp"
#include "my_tile.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <utility>
#ifdef WRITE_TILED
#include <libgen.h>
#endif
#include <vector>

static std::unordered_map< std::string, class Tile * > all_tiles;
static std::vector< class Tile * >                     all_tiles_array;

static bool tile_init_done;

class Tile
{
public:
  Tile();
  ~Tile();
  explicit Tile(const class Tile *tile);

  std::string name;

  //
  // Grabbed by a template
  //
  uint8_t   in_use {};
  TileIndex global_index {};

  //
  // Index within the overall texture, left to right, top to bottom.
  //
  TileTexIndex tile_tex_index {};

  int pix_width {};
  int pix_height {};

  //
  // Texture coordinates within the image.
  //
  float x1 {};
  float y1 {};
  float x2 {};
  float y2 {};

  //
  // Percentage points that indicate the start of the pixels within the tile
  // texture for use in collisions.
  //
  float px1 {};
  float py1 {};
  float px2 {};
  float py2 {};

  class Tex *tex {};
  class Tex *tex_monochrome {};
  class Tex *tex_mask {};
  class Tex *tex_outline_w_black_inside {};
  class Tex *tex_outline_w_invis_inside {};

  uint8_t pix[ TILE_WIDTH_MAX ][ TILE_HEIGHT_MAX ] {};

  //
  // Ascii graphics
  //
  wchar_t ascii_fg_char {};
  wchar_t ascii_bg_char {};
  color   ascii_fg_color {};
  color   ascii_bg_color {};
  bool    ascii_set {};
  bool    ascii_wide {};
  bool    ascii_bg_color_darken {};
  bool    ascii_bg_color_change {};

  //
  // Delay in ms between frames.
  //
  uint32_t delay_ms {};

  uint8_t frame {};
  uint8_t dir {};

  bool is_alive_on_end_of_anim   : 1 {};
  bool is_cleanup_on_end_of_anim : 1 {};
  bool is_end_of_anim            : 1 {};
  bool is_loggable               : 1 {};

private:
  int _gl_binding {};
  int _gl_binding_monochrome {};
  int _gl_binding_mask {};
  int _gl_binding_outline_w_black_inside {};
  int _gl_binding_outline_w_invis_inside {};

public:
  [[nodiscard]] auto gl_binding() const -> int;
  [[nodiscard]] auto gl_binding_monochrome() const -> int;
  [[nodiscard]] auto gl_binding_mask() const -> int;
  [[nodiscard]] auto gl_binding_outline_w_black_inside() const -> int;
  [[nodiscard]] auto gl_binding_outline_w_invis_inside() const -> int;

  void set_gl_binding(int v);
  void set_gl_binding_monochrome(int v);
  void set_gl_binding_mask(int v);
  void set_gl_binding_outline_w_black_inside(int v);
  void set_gl_binding_outline_w_invis_inside(int v);
};

Tile::Tile() { NEWPTR(MTYPE_TILE, this, "Tile"); }

Tile::~Tile() { OLDPTR(MTYPE_TILE, this); }

[[nodiscard]] auto tile_init() -> bool
{
  TRACE();

  tile_init_done = true;

  all_tiles_array.reserve(16384);

  return true;
}

void tile_fini()
{
  TRACE();

  if (tile_init_done) {
    tile_init_done = false;
  }

  for (auto &t : all_tiles) {
    VERIFY(MTYPE_TILE, t.second);
    delete t.second;
  }

  all_tiles.clear();
  all_tiles_array.clear();
}

void tile_load_arr(const char *file, const char *alias, uint32_t width, uint32_t height, int nargs, const char *arr[])
{
  TRACE();

  Texp tex = tex_load(file, alias, GL_NEAREST);

  float const fw = static_cast< float >(1.0) / (((static_cast< float >(tex_get_width(tex)))) / ((static_cast< float >(width))));
  float const fh = static_cast< float >(1.0) / (((static_cast< float >(tex_get_height(tex)))) / ((static_cast< float >(height))));

  int x   = 0;
  int y   = 0;
  int idx = 0;

  isize pixel_size;

  pixel_size.w = static_cast< short >(width);
  pixel_size.h = static_cast< short >(height);

  while (nargs-- > 0) {
    std::string const name = arr[ idx++ ];

    if (! name.empty()) {
      if (tile_find(name) != nullptr) {
        CROAK("tile name [%s] already used", name.c_str());
      }

      auto *t      = new Tile(); // std::make_shared< class Tile >();
      auto  result = all_tiles.insert(std::make_pair(name, t));
      if (! result.second) {
        ERR("tile insert name [%s] failed", name.c_str());
      }

      //
      // Global array of all tiles
      //
      all_tiles_array.push_back(t);
      t->global_index = static_cast< TileIndex >(all_tiles_array.size());

      t->name           = name;
      t->tile_tex_index = static_cast< TileTexIndex >(idx - 1);
      t->pix_width      = static_cast< int >(width);
      t->pix_height     = static_cast< int >(height);
      t->tex            = tex;
      t->set_gl_binding(tex_get_gl_binding(tex));

      t->x1 = fw * (static_cast< float >(x));
      t->y1 = fh * (static_cast< float >(y));
      t->x2 = t->x1 + fw;
      t->y2 = t->y1 + fh;

#ifdef ENABLE_DEBUG_TILE
      printf("Tile: %-10s %ux%u (%u, %u)", name.c_str(), width, height, x, y);
#endif

#ifdef ENABLE_TILE_BOUNDS
      if ((pixel_size.w <= TILE_WIDTH_MAX) && (pixel_size.h <= TILE_HEIGHT_MAX)) {
        SDL_Surface *s = tex_get_surface(tex);

        spoint off(pixel_size.w * x, pixel_size.h * y);

        spoint MAX(pixel_size.w * x, pixel_size.h * y);

        spoint MIN((pixel_size.w * x) + pixel_size.w - 1, (pixel_size.h * y) + pixel_size.h - 1);

        int x1, y1;

        for (y1 = pixel_size.h - 1; y1 >= 0; y1--) {
          for (x1 = 0; x1 < pixel_size.w; x1++) {

            spoint at((pixel_size.w * x) + x1, (pixel_size.h * y) + y1);

            color p;
            GET_PIXEL(s, at.x, at.y, p);

            //
            // If solid...
            //
            if (p.a >= 0xef) {
              MIN.x = std::min(at.x, MIN.x);
              MIN.y = std::min(at.y, MIN.y);
              MAX.x = std::max(at.x, MAX.x);
              MAX.y = std::max(at.y, MAX.y);
#ifdef ENABLE_DEBUG_TILE
              printf("X");
#endif
              if ((x1 < TILE_WIDTH_MAX) && (y1 < TILE_HEIGHT_MAX)) {
                t->pix[ x1 ][ y1 ] = 1U;
              }
            } else if (p.a > 0) {
#ifdef ENABLE_DEBUG_TILE
              printf(".");
#endif
            } else {
#ifdef ENABLE_DEBUG_TILE
              printf(" ");
#endif
            }
          }
#ifdef ENABLE_DEBUG_TILE
          printf("\n");
#endif
        }

        t->px1 = (((float) (MIN.x) - off.x)) / ((float) pixel_size.w);
        t->px2 = (((float) (MAX.x) - off.x + 1)) / ((float) pixel_size.w);
        t->py1 = (((float) (MIN.y) - off.y)) / ((float) pixel_size.h);
        t->py2 = (((float) (MAX.y) - off.y + 1)) / ((float) pixel_size.h);
      }
#endif

#ifdef ENABLE_DEBUG_TILE
      printf("^^^  %s %f %f %f %f\n", name.c_str(), t->px1, t->py1, t->px2, t->py2);
#endif
    }

    x++;

    //
    // Check the whole tile can be read
    //
    if ((static_cast< uint32_t >(x) * width) + (width - 1) >= tex_get_width(tex)) {
      x = 0;
      y++;
    }

    if (static_cast< uint32_t >(y) * height > tex_get_height(tex)) {
      if (! name.empty()) {
        CROAK("overflow reading tile arr[%s] for %s", name.c_str(), file);
      } else {
        ERR("overflow reading tile arr at x %d y %d for %s", x, y, file);
      }
    }
  }
}

void tile_load_arr_sprites(const char *file, const char *alias, uint32_t tile_width, uint32_t tile_height, int nargs, const char *arr[],
                           int gl_mode)
{
  TRACE();

  Texp tex                        = nullptr;
  Texp tex_monochrome             = nullptr;
  Texp tex_mask                   = nullptr;
  Texp tex_outline_w_black_inside = nullptr;
  Texp tex_outline_w_invis_inside = nullptr;

  tex_load_sprites(&tex, &tex_monochrome, &tex_mask, // newline
                   &tex_outline_w_black_inside,      // newline
                   &tex_outline_w_invis_inside,      // newline
                   file, alias, tile_width, tile_height, gl_mode);

  float const fw = static_cast< float >(1.0) / (((static_cast< float >(tex_get_width(tex)))) / ((static_cast< float >(tile_width))));
  float const fh = static_cast< float >(1.0) / (((static_cast< float >(tex_get_height(tex)))) / ((static_cast< float >(tile_height))));

  int x   = 0;
  int y   = 0;
  int idx = 0;

#ifdef WRITE_TILED
  uint32_t rmask, gmask, bmask, amask;
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
  rmask = 0xff000000;
  gmask = 0x00ff0000;
  bmask = 0x0000ff00;
  amask = 0x000000ff;
#else
  rmask = 0x000000ff;
  gmask = 0x0000ff00;
  bmask = 0x00ff0000;
  amask = 0xff000000;
#endif
  auto tmp = sdl_compat_create_rgb_surface(tex_get_width(tex) * 2, tex_get_height(tex) * 2, 32, rmask, gmask, bmask, amask);
#endif

  isize pixel_size;

  pixel_size.w = static_cast< short >(tile_width);
  pixel_size.h = static_cast< short >(tile_height);

  while (nargs-- > 0) {
    std::string const name = arr[ idx++ ];

    if (! name.empty()) {
      if (tile_find(name) != nullptr) {
        CROAK("tile name [%s] already used", name.c_str());
      }

      IF_DEBUG3
      { //
        log("add tile name [%s]", name.c_str());
      }

      auto *t      = new Tile(); // std::make_shared< class Tile >();
      auto  result = all_tiles.insert(std::make_pair(name, t));
      if (! result.second) {
        CROAK("tile insert name [%s] failed", name.c_str());
      }

      //
      // Global array of all tiles
      //
      all_tiles_array.push_back(t);
      t->global_index = static_cast< TileIndex >(all_tiles_array.size());

      t->name                       = name;
      t->tile_tex_index             = static_cast< TileTexIndex >(idx - 1);
      t->pix_width                  = static_cast< int >(tile_width);
      t->pix_height                 = static_cast< int >(tile_height);
      t->tex                        = tex;
      t->tex_monochrome             = tex_monochrome;
      t->tex_mask                   = tex_mask;
      t->tex_outline_w_black_inside = tex_outline_w_black_inside;
      t->tex_outline_w_invis_inside = tex_outline_w_invis_inside;

      t->set_gl_binding(tex_get_gl_binding(t->tex));
      t->set_gl_binding_monochrome(tex_get_gl_binding(t->tex_monochrome));
      t->set_gl_binding_mask(tex_get_gl_binding(t->tex_mask));
      t->set_gl_binding_outline_w_black_inside(tex_get_gl_binding(t->tex_outline_w_black_inside));
      t->set_gl_binding_outline_w_invis_inside(tex_get_gl_binding(t->tex_outline_w_invis_inside));

      t->x1 = fw * (static_cast< float >(x));
      t->y1 = fh * (static_cast< float >(y));
      t->x2 = t->x1 + fw;
      t->y2 = t->y1 + fh;

#ifdef ENABLE_DEBUG_TILE
      printf("Tile: %-10s %ux%u (%u, %u)", name.c_str(), tile_width, tile_height, x, y);
#endif

#ifdef ENABLE_TILE_BOUNDS
      if ((pixel_size.w <= TILE_WIDTH_MAX) && (pixel_size.h <= TILE_HEIGHT_MAX)) {
        SDL_Surface *s = tex_get_surface(tex);

        spoint off(pixel_size.w * x, pixel_size.h * y);

        spoint MAX(pixel_size.w * x, pixel_size.h * y);

        spoint MIN((pixel_size.w * x) + pixel_size.w - 1, (pixel_size.h * y) + pixel_size.h - 1);

        int x1, y1;

        for (y1 = pixel_size.h - 1; y1 >= 0; y1--) {
          for (x1 = 0; x1 < pixel_size.w; x1++) {

            spoint at((pixel_size.w * x) + x1, (pixel_size.h * y) + y1);

            color p;
            GET_PIXEL(s, at.x, at.y, p);

#ifdef WRITE_TILED
            spoint at2(((pixel_size.w + 2) * x) + x1, ((pixel_size.h + 2) * y) + y1);
            PUT_PIXEL(tmp, at2.x, at2.y, p);
#endif

            //
            // If solid...
            //
            if (p.a >= 0xef) {
              MIN.x = std::min(at.x, MIN.x);
              MIN.y = std::min(at.y, MIN.y);
              MAX.x = std::max(at.x, MAX.x);
              MAX.y = std::max(at.y, MAX.y);
#ifdef ENABLE_DEBUG_TILE
              printf("X");
#endif
              if ((x1 < TILE_WIDTH_MAX) && (y1 < TILE_HEIGHT_MAX)) {
                t->pix[ x1 ][ y1 ] = 1U;
              }
            } else if (p.a > 0) {
#ifdef ENABLE_DEBUG_TILE
              printf(".");
#endif
            } else {
#ifdef ENABLE_DEBUG_TILE
              printf(" ");
#endif
            }
          }
#ifdef ENABLE_DEBUG_TILE
          printf("\n");
#endif
        }

        t->px1 = (((float) (MIN.x) - off.x)) / ((float) pixel_size.w);
        t->px2 = (((float) (MAX.x) - off.x + 1)) / ((float) pixel_size.w);
        t->py1 = (((float) (MIN.y) - off.y)) / ((float) pixel_size.h);
        t->py2 = (((float) (MAX.y) - off.y + 1)) / ((float) pixel_size.h);
      }
#endif

#ifdef ENABLE_DEBUG_TILE
      printf("^^^  %s %f %f %f %f\n", name.c_str(), t->px1, t->py1, t->px2, t->py2);
#endif
    }

    x++;

    //
    // Check the whole tile can be read
    //
    if ((static_cast< uint32_t >(x) * tile_width) + (tile_width - 1) >= tex_get_width(tex)) {
      x = 0;
      y++;
    }

    if (static_cast< uint32_t >(y) * tile_height > tex_get_height(tex)) {
      if (! name.empty()) {
        CROAK("overflow reading tile arr[%s]", name.c_str());
      } else {
        CROAK("overflow reading tile arr at x %d y %d", x, y);
      }
    }
  }

#ifdef WRITE_TILED
  con("save %s", file);
  std::string bmp = std::string(basename((char *) file)) + ".bmp";
  SDL_SaveBMP(tmp, bmp.c_str());
#endif
}

//
// Create a texture from an FBO
//
void tile_from_fbo(Gamep g, FboEnum fbo)
{
  TRACE();

  int w = 0;
  int h = 0;
  fbo_get_size(g, fbo, w, h);
  auto name = FboEnum_to_string(fbo);

  if (tile_find(name) != nullptr) {
    CROAK("tile name [%s] already used", name.c_str());
  }

  auto *tex = tex_from_fbo(g, fbo);
  if (tex == nullptr) {
    CROAK("tile name [%s] failed to create tex", name.c_str());
  }

  auto *t      = new Tile(); // std::make_shared< class Tile >();
  auto  result = all_tiles.insert(std::make_pair(name, t));
  if (! result.second) {
    CROAK("tile insert name [%s] failed", name.c_str());
  }

  //
  // Global array of all tiles
  //
  all_tiles_array.push_back(t);
  t->global_index = static_cast< TileIndex >(all_tiles_array.size());

  t->name       = name;
  t->pix_width  = w;
  t->pix_height = h;
  t->tex        = tex;
  t->set_gl_binding(tex_get_gl_binding(t->tex));

  t->x1 = 0;
  t->y1 = 0;
  t->x2 = 1;
  t->y2 = 1;
}

//
// Find an existing tile.
//
[[nodiscard]] auto tile_find(const std::string &name) -> Tilep
{
  TRACE();

  if (name.empty()) {
    return nullptr;
  }

  auto result = all_tiles.find(name);
  if (result == all_tiles.end()) {
    return nullptr;
  }

  return result->second;
}

[[nodiscard]] auto tile_find_mand(const std::string &name) -> Tilep
{
  TRACE();

  if (name.empty()) {
    ERR("no tile name given");
    return nullptr;
  }

  auto result = all_tiles.find(name);
  if (result == all_tiles.end()) {
    CROAK("tile name %s not found", name.c_str());
    return nullptr;
  }

  return result->second;
}

[[nodiscard]] auto tile_width(Tilep tile) -> int
{
  TRACE_DEBUG();
  return tile->pix_width;
}

[[nodiscard]] auto tile_height(Tilep tile) -> int
{
  TRACE_DEBUG();
  return tile->pix_height;
}

[[nodiscard]] auto tile_tex(Tilep tile) -> Texp
{
  TRACE_DEBUG();
  return tile->tex;
}

[[nodiscard]] auto tile_tex_index(Tilep tile) -> TileTexIndex
{
  TRACE_DEBUG();
  return tile->tile_tex_index;
}

void tile_coords(Tilep tile, float *x1, float *y1, float *x2, float *y2)
{
  TRACE_DEBUG();

  *x1 = tile->x1;
  *y1 = tile->y1;
  *x2 = tile->x2;
  *y2 = tile->y2;
}

[[nodiscard]] auto string2tile(std::string &s, int *len) -> Tilep
{
  TRACE();
  auto        iter = s.begin();
  std::string name;

  while (iter != s.end()) {
    auto c = *iter;

    if ((c == '\0') || (c == '$')) {
      break;
    }

    name += c;
    iter++;
  }

  if (iter == s.end()) {
    ERR("unknown tile [%s]", name.c_str());
  }

  if (len != nullptr) {
    *len = static_cast< int >(iter - s.begin());
  }

  auto result = all_tiles.find(name);
  if (result == all_tiles.end()) {
    ERR("unknown tile [%s]", name.c_str());
    return nullptr;
  }

  return result->second;
}

[[nodiscard]] auto tile_index_to_tile(TileIndex i) -> Tilep
{
  TRACE_DEBUG();

  if (i == 0) [[unlikely]] {
    return nullptr;
  }

  return all_tiles_array[ i - 1 ];
}

[[nodiscard]] auto tile_name(Tilep t) -> std::string
{
  TRACE();
  return t->name;
}

[[nodiscard]] auto tile_delay_ms(Tilep t) -> uint32_t
{
  TRACE_DEBUG();

  if (! static_cast< bool >(t->delay_ms)) {
    return 5000;
  }
  return t->delay_ms;
}
void tile_delay_ms_set(Tilep t, int val)
{
  TRACE();
  t->delay_ms = static_cast< uint32_t >(val);
}

void tile_size_set(Tilep t, int w, int h)
{
  TRACE();

  float const dx = (t->x2 - t->x1) / static_cast< float >(t->pix_width);
  auto const  cx = static_cast< float >((t->pix_width - w) / 2);
  t->x1 += cx * dx;
  t->x2 -= cx * dx;

  float const dy = (t->y2 - t->y1) / static_cast< float >(t->pix_height);
  auto const  cy = static_cast< float >((t->pix_height - h) / 2);
  t->y1 += cy * dy;
  t->y2 -= cy * dy;

  t->pix_width  = w;
  t->pix_height = h;
}

[[nodiscard]] auto tile_global_index(Tilep t) -> TileIndex
{
  TRACE();
  return t->global_index;
}

[[nodiscard]] auto tile_is_loggable(Tilep t) -> bool
{
  TRACE();
  return t->is_loggable;
}

[[nodiscard]] auto tile_is_end_of_anim(Tilep t) -> bool
{
  TRACE();
  return t->is_end_of_anim;
}

void tile_is_end_of_anim_set(Tilep t)
{
  TRACE();
  t->is_end_of_anim = true;
}

[[nodiscard]] auto tile_is_cleanup_on_end_of_anim(Tilep t) -> bool
{
  TRACE();
  return t->is_cleanup_on_end_of_anim;
}

void tile_is_cleanup_on_end_of_anim_set(Tilep t)
{
  TRACE();
  t->is_cleanup_on_end_of_anim = true;
}

[[nodiscard]] auto tile_is_alive_on_end_of_anim(Tilep t) -> bool
{
  TRACE();
  return t->is_alive_on_end_of_anim;
}

void tile_is_alive_on_end_of_anim_set(Tilep t)
{
  TRACE();
  t->is_alive_on_end_of_anim = true;
}

[[nodiscard]] auto tile_ascii_fg_char(Tilep t) -> wchar_t
{
  TRACE();
  return t->ascii_fg_char;
}

void tile_ascii_fg_char_set(Tilep t, wchar_t val)
{
  TRACE();
  t->ascii_fg_char = val;
  t->ascii_set     = true;
}

[[nodiscard]] auto tile_ascii_bg_char(Tilep t) -> wchar_t
{
  TRACE();
  return t->ascii_bg_char;
}

void tile_ascii_bg_char_set(Tilep t, wchar_t val)
{
  TRACE();
  t->ascii_bg_char = val;
  t->ascii_set     = true;
}

[[nodiscard]] auto tile_ascii_fg_color(Tilep t) -> color
{
  TRACE();
  return t->ascii_fg_color;
}

void tile_ascii_fg_color_set(Tilep t, color val)
{
  TRACE();
  t->ascii_fg_color = val;
  t->ascii_set      = true;
}

[[nodiscard]] auto tile_ascii_bg_color(Tilep t) -> color
{
  TRACE();
  return t->ascii_bg_color;
}

void tile_ascii_bg_color_set(Tilep t, color val)
{
  TRACE();
  t->ascii_bg_color = val;
  t->ascii_set      = true;
}

[[nodiscard]] auto tile_ascii_bg_color_darken(Tilep t) -> bool
{
  TRACE();
  return t->ascii_bg_color_darken;
}

void tile_ascii_bg_color_darken_set(Tilep t, bool val)
{
  TRACE();
  t->ascii_bg_color_darken = val;
}

[[nodiscard]] auto tile_ascii_bg_color_change(Tilep t) -> bool
{
  TRACE();
  return t->ascii_bg_color_change;
}

void tile_ascii_bg_color_change_set(Tilep t, bool val)
{
  TRACE();
  t->ascii_bg_color_change = val;
}

[[nodiscard]] auto tile_ascii_is_set(Tilep t) -> bool
{
  TRACE();
  return t->ascii_set;
}

void tile_ascii_is_wide_set(Tilep t, bool val)
{
  TRACE();
  t->ascii_wide = val;
  t->ascii_set  = true;
}

[[nodiscard]] auto tile_ascii_is_wide(Tilep t) -> bool
{
  TRACE();
  return t->ascii_wide;
}

[[nodiscard]] auto Tile::gl_binding() const -> int
{
  TRACE();
  if (g_monochrome) {
    return _gl_binding_monochrome;
  }
  return _gl_binding;
}

void Tile::set_gl_binding(int v)
{
  TRACE();
  _gl_binding = v;
}

[[nodiscard]] auto tile_gl_binding(Tilep t) -> int
{
  TRACE();
  return t->gl_binding();
}

[[nodiscard]] auto Tile::gl_binding_monochrome() const -> int
{
  TRACE();
  return _gl_binding_monochrome;
}

void Tile::set_gl_binding_monochrome(int v)
{
  TRACE();
  _gl_binding_monochrome = v;
}

[[nodiscard]] auto Tile::gl_binding_mask() const -> int
{
  TRACE();
  return _gl_binding_mask;
}

void Tile::set_gl_binding_mask(int v)
{
  TRACE();
  _gl_binding_mask = v;
}

[[nodiscard]] auto Tile::gl_binding_outline_w_black_inside() const -> int
{
  TRACE();
  return _gl_binding_outline_w_black_inside;
}

void Tile::set_gl_binding_outline_w_black_inside(int v)
{
  TRACE();
  _gl_binding_outline_w_black_inside = v;
}

[[nodiscard]] auto Tile::gl_binding_outline_w_invis_inside() const -> int
{
  TRACE();
  return _gl_binding_outline_w_invis_inside;
}

void Tile::set_gl_binding_outline_w_invis_inside(int v)
{
  TRACE();
  _gl_binding_outline_w_invis_inside = v;
}

static auto ascii_tile_blit(Tilep &tile, const spoint tl, const spoint br) -> bool
{
  TRACE_DEBUG();

  if (! tile_ascii_is_set(tile)) {
    // warn("tile [%s] has no ascii tile", tile_name(tile).c_str());
    return false;
  }

  float const tex_width   = br.x - tl.x;
  float const font_aspect = static_cast< float >(UI_FONT_WIDTH) / static_cast< float >(UI_FONT_HEIGHT);
  float       diff        = tex_width - (tex_width * font_aspect);

  spoint ntl = tl;
  spoint nbr = br;

  diff /= 2;
  ntl.x += static_cast< int >(diff);
  nbr.x -= static_cast< int >(diff);

  //
  // bg
  //
  const auto bg_char = tile_ascii_bg_char(tile);
  if (bg_char != 0) {
    auto *bg_tile = font_ui->font_get_tile(bg_char);
    if (bg_tile != nullptr) {
      auto col = tile_ascii_bg_color(tile);

      float bg_x1 = {};
      float bg_x2 = {};
      float bg_y1 = {};
      float bg_y2 = {};

      tile_coords(bg_tile, &bg_x1, &bg_y1, &bg_x2, &bg_y2);

      //
      // Some tiles like walls, we want to darken the colors to add interest
      //
      tile_blit(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, col);
    }
  }

  //
  // fg
  //
  {
    const auto col     = tile_ascii_fg_color(tile);
    const auto fg_char = tile_ascii_fg_char(tile);
    if (fg_char != 0) {
      tile = font_ui->font_get_tile(fg_char);

      float x1 = {};
      float x2 = {};
      float y1 = {};
      float y2 = {};

      tile_coords(tile, &x1, &y1, &x2, &y2);

      blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, col, col, col, col);
    }
  }

  return true;
}

static auto ascii_tile_blit_section(Tilep &tile, const fpoint &tile_tl, const fpoint &tile_br, const spoint tl, const spoint br,
                                    const color &color_bl, const color &color_br) -> bool
{
  TRACE_DEBUG();

  if (! tile_ascii_is_set(tile)) {
    // warn("tile [%s] has no ascii tile", tile_name(tile).c_str());
    return false;
  }

  float const tex_width   = br.x - tl.x;
  float const font_aspect = static_cast< float >(UI_FONT_WIDTH) / static_cast< float >(UI_FONT_HEIGHT);
  float       diff        = tex_width - (tex_width * font_aspect);

  spoint ntl = tl;
  spoint nbr = br;

  diff /= 2;
  ntl.x += static_cast< int >(diff);
  nbr.x -= static_cast< int >(diff);

  //
  // bg
  //
  const auto bg_char = tile_ascii_bg_char(tile);
  if (bg_char != 0) {
    auto *bg_tile = font_ui->font_get_tile(bg_char);
    if (bg_tile != nullptr) {
      auto col = tile_ascii_bg_color(tile);

      float bg_x1 = {};
      float bg_x2 = {};
      float bg_y1 = {};
      float bg_y2 = {};

      tile_coords(bg_tile, &bg_x1, &bg_y1, &bg_x2, &bg_y2);

      //
      // Some tiles like walls, we want to darken the colors to add interest
      //
      tile_blit(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, col);
    }
  }

  //
  // fg
  //
  {
    const auto col     = tile_ascii_fg_color(tile);
    const auto fg_char = tile_ascii_fg_char(tile);
    if (fg_char != 0) {
      tile = font_ui->font_get_tile(fg_char);

      auto const tw = tile->x2 - tile->x1;
      auto const th = tile->y2 - tile->y1;

      auto x1 = tile->x1 + (tile_tl.x * tw);
      auto x2 = tile->x1 + (tile_br.x * tw);
      auto y1 = tile->y1 + (tile_tl.y * th);
      auto y2 = tile->y1 + (tile_br.y * th);

      blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, col, col, col, col);
    }
  }

  return true;
}

void tile_blit(Tilep &tile, const spoint tl, const spoint br, const color &c)
{
  TRACE_DEBUG();

  if (g_opt_ascii) {
    if (ascii_tile_blit(tile, tl, br)) {
      return;
    }
  }

  auto x1 = tile->x1;
  auto x2 = tile->x2;
  auto y1 = tile->y1;
  auto y2 = tile->y2;

  blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, c);
}

void tile_blit(Tilep &tile, float x1, float y1, float x2, float y2, const spoint tl, const spoint br, const color &c)
{
  TRACE_DEBUG();

  if (g_opt_ascii) {
    if (ascii_tile_blit(tile, tl, br)) {
      return;
    }
  }

  blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, c);
}

void tile_blit(Tilep &tile, spoint tl, spoint br, const color &color_tl, const color &color_tr, const color &color_bl, const color &color_br)
{
  TRACE_DEBUG();

  if (g_opt_ascii) {
    if (ascii_tile_blit(tile, tl, br)) {
      return;
    }
  }

  auto x1 = tile->x1;
  auto x2 = tile->x2;
  auto y1 = tile->y1;
  auto y2 = tile->y2;

  blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, color_tl, color_tr, color_bl, color_br);
}

void tile_blit_section(Tilep &tile, const fpoint &tile_tl, const fpoint &tile_br, const spoint tl, const spoint br, const color &color_tl,
                       const color &color_tr, const color &color_bl, const color &color_br)
{
  TRACE_DEBUG();

  if (g_opt_ascii) {
    if (ascii_tile_blit_section(tile, tile_tl, tile_br, tl, br, color_bl, color_br)) {
      return;
    }
  }

  auto const tw = tile->x2 - tile->x1;
  auto const th = tile->y2 - tile->y1;

  auto x1 = tile->x1 + (tile_tl.x * tw);
  auto x2 = tile->x1 + (tile_br.x * tw);
  auto y1 = tile->y1 + (tile_tl.y * th);
  auto y2 = tile->y1 + (tile_br.y * th);

  blit(tile->gl_binding(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, color_tl, color_tr, color_bl, color_br);
}

//
// Outline with solid black interior
//
void tile_blit_outline_w_black_inside(Tilep &tile, float x1, float y1, float x2, float y2, const spoint tl, const spoint br, const color &c)
{
  TRACE_DEBUG();

  blit(tile->gl_binding_outline_w_black_inside(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, c);
}

//
// Outline with solid empty interior
//
void tile_blit_outline_w_invis_inside(Tilep &tile, float x1, float y1, float x2, float y2, const spoint tl, const spoint br, const color &c)
{
  TRACE_DEBUG();

  blit(tile->gl_binding_outline_w_invis_inside(), x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, c);
}

//
// Add a black outline
//
void tile_blit_outlined(Tilep &tile, float x1, float y1, float x2, float y2, const spoint tl, const spoint br, const color &c,
                        const color &outline, int single_pix_size, bool square)
{
  TRACE_DEBUG();

  auto binding = tile->gl_binding_mask();

  if (single_pix_size != 0) {
    int dx = single_pix_size - 1;
    int dy = single_pix_size - 1;

    if (dx == 0) {
      dx = 1;
    }
    if (dy == 0) {
      dy = 1;
    }

    if (square) {
      blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x - dx), static_cast< GLshort >(br.y - dy), static_cast< GLshort >(br.x - dx), static_cast< GLshort >(tl.y - dy), outline);
      blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x + dx), static_cast< GLshort >(br.y + dy), static_cast< GLshort >(br.x + dx), static_cast< GLshort >(tl.y + dy), outline);
      blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x - dx), static_cast< GLshort >(br.y + dy), static_cast< GLshort >(br.x - dx), static_cast< GLshort >(tl.y + dy), outline);
      blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x + dx), static_cast< GLshort >(br.y - dy), static_cast< GLshort >(br.x + dx), static_cast< GLshort >(tl.y - dy), outline);
    }
    blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x + dx), br.y, static_cast< GLshort >(br.x + dx), tl.y, outline);
    blit(binding, x1, y2, x2, y1, static_cast< GLshort >(tl.x - dx), br.y, static_cast< GLshort >(br.x - dx), tl.y, outline);
    blit(binding, x1, y2, x2, y1, tl.x, static_cast< GLshort >(br.y + dy), br.x, static_cast< GLshort >(tl.y + dy), outline);
    blit(binding, x1, y2, x2, y1, tl.x, static_cast< GLshort >(br.y - dy), br.x, static_cast< GLshort >(tl.y - dy), outline);
  }

  binding = tile->gl_binding();
  blit(binding, x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, c);
}

//
// Blit as a solid white mask
//
void tile_blit_white_mask(Tilep &tile, float x1, float y1, float x2, float y2, const spoint tl, const spoint br, const color &col)
{
  TRACE_DEBUG();

  auto binding = tile->gl_binding_mask();

  blit(binding, x1, y2, x2, y1, tl.x, br.y, br.x, tl.y, col);
}
