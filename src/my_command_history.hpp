//
// Copyright goblinhack@gmail.com
//

#ifndef MY_COMMAND_HISTORY_HPP
#define MY_COMMAND_HISTORY_HPP

#include <array>
#include <cstdint>
#include <string>

//
// History for all text widgets.
//
#define HISTORY_MAX 16
extern std::array< std::string, HISTORY_MAX > history;
extern uint32_t                               g_history_at;
extern uint32_t                               g_history_walk;

#endif
