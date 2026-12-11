#include "Particle.h"
#include "time/HibernateCycle.h"

#include <cassert>
#include <cstring>
#include <iostream>

int main() {
  const char *codes[] = {
      "disabled", "device_os", "duration", "rtc_not_set", "rtc_read",
      "rtc_invalid", "wake_pin_low", "sleep_returned", "ok"};

  time_t epoch = 1700000000;
  for (const char *code : codes) {
    Time.epoch = epoch++;
    Log.count = 0;
    Log.last.clear();
    HibernateCycle::recordResult(code);
    assert(Log.count == 1);
    assert(Log.last == std::string("HIBERNATE: result=") + code);
    assert(std::strcmp(HibernateCycle::lastResultCode, code) == 0);
    assert(HibernateCycle::lastResultAt == Time.epoch);
  }

  std::cout << "Hibernate result helper tests passed\n";
  return 0;
}
