// src/PIRSensor.cpp
#include "sensors/PIRSensor.h"
#include "device_pinout.h"
#include "persist/CurrentReadings.h"
#include "persist/SystemConfig.h"
#include "../time/Clock.h"
#include "../time/DailyBoundary.h"

volatile bool PIRSensor::_motionDetected = false;

// Static ISR handler
void PIRSensor::pirISR() {
    _motionDetected = true;
}

void PIRSensor::resetTotals(ResetPeriod period) {
    CurrentReadings::set_hourlyCount(0);
    if (period == ResetPeriod::Daily) {
        CurrentReadings::set_dailyCount(0);
        CurrentReadings::set_occupied(false);
        CurrentReadings::set_lastOccupancyEvent(0);
        CurrentReadings::set_occupancyStartTime(0);
        CurrentReadings::set_totalOccupiedSeconds(0);
    }
}

void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
    if (sensorMode == SystemConfig::OCCUPANCY) {
        snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
        const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
            snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
                     (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
        }
    } else {
        snprintf(out, len, "\"hourly\":%i,\"daily\":%i,",
                 CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());
    }
}
