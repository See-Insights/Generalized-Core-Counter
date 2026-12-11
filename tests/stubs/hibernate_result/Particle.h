#pragma once

#include <ctime>

struct TestTime {
  time_t epoch = 0;
  time_t now() const { return epoch; }
};

inline TestTime Time;
