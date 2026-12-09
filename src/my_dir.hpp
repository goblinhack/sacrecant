//
// Copyright goblinhack@gmail.com
//

#ifndef MY_DIR_HPP
#define MY_DIR_HPP

#include <string>

[[nodiscard]] auto dir_exists(const std::string & /*in*/) -> bool;
[[nodiscard]] auto dir_dot() -> char *;
[[nodiscard]] auto dir_dotdot(char *s) -> char *;
[[nodiscard]] auto dospath2unix(char *in) -> char *;

#endif
