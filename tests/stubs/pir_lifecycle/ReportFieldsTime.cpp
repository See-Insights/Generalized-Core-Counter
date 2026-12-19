#include "persist/SystemConfig.h"
#include "time/DailyBoundary.h"

namespace DailyBoundary {
Result check(time_t) { return {false, 1, 0}; }
}

namespace SystemConfig {
time_t get_lastDailyCleanup() { return 0; }
}
