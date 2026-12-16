#include "persist/SystemConfig.h"
#include "time/Clock.h"
#include "time/DailyBoundary.h"

namespace Clock {
bool isTrusted() { return true; }
}

namespace DailyBoundary {
Result check(time_t) { return {false, 0, 0}; }
}

namespace SystemConfig {
time_t get_lastDailyCleanup() { return 0; }
}
