//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_ptrcheck.hpp"
#include "my_sdl_compat.hpp"
#include "my_sdl_event.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_class.hpp"

#include <algorithm>
#include <cinttypes>
#include <cstdint>
#include <cstring>

static struct SDL_Keysym last_key_pressed;

void sdl_get_drawable_size(int *x, int *y)
{
  TRACE();

  *x = 0;
  *y = 0;

#ifdef USE_SDL3
  auto renderer = SDL_GetRenderer(sdl.window);
  if (renderer) {
    if (SDL_GetRenderOutputSize(renderer, x, y) || SDL_GetCurrentRenderOutputSize(renderer, x, y)) {
      return;
    }
  }

  SDL_GetWindowSizeInPixels(sdl.window, x, y);
#else
  SDL_GL_GetDrawableSize(sdl.window, x, y);
#endif
}

auto sdl_get_mouse_state(Gamep g, int *x, int *y) -> int
{
  TRACE();

  float fx {};
  float fy {};

  int mx {};
  int my {};

  if (x != nullptr) {
    *x = 0;
  }

  if (y != nullptr) {
    *y = 0;
  }

  auto button = sdl_compat_get_mouse_state(&mx, &my);
  if ((x == nullptr) || (y == nullptr)) {
    return static_cast< int >(button);
  }

  if (compiler_unused) {
    topcon("mouse %dx%d", mx, my);
  }

  int px {};
  int py {};
  SDL_GetWindowPosition(sdl.window, &px, &py);

  if (compiler_unused) {
    topcon("window offset %d,%d", px, py);
  }

  auto flags = SDL_GetWindowFlags(sdl.window);

  //
  // Account for window position
  //
  if (((flags & SDL_WINDOW_FULLSCREEN) != 0U) || ((flags & SDL_WINDOW_FULLSCREEN_DESKTOP) != 0U)) {
    mx += px;
    my += py;
  }

  fx = static_cast< float >(mx);
  fy = static_cast< float >(my);

  int w1 {};
  int h1 {};
  int w2 {};
  int h2 {};

  sdl_get_drawable_size(&w1, &h1);
  if ((w1 == 0) || (h1 == 0)) {
    return static_cast< int >(button);
  }

  if (compiler_unused) {
    topcon("drawable %dx%d", w1, h1);
  }

  SDL_GetWindowSize(sdl.window, &w2, &h2);
  if ((w2 == 0) || (h2 == 0)) {
    return static_cast< int >(button);
  }

  if (compiler_unused) {
    topcon("window %dx%d", w2, h2);
  }

  fx *= static_cast< float >(w1) / static_cast< float >(w2);
  fy *= static_cast< float >(h1) / static_cast< float >(h2);

  if (compiler_unused) {
    con("%dx%d %dx%d mouse %d,%d", w1, h1, w2, h2, *x, *y);
  }

  *x = static_cast< int >(fx);
  *y = static_cast< int >(fy);

  if (compiler_unused) {
    con("%dx%d %dx%d mouse %d,%d final", w1, h1, w2, h2, *x, *y);
  }

  return static_cast< int >(button);
}

void sdl_warp_mouse(int x, int y)
{
  TRACE();

  float fx {};
  float fy {};

  fx = static_cast< float >(x);
  fy = static_cast< float >(y);

  int w1 {};
  int h1 {};
  int w2 {};
  int h2 {};

  sdl_get_drawable_size(&w1, &h1);
  if ((w1 == 0) || (h1 == 0)) {
    return;
  }

  SDL_GetWindowSize(sdl.window, &w2, &h2);
  if ((w2 == 0) || (h2 == 0)) {
    return;
  }

  fx /= static_cast< float >(w1) / static_cast< float >(w2);
  fy /= static_cast< float >(h1) / static_cast< float >(h2);

  x = static_cast< int >(fx);
  y = static_cast< int >(fy);

  SDL_WarpMouseInWindow(sdl.window, x, y);
}

