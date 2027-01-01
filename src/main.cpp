//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_audio.hpp"
#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_command.hpp"
#include "my_font.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_gfx.hpp"
#include "my_gl.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_music.hpp"
#include "my_ramdisk.hpp"
#include "my_random_name.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_test.hpp"
#include "my_tex.hpp"
#include "my_tile.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <locale>
#include <print>
#include <strings.h>

//
// Used to stop the compiler removing unused code I want to keep
//
#ifdef DEBUG_BUILD
bool compiler_unused;
#endif

static void usage()
{
  TRACE();
  static int whinged;

  if (whinged != 0) {
    return;
  }
  whinged = 1;

  con("Sacrecant, options:");
  con(" ");
  con("Commonly used options:");
  con(" --seed <name/number>              -- Set the random seed.");
  con(" --ascii                           -- Switch to ascii mode");
  con(" ");
  con("Debugging:");
  con(" --debug                           -- Basic debug.");
  con(" --debug2                          -- More debugs.");
  con(" --debug3                          -- All debugs. Slow.");
  con(" ");
  con("Testing:");
  con(" --level name/<number>             -- Start in this level only (levels numbered from 1).");
  con(" --level-select                    -- Start in the level select menu.");
  con(" --player-select                   -- Start in the player select menu.");
  con(" --game-over-select                -- Start in the game over menu.");
  con(" --quick-start                     -- Quick start inside level.");
  con(" --test <name>                     -- Run test foo only.");
  con(" --tests                           -- Run all tests.");
  con(" --repeat <n>                      -- Repeat tests n times.");
  con(" --boss1                           -- Start in boss1 level");
  con(" --boss2                           -- Start in boss2 level");
  con(" --boss3                           -- Start in boss3 level");
  con(" --boss4                           -- Start in boss4 level");
  con(" --boss5                           -- Start in boss5 level");
  con(" --robot                           -- Auto play robot mode.");
  con(" ");
  con("Code generation:");
  con(" --do-level-gen                    -- Do level gen only.");
  con(" --do-level-select-gen             -- Do level select gen only.");
  con(" --do-room-gen                     -- Generate room files only.");
  con(" ");
  con("Examples");
  con(" # start on seed crowcod, level 10");
  con(" ./sacrecant --seed crowcod --level 10");
  con(" ");
  con(" # start on seed crowcod, last level and at the level select menu");
  con(" ./sacrecant --seed crowcod --level 100 --level-select");
  con(" ");
  con("Written by goblinhack@gmail.com");
}

