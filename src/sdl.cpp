//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_command.hpp" // NOLINT
#include "my_game.hpp"
#include "my_gl.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_sdl_compat.hpp"
#include "my_sdl_event.hpp"
#include "my_sdl_proto.hpp"
#include "my_time.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

SDL sdl;

void sdl_fini(Gamep g)
{
  if (sdl.init_video == 0) {
    return;
  }

  log("SDL: Fini");
  TRACE();

  sdl_display_fini(g);

  log("SDL: Quit");
  SDL_Quit();
}

void sdl_joy_rumble(float strength, uint32_t ms)
{
  TRACE();
  if (sdl.haptic == nullptr) {
    return;
  }

#ifdef USE_SDL3
  SDL_PlayHapticRumble(sdl.haptic, strength, ms);
#else
  SDL_HapticRumblePlay(sdl.haptic, strength, ms);
#endif
}

static void sdl_init_rumble()
{
  log("SDL: Init rumble:");
  TRACE();

#ifdef USE_SDL3
  if (sdl.haptic == nullptr) {
    sdl.haptic = SDL_OpenHapticFromJoystick(sdl.joy);
    if (sdl.haptic == nullptr) {
      log("- Couldn't initialize SDL rumble: %s", SDL_GetError());
      SDL_ClearError();
      return;
    }
  }

  if (! SDL_HapticRumbleSupported(sdl.haptic)) {
    log("- No SDL rumble support: %s", SDL_GetError());
    SDL_ClearError();
    return;
  }

  if (! SDL_InitHapticRumble(sdl.haptic)) {
    log("- SDL rumble nit failed: %s", SDL_GetError());
    SDL_ClearError();
    return;
  }
#else
  if (sdl.haptic == nullptr) {
    sdl.haptic = SDL_HapticOpenFromJoystick(sdl.joy);
    if (sdl.haptic == nullptr) {
      log("- Couldn't initialize SDL rumble: %s", SDL_GetError());
      SDL_ClearError();
      return;
    }
  }

  if (SDL_HapticRumbleSupported(sdl.haptic) == 0) {
    log("- No SDL rumble support: %s", SDL_GetError());
    SDL_ClearError();
    return;
  }

  if (SDL_HapticRumbleInit(sdl.haptic) != 0) {
    log("- SDL rumble nit failed: %s", SDL_GetError());
    SDL_ClearError();
    return;
  }

#endif

  log("- Opened Haptic for joy index %d", sdl.joy_index);
}

#ifdef USE_SDL3
static SDL_Gamepad *sdl_controller;
#else
static SDL_GameController *sdl_controller;
#endif