[[nodiscard]] auto sdl_filter_events(void * /*userdata*/, SDL_Event *event) -> sdl_compat_event_filter_ret_t
{
  TRACE_DEBUG();

  switch (event->type) {
    // This is important!  Queue it if we want to quit.
    case SDL_QUIT : return 1;

    // Mouse and keyboard events go to threads
    case SDL_MOUSEMOTION :
    case SDL_MOUSEBUTTONDOWN :
    case SDL_MOUSEBUTTONUP :
    case SDL_MOUSEWHEEL :
    case SDL_KEYDOWN :
    case SDL_KEYUP :
    case SDL_CONTROLLERDEVICEADDED :
    case SDL_CONTROLLERBUTTONDOWN :
    case SDL_CONTROLLERBUTTONUP :
    case SDL_CONTROLLERAXISMOTION :
    case SDL_JOYAXISMOTION : // Joystick axis motion
    case SDL_JOYBALLMOTION : // Joystick trackball motion
    case SDL_JOYHATMOTION :  // Joystick hat position change
    case SDL_JOYBUTTONDOWN : // Joystick button pressed
    case SDL_JOYBUTTONUP :   // Joystick button released
      return 1;

    // Drop all other events
    default : return 0;
  }
}

static void __attribute__((noinline)) sdl_event_keydown_repeat(SDL_Keysym *key, SDL_Event *event)
{
  TRACE_DEBUG();

  //
  // Pressing the same key
  //
  if (sdl.key_repeat_count > 0) {
    //
    // Fast repeat
    //
    if (! game_time_have_x_hundredths_passed_since(SDL_KEY_REPEAT_HUNDREDTHS_NEXT, sdl.key_repeat_this_key)) {
      return;
    }
  } else {
    //
    // First press
    //
    if (! game_time_have_x_hundredths_passed_since(SDL_KEY_REPEAT_HUNDREDTHS_FIRST, sdl.key_repeat_this_key)) {
      return;
    }
    sdl.key_repeat_count++;
  }

  sdl.key_repeat_this_key = game_time_ms();
}

[[nodiscard]] static auto __attribute__((noinline)) sdl_event_keydown_same_key(SDL_Keysym *key) -> bool
{
  TRACE_DEBUG();

  //
  // SDL2 has no auto repeat.
  //
  // Do not use memcmp; SDL_Keysym has an unused field and this will trigger valgrind.
  //
  if (key->scancode != last_key_pressed.scancode) {
    return false;
  }

  if (key->sym != last_key_pressed.sym) {
    return false;
  }

  if (key->mod != last_key_pressed.mod) {
    return false;
  }

  return true;
}

static void __attribute__((noinline)) sdl_event_keydown_handler(Gamep g, SDL_Keysym *key)
{
  TRACE_DEBUG();

  last_key_pressed.scancode = key->scancode;
  last_key_pressed.sym      = key->sym;
  last_key_pressed.mod      = key->mod;

  wid_key_down(g, key, sdl.mouse_x, sdl.mouse_y);

  sdl.shift_held = ((key->mod & KMOD_SHIFT) != 0) ? 1 : 0;
}

static void __attribute__((noinline)) sdl_event_keydown(Gamep g, SDL_Keysym *key, SDL_Event *event)
{
  TRACE_DEBUG();

  sdl.event_count++;

  DBG("SDL: Keyboard: Key pressed keycode 0x%08" PRIX32 " = %s %d", key->sym, to_plain_text_string(*key).c_str(), key->mod);

  //
  // SDL2 has no auto repeat.
  //
  if (sdl_event_keydown_same_key(key)) {
    sdl_event_keydown_repeat(key, event);
  } else {
    //
    // Pressing a different key
    //
    sdl.key_repeat_count = 0;
  }

  sdl_event_keydown_handler(g, key);
}

static void __attribute__((noinline)) sdl_event_keyup(Gamep g, SDL_Keysym *key)
{
  TRACE_DEBUG();

  sdl.event_count++;
  if (g_grab_next_key) {
    DBG("SDL: Keyboard: Grabbed 0x%08" PRIX32 " = %s / %s", key->sym, to_plain_text_string(*key).c_str(), SDL_GetScancodeName(key->scancode));

    g_grab_next_key = false;

    sdl.grabbed_key = *key;

    if (sdl.on_sdl_key_grab != nullptr) {
      ((void) sound_play(g, "keypress"));
      (*sdl.on_sdl_key_grab)(g, sdl.grabbed_key);
    }
    return;
  }

  sdl.key_repeat_count    = 0;
  sdl.key_repeat_this_key = 0;

  memset(&last_key_pressed, 0, SIZEOF(last_key_pressed));

  DBG("SDL: Keyboard: Key released keycode 0x%08" PRIX32 " = %s", key->sym, to_plain_text_string(*key).c_str());

  wid_key_up(g, key, sdl.mouse_x, sdl.mouse_y);

  sdl.shift_held = ((key->mod & KMOD_SHIFT) != 0) ? 1 : 0;
}

