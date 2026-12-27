//
// Copyright goblinhack@gmail.com
//

#include "cfg.hpp"
#include "my_build.hpp"
#include "my_callstack.hpp"
#include "my_color_defs.hpp"
#include "my_game.hpp"
#include "my_gfx.hpp"
#include "my_gl.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_sdl_compat.hpp"
#include "my_sdl_event.hpp"
#include "my_sdl_proto.hpp"
#include "my_types.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <format>
#include <thread>

void sdl_display(Gamep g)
{
  TRACE();

  if (sdl.window == nullptr) {
    return;
  }

  blit_fbo_bind(FBO_FULL_SCREEN_FINAL);
  {
    //
    // Blit the levels
    //
    level_blit(g);

    //
    // Blit the widgets
    //
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    blit_fbo(g, FBO_FULL_SCREEN_WID, WHITE);
  }
  blit_fbo_unbind();

  glBlendFunc(GL_ONE, GL_ZERO); // No need to gl_clear
  blit_fbo(g, FBO_FULL_SCREEN_FINAL, WHITE);

  //
  // Screenshot?
  //
  if ((g_do_screenshot)) [[unlikely]] {
    g_do_screenshot = false;
    sdl_screenshot_do(g);
  }

  //
  // With vsync on, the swap already paces us, so an extra sleep only adds latency (and on some
  // platforms a 1ms sleep can last far longer). Only yield the cpu when vsync is off.
  //
  if (! gfx_vsync_enable_get(g)) {
    SDL_Delay((Uint32) (game_sdl_delay_get(g)));
  }

  //
  // Flip
  //
  SDL_GL_SwapWindow(sdl.window);
}

void sdl_flush_display(Gamep g, bool force)
{
  TRACE();

  if (sdl.window == nullptr) {
    return;
  }

  if (! force) {
    IF_NODEBUG { return; }
    if (g_opt_no_slow_log_flush) {
      return;
    }
  }

  wid_display_all(g);
  gl_enter_2d_mode(g, game_window_pix_width_get(g), game_window_pix_height_get(g));
  sdl_display(g);
}

void sdl_display_reset(Gamep g)
{
  TRACE();

  if (sdl.window == nullptr) {
    return;
  }

  con("SDL: Video resetting");

  auto old_console = wid_console_serialize();

  wid_console_fini(g);
  gfx_update(g);

  (void) wid_console_init(g);
  wid_hide(g, wid_console_window);
  sdl_flush_display(g);

  wid_console_deserialize(old_console);

  //
  // DO NOT CALL THIS HERE. We could be inside a widget mouse up handler.
  //
  // wid_gc_all();
  //
  wid_display_all(g);

  con("SDL: Video reset");
  sdl_flush_display(g);
}

static inline void sdl_list_video_size()
{
  TRACE();
  int i = 0;

  IF_NODEBUG { return; }

  for (i = 0; i < sdl_compat_num_display_modes(); ++i) {
    SDL_DisplayMode mode;
    sdl_compat_get_display_mode(i, &mode);
    DBG("+ SDL video            : %dx%d available, ratio %f", mode.w, mode.h,
        (double) (((float) (mode.w)) / ((float) (mode.h))));
  }
}

//
// glGetString returns null if the enum is not valid for this context (e.g. GL_EXTENSIONS on a core profile).
//
[[nodiscard]] static auto sdl_gl_string(GLenum name) -> const char *
{
  const auto *s = reinterpret_cast< const char * >(glGetString(name));
  return (s != nullptr) ? s : "unknown";
}

[[nodiscard]] auto sdl_display_init(Gamep g) -> bool
{
  int video_width  = 0;
  int video_height = 0;

  sdl.init_video = 1;

  sdl_list_video_size();

  //
  // If we have a saved setting, use that.
  //
  if ((game_config_pix_width_get(g) != 0) && (game_config_pix_height_get(g) != 0)) {
    video_width  = game_config_pix_width_get(g);
    video_height = game_config_pix_height_get(g);
    log("SDL: Used saved resolution %ux%u", video_width, video_height);
  } else {
    //
    // Else guess.
    //
    SDL_DisplayMode mode;
    memset(&mode, 0, SIZEOF(mode));

    log("SDL: Init display");
    if (sdl_compat_get_current_display_mode(&mode) < 0) {
      CROAK("SDL_GetCurrentDisplayMode couldn't set windowed display: '%s'", SDL_GetError());
      return false;
    }

    game_config_pix_width_set(g, mode.w);
    game_config_pix_height_set(g, mode.h);

    video_width  = game_config_pix_width_get(g);
    video_height = game_config_pix_height_get(g);
    log("SDL: Used current resolution %ux%u", video_width, video_height);
  }

  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);