static void sdl_init_joystick()
{
  log("SDL: Init input:");
  TRACE();

#ifdef USE_SDL3
  //
  // SDL3 identifies joysticks by an instance id and not an index.
  //

  log("- Init game controleer");
  SDL_InitSubSystem(SDL_INIT_GAMEPAD);

  log("- Init haptic");
  SDL_InitSubSystem(SDL_INIT_HAPTIC);

  log("- Init joystick");
  SDL_InitSubSystem(SDL_INIT_JOYSTICK);

  int             njoysticks = 0;
  SDL_JoystickID *joysticks  = SDL_GetJoysticks(&njoysticks);
  if (joysticks == nullptr) {
    log("- No found gamecontroller");
    return;
  }

  sdl.joy_index = 0;
  for (sdl.joy_index = 0; sdl.joy_index < njoysticks; ++sdl.joy_index) {
    if (SDL_IsGamepad(joysticks[ sdl.joy_index ])) {
      sdl_controller = SDL_OpenGamepad(joysticks[ sdl.joy_index ]);
      if (sdl_controller != nullptr) {
        log("- Found gamecontroller");
        break;
      }
      warn("could not open gamecontroller %i: %s", sdl.joy_index, SDL_GetError());
      SDL_ClearError();
    }
  }

  if (sdl_controller == nullptr) {
    log("- No found gamecontroller");
    SDL_free(joysticks);
    return;
  }

  sdl.joy = SDL_OpenJoystick(joysticks[ sdl.joy_index ]);
  if (sdl.joy != nullptr) {
    log("- Opened Joystick  : %d", sdl.joy_index);
    log("- Name             : %s", SDL_GetJoystickNameForID(joysticks[ sdl.joy_index ]));
    log("- Number of Axes   : %d", SDL_GetNumJoystickAxes(sdl.joy));
    log("- Number of Buttons: %d", SDL_GetNumJoystickButtons(sdl.joy));
    log("- Number of Balls  : %d", SDL_GetNumJoystickBalls(sdl.joy));

    sdl.joy_naxes    = SDL_GetNumJoystickAxes(sdl.joy);
    sdl.joy_nbuttons = SDL_GetNumJoystickButtons(sdl.joy);
    sdl.joy_balls    = SDL_GetNumJoystickBalls(sdl.joy);
  } else {
    warn("Couldn't open Joystick 0");
  }

  SDL_free(joysticks);
#else

  log("- Init game controleer");
  SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);

  log("- Init haptic");
  SDL_InitSubSystem(SDL_INIT_HAPTIC);

  log("- Init joystick");
  SDL_InitSubSystem(SDL_INIT_JOYSTICK);

  sdl.joy_index = 0;
  for (sdl.joy_index = 0; sdl.joy_index < SDL_NumJoysticks(); ++sdl.joy_index) {

    if (SDL_IsGameController(sdl.joy_index) != 0U) {
      sdl_controller = SDL_GameControllerOpen(sdl.joy_index);
      if (sdl_controller != nullptr) {
        log("- Found gamecontroller");
        break;
      }
      warn("could not open gamecontroller %i: %s", sdl.joy_index, SDL_GetError());
      SDL_ClearError();
    }
  }

  if (sdl_controller == nullptr) {
    log("- No found gamecontroller");
    return;
  }

  sdl.joy = SDL_JoystickOpen(sdl.joy_index);
  if (sdl.joy != nullptr) {
    log("- Opened Joystick  : %d", sdl.joy_index);
    log("- Name             : %s", SDL_JoystickNameForIndex(sdl.joy_index));
    log("- Number of Axes   : %d", SDL_JoystickNumAxes(sdl.joy));
    log("- Number of Buttons: %d", SDL_JoystickNumButtons(sdl.joy));
    log("- Number of Balls  : %d", SDL_JoystickNumBalls(sdl.joy));

    sdl.joy_naxes    = SDL_JoystickNumAxes(sdl.joy);
    sdl.joy_nbuttons = SDL_JoystickNumButtons(sdl.joy);
    sdl.joy_balls    = SDL_JoystickNumBalls(sdl.joy);
  } else {
    warn("Couldn't open Joystick 0");
  }
#endif
}

//
// A controller was plugged in or pulled out
//
void sdl_joystick_changed()
{
  TRACE();

#ifdef USE_SDL3
  if ((sdl_controller != nullptr) && SDL_GamepadConnected(sdl_controller)) {
    return; // ours is still there
  }
#else
  if ((sdl_controller != nullptr) && (SDL_GameControllerGetAttached(sdl_controller) != 0U)) {
    return; // ours is still there
  }
#endif

  if (sdl.haptic != nullptr) {
#ifdef USE_SDL3
    SDL_CloseHaptic(sdl.haptic);
#else
    SDL_HapticClose(sdl.haptic);
#endif
    sdl.haptic = nullptr;
  }

  if (sdl.joy != nullptr) {
#ifdef USE_SDL3
    SDL_CloseJoystick(sdl.joy);
#else
    SDL_JoystickClose(sdl.joy);
#endif
    sdl.joy = nullptr;
  }

  if (sdl_controller != nullptr) {
#ifdef USE_SDL3
    SDL_CloseGamepad(sdl_controller);
#else
    SDL_GameControllerClose(sdl_controller);
#endif
    sdl_controller = nullptr;
  }

  //
  // Nothing can be held down on a controller that has gone
  //
  sdl.joy_buttons = {};
  if (sdl.joy_axes != nullptr) {
    for (auto axis = 0; axis < std::max(sdl.joy_naxes, 6); axis++) {
      sdl.joy_axes[ axis ] = 0;
    }
  }

  sdl_init_joystick();
}

