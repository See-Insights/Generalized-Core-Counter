#pragma once

#include "power/PowerManager.h"

namespace PowerDiagnostics {

inline void logPowerState(const char *, bool = false) {}
inline const char *inputProfileLabel(PowerInputProfile) { return "NotApplicable"; }
inline const char *powerSourceLabel(int) { return "UNAVAILABLE"; }
inline const char *profileSelectionReasonLabel(PowerProfileSelectionReason) { return "reason"; }

} // namespace PowerDiagnostics