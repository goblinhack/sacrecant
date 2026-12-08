//
// Copyright goblinhack@gmail.com
//

#ifndef MY_GFX_HPP
#define MY_GFX_HPP

#include "my_game.hpp"
#include "my_token.hpp"

[[nodiscard]] auto gfx_vsync_enable(Gamep g, class Tokens *tokens, void *context) -> uint8_t;

void gfx_init();
void gfx_fini();
auto gfx_update(Gamep g) -> void;
auto gfx_vsync_update(Gamep g) -> void;

#endif