[[nodiscard]] auto sdl_init() -> bool
{
  gl_ext_init();

  log("SDL: Version: %u.%u", SDL_MAJOR_VERSION, SDL_MINOR_VERSION);
  TRACE();

  log("SDL: Init audio and video");
  if (sdl_compat_init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    CROAK("SDL_Init failed %s", SDL_GetError());
    return false;
  }

#ifndef USE_SDL3
  //
  // SDL3 has no SDL_VideoInit; SDL_Init(SDL_INIT_VIDEO) above is enough.
  //
  log("SDL: Init video");
  if (SDL_VideoInit(nullptr) != 0) {
    CROAK("SDL_VideoInit failed %s", SDL_GetError());
    return false;
  }
#endif

  //
  // Unused for now
  //
  if (compiler_unused) {
    sdl_init_joystick();
    sdl_init_rumble();
  }

  return true;
}

[[nodiscard]] auto sdl_mouse_read_position(Gamep g) -> unsigned int
{
  TRACE();

  if (! wid_mouse_visible) {
    return 0;
  }

  int                x      = 0;
  int                y      = 0;
  unsigned int const button = sdl_get_mouse_state(g, &x, &y);

  if ((x == 0) && (y == 0)) {
    return button;
  }

  sdl.mouse_x = x;
  sdl.mouse_y = y;

  return button;
}

void sdl_mouse_center(Gamep g)
{
  TRACE();

  int x = 0;
  int y = 0;

  x = game_window_pix_width_get(g) / 2;
  y = game_window_pix_height_get(g) / 2;

  sdl_mouse_warp(g, x, y);
}

void sdl_mouse_warp(Gamep g, int x, int y)
{
  TRACE();

  int const border = 10;

  if (x <= 0) {
    x = border;
  } else if (x >= game_window_pix_width_get(g) - border) {
    x = game_window_pix_width_get(g) - border;
  }
  if (y <= 0) {
    y = border;
  } else if (y >= game_window_pix_height_get(g) - border) {
    y = game_window_pix_height_get(g) - border;
  }

  sdl_warp_mouse(g, x, y);
  sdl.mouse_x = x;
  sdl.mouse_y = y;
}

void sdl_tick(Gamep g)
{
  TRACE();
  sdl.left_fire  = 0;
  sdl.right_fire = 0;

  sdl.joy1_right = 0;
  sdl.joy1_left  = 0;
  sdl.joy1_down  = 0;
  sdl.joy1_up    = 0;

  sdl.joy2_right = 0;
  sdl.joy2_left  = 0;
  sdl.joy2_down  = 0;
  sdl.joy2_up    = 0;

  (void) sdl_mouse_read_position(g);

  //
  // Right stick
  //
  if (sdl.joy_axes[ 3 ] > sdl.joy_deadzone) {
    DBG2("SDL: right stick, right");
    sdl.joy1_right = 1;

    sdl.joy_buttons[ SDL_JOY_BUTTON_RIGHT ]++;
    wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
    sdl.joy_buttons[ SDL_JOY_BUTTON_RIGHT ]--;
  }

  if (sdl.joy_axes[ 3 ] < -sdl.joy_deadzone) {
    DBG2("SDL: right stick, left");
    sdl.joy1_left = 1;

    sdl.joy_buttons[ SDL_JOY_BUTTON_LEFT ]++;
    wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
    sdl.joy_buttons[ SDL_JOY_BUTTON_LEFT ]--;
  }

  if (sdl.joy_axes[ 4 ] > sdl.joy_deadzone) {
    DBG2("SDL: right stick, down");
    sdl.joy1_down = 1;

    sdl.joy_buttons[ SDL_JOY_BUTTON_DOWN ]++;
    wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
    sdl.joy_buttons[ SDL_JOY_BUTTON_DOWN ]--;
  }

  if (sdl.joy_axes[ 4 ] < -sdl.joy_deadzone) {
    DBG2("SDL: right stick, up");
    sdl.joy1_up = 1;

    sdl.joy_buttons[ SDL_JOY_BUTTON_UP ]++;
    wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
    sdl.joy_buttons[ SDL_JOY_BUTTON_UP ]--;
  }

  //
  // Left stick
  //
  int mx = 0;
  int my = 0;

  if (sdl.joy_axes[ 0 ] > sdl.joy_deadzone) {
    DBG2("SDL: left stick, right");
    sdl.joy2_right = 1;
    mx             = 1;
  }

  if (sdl.joy_axes[ 0 ] < -sdl.joy_deadzone) {
    DBG2("SDL: left stick, left");
    sdl.joy2_left = 1;
    mx            = -1;
  }

  if (sdl.joy_axes[ 1 ] > sdl.joy_deadzone) {
    DBG2("SDL: left stick, down");
    sdl.joy2_down = 1;
    my            = 1;
  }

  if (sdl.joy_axes[ 1 ] < -sdl.joy_deadzone) {
    DBG2("SDL: left stick, up");
    sdl.joy2_up = 1;
    my          = -1;
  }

  static float accel = 1.0;
  static ts_t  ts;

  if (game_time_have_x_tenths_passed_since(5, ts)) {
    accel = 1.0;
  }

  if ((mx != 0) || (my != 0)) {
    ts = game_time_ms();

    accel *= (float) (UI_SCROLL_JOY_SCALE);

    accel = std::min(accel, (float) (UI_SCROLL_JOY_SCALE_MAX));

    int x = (int) ((float) (sdl.mouse_x) + ((float) (mx) *accel));
    int y = (int) ((float) (sdl.mouse_y) + ((float) (my) *accel));

    x = std::max(x, 0);

    y = std::max(y, 0);

    x = std::min(x, game_window_pix_width_get(g) - 1);

    y = std::min(y, game_window_pix_height_get(g) - 1);

    if ((int) (wid_mouse_visible) != 0) {
      sdl_mouse_warp(g, x, y);
    }
  }
}

