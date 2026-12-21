//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_cfg.hpp"
#include "my_console.hpp"
#include "my_globals.hpp"
#include "my_log.hpp"
#include "my_main.hpp"
#include "my_string.hpp"
#include "my_time.hpp"
#include "my_types.hpp"
#include "my_wids.hpp"

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <print>
#include <string>
#include <sys/stat.h>

extern Game *game;

//
// Where all logs go
//
[[nodiscard]] auto log_dir_create() -> std::string
{
  TRACE();

  const char *appdata = nullptr;
  appdata             = getenv("APPDATA");
  if ((appdata == nullptr) || (appdata[ 0 ] == 0)) {
    appdata = "appdata";
  }

#ifdef _WIN32
  mkdir(appdata);
#else
  mkdir(appdata, 0700);
#endif

  auto dir = std::format("{}{}{}", appdata, DIR_SEP, "sacrecant");
#ifdef _WIN32
  mkdir(dir.c_str());
#else
  mkdir(dir.c_str(), 0700);
#endif

  return {appdata};
}

void log_(const char *fmt, va_list args)
{
  TRACE_DEBUG();

  if (MY_STDOUT == stdout) {
    return;
  }

  char buf[ MAXLOGSTR ];
  buf[ 0 ] = '\0';
  int len  = 0;

  get_timestamp(buf, MAXLOGSTR);
  len = static_cast< int >(strlen(buf));

  IF_DEBUG
  {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "[%-70s]: %s%*s", "", "", g_callframes_indent, "");
    len = static_cast< int >(strlen(buf));
  }

  vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);

  putf(MY_STDOUT, buf);
}

void log(const char *fmt, ...)
{
  TRACE_DEBUG();

  va_list args = {};
  va_start(args, fmt);
  log_(fmt, args);
  va_end(args);
}

static void warn_(const char *fmt, va_list args)
{
  TRACE_DEBUG();

  char buf[ MAXLOGSTR ];
  buf[ 0 ] = '\0';
  int len  = 0;

  get_timestamp(buf, MAXLOGSTR);
  len = static_cast< int >(strlen(buf));
  vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);

  putf(MY_STDOUT, buf);

  wid_console_log(buf);
}

void warn(const char *fmt, ...)
{
  TRACE_DEBUG();

  va_list args = {};

  va_start(args, fmt);
  warn_(fmt, args);
  va_end(args);
}

static void con_(const char *fmt, va_list args)
{
  TRACE_DEBUG();

  char buf[ MAXLOGSTR ];
  buf[ 0 ] = '\0';
  int len  = 0;

  get_timestamp(buf, MAXLOGSTR);
  len = static_cast< int >(strlen(buf));
  if (fmt != nullptr) {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "CON: ");
  }
  len = static_cast< int >(strlen(buf));
  if (fmt != nullptr) {
    vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);
  }

  putf(MY_STDOUT, buf);

  if (! g_opt_tests) {
    term_log(buf);
    putchar('\n');
  }

  wid_console_log(buf);
}

void con(const char *fmt, ...)
{
  TRACE_DEBUG();

  va_list args = {};
  va_start(args, fmt);
  con_(fmt, args);
  va_end(args);
}

void con_newline()
{
  TRACE_DEBUG();

  va_list args = {};
  con_(nullptr, args);
}

static void croak_handle(bool clean, const char *fmt, va_list args)
{
  TRACE();

  auto *g = game;

  if (g_dying) {
    //
    // Could be a different thread also crashing.
    //
    std::println(stderr, "Nested dying loop, exiting");
    exit(1);
  }
  g_dying = true;

  //
  // std::println seems to need the whoel buffer initialized
  //
  char buf[ MAXLOGSTR * 10 ] = {};
  int  len                    = 0;

  get_timestamp(buf, MAXLOGSTR);
  len = static_cast< int >(strlen(buf));

  if (! g_opt_test_current.empty()) {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "test %s: ", g_opt_test_current.c_str());
    len = static_cast< int >(strlen(buf));
  }

  if (clean) {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "EXITED: ");
  } else {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "FATAL ERROR: ");
  }
  len = static_cast< int >(strlen(buf));
  vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);

  if (clean) {
    std::println(stderr, "{}", buf);
  } else {
    if (MY_STDERR != stderr) {
      std::println(MY_STDERR, "{}", buf);
    }
    error_message(g, buf);
  }
}