static void __attribute__((noinline)) sdl_event_mousemotion(Gamep g, SDL_Event *event, bool &processed_mouse_motion_event)
{
  TRACE_DEBUG();

  sdl.event_count++;
  sdl.mouse_down = static_cast< uint32_t >(sdl_mouse_read_position(g));
  int        mx  = 0;
  int        my  = 0;
  static int last_mx;
  static int last_my;

  //
  // Catch up with the latest mouse position; and dampen identical events.
  //
  sdl_get_mouse_state(g, &mx, &my);
  if ((mx == last_mx) && (my == last_my)) {
    return;
  }

  last_mx = mx;
  last_my = my;

  DBG2("SDL: Mouse: Moved to (%d,%d) (rel %d,%d) state %d (actually at (%d,%d))", static_cast< int >(event->motion.x),
       static_cast< int >(event->motion.y), static_cast< int >(event->motion.xrel), static_cast< int >(event->motion.yrel), sdl.mouse_down, mx,
       my);

  wid_mouse_visible = true;
  sdl.mouse_tick++;
  if (! processed_mouse_motion_event) {
    wid_mouse_motion(g, mx, my, static_cast< int >(event->motion.xrel), static_cast< int >(event->motion.yrel), 0, 0);
    processed_mouse_motion_event = true;
  }
}

static void __attribute__((noinline)) sdl_event_mousedown(Gamep g, SDL_Event *event)
{
  TRACE_DEBUG();

  sdl.event_count++;
  sdl.mouse_down                = static_cast< uint32_t >(sdl_mouse_read_position(g));
  sdl.last_mouse_held_down_when = static_cast< uint32_t >(game_time_ms());
  sdl.held_mouse_x              = sdl.mouse_x;
  sdl.held_mouse_y              = sdl.mouse_y;

  DBG("SDL: Mouse DOWN: button %d pressed at (%d,%d) state %X", event->button.button, static_cast< int >(event->button.x),
      static_cast< int >(event->button.y), sdl.mouse_down);

  auto now             = game_time_ms();
  wid_mouse_visible    = true;
  wid_mouse_two_clicks = (static_cast< uint32_t >(now) - sdl.mouse_down_when < UI_MOUSE_DOUBLE_CLICK);

  wid_mouse_down(g, event->button.button, sdl.mouse_x, sdl.mouse_y);
  sdl.mouse_down_when = static_cast< uint32_t >(now);
}

static void __attribute__((noinline)) sdl_event_mouseup(Gamep g, SDL_Event *event)
{
  TRACE_DEBUG();

  sdl.event_count++;
  sdl.mouse_down                = static_cast< uint32_t >(sdl_mouse_read_position(g));
  sdl.last_mouse_held_down_when = 0;
  sdl.held_mouse_x              = 0;
  sdl.held_mouse_y              = 0;

  DBG("SDL: Mouse UP: button %d released at (%d,%d) state %d", event->button.button, static_cast< int >(event->button.x),
      static_cast< int >(event->button.y), sdl.mouse_down);

  wid_mouse_up(g, event->button.button, sdl.mouse_x, sdl.mouse_y);
}

