//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_dir.hpp"
#include "my_file.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_string.hpp"
#include "my_types.hpp"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <format>
#include <sstream>
#include <string>

//
// Find the binary we are running.
//
static void find_executable()
{
  TRACE();

  char const *path = nullptr;
  std::string exec_name;

  exec_name = string_basename(g_argv[ 0 ]);
  log("INIT: will use EXEC_NAME as '%s'", exec_name.c_str());

  //
  // Get the current directory, ending in a single /
  //
  std::string curr_dir = std::format("{}" DIR_SEP, dir_dot());
  string_replace(curr_dir, DIR_SEP DIR_SEP, DIR_SEP);

  //
  // Get the parent directory, ending in a single /
  //
  std::string parent_dir = std::format("{}" DIR_SEP, dir_dotdot(dir_dot()));
  string_replace(parent_dir, DIR_SEP DIR_SEP, DIR_SEP);

  //
  // Get rid of ../ from the program name and replace with the path.
  //
  std::string exec_expanded_name = std::string(g_argv[ 0 ]);
  if (exec_expanded_name[ 0 ] == '.') {
    string_replace(exec_expanded_name, ".." DIR_SEP, parent_dir);
  }

  //
  // Get rid of ./ from the program name.
  //
  if (exec_expanded_name[ 0 ] == '.') {
    string_replace(exec_expanded_name, "." DIR_SEP, "");
  }

  //
  // Get rid of any // from the path
  //
  string_replace(exec_expanded_name, DIR_SEP DIR_SEP, DIR_SEP);

  //
  // Look in the simplest case first.
  //
  g_exec_full_path_and_name = std::format("{}{}", curr_dir, exec_name);
  if (static_cast< bool >(file_exists(g_exec_full_path_and_name.c_str()))) {
    g_exec_dir = std::string(curr_dir);
    goto cleanup;
  }

  //
  // Try the parent dir.
  //
  g_exec_full_path_and_name = std::format("{}{}", parent_dir, exec_name);
  if (static_cast< bool >(file_exists(g_exec_full_path_and_name.c_str()))) {
    g_exec_dir = std::string(parent_dir);
    goto cleanup;
  }

  //
  // Try the PATH.
  //
  path = getenv("PATH");
  if (path != nullptr) {
    std::istringstream iss(path);
    std::string        path_element;
    while (std::getline(iss, path_element, PATHSEP_CHAR)) {
      g_exec_full_path_and_name = std::format("{}" DIR_SEP "{}", path_element, exec_name);
      if (static_cast< bool >(file_exists(g_exec_full_path_and_name.c_str()))) {
        g_exec_dir = std::format("{}" DIR_SEP, path_element);
        goto cleanup;
      }
    }
  }

  g_exec_full_path_and_name = std::string(exec_expanded_name);

  //
  // We could not find the executable anywhere, so use argv[0]. g_exec_dir must be a directory, so drop the
  // program name from the end. This used to keep the program name, giving a directory like "/usr/bin/game/".
  //
  {
    auto const last_sep = exec_expanded_name.find_last_of("/\\");
    if (last_sep != std::string::npos) {
      g_exec_dir = exec_expanded_name.substr(0, last_sep + 1);
    } else {
      g_exec_dir = std::string(curr_dir); // a bare program name, so it must be relative to here
    }
  }

cleanup:
  string_replace(g_exec_dir, "/", DIR_SEP);

  DBG2("g_exec_dir set to %s", g_exec_dir.c_str());
  DBG2("Parent dir  : \"%s\"", parent_dir.c_str());
  DBG2("Curr dir    : \"%s\"", curr_dir.c_str());
  DBG2("Full name   : \"%s\"", exec_expanded_name.c_str());
}

//
// Find all installed file locations.
//
static void find_exec_dir()
{
  TRACE();

  find_executable();

  //
  // Make sure the exec dir ends in a /
  //
  g_exec_dir = std::format("{}" DIR_SEP, g_exec_dir);
  string_replace(g_exec_dir, "//", DIR_SEP);
  string_replace(g_exec_dir, "\\\\", DIR_SEP);
  string_replace(g_exec_dir, "/", DIR_SEP);
  string_replace(g_exec_dir, "\\", DIR_SEP);
}

//
// Hunt down the data/ dir.
//
static void find_data_dir()
{
  TRACE();

  g_data_path = std::format("{}data" DIR_SEP, g_exec_dir);
  if (dir_exists(g_data_path)) {
    return;
  }

  g_data_path = std::string(".." DIR_SEP "data");
  if (dir_exists(g_data_path)) {
    return;
  }

  g_data_path = g_exec_dir;
}

//
// Hunt down the gfx/ dir.
//
static void find_gfx_dir()
{
  TRACE();

  g_gfx_path = std::format("{}data" DIR_SEP "gfx" DIR_SEP, g_exec_dir);
  if (dir_exists(g_gfx_path)) {
    return;
  }

  g_gfx_path = std::string(".." DIR_SEP "gfx" DIR_SEP);
  if (dir_exists(g_gfx_path)) {
    return;
  }

  g_gfx_path = g_exec_dir;
}

//
// Find all installed file locations.
//
void find_file_locations()
{
  TRACE();

  find_exec_dir();
  find_data_dir();
  find_gfx_dir();

  log("INIT: exec path   : \"%s\"", g_exec_dir.c_str());
  log("INIT: data path   : \"%s\"", g_data_path.c_str());
  log("INIT: gfx path    : \"%s\"", g_gfx_path.c_str());
}
