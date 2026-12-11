#pragma once

#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <string>

struct TestTime {
  time_t epoch = 0;
  time_t now() const { return epoch; }
};

inline TestTime Time;

struct TestLog {
  int count = 0;
  std::string last;

  void info(const char *format, ...) {
    char buffer[128];
    va_list args;
    va_start(args, format);
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    ++count;
    last = buffer;
  }
};

inline TestLog Log;
