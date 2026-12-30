//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_types.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <print>
#include <string>

#include <climits>
#include <utility>

#ifdef _WIN32
#include <stdio.h>
#else
#include <sys/resource.h>
#endif

/*
 * Try to raise the open file limit to `wanted`. Never lowers it.
 * Returns the resulting limit (which may be less than `wanted`),
 * or -1 if the current limit can't be read.
 */
[[nodiscard]] auto raise_open_file_limit(long long wanted) -> long long
{
#ifdef _WIN32
  /* Applies to the C runtime only, not to native HANDLEs. */
  int current = _getmaxstdio();
  int target  = wanted > 8192 ? 8192 : (int) wanted;

  if (target <= current)
    return current;

  if (_setmaxstdio(target) == -1 && target > 2048)
    _setmaxstdio(2048); /* older runtimes cap at 2048 */

  return _getmaxstdio();
#else
  struct rlimit rl {};

  if (getrlimit(RLIMIT_NOFILE, &rl) != 0) {
    return -1;
  }

  if (wanted > 0 && rl.rlim_cur != RLIM_INFINITY && std::cmp_greater(wanted, rl.rlim_cur)) {
    rlim_t const old    = rl.rlim_cur;
    auto         target = static_cast< rlim_t >(wanted);

    if (rl.rlim_max != RLIM_INFINITY && target > rl.rlim_max) {
      target = rl.rlim_max;
    }

    rl.rlim_cur = target;
    if (setrlimit(RLIMIT_NOFILE, &rl) != 0) {
#if defined(__APPLE__) && defined(OPEN_MAX)
      /* macOS may reject values above OPEN_MAX */
      if (target > OPEN_MAX && old < OPEN_MAX) {
        rl.rlim_cur = OPEN_MAX;
        setrlimit(RLIMIT_NOFILE, &rl);
      }
#else
      (void) old;
#endif
    }

    if (getrlimit(RLIMIT_NOFILE, &rl) != 0) {
      return -1;
    }
  }

  return rl.rlim_cur == RLIM_INFINITY ? LLONG_MAX : static_cast< long long >(rl.rlim_cur);
#endif
}

//
// Remap stdout to a file of our choosing.
//
// This can be done for a thread also.
//
[[nodiscard]] auto redirect_stdout() -> FILE *
{
  if (compiler_unused) {
    //
    // Useful if github tests fail
    //
    g_log_stdout = stdout;
  }

  [[likely]] if ((g_log_stdout != nullptr)) {
    return g_log_stdout;
  }

  TRACE();

  const char *appdata = nullptr;
  appdata             = getenv("APPDATA");
  if ((appdata == nullptr) || (appdata[ 0 ] == 0)) {
    appdata = "appdata";
  }

  std::string out;
  if (g_thread_id == MAIN_THREAD) {
    out = std::format("{}{}{}{}{}", appdata, DIR_SEP, "sacrecant", DIR_SEP, "stdout.txt");
  } else {
    out = std::format("{}{}{}{}{}.level.{}", appdata, DIR_SEP, "sacrecant", DIR_SEP, "stdout.txt", g_thread_id);
  }
  g_log_stdout_filename = out;
  g_log_stdout          = fopen(out.c_str(), "w+");

  //
  // If we failed to create, try a local file
  //
  if (g_log_stdout == nullptr) {
    if (g_thread_id == MAIN_THREAD) {
      out = "sacrecant.stdout.txt";
    } else {
      out = std::format("{}.level.{}", "sacrecant.stdout.txt", g_thread_id);
    }
    g_log_stdout_filename = out;
    g_log_stdout          = fopen(out.c_str(), "w+");

    //
    // Last resort
    //
    if (g_log_stdout == nullptr) {
      std::println(stderr, "failed to create stdout log file \"{}\" for thread {}, error: {}", out, g_thread_id, strerror(errno));
      g_log_stdout = stdout;
    }
  }

  return g_log_stdout;
}

//
// Remap stderr to a file of our choosing.
//
// This can be done for a thread also.
//
[[nodiscard]] auto redirect_stderr() -> FILE *
{
  if (compiler_unused) {
    //
    // Useful if github tests fail
    //
    g_log_stderr = stderr;
  }

  [[likely]] if ((g_log_stderr != nullptr)) {
    return g_log_stderr;
  }

  TRACE();

  const char *appdata = nullptr;
  appdata             = getenv("APPDATA");
  if ((appdata == nullptr) || (appdata[ 0 ] == 0)) {
    appdata = "appdata";
  }

  std::string out;
  if (g_thread_id == MAIN_THREAD) {
    out = std::format("{}{}{}{}{}", appdata, DIR_SEP, "sacrecant", DIR_SEP, "stderr.txt");
  } else {
    out = std::format("{}{}{}{}{}.level.{}", appdata, DIR_SEP, "sacrecant", DIR_SEP, "stderr.txt", g_thread_id);
  }
  g_log_stderr_filename = out;
  g_log_stderr          = fopen(out.c_str(), "w+");

  //
  // If we failed to create, try a local file
  //
  if (g_log_stderr == nullptr) {
    if (g_thread_id == MAIN_THREAD) {
      out = "sacrecant.stderr.txt";
    } else {
      out = std::format("{}.level.{}", "sacrecant.stderr.txt", g_thread_id);
    }
    g_log_stderr_filename = out;
    g_log_stderr          = fopen(out.c_str(), "w+");

    //
    // Last resort
    //
    if (g_log_stderr == nullptr) {
      std::println(stderr, "failed to create stderr log file \"{}\" for thread {}, error: {}", out, g_thread_id, strerror(errno));
      g_log_stderr = stderr;
    }
  }

  return g_log_stderr;
}

//
// Close the per thread file handle
//
void close_stdout()
{
  if ((g_log_stdout != nullptr) && (g_log_stdout != stdout)) {
    fclose(g_log_stdout);
    g_log_stdout = nullptr;
  }
}

//
// Close the per thread file handle
//
void close_stderr()
{
  if ((g_log_stderr != nullptr) && (g_log_stderr != stderr)) {
    fclose(g_log_stderr);
    g_log_stderr = nullptr;
  }
}