void croak_handler(bool clean, const char *fmt, ...)
{
  TRACE();

  va_list args = {};

  if (! clean) {
    g_errored_thread_id = g_thread_id;
  }

  va_start(args, fmt);
  croak_handle(clean, fmt, args);
  va_end(args);
}

static void err_handle(Gamep g, const char *fmt, va_list args)
{
  TRACE();

  char buf[ MAXLOGSTR * 10 ];
  buf[ 0 ] = '\0';
  int len  = 0;

  get_timestamp(buf, MAXLOGSTR);
  len = static_cast< int >(strlen(buf));

  if (! g_opt_test_current.empty()) {
    snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "test %s: ", g_opt_test_current.c_str());
    len = static_cast< int >(strlen(buf));
  }

  snprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), "ERROR: ");
  len = static_cast< int >(strlen(buf));
  vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);

  error_message(g, buf);
}

void err(const char *fmt, ...)
{
  TRACE();

  //
  // This is a guard against recursion (an error raised while handling an error), not a latch.
  // It used to be set on the first error and never cleared, which meant every later error on this thread
  // was silently dropped, even after "clear errored" (error_clear) and the ENABLE_MAX_ERR_COUNT limit below
  // could never be reached.
  //
  static thread_local bool handling_err;
  if (handling_err) {
    return;
  }

  struct ErrGuard {
    ErrGuard() { handling_err = true; }
    ~ErrGuard() { handling_err = false; }
  } const err_guard;

  if (g_err_count++ > ENABLE_MAX_ERR_COUNT) {
    CROAK("Too many errors: %d, max %d", g_err_count, ENABLE_MAX_ERR_COUNT);
    exit(1);
  }

  auto *g             = game;
  g_errored_thread_id = g_thread_id;

  va_list args = {};
  va_start(args, fmt);
  err_handle(g, fmt, args);
  va_end(args);
}

void putf(FILE *fp, const char *s)
{
  TRACE_DEBUG();

  const auto *sp = s;
  while (*sp != 0) {
    if (*sp == '%') {
      std::string const out = ascii_strip(s);
      fputs(out.c_str(), fp);
      putc('\n', fp);
      return;
    }
    sp++;
  }

  fputs(s, fp);
  putc('\n', fp);
}

static void topcon_(const char *fmt, va_list args)
{
  TRACE_DEBUG();

  char buf[ MAXLOGSTR ];
  buf[ 0 ] = '\0';
  char ts[ MAXLOGSTR / 2 ];
  int  len = 0;

  get_timestamp(ts, SIZEOF(ts)); // the buffer is only MAXLOGSTR / 2
  snprintf(buf, SIZEOF(buf) - 1, "%s", ts);
  len = static_cast< int >(strlen(buf));
  if (fmt != nullptr) {
    vsnprintf(buf + len, static_cast< size_t >(MAXLOGSTR - len), fmt, args);
  }

  putf(MY_STDOUT, buf);

  if (! g_opt_tests) {
    term_log(buf);
    putchar('\n');
  }

  wid_topcon_log(buf + len);
  wid_console_log(buf + len);
}

void topcon(const char *fmt, ...)
{
  TRACE_DEBUG();

  va_list args = {};

  va_start(args, fmt);
  topcon_(fmt, args);
  va_end(args);
}

void topcon_newline()
{
  TRACE_DEBUG();

  va_list args = {};
  topcon_(nullptr, args);
}

static void botcon_(const char *fmt, va_list args)
{
  TRACE_DEBUG();

  char buf[ MAXLOGSTR ];
  buf[ 0 ] = '\0';

  if (fmt != nullptr) {
    vsnprintf(buf, MAXLOGSTR, fmt, args);
  }

  wid_botcon_log(buf);
}

void botcon(const char *fmt, ...)
{
  TRACE_DEBUG();

  va_list args = {};

  va_start(args, fmt);
  botcon_(fmt, args);
  va_end(args);
}

void botcon_newline()
{
  TRACE_DEBUG();

  va_list args = {};

  botcon_(nullptr, args);
}