void sdl_event(Gamep g, SDL_Event *event, bool &processed_mouse_motion_event)
{
  TRACE_DEBUG();

#ifdef USE_SDL3
  //
  // SDL3 has no keysym in the event, so make one.
  //
  SDL_Keysym keysym {};
  if ((event->type == SDL_KEYDOWN) || (event->type == SDL_KEYUP)) {
    keysym = sdl_compat_keysym_from_event(event);
  }
  SDL_Keysym *key = &keysym;
#else
  SDL_Keysym *key = &event->key.keysym;
#endif

  wid_mouse_two_clicks = false;

  switch (event->type) {
    case SDL_KEYDOWN :
      DBG("SDL: Event key down");
      sdl_event_keydown(g, key, event);
      break;
    case SDL_KEYUP :
      DBG("SDL: Event key up");
      sdl_event_keyup(g, key);
      break;
    case SDL_MOUSEMOTION :
      if (compiler_unused) {
        DBG("SDL: Event mouse motion");
      }
      sdl_event_mousemotion(g, event, processed_mouse_motion_event);
      break;
    case SDL_MOUSEBUTTONDOWN :
      DBG("SDL: Event mouse button down");
      sdl_event_mousedown(g, event);
      break;
    case SDL_MOUSEBUTTONUP :
      DBG("SDL: Event mouse button up");
      sdl_event_mouseup(g, event);
      break;
    case SDL_TEXTINPUT :
      {
        sdl.event_count++;
        DBG("SDL: Keyboard: text input \"%s\" in window %d", event->text.text, static_cast< int >(event->text.windowID));
        break;
      }
    case SDL_MOUSEWHEEL :
      {
        sdl.event_count++;
        DBG("SDL: Mouse: wheel scrolled %d in x and %d in y in window %d", static_cast< int >(event->wheel.x),
            static_cast< int >(event->wheel.y), static_cast< int >(event->wheel.windowID));

        (void) sdl_mouse_read_position(g);

        static double accel = 1.0;

        {
          static ts_t ts;

          if (game_time_have_x_tenths_passed_since(10, ts)) {
            accel = 1.0;
          } else {
            if (wid_over != nullptr) {
              //
              // Slower wheel acceleration when over a wid
              //
              accel *= UI_WID_MOUSE_WHEEL_SCALE;

              accel = std::min< double >(accel, UI_WID_MOUSE_WHEEL_SCALE_MAX);
            } else {
              //
              // Faster wheel acceleration when over the map
              //
              accel *= UI_GAME_MOUSE_WHEEL_SCALE;

              accel = std::min< double >(accel, UI_GAME_MOUSE_WHEEL_SCALE_MAX);
            }
          }

          ts = game_time_ms();
        }

        sdl.wheel_x = static_cast< int >(event->wheel.x);
        sdl.wheel_y = static_cast< int >(event->wheel.y);

        //
        // Handle "natural" scrolling direction.
        //
        if (! game_mouse_wheel_lr_negated_get(g)) {
          sdl.wheel_x = -sdl.wheel_x;
        }

        if (game_mouse_wheel_ud_negated_get(g)) {
          sdl.wheel_y = -sdl.wheel_y;
        }

        sdl.wheel_x = static_cast< int >(static_cast< double >(static_cast< float >(sdl.wheel_x)) * accel);
        sdl.wheel_y = static_cast< int >(static_cast< double >(static_cast< float >(sdl.wheel_y)) * accel);

        wid_mouse_visible = true;
        sdl.mouse_tick++;
        if (! processed_mouse_motion_event) {
          wid_mouse_motion(g, sdl.mouse_x, sdl.mouse_y, 0, 0, -sdl.wheel_x, sdl.wheel_y);
          processed_mouse_motion_event = true;
        }
        break;
      }
    case SDL_JOYAXISMOTION :
      {
        sdl.event_count++;
        DBG("SDL: Joystick %d: Axis %d moved by %d", event->jaxis.which, event->jaxis.axis, event->jaxis.value);

        int const axis  = event->jaxis.axis;
        int const value = event->jaxis.value;

        //
        // The code that reads the axes (here and in sdl_tick) uses indexes up to 5, so always
        // allocate at least that many, else a joystick with fewer axes is read out of bounds.
        //
        const int joy_axes_alloc = std::max(sdl.joy_naxes, 6);

        if (sdl.joy_axes == nullptr) {
          sdl.joy_axes = static_cast< int * >(MYZALLOC(SIZEOF(int) * joy_axes_alloc, "joy axes"));
        }

        if ((axis < 0) || (axis >= joy_axes_alloc)) {
          break;
        }

        sdl.joy_axes[ axis ] = value;

        sdl.left_fire  = 0;
        sdl.right_fire = 0;

        if (sdl.joy_axes[ 2 ] > sdl.joy_deadzone) {
          DBG("SDL: left fire");
          sdl.left_fire                               = 1;
          sdl.joy_buttons[ SDL_JOY_BUTTON_LEFT_FIRE ] = 1U;
        } else {
          sdl.joy_buttons[ SDL_JOY_BUTTON_LEFT_FIRE ] = 0U;
        }

        if (sdl.joy_axes[ 5 ] > sdl.joy_deadzone) {
          DBG("SDL: right fire");
          sdl.right_fire                               = 1;
          sdl.joy_buttons[ SDL_JOY_BUTTON_RIGHT_FIRE ] = 1U;
        } else {
          sdl.joy_buttons[ SDL_JOY_BUTTON_RIGHT_FIRE ] = 0U;
        }

        if ((sdl.right_fire != 0) || (sdl.left_fire != 0)) {
          (void) sdl_mouse_read_position(g);
          wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
        }

        break;
      }
    case SDL_JOYBALLMOTION :
      {
        sdl.event_count++;
        DBG("SDL: Joystick %d: Ball %d moved by %d,%d", event->jball.which, event->jball.ball, event->jball.xrel, event->jball.yrel);
        break;
      }
    case SDL_JOYHATMOTION :
      {
        sdl.event_count++;
        DBG("SDL: Joystick %d: Hat %d moved to ", event->jhat.which, event->jhat.hat);

        switch (event->jhat.value) {
          case SDL_HAT_CENTERED : break;
          case SDL_HAT_UP :
            {
              DBG("SDL: UP");
              sdl.joy2_up = 1;
              break;
            }
          case SDL_HAT_RIGHTUP :
            {
              DBG("SDL: RIGHTUP");
              sdl.joy2_right = 1;
              sdl.joy2_up    = 1;
              break;
            }
          case SDL_HAT_RIGHT :
            {
              DBG("SDL: RIGHT");
              sdl.joy2_right = 1;
              break;
            }
          case SDL_HAT_RIGHTDOWN :
            {
              DBG("SDL: RIGHTDOWN");
              sdl.joy2_right = 1;
              sdl.joy2_down  = 1;
              break;
            }
          case SDL_HAT_DOWN :
            {
              DBG("SDL: DOWN");
              sdl.joy2_down = 1;
              break;
            }
          case SDL_HAT_LEFTDOWN :
            {
              DBG("SDL: LEFTDOWN");
              sdl.joy2_left = 1;
              sdl.joy2_down = 1;
              break;
            }
          case SDL_HAT_LEFT :
            {
              DBG("SDL: LEFT");
              sdl.joy2_left = 1;
              break;
            }
          case SDL_HAT_LEFTUP :
            {
              sdl.joy2_left = 1;
              sdl.joy2_up   = 1;
              DBG("SDL: LEFTUP");
              break;
            }
          default : DBG("SDL: UNKNOWN"); break;
        }
        break;
      }
    case SDL_JOYBUTTONDOWN :
      {
        sdl.event_count++;
        DBG("SDL: Joystick %d: Button %d pressed", event->jbutton.which, event->jbutton.button);
        sdl.joy_buttons[ event->jbutton.button ] = 1U;
        (void) sdl_mouse_read_position(g);
        wid_joy_button(g, sdl.mouse_x, sdl.mouse_y);
        break;
      }
    case SDL_JOYBUTTONUP :
      {
        sdl.event_count++;
        DBG("SDL: Joystick %d: Button %d released", event->jbutton.which, event->jbutton.button);
        sdl.joy_buttons[ event->jbutton.button ] = 0U;
        break;
      }
    case SDL_CLIPBOARDUPDATE :
      {
        DBG("SDL: Clipboard updated");
        break;
      }
    case SDL_QUIT :
      {
#ifdef ENABLE_UI_ASCII_MOUSE
        sdl_compat_show_cursor(true);
#endif
        DIE_CLEAN("Quit requested");
        break;
      }
    case SDL_USEREVENT :
      {
        DBG("SDL: User event %d", event->user.code);
        break;
      }
    default :
      {
        DBG("SDL: Unknown event %d", event->type);
        break;
      }
  }
}

