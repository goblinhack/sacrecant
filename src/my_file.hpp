//
// Copyright goblinhack@gmail.com
//

#ifndef MY_FILE_HPP
#define MY_FILE_HPP

#include "my_types.hpp"

[[nodiscard]] auto file_write(const char *filename, uint8_t *buffer, int len) -> int;
[[nodiscard]] auto file_exists(const char *filename) -> uint8_t;
[[nodiscard]] auto file_size(const char *filename) -> int;
[[nodiscard]] auto file_exists_and_is_newer_than(const char *filename, const char *filename2) -> uint8_t;
[[nodiscard]] auto file_load(const char *filename, int *outlen) -> uint8_t *;

#if defined(__WIN64__) || defined(_WIN64) || defined(WIN64) || defined(__WIN32__) || defined(_WIN32) || defined(WIN32)                          \
    || defined(__WINDOWS_386__) || defined(__CYGWIN__)
#define SET_BINARY_MODE(file) setmode(fileno(file), O_BINARY)
#else
#define SET_BINARY_MODE(file)
#endif

void file_log(const char *fmt, ...) CHECK_FORMAT_STR(printf, 1, 2);
void file_dbg(const char *fmt, ...) CHECK_FORMAT_STR(printf, 1, 2);

#endif
