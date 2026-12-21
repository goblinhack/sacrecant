//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_color_defs.hpp"
#include "my_main.hpp"
#include "my_string.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <numbers>
#include <string>
#include <strings.h>
#include <unordered_map>
#include <utility>

using colors = std::unordered_map< std::string, color >;

static colors color_map;

bool color_init_done;

void color_set(const std::string &name, color *c, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
  TRACE();

  c->r = r;
  c->g = g;
  c->b = b;
  c->a = a;

  auto result = color_map.insert(std::make_pair(name, *c));
  if (! result.second) {
    ERR("color insert name [%s] failed", name.c_str());
  }
}

void color_fini()
{
  TRACE();

  //
  // Do not clear the color map - else an error during shutdown will fail to find
  // error colors
  //
  // color_map.clear();
}

[[nodiscard]] auto string2color(const char **s) -> color
{
  TRACE();

  char        tmp[ MAXSHORTSTR ];
  const char *eo_tmp = tmp + SIZEOF(tmp);
  const char *c      = *s;
  char       *t      = tmp; // NOLINT

  while (t < eo_tmp) {
    if ((*c == '\0') || (*c == '$')) {
      break;
    }

    *t++ = *c++;
  }

  if (t >= eo_tmp) {
    //
    // The name filled the buffer. There is no room for the terminating nul, so do not write it.
    //
    return WHITE;
  }

  *t++ = '\0';
  *s += (t - tmp);

  if (strcasecmp(tmp, "reset") == 0) {
    return UI_TEXT_COLOR;
  }

  auto result = color_map.find(std::string(tmp));

  if (result == color_map.end()) {
    if (color_init_done) { // avoids color warnings due to very early errors
      ERR("string2color: unknown color [%s]", tmp);
    }
    return WHITE;
  }

  return result->second;
}

[[nodiscard]] auto string2colorname(std::string &s, int *len) -> std::string
{
  TRACE();

  auto        iter = s.begin();
  std::string out;

  while (iter != s.end()) {
    auto c = *iter;

    if ((c == '\0') || (c == '$')) {
      break;
    }

    out += c;
    iter++;
  }

  if (len != nullptr) {
    *len = static_cast< int >(iter - s.begin());
  }

  return out;
}

[[nodiscard]] auto string2color(std::string &s, int *len) -> color
{
  TRACE();

  auto        iter = s.begin();
  std::string out;

  while (iter != s.end()) {
    auto c = *iter;

    if ((c == '\0') || (c == '$')) {
      break;
    }

    out += c;
    iter++;
  }

  if (len != nullptr) {
    *len = static_cast< int >(iter - s.begin());
  }

  if (out == "reset") {
    return UI_TEXT_COLOR;
  }

  auto result = color_map.find(out);

  if (result == color_map.end()) {
    if (color_init_done) { // avoids color warnings due to very early errors
      ERR("string2color(2): unknown color [%s]", out.c_str());
    }
    return WHITE;
  }

  return result->second;
}

[[nodiscard]] auto string2color(std::string &s) -> color
{
  auto        iter = s.begin();
  std::string out;

  while (iter != s.end()) {
    auto c = *iter;

    if ((c == '\0') || (c == '$')) {
      break;
    }

    out += c;
    iter++;
  }

  if (out == "reset") {
    return UI_TEXT_COLOR;
  }

  auto result = color_map.find(out);

  if (result == color_map.end()) {
    if (color_init_done) { // avoids color warnings due to very early errors
      ERR("string2color(3): unknown color [%s]", out.c_str());
    }
    return WHITE;
  }

  return result->second;
}

[[nodiscard]] auto color_find(const char *s) -> color
{
  TRACE();

  if (s == nullptr) {
    return WHITE;
  }

  if (strcmp(s, "") == 0) {
    return WHITE;
  }

  auto result = color_map.find(std::string(s));

  if (result == color_map.end()) {
    if (color_init_done) { // avoids color warnings due to very early errors
      ERR("color_find: unknown color [%s]", s);
    }
    return WHITE;
  }

  return result->second;
}

static auto clamp_to_uint8(float v) -> uint8_t // define a function to bound and round the input float value to 0-255
{
  TRACE();

  if (v < 0) {
    return 0;
  }
  if (v > 255) {
    return 255;
  }
  return static_cast< uint8_t >(v);
}

// https://stackoverflow.com/questions/8507885/shift-hue-of-an-rgb-color#8509802
[[nodiscard]] auto color_change_hue(const color &in, const float fHue) -> color
{
  TRACE();

  color       out;
  const float cosA = cos(fHue * std::numbers::pi_v< float > / 180); // convert degrees to radians
  const float sinA = sin(fHue * std::numbers::pi_v< float > / 180); // convert degrees to radians
  // calculate the rotation matrix, only depends on Hue
  float const matrix[ 3 ][ 3 ] = {{cosA + ((1.0F - cosA) / 3.0F), (1.0F / 3.0F * (1.0F - cosA)) - (sqrtf(1.0F / 3.0F) * sinA),
                                   (1.0F / 3.0F * (1.0F - cosA)) + (sqrtf(1.0F / 3.0F) * sinA)},
                                  {(1.0F / 3.0F * (1.0F - cosA)) + (sqrtf(1.0F / 3.0F) * sinA), cosA + (1.0F / 3.0F * (1.0F - cosA)),
                                   (1.0F / 3.0F * (1.0F - cosA)) - (sqrtf(1.0F / 3.0F) * sinA)},
                                  {(1.0F / 3.0F * (1.0F - cosA)) - (sqrtf(1.0F / 3.0F) * sinA),
                                   (1.0F / 3.0F * (1.0F - cosA)) + (sqrtf(1.0F / 3.0F) * sinA), cosA + (1.0F / 3.0F * (1.0F - cosA))}};
  // Use the rotation matrix to convert the RGB directly
  out.r = clamp_to_uint8(((static_cast< float >(in.r)) * matrix[ 0 ][ 0 ]) + ((static_cast< float >(in.g)) * matrix[ 0 ][ 1 ])
                         + ((static_cast< float >(in.b)) * matrix[ 0 ][ 2 ]));
  out.g = clamp_to_uint8(((static_cast< float >(in.r)) * matrix[ 1 ][ 0 ]) + ((static_cast< float >(in.g)) * matrix[ 1 ][ 1 ])
                         + ((static_cast< float >(in.b)) * matrix[ 1 ][ 2 ]));
  out.b = clamp_to_uint8(((static_cast< float >(in.r)) * matrix[ 2 ][ 0 ]) + ((static_cast< float >(in.g)) * matrix[ 2 ][ 1 ])
                         + ((static_cast< float >(in.b)) * matrix[ 2 ][ 2 ]));
  out.a = in.a; // keep the alpha, otherwise it is left uninitialized
  return out;
}