#ifdef __APPLE__
  //
  // This is wild. Why homebrew, why!
  //
  // Homebrew's sdl2 is now sdl2-compat, an SDL2-shaped wrapper around SDL3 that still reports 2.32.
  // MacPorts should be giving the SDL2, so a difference in SDL3's macOS window handling gives the
  // height of the notch.
  //
  // A workaround is to do:
  //
  // SDL_VIDEO_MAC_FULLSCREEN_SPACES=0 /Applications/Sacrecant.app/Contents/MacOS/sacrecant
  //
  //  SDL_SetHint(SDL_HINT_VIDEO_MAC_FULLSCREEN_SPACES, "0");
#endif

#ifdef GLES_BUILD
  //
  // We use OpenGL ES 3.0 everywhere. These must be set before the window is created.
  //
#if defined(_WIN32) || defined(__APPLE__)
  //
  // Use the EGL/GLES libraries (e.g. ANGLE) rather than the native desktop OpenGL.
  //
  SDL_SetHint(SDL_HINT_OPENGL_ES_DRIVER, "1");
#endif
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#endif

  uint64_t video_flags = 0; // 64 bits in SDL3

  log("SDL: Set SDL_WINDOW_OPENGL");
  video_flags = SDL_WINDOW_OPENGL;

  log("SDL: Set SDL_WINDOW_ALLOW_HIGHDPI");
  video_flags |= SDL_WINDOW_ALLOW_HIGHDPI;

  if (AN_ERROR_OCCURRED()) {
    //
    // Safe mode
    //
    video_width  = 1024;
    video_height = 768;
  } else {
    if (game_gfx_borderless_get(g)) {
      log("SDL: Set SDL_WINDOW_BORDERLESS");
      video_flags |= SDL_WINDOW_BORDERLESS;
    }

    if (game_gfx_fullscreen_get(g)) {
      log("SDL: Set SDL_WINDOW_FULLSCREEN");
      video_flags |= SDL_WINDOW_FULLSCREEN;
    }

    if (game_gfx_fullscreen_desktop_get(g)) {
      log("SDL: Set SDL_WINDOW_FULLSCREEN_DESKTOP");
      video_flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    }

    log("SDL: Set SDL_WINDOW_INPUT_FOCUS");
    video_flags |= SDL_WINDOW_INPUT_FOCUS;

    //
    // SDL_WINDOW_ALWAYS_ON_TOP is meant to help with focus
    //
    // but does it cause issues with debugging, where the debugger window is always behind?
    //
    // log("SDL: Set SDL_WINDOW_ALWAYS_ON_TOP");
    // video_flags |= SDL_WINDOW_ALWAYS_ON_TOP;
  }

#ifdef WEB_BUILD
  log("SDL: Set SDL_WINDOW_RESIZABLE");
  video_flags |= SDL_WINDOW_RESIZABLE;

  log("SDL: Set SDL_WINDOW_FULLSCREEN_DESKTOP");
  video_flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
#endif

  if (g_skip_audio_and_gfx) {
    video_width  = 640;
    video_height = 480;
    video_flags  = 0;
  }

  const bool resolution_test = false;
  if (resolution_test) {
    video_flags = 0;

    video_width  = 1920; // widescreen
    video_height = 1080;

    video_width  = 1536;
    video_height = 864;

    video_width  = 3840;
    video_height = 2160;

    video_width  = 3440; // widescreen
    video_height = 1440;

    video_width  = 1440;
    video_height = 900;

    video_width  = 1280; // widescreen
    video_height = 720;

    video_width  = 2560;
    video_height = 1440;

    video_width  = 1366;
    video_height = 768;

    video_width  = 800;
    video_height = 600;

    video_width  = 640;
    video_height = 480;

    video_width  = 2000;
    video_height = 640;
  }

  if (AN_ERROR_OCCURRED()) {
    log("%s", std::format("SDL: Create (safe mode) window size {}x{} video_flags {}", video_width, video_height, video_flags).c_str());
  } else {
    log("%s", std::format("SDL: Create window size {}x{} video_flags {}", video_width, video_height, video_flags).c_str());
  }

  sdl.window = sdl_compat_create_window("sacrecant", video_width, video_height, video_flags);

  if (sdl.window == nullptr) {
    ERR("SDL_CreateWindow couldn't set windowed display %ux%u: '%s'", video_width, video_height, SDL_GetError());
    game_config_reset(g);
    game_save_config(g);
    return false;
  }

#ifdef USE_SDL3
  //
  // SDL3 applies fullscreen asynchronously, and on macOS the window can then shrink to fit below the menu
  // bar and notch. Wait for that, or the sizes read below are those of a window that no longer exists.
  //
  if (! SDL_SyncWindow(sdl.window)) {
    log("SDL: SDL_SyncWindow timed out");
  }
  SDL_PumpEvents();
