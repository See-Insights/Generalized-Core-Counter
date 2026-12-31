#!/bin/zsh
set -euo pipefail

# WO-2026-12-29-001 Stage 7 F1/F2: exercise the real pinout implementation
# and the post-ULP-wake button reset extracted from State_Sleep.cpp.
# MSOM_PINOUT_SRC_ROOT may point at a scratch copy of src/ for mutation checks.

tests_dir="${0:A:h}"
repo_root="${tests_dir:h}"
src_root="${MSOM_PINOUT_SRC_ROOT:-$repo_root/src}"
work="$(mktemp -d "${TMPDIR:-/tmp}/msom_pinout_wake.XXXXXX")"
trap 'rm -rf "$work"' EXIT

python3 - "$src_root/state/State_Sleep.cpp" "$work/post_wake.inc" <<'PY'
import re
import sys

source, output = sys.argv[1:3]
text = open(source).read()
start = text.index("  // Clear any pending interrupts on wake pins after sleep")
end = text.index("  // Resume hardware watchdog immediately after wake", start)
block = text[start:end]
matches = re.findall(r"^\s*(pinMode\(BUTTON_PIN,\s*[^;]+;)", block, re.M)
if len(matches) != 1:
    sys.exit(f"POST_WAKE_BUTTON_RESET_NOT_UNIQUE: {len(matches)} matches")
open(output, "w").write(matches[0].strip() + "\n")
PY

cat > "$work/Particle.h" <<'CPP'
#pragma once

#include <cstdint>
#include <ctime>

using pin_t = int;
enum PinMode { INPUT, INPUT_PULLUP, OUTPUT };

constexpr pin_t PIN_INVALID = -1;
constexpr pin_t D2 = 2;
constexpr pin_t D3 = 3;
constexpr pin_t D4 = 4;
constexpr pin_t D5 = 5;
constexpr pin_t D6 = 6;
constexpr pin_t D7 = 7;
constexpr pin_t D26 = 26;
constexpr pin_t WKP = 110;
constexpr pin_t A4 = 204;
constexpr pin_t S0 = 300;
constexpr pin_t S1 = 301;
constexpr pin_t S2 = 302;
constexpr pin_t S4 = 304;
constexpr pin_t SCK = 400;
constexpr pin_t MOSI = 401;
constexpr pin_t MISO = 402;
constexpr int LOW = 0;
constexpr int HIGH = 1;

#define retained

void pinMode(pin_t pin, PinMode mode);
void digitalWrite(pin_t pin, int value);
int digitalRead(pin_t pin);

struct FakeTime {
    bool isValid() const;
    time_t now() const;
};
extern FakeTime Time;
CPP

cat > "$work/test.cpp" <<'CPP'
#include <iostream>
#include <string>
#include <vector>

#include "device_pinout.h"

struct PinModeCall {
    pin_t pin;
    PinMode mode;
};

static std::vector<PinModeCall> calls;
FakeTime Time;

void pinMode(pin_t pin, PinMode mode) {
    calls.push_back({pin, mode});
}
void digitalWrite(pin_t, int) {}
int digitalRead(pin_t) { return LOW; }
bool FakeTime::isValid() const { return false; }
time_t FakeTime::now() const { return 0; }

static void postUlpWakeButtonReset() {
#include "post_wake.inc"
}

static int failures = 0;

static void check(bool condition, const std::string &name) {
    if (!condition) {
        std::cerr << "FAIL " << name << '\n';
        ++failures;
    }
}

static void checkCall(size_t index, pin_t pin, PinMode mode, const std::string &name) {
    check(calls.size() > index && calls[index].pin == pin && calls[index].mode == mode, name);
}

int main() {
#if PLATFORM_ID == PLATFORM_MSOM
    check(intPin == D2, "msom intPin is D2");
    check(disableModule == D26, "msom disableModule is D26");
    check(ledPower == D6, "msom ledPower is D6");
    check(BUTTON_PIN == D3, "msom BUTTON_PIN is D3");
    check(BLUE_LED == PIN_INVALID, "msom BLUE_LED is invalid");
    check(WAKEUP_PIN == PIN_INVALID, "msom WAKEUP_PIN is invalid");

    calls.clear();
    initializePinModes();
    checkCall(0, D3, INPUT_PULLUP, "msom initialize button uses INPUT_PULLUP");
    checkCall(1, PIN_INVALID, INPUT_PULLUP, "msom initialize keeps invalid WAKEUP_PIN");
    checkCall(2, PIN_INVALID, OUTPUT, "msom initialize keeps invalid BLUE_LED");

    calls.clear();
    postUlpWakeButtonReset();
    checkCall(0, D3, INPUT_PULLUP, "msom post-ULP-wake button uses INPUT_PULLUP");
#else
    calls.clear();
    initializePinModes();
    checkCall(0, BUTTON_PIN, INPUT, "Boron initialize button uses INPUT");

    calls.clear();
    postUlpWakeButtonReset();
    checkCall(0, BUTTON_PIN, INPUT, "Boron post-ULP-wake button uses INPUT");
#endif

    if (failures == 0) {
        std::cout << "PASS pinout initialization and post-ULP-wake button mode\n";
    }
    return failures == 0 ? 0 : 1;
}
CPP

build_and_run() {
  local platform_id="$1" output="$2"
  c++ -std=c++17 -Wall -Wextra -Werror \
    -DPLATFORM_MSOM=35 -DPLATFORM_BORON=13 -DPLATFORM_P2=32 -DPLATFORM_ID="$platform_id" \
    -I"$work" -I"$src_root" \
    "$work/test.cpp" "$src_root/device_pinout.cpp" -o "$work/$output"
  "$work/$output"
}

build_and_run 35 msom_test
build_and_run 13 boron_test

echo "msom_pinout_wake_test: real pinout and wake reset passed for msom and Boron"
