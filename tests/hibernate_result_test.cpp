#include "Particle.h"
#include "time/HibernateCycle.h"

#include <cassert>
#include <cstring>
#include <iostream>

int main() {
  const char *codes[] = {
      "disabled", "device_os", "duration", "rtc_not_set", "rtc_read",
      "rtc_invalid", "wake_pin_low", "sleep_returned", "ok"};

  bool logged = false;
  time_t epoch = 1700000000;
  for (const char *code : codes) {
    Time.epoch = epoch++;
    logged = false;
    HibernateCycle::recordResult(code, [&] { logged = true; });
    const HibernateCycle::Result &result = HibernateCycle::lastResult();
    assert(logged);
    assert(std::strcmp(result.code, code) == 0);
    assert(result.at == Time.epoch);
  }

  std::cout << "Hibernate result helper tests passed\n";
  return 0;
}