#endif

  int w = 0;
  int h = 0;

  SDL_GetWindowSize(sdl.window, &w, &h);
  log("SDL: SDL_GetWindowSize -> created window size %ux%u", w, h);

  game_config_pix_width_set(g, w);
  game_config_pix_height_set(g, h);

  if ((video_flags & SDL_WINDOW_ALLOW_HIGHDPI) != 0U) {
    sdl_get_drawable_size(&w, &h);
    log("SDL: Created SDL_WINDOW_ALLOW_HIGHDPI window drawable size %ux%u", w, h);
  }

  game_window_pix_width_set(g, w);
  game_window_pix_height_set(g, h);

  log("SDL: Call create GL context (%dx%d)", game_window_pix_width_get(g), game_window_pix_height_get(g));
  sdl.context = SDL_GL_CreateContext(sdl.window);
  if (sdl.context == nullptr) {
    ERR("SDL_GL_CreateContext failed %s", SDL_GetError());
    SDL_ClearError();
    return false;
  }

  log("SDL: Call sdl_compat_gl_make_current()");
  if (sdl_compat_gl_make_current(sdl.window, sdl.context) < 0) {
    ERR("SDL_GL_MakeCurrent failed %s", SDL_GetError());
    SDL_ClearError();
    return false;
  }

  SDL_ClearError();

  if (AN_ERROR_OCCURRED()) {
    SDL_SetWindowTitle(sdl.window, "sacrecant (safe mode)");
  } else {
    SDL_SetWindowTitle(sdl.window, "sacrecant");
  }

#ifndef USE_SDL3
  SDL_SetWindowInputFocus(sdl.window);
#endif

#if __APPLE__
  SDL_Event evt;
  //
  // Work around macos focus issue, possibly caused by "iTerm2"
  //
  // Seems more to be moving the trackpad during startup
  //
  while (SDL_PollEvent(&evt) != 0) {}
#endif

  //
  // Ensure the window is always in front.
  //
  SDL_RaiseWindow(sdl.window);

  con("Build info");
  con("==========");
  con("Version : " MYVER);
#ifdef MY_CFLAGS
  con("CFLAGS  : " MY_CFLAGS);
#endif
#ifdef MY_LDFLAGS
  con("LDFLAGS : " MY_LDFLAGS);
#endif
#ifdef MY_LDLIBS
  con("LDLIBS  : " MY_LDLIBS);
#endif
  con("-");

  con("Thread info");
  con("===========");
#ifdef __EMSCRIPTEN_PTHREADS__
  con("__EMSCRIPTEN_PTHREADS__  : enabled");
#endif
#ifdef WEB_BUILD
  con("WEB_BUILD                : enabled");
#endif
#ifdef WEB_THREADS_BUILD
  con("WEB_THREADS_BUILD        : enabled");
#endif
  con("thread count             : %d", std::thread::hardware_concurrency());
  con("-");

#ifdef MY_COMMITS
  con("Commit info");
  con("===========");
  for (const auto &c : commits) {
    con("%s", c.c_str());
  }
  con("-");
#endif

#ifdef MY_FIXES
  con("Bugfix info");
  con("===========");
  for (const auto &c : fixes) {
    con("%s", c.c_str());
  }
  con("-");
#endif

  con("Display info");
  con("============");
  con("SDL: Version         : %u.%u", SDL_MAJOR_VERSION, SDL_MINOR_VERSION);
  con("SDL: OpenGL Vendor   : %s", sdl_gl_string(GL_VENDOR));
  con("SDL: OpenGL Renderer : %s", sdl_gl_string(GL_RENDERER));
  con("SDL: OpenGL Version  : %s", sdl_gl_string(GL_VERSION));
  con("-");

  //
  // Do we really need to do this? it takes a small bit of time.
  //
  if (compiler_unused) {
    //
    // Clear the screen, both buffers
    //
    gl_clear();
    SDL_GL_SwapWindow(sdl.window);
    gl_clear();
    SDL_GL_SwapWindow(sdl.window);
  }

  DBG("SDL: OpenGL Exts     : %s", sdl_gl_string(GL_EXTENSIONS));

  return true;
}

void sdl_display_fini(Gamep g)
{
  log("SDL: Video fini");
  TRACE();

  if (sdl.init_video == 0) {
    return;
  }
  sdl.init_video = 0;

  gl_fini_2d_mode(g);

#ifdef ENABLE_UI_ASCII_MOUSE
  sdl_compat_show_cursor(false);
  sdl_compat_show_cursor(true);
#endif

#ifndef USE_SDL3
  log("SDL: Video quit");
  SDL_VideoQuit();
#endif

  log("SDL: Delete GL context");
  SDL_GL_DeleteContext(sdl.context);
  sdl.context = nullptr;

  log("SDL: Destroy window");
  SDL_DestroyWindow(sdl.window);
  sdl.window = nullptr;
}