static void parse_args(int argc, char *argv[])
{
  TRACE();
  int i = 0;

  //
  // Parse format arguments
  //
  IF_DEBUG { con("Parse command line arguments for '%s'", argv[ 0 ]); }
  else { log("INIT: parse command line arguments for '%s'", argv[ 0 ]); }

  for (i = 1; i < argc; i++) {
    IF_DEBUG { con("+ argument: \"%s\"", argv[ i ]); }
    else { log("INIT: + argument: \"%s\"", argv[ i ]); }
  }

  if (argc != 0) {
    g_opt_no_slow_log_flush = true;
  }

  for (i = 1; i < argc; i++) {
    if ((strcasecmp(argv[ i ], "--seed") == 0) || (strcasecmp(argv[ i ], "-seed") == 0)) {
      if (i == argc - 1) {
        usage();
        CROAK("missing parameter for argument, %s", argv[ i ]);
      }
      g_opt_seed_name = argv[ i + 1 ];

      if (g_opt_seed_name == "weekly") {
        g_opt_seed_name = g_opt_seed_name_weekly;
      }

      if (g_opt_seed_name == "daily") {
        g_opt_seed_name = g_opt_seed_name_daily;
      }

      i++;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--debug") == 0) || (strcasecmp(argv[ i ], "-debug") == 0) || (strcasecmp(argv[ i ], "--debug1") == 0)
        || (strcasecmp(argv[ i ], "-debug1") == 0)) {
      g_opt_debug1               = true;
      g_opt_override_debug_level = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--debug2") == 0) || (strcasecmp(argv[ i ], "-debug2") == 0)) {
      g_opt_debug1               = true;
      g_opt_debug2               = true;
      g_opt_override_debug_level = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--debug3") == 0) || (strcasecmp(argv[ i ], "-debug3") == 0)) {
      g_opt_debug1               = true;
      g_opt_debug2               = true;
      g_opt_debug3               = true;
      g_opt_override_debug_level = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--quick-start") == 0) || (strcasecmp(argv[ i ], "-quick-start") == 0)) {
      g_opt_quick_start = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--level-select") == 0) || (strcasecmp(argv[ i ], "-level-select") == 0)) {
      g_opt_level_select_menu = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--player-select") == 0) || (strcasecmp(argv[ i ], "-player-select") == 0)) {
      g_opt_player_select_menu = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--game-over-select") == 0) || (strcasecmp(argv[ i ], "-game-over-select") == 0)) {
      g_opt_game_over_select_menu = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--level") == 0) || (strcasecmp(argv[ i ], "-level") == 0)) {
      if (i == argc - 1) {
        usage();
        CROAK("missing parameter for argument, %s", argv[ i ]);
      }

      //
      // Check if this is a level number or name
      //
      char *p   = nullptr; // NOLINT
      auto  num = strtol(argv[ i + 1 ], &p, 10);
      if (*p != 0) {
        //
        // Level name
        //
        g_level_opt.level_name = argv[ i + 1 ];
        g_level_opt.is_set     = true;
      } else if (num > 0) {
        //
        // Level number
        //
        g_level_opt.level_arr_idx = (LevelArrIdx) (num - 1);
        g_level_opt.is_set        = true;
      }

      g_opt_quick_start = true;
      i++;

      if (g_level_opt.level_name == "boss1") {
        g_level_opt.level_name    = "";
        g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_1;
        g_level_opt.is_set        = true;
      }

      if (g_level_opt.level_name == "boss2") {
        g_level_opt.level_name    = "";
        g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_2;
        g_level_opt.is_set        = true;
      }

      if (g_level_opt.level_name == "boss3") {
        g_level_opt.level_name    = "";
        g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_3;
        g_level_opt.is_set        = true;
      }

      if (g_level_opt.level_name == "boss4") {
        g_level_opt.level_name    = "";
        g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_4;
        g_level_opt.is_set        = true;
      }

      if (g_level_opt.level_name == "boss5") {
        g_level_opt.level_name    = "";
        g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_5;
        g_level_opt.is_set        = true;
      }

      continue;
    }

    if ((strcasecmp(argv[ i ], "--boss1") == 0) || (strcasecmp(argv[ i ], "-boss1") == 0)) {
      g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_1;
      g_level_opt.is_set        = true;
      g_opt_quick_start         = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--boss2") == 0) || (strcasecmp(argv[ i ], "-boss2") == 0)) {
      g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_2;
      g_level_opt.is_set        = true;
      g_opt_quick_start         = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--boss3") == 0) || (strcasecmp(argv[ i ], "-boss3") == 0)) {
      g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_3;
      g_level_opt.is_set        = true;
      g_opt_quick_start         = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--boss4") == 0) || (strcasecmp(argv[ i ], "-boss4") == 0)) {
      g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_4;
      g_level_opt.is_set        = true;
      g_opt_quick_start         = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--boss5") == 0) || (strcasecmp(argv[ i ], "-boss5") == 0)) {
      g_level_opt.level_arr_idx = LEVEL_ARR_IDX_BOSS_5;
      g_level_opt.is_set        = true;
      g_opt_quick_start         = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--test") == 0) || (strcasecmp(argv[ i ], "-test") == 0)) {
      if (i == argc - 1) {
        usage();
        CROAK("missing parameter for argument, %s", argv[ i ]);
      }
      g_opt_test_name_filter = argv[ i + 1 ];
      g_opt_tests            = true;
      g_opt_debug1           = true;
      g_skip_audio_and_gfx   = true;
      i++;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--tests") == 0) || (strcasecmp(argv[ i ], "-tests") == 0)) {
      g_opt_tests          = true;
      g_opt_debug1         = true;
      g_skip_audio_and_gfx = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--repeat") == 0) || (strcasecmp(argv[ i ], "-repeat") == 0)) {
      if (i == argc - 1) {
        usage();
        CROAK("missing parameter for argument, %s", argv[ i ]);
      }

      char *p   = nullptr; // NOLINT
      auto  num = strtol(argv[ i + 1 ], &p, 10);
      if (*p != 0) {
        //
        // Level name
        //
        CROAK("specify an integer for parameter, %s", argv[ i ]);
      } else if (num > 0) {
        g_opt_test_repeat = (int) (num);
      }

      i++;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--ascii") == 0) || (strcasecmp(argv[ i ], "-ascii") == 0)) {
      g_opt_ascii = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--robot") == 0) || (strcasecmp(argv[ i ], "-robot") == 0)) {
      g_opt_robot = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--do-room-gen") == 0) || (strcasecmp(argv[ i ], "-do-room-gen") == 0)) {
      g_opt_do_room_gen    = true;
      g_skip_audio_and_gfx = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--do-level-select-gen") == 0) || (strcasecmp(argv[ i ], "-do-level-select-gen") == 0)) {
      g_opt_do_level_select_gen = true;
      g_skip_audio_and_gfx      = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--do-level-gen") == 0) || (strcasecmp(argv[ i ], "-do-level-gen") == 0)) {
      g_opt_do_level_gen   = true;
      g_skip_audio_and_gfx = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--restart") == 0) || (strcasecmp(argv[ i ], "-restart") == 0)) {
      g_opt_restarted = true;
      continue;
    }

    if ((strcasecmp(argv[ i ], "--restart-in-gfx-menu") == 0) || (strcasecmp(argv[ i ], "-restart-in-gfx-menu") == 0)) {
      g_opt_restarted_in_gfx_menu = true;
      continue;
    }

    //
    // Bad argument.
    //
    if (argv[ i ][ 0 ] == '-') {
      usage();
      //
      // Win32 puts spaces in argv when we restart the process. I'm not sure
      // how to handle that, so don't fail the program. Warn and continue.
      //
      con("unknown format argument, %s", argv[ i ]);
#ifdef _WIN32
      return;
#else
      exit(1);
#endif
    }

    usage();
    con("unknown format argument, %s", argv[ i ]);
#ifdef _WIN32
    return;
#else
    exit(1);
#endif
  }
}