void sdl_key_repeat_events(Gamep g)
{
  TRACE_DEBUG();

  //
  // For example. You close the item menu with 'd'. This should not translate into a movement
  // also.
  //
  if (wid_some_recent_event_occurred()) {
    return;
  }

  if (game_state(g) != STATE_PLAYING) {
    return;
  }

  if (AN_ERROR_OCCURRED()) {
    return;
  }

  if ((wid_console_window != nullptr) && (static_cast< bool >(wid_console_window->visible))) {
    return;
  }

  const uint8_t *state = sdl_compat_keyboard_state();

  static bool fire_held_prev;
  static bool up_held_prev;
  static bool down_held_prev;
  static bool left_held_prev;
  static bool right_held_prev;

  bool fire_held  = static_cast< bool >(state[ sdlk_to_scancode(game_key_fire_get(g)) ]);
  bool up_held    = static_cast< bool >(state[ sdlk_to_scancode(game_key_move_up_get(g)) ]);
  bool down_held  = static_cast< bool >(state[ sdlk_to_scancode(game_key_move_down_get(g)) ]);
  bool left_held  = static_cast< bool >(state[ sdlk_to_scancode(game_key_move_left_get(g)) ]);
  bool right_held = static_cast< bool >(state[ sdlk_to_scancode(game_key_move_right_get(g)) ]);

  if (compiler_unused) {
    DBG("held down: u%d d%d l%d r%d", static_cast< int >(up_held), static_cast< int >(down_held), static_cast< int >(left_held),
        static_cast< int >(right_held));
  }

  //
  // Keypad stuff is hard-coded.
  //
  if ((static_cast< bool >(state[ SDL_SCANCODE_KP_5 ])) || (static_cast< bool >(state[ SDL_SCANCODE_KP_ENTER ]))) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    fire_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_1 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    left_held = true;
    down_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_2 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    down_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_3 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    right_held = true;
    down_held  = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_4 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    left_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_6 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    right_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_7 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    left_held = true;
    up_held   = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_8 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    up_held = true;
  }
  if (static_cast< bool >(state[ SDL_SCANCODE_KP_9 ])) {
    // 7 8 9
    // 4 5 6
    // 1 2 3
    right_held = true;
    up_held    = true;
  }

  static int fire_pressed  = 0;
  static int up_pressed    = 0;
  static int down_pressed  = 0;
  static int left_pressed  = 0;
  static int right_pressed = 0;

  if (fire_held && (fire_held != fire_held_prev)) {
    fire_pressed++;
  }
  if (up_held && (up_held != up_held_prev)) {
    up_pressed++;
  }
  if (down_held && (down_held != down_held_prev)) {
    down_pressed++;
  }
  if (left_held && (left_held != left_held_prev)) {
    left_pressed++;
  }
  if (right_held && (right_held != right_held_prev)) {
    right_pressed++;
  }

  fire_held_prev  = fire_held;
  up_held_prev    = up_held;
  down_held_prev  = down_held;
  right_held_prev = right_held;
  left_held_prev  = left_held;

  bool const fire  = (fire_pressed != 0) || fire_held;
  bool const up    = (up_pressed != 0) || up_held;
  bool const down  = (down_pressed != 0) || down_held;
  bool const left  = (left_pressed != 0) || left_held;
  bool const right = (right_pressed != 0) || right_held;

  static ts_t last_movement_keypress = 0;

  //
  // If any key is held? Either in this call, or a previous call within SDL_KEY_REPEAT_PLAYER
  //
  if (up || down || left || right || fire) {
    //
    // Upon the first key held, we keep track of the time.
    //
    // If another key is pressed within the window of this value and SDL_KEY_REPEAT_PLAYER then we combine
    // the moves; this allows two keeps to be pressed to achieve diagonal movement.
    //
    if (last_movement_keypress == 0) {
      last_movement_keypress = game_time_ms();
    }

    auto *player = thing_player(g);
    if (player != nullptr) {
      //
      // This allows for smoother movement in that we are ready to move as soon as the
      // player finishes the previous move.
      //
      auto fast_repeat_allowed = thing_is_moving(player) && (static_cast< double >(player->thing_dt) > 0.9);
      if (fire) {
        //
        // But firing should not be as quick as moving.
        //
        fast_repeat_allowed = false;
      }

      if (fast_repeat_allowed || game_time_have_x_hundredths_passed_since(SDL_KEY_REPEAT_PLAYER, last_movement_keypress)) {
        if (player_move_request(g, up, down, left, right, fire)) {
          last_movement_keypress = 0;

          if (fire_pressed > 0) {
            fire_pressed--;
          }
          if (up_pressed > 0) {
            up_pressed--;
          }
          if (down_pressed > 0) {
            down_pressed--;
          }
          if (left_pressed > 0) {
            left_pressed--;
          }
          if (right_pressed > 0) {
            right_pressed--;
          }
        }
      }
    }
  }
}