void sdl_prepare_to_exit(Gamep g)
{
  if (! g_main_loop_running) {
    return;
  }

  log("FINI: finishing: SDL main loop is exiting...");
  TRACE();

#ifdef ENABLE_UI_ASCII_MOUSE
  sdl_compat_show_cursor(true);
#endif

  g_main_loop_running = false;
}

//
// User has entered a command, run it
//
[[nodiscard]] auto config_fps_counter_set(Gamep g, class Tokens *tokens, void * /*context*/) -> uint8_t
{
  TRACE();

  char const *s = tokens->args[ 2 ];

  if ((s == nullptr) || (*s == '\0')) {
    game_fps_counter_set(g);
    con("FPS counter enabled (default).");
  } else {
    if (strtol(s, nullptr, 10) != 0) {
      game_fps_counter_set(g);
    } else {
      game_fps_counter_unset(g);
    }
    if (game_fps_counter_get(g)) {
      con("FPS counter enabled.");
    } else {
      con("FPS counter disabled.");
    }
  }

  return 1U;
}

//
// User wants to change the debug level
//
[[nodiscard]] auto config_debug_set(Gamep g, class Tokens *tokens, void * /*context*/) -> uint8_t
{
  TRACE();

  char const *s = tokens->args[ 2 ];

  if ((s == nullptr) || (*s == '\0')) {
    g_opt_debug1 = false;
    g_opt_debug2 = false;
    g_opt_debug3 = false;
  } else {
    g_opt_debug1 = false;
    g_opt_debug2 = false;
    g_opt_debug3 = false;
    switch ((strtol(s, nullptr, 10) != 0) ? 1 : 0) {
      case 0 :  break;
      default : g_opt_debug1 = true; break;
    }
  }

  IF_DEBUG { con("Debug: on."); }
  else { con("Debug: off."); }

  return 1U;
}

//
// User has entered a command, run it
//
[[nodiscard]] auto config_errored_clear(Gamep g, class Tokens * /*tokens*/, void * /*context*/) -> uint8_t
{
  TRACE();

  error_clear(g);

  con("SDL: Error cleared.");
  wid_hide(g, wid_console_window);
  sdl_display_reset(g);

  //
  // If we died during startup, we need to recreate the main menu if we can
  //
  if (game_state(g) != STATE_PLAYING) {
    wid_main_menu_select(g);
  }

  return 1U;
}

[[nodiscard]] auto show_error(Gamep g, class Tokens * /*tokens*/, void * /*context*/) -> uint8_t
{
  TRACE();

  if (AN_ERROR_OCCURRED()) {
    con("Last error: %s", g_error_last.c_str());
    auto key = ::to_fmt_text_string(game_key_console_get(g));
    con("To continue playing at your own risk, 'clear errored' and then press <%s>", key.c_str());
    wid_console_raise(g);
  } else {
    con("no error.");
  }

  return 1U;
}

//
// User has entered a command, run it
//
[[nodiscard]] auto sdl_user_exit(Gamep g, class Tokens * /*tokens*/, void * /*context*/) -> uint8_t
{
  TRACE();
  sdl_prepare_to_exit(g);

  return 1U;
}