[[nodiscard]] auto main(int argc, char *argv[]) -> int
{
  Gamep g = nullptr;
  g_argv  = argv;
  g_argc  = argc;

  g_thread_id = MAIN_THREAD;

#ifdef DEBUG_BUILD
  g_opt_debug1               = true;
  g_opt_override_debug_level = true;
#endif

  TRACE();
  auto appdata = log_dir_create(); // Want this first so we get all logs

  TRACE_DEBUG();
  (void) redirect_stdout();
  log("INIT: will use STDOUT as '%s'", g_log_stdout_filename.c_str());

  TRACE_DEBUG();
  (void) redirect_stderr();
  log("INIT: will use STDERR as '%s'", g_log_stderr_filename.c_str());

  //////////////////////////////////////////////////////////////////////////////
  // Set the weekly seed
  //////////////////////////////////////////////////////////////////////////////
  {
    const auto now         = std::chrono::system_clock::now();
    auto       seed_str    = std::format("weekly:{:%Y:%U}", now);
    auto       h           = string_to_hash(seed_str);
    g_opt_seed_name_weekly = os_random_name_from_hash(h, UI_MAX_SEED_NAME_LEN);
  }

  //////////////////////////////////////////////////////////////////////////////
  // Set the daily seed
  //////////////////////////////////////////////////////////////////////////////
  {
    const auto now        = std::chrono::system_clock::now();
    auto       seed_str   = std::format("daily:{:%Y:%U:%D}", now);
    auto       h          = string_to_hash(seed_str);
    g_opt_seed_name_daily = os_random_name_from_hash(h, UI_MAX_SEED_NAME_LEN);
  }

  //////////////////////////////////////////////////////////////////////////////
  // Call parse_args before any memory allocations, in case debug3 is enabled
  //////////////////////////////////////////////////////////////////////////////
  TRACE_DEBUG();
  parse_args(argc, argv);

  if (g_opt_tests) {
    std::println("Test info:");
    std::println("----------");
    std::println("- APPDATA as '{}'", appdata);
    std::println("- STDOUT as '{}'", g_log_stdout_filename);
    std::println("- STDERR as '{}'", g_log_stderr_filename);
  }

  //
  // We write one file per thread for debugging, so increase the limit
  //
  IF_DEBUG2
  {
    TRACE_DEBUG();
    auto s = std::format("INIT: file limit is {}", raise_open_file_limit((LEVEL_ARR_IDX_MAX * 2) + 100));
    log("%s", s.c_str());
  }

  //////////////////////////////////////////////////////////////////////////////
  // Use LOG instead of CON until we set stdout or you see two logs
  // v v v v v v v v v v v v v v v v v v v v v v v v v v v v v v v
  //////////////////////////////////////////////////////////////////////////////
  TRACE_DEBUG();
#ifdef _WIN32
  log("INIT: platform is _WIN32");
#endif
#ifdef __MINGW32__
  log("INIT: platform is __MINGW32__");
#endif
#ifdef __MINGW64__
  log("INIT: platform is __MINGW64__");
#endif
#ifdef __APPLE__
  log("INIT: platform is __APPLE__");
#endif
#ifdef __linux__
  log("INIT: platform is __linux__");
#endif

  //////////////////////////////////////////////////////////////////////////////
  // ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ ^ Use LOG
  // instead of CON until we set stdout or you see two logs
  //////////////////////////////////////////////////////////////////////////////

  {
    TRACE_DEBUG();
    find_file_locations();
  }

  {
    log("INIT: ramdisk init");
    TRACE_INDENT();
    ramdisk_init();
  }

  {
    log("INIT: create console");
    TRACE_INDENT();
    ascii_init();
  }

  //
  // Need this to get the UTF on the console
  //
#ifndef _WIN32
  log("INIT: set locale for console");
  std::locale const loc("");
  std::ios_base::sync_with_stdio(false);
  std::wcout.imbue(loc);
#endif

#ifdef ENABLE_CRASH_HANDLER
  //
  // Crash handlers
  //
  log("INIT: install crash handlers");
#ifdef SIGSEGV
  signal(SIGSEGV, crash_handler);
#endif
#ifdef SIGBUS
  signal(SIGBUS, crash_handler);
#endif
#ifdef SIGABRT
  signal(SIGABRT, crash_handler);
#endif
#ifdef SIGFPE
  signal(SIGFPE, crash_handler);
#endif
#ifdef SIGILL
  signal(SIGILL, crash_handler);
#endif

#ifdef SIGPIPE
  signal(SIGPIPE, ctrlc_handler);
#endif
#ifdef SIGINT
  signal(SIGINT, ctrlc_handler);
#endif

#endif // ENABLE_CRASH_HANDLER

  //
  // Create and load the last saved game
  //
  extern Gamep game;
  (void) game_load_last_config(appdata.c_str());
  g = game;
  if (g == nullptr) [[unlikely]] {
    CROAK("no game config was loaded");
  }
  game_init(g);

  if (! g_opt_tests && ! g_opt_do_level_gen) {
    TRACE_DEBUG();
    if (! sdl_init()) {
      ERR("SDL: Init");
    }
  }

  if (! g_opt_tests && ! g_opt_do_level_gen) {
    TRACE_DEBUG();
    if (! sdl_display_init(g)) {
      //
      // Without a window and an OpenGL context nothing else we do will work; say why we stopped now
      // rather than crash later in the first GL call.
      //
#ifdef GLES_BUILD
      CROAK("SDL: Display init failed. No window / OpenGL ES 3.0 context; check the graphics driver supports it. See the log for details.");
#else
      CROAK("SDL: Display init failed. No window / Desktop OpenGL context; check the graphics driver supports it. See the log for details.");
#endif
    }
  }

  if (! g_opt_tests && ! g_opt_do_level_gen) {
    TRACE_DEBUG();
    gfx_update(g);
    gfx_vsync_update(g);
    game_map_zoom_best_find(g);
    gl_init_2d_mode(g);
  }

  if (g_skip_audio_and_gfx) {
    //
    // Skip for speed of test setup
    //
  } else {
    //
    // Causes a 0.3 sec delay first time it seems to run
    //
    log("SDL: Pump events");
    SDL_PumpEvents();
    log("SDL: Pump events done");
  }

  if (! g_need_restart_with_given_arguments.empty()) {
    TRACE_DEBUG();
    restart(g, g_need_restart_with_given_arguments);
  }

  {
    TRACE_DEBUG();
    IF_DEBUG { con("Load early gfx tiles, text, UI etc..."); }
    else { log("INIT: load early gfx tiles, text, UI etc..."); }
    gfx_init();
  }

  //
  // Disable vsync so the console is faster
  //
  if (! g_opt_tests) {
    TRACE_DEBUG();
    SDL_GL_SetSwapInterval(0);
  }

  //
  // Colors
  //
  color_init();

  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    IF_DEBUG { con("Load fonts"); }
    else { log("INIT: load fonts"); }
    if (! font_init(g)) {
      ERR("font init");
    }
  }

  if (! wid_init()) {
    ERR("widget init");
  }

  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    IF_DEBUG { con("Load console"); }
    else { log("INIT: load console"); }
    if (! wid_console_init(g)) {
      ERR("wid_console init");
    }
    wid_console_flush(g);
  }

  if (! g_opt_tests) {
    con("Press " UI_WARN_FMT_STR "<tab>" UI_RESET_FMT " to complete commands.");
    con("Press " UI_WARN_FMT_STR "?" UI_RESET_FMT "     to show command options.");
    auto key = ::to_fmt_text_string(game_key_console_get(g));
    con("Press " UI_WARN_FMT_STR "<%s>" UI_RESET_FMT "   to hide this console", key.c_str());
  }

  //
  // Need to preserve spaces for restarting via exec
  //
  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    g_program_name = std::string(argv[ 0 ]);
    IF_DEBUG { con("Original program name: %s", g_program_name.c_str()); }
    else { log("INIT: original program name: %s", g_program_name.c_str()); }
    wid_console_flush(g);
  }

  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    if (! tile_init()) {
      ERR("tile init");
    }
    wid_console_flush(g);
  }

  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    IF_DEBUG { con("Load textures"); }
    else { log("INIT: load textures"); }
    if (! tex_init()) {
      ERR("tex init");
    }
    wid_console_flush(g);
  }

  if (! g_skip_audio_and_gfx) {
    TRACE_DEBUG();
    IF_DEBUG { con("Init audio"); }
    else { log("INIT: init audio"); }
    if (! audio_init()) {
      con("Continuing without sound");
    }
    wid_console_flush(g);
  }

  //
  // Without an audio device, there is no point trying to load music and sounds; that would fail.
  //
  if (! g_skip_audio_and_gfx && audio_is_available()) {
    TRACE_DEBUG();
    IF_DEBUG { con("Init music"); }
    else { log("INIT: init music"); }
    if (! music_init()) {
      ERR("music init");
    } else {
      music_load(g);
    }
    wid_console_flush(g);
  }

  if (! g_skip_audio_and_gfx && audio_is_available()) {
    TRACE_DEBUG();
    IF_DEBUG { con("Load sounds"); }
    else { log("INIT: load sounds"); }
    if (! sound_init()) {
      ERR("sound init");
    } else {
      sounds_load(g);
    }
    wid_console_flush(g);
  }

  {
    TRACE_DEBUG();

    log("INIT: load templates");
    if (! tp_init()) {
      ERR("templates init");
    }
    log("INIT: loaded templates");
  }

  {
    TRACE_DEBUG();
    log("INIT: load commands");
    if (! command_init()) {
      ERR("command init");
    }
    log("INIT: loaded commands");
    wid_console_flush(g);
  }

  {
    rooms_init(g);
    levels_init(g);
    fragments_init(g);

    if (g_opt_tests) {
      test_init();

      con("Running tests");
      con("-------------");
      tests_run(g);

      DIE_CLEAN("done");
    }

    if (g_opt_do_level_gen) {
      con("Creating many levels. Look in the log file for output.");
      con("------------------------------------------------------");
      level_gen_test(g);
      DIE_CLEAN("done");
    }

    if (g_opt_do_level_select_gen) {
      con("Creating level select levels. Look in the log file for output.");
      con("--------------------------------------------------------------");
      level_select_test(g);
      DIE_CLEAN("done");
    }

    if (g_opt_do_room_gen) {
      con("Creating room gen files. You will need to recompile after this.");
      con("---------------------------------------------------------------");
      rooms_test(g);
      DIE_CLEAN("done");
    }
  }

  TRACE_DEBUG();
  wid_console_flush(g);

  //
  // Main menu
  //
  TRACE_DEBUG();
  if (AN_ERROR_OCCURRED()) {
    wid_console_raise(g);
  } else if (g_opt_restarted_in_gfx_menu) {
    con("Restarted in gfx menu");
    TRACE_INDENT();

    g_opt_restarted_in_gfx_menu = false;
    wid_hide(g, wid_console_window);
    //
    // Need this to get the background working
    //
    game_state_reset(g, "g_opt_restarted_in_gfx_menu");
    wid_cfg_display_select(g, true /* menu_was_created_due_to_game_restarting */);
  } else if (g_opt_quick_start) {
    con("Quick start");
    TRACE_INDENT();

    wid_hide(g, wid_console_window);
    wid_new_game(g);
  } else if (g_opt_player_select_menu) {
    con("Player select menu");
    TRACE_INDENT();

    wid_hide(g, wid_console_window);
    wid_player_and_sacrfifice_select(g);
  } else if (g_opt_level_select_menu) {
    con("Level select menu");
    TRACE_INDENT();

    wid_hide(g, wid_console_window);
    wid_new_game(g);
  } else {
    con("Open main menu");
    TRACE_INDENT();

    wid_hide(g, wid_console_window);
    game_state_reset(g, "main");
  }

  {
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    GL_ERROR_CHECK();

    gfx_vsync_update(g);

    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1);
    GL_ERROR_CHECK();
  }

  g_opt_no_slow_log_flush = false;

#if 0
  {
    Tick a = 50;
    Tick b = 100;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 200;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 255;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 0;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 10;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 49;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 50;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }

  {
    Tick a = 50;
    Tick b = 51;
    fprintf(stderr, "ZZZ NEIL %s %s %d %d .. %d .. diff %d\n", __FILE__, __FUNCTION__, __LINE__, a, b, tick_difference(a, b));
  }
#endif

  sdl_loop(g);
  wid_console_flush(g);

  if (! g_need_restart_with_given_arguments.empty()) {
    TRACE_DEBUG();
    restart(g, g_need_restart_with_given_arguments);
  }

  log("FINI: quit");
  cleanup();

  return 0;
}
