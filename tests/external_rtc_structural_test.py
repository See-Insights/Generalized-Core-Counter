#!/usr/bin/env python3
"""v50 S1: structural checks on src/ plus the ExternalRtc helper/bind host test and its mutations.

Each mutation is applied to a copy of the real source in a temp dir; the check must then FAIL.
Run from anywhere; zsh not required.
"""
import os, re, subprocess, sys, tempfile, shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
MAIN = SRC / "Generalized-Core-Counter.cpp"
HDR = SRC / "time" / "ExternalRtc.h"
TEST = ROOT / "tests" / "external_rtc_test.cpp"
STUB = ROOT / "tests" / "stubs" / "external_rtc"


def strip(code):
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    return re.sub(r"//[^\n]*", "", code)


def structural(main_text, hdr_text, resetcause_text, publisher_text):
    errs = []
    m = strip(main_text)
    if "ab1805.withFOUT" in m or "ab1805.setup()" in m:
        errs.append("ab1805.setup() is still called")
    if "RESET_CAUSE_EXRTC_BINDING_DELETE" in m or "disable(" in m and "Am18x5" in m:
        errs.append("the v49 binding-delete guard is still present")
    sm = re.search(r"inline bool set\(time_t t\) \{(.*?)\n\}", strip(hdr_text), re.S)
    body = sm.group(1) if sm else ""
    if "hal_rtc_set_time" not in body or "get(back)" not in body or body.index("hal_rtc_set_time") > body.index("get(back)"):
        errs.append("set() does not read the chip back after hal_rtc_set_time")
    configs = re.findall(r"ExternalRtc::ensureBound\(Am18x5,(.*?)\);", m, re.S)
    if len(configs) != 2:
        errs.append("setup() must have separate M-SoM and fleet ExternalRtc configurations")
    else:
        msom, fleet = configs
        if ".i2c(Wire)" not in msom or ".interruptPin(" in msom or ".watchdogPin(" in msom:
            errs.append("M-SoM config must use Wire with no interrupt or watchdog pin")
        if ".i2c(Wire).interruptPin(WKP)" not in fleet or ".watchdogPin(" in fleet:
            errs.append("fleet config is not Wire/WKP with no watchdog pin (the feed goes through the WDT register)")
        for name, config in (("M-SoM", msom), ("fleet", fleet)):
            if ".capabilities(particle::RtcCap::AUTO_CLOCK_SOURCE_INTERNAL_ON_FAIL)" not in config:
                errs.append(f"fallback capability missing from the {name} config")
            if ".clockSource(particle::RtcClockSource::EXTERNAL)" not in config:
                errs.append(f"clock source EXTERNAL missing from the {name} config")
    if m.index("ensureBound") > m.index("ensureRetainedLoopForensicsInitialized();"):
        errs.append("bind must come before the first Time-dependent setup work")
    if "RESET_CAUSE_EXRTC_BINDING_DELETE" in strip(resetcause_text):
        errs.append("reset cause 8 is still declared")
    if "kLedgerSchemaVersion = 3" not in publisher_text:
        errs.append("kLedgerSchemaVersion is not 3")
    if 'name("oscStatus")' in publisher_text or 'name("oscCtrl")' in publisher_text:
        errs.append("oscStatus/oscCtrl are still published")
    if "startupOscStatusReg" in publisher_text or "startupOscStatusReg" in m:
        errs.append("raw osc register global still present")
    for f in ("time/Clock.cpp", "time/HibernateEligibility.cpp"):
        t = strip((SRC / f).read_text())
        if re.search(r"ab1805\.(getRtcAsTime|setRtcFromSystem|isRTCSet|setRtcFromTime)", t):
            errs.append(f"{f} still reads/writes the RTC through ab1805")
    # v50 S4: the oscillator-fault latch (registration-time rule, registration order, RAM only, never cleared).
    reg = "ExternalTime.onEvent(ExternalRtc::onOscillatorEvent)"
    setrc = re.search(r"if \(startupOscUsingRC\) ExternalRtc::oscillatorFaultSeenSinceBind\(\) = true;", m)
    read = re.search(r"startupOscUsingRC = Am18x5\.status\(\)\.clockSource\(\) == particle::RtcClockSource::INTERNAL;", m)
    if m.count(reg) != 1:
        errs.append("the oscillator-event callback is not registered exactly once")
    elif not (read and setrc and m.index("ensureBound") < read.start() < setrc.start() < m.index(reg)):
        errs.append("order must be: bind, clockSource() read, flag set from it, then register the callback")
    h = strip(hdr_text)
    if not re.search(r"if \(e\.isSet\(particle::RtcEvent::CLOCK_SOURCE_EXTERNAL_FAILURE\)\) oscillatorFaultSeenSinceBind\(\)\.store\(true, std::memory_order_relaxed\);", h):
        errs.append("the callback does not set the latch on CLOCK_SOURCE_EXTERNAL_FAILURE (relaxed atomic store)")
    if "#include <atomic>" not in hdr_text or not re.search(r"std::atomic<bool> &oscillatorFaultSeenSinceBind\(\) \{ static std::atomic<bool> \w+\{false\};", h):
        errs.append("the latch is not std::atomic<bool> initialised false")
    for name, text in (("main", m), ("header", h), ("publisher", strip(publisher_text))):
        for line in text.splitlines():
            if "oscillatorFaultSeenSinceBind" in line and re.search(r"oscillatorFaultSeenSinceBind\(\) = false|store\(false|set_|flushNow|retained|persist|EEPROM|\.put\(", line):
                errs.append(f"{name}: the latch is cleared or persisted: {line.strip()}")
    return errs


def build_and_run(hdr_text):
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / "time").mkdir()
        (Path(d) / "time" / "ExternalRtc.h").write_text(hdr_text)
        exe = Path(d) / "t"
        r = subprocess.run(["c++", "-std=c++17", "-Wall", "-Wextra", "-I", str(STUB), "-I", d, str(TEST), "-o", str(exe)],
                           capture_output=True, text=True)
        if r.returncode:
            return False, r.stderr
        r = subprocess.run([str(exe)], capture_output=True, text=True)
        return r.returncode == 0, r.stdout


def main():
    hdr = HDR.read_text()
    errs = structural(MAIN.read_text(), hdr, (SRC / "ResetCause.h").read_text(), (SRC / "cloud" / "DeviceStatusPublisher.cpp").read_text())
    if errs:
        for e in errs:
            print("FAIL:", e)
        sys.exit(1)
    print("OK: structural checks")
    ok, out = build_and_run(hdr)
    if not ok:
        print("FAIL: host test\n" + out)
        sys.exit(1)
    print("OK: host helper/bind test")

    def rep(a, b):
        assert a in hdr, a
        return hdr.replace(a, b, 1)

    hmut = {
        "enable-unconditionally": rep("if (!rtc.status().bound()) {", "if (true) {"),
        "skip-bound-check": rep("if (!sameFleetConfig(stored, want)) {", "if (false) {"),
        "reset-on-enable-failure": rep("r = rtc.enable(fleet);\n    Log.info", "r = rtc.enable(fleet); if (r) std::exit(1);\n    Log.info"),
        "write-via-internal-source": hdr.replace("HAL_RTC_SOURCE_EXTERNAL", "HAL_RTC_SOURCE_INTERNAL"),
        "no-readback": rep("return get(back) && (back > t ? back - t : t - back) <= kWriteVerifyToleranceSec;", "return true;"),
        "threshold-removed": rep("(back > t ? back - t : t - back) <= kWriteVerifyToleranceSec", "true"),
        "readback-error-ignored": rep("time_t back = 0;\n  return get(back) &&", "time_t back = t;\n  get(back); return"),
        "wrong-sign": rep("(back > t ? back - t : t - back) <= kWriteVerifyToleranceSec", "back - t <= kWriteVerifyToleranceSec"),
        "ignore-write-error": rep("if (hal_rtc_set_time(&tv, &opt) != 0) return false;", "hal_rtc_set_time(&tv, &opt);"),
        "ignore-fallback-capability": rep("a.capabilities().value() == b.capabilities().value()", "true"),
        "ignore-clock-source": rep("a.clockSource() == b.clockSource()", "true"),
        "wrong-clock-source-value": rep("a.clockSource() == b.clockSource()", "a.clockSource() == particle::RtcClockSource::INTERNAL"),
        "ignore-pin": rep("a.watchdogPin() == b.watchdogPin()", "true"),
        "nonzero-usec": rep("tv.tv_sec = t;", "tv.tv_sec = t; tv.tv_usec = 5;"),
        "latch-event-ignored": rep("if (e.isSet(", "if (false && e.isSet("),
        "latch-wrong-event-enum": rep("e.isSet(particle::RtcEvent::CLOCK_SOURCE_EXTERNAL_FAILURE)", "e.isSet(particle::RtcEvent::CALIBRATION_FAILURE)"),
        "latch-cleared-by-later-event": rep("std::memory_order_relaxed);\n}", "std::memory_order_relaxed); else oscillatorFaultSeenSinceBind().store(false);\n}"),
        "latch-initialised-true": rep("seen{false}", "seen{true}"),
        "latch-calibration-failure-also-sets": rep("if (e.isSet(particle::RtcEvent::CLOCK_SOURCE_EXTERNAL_FAILURE))", "if (e.isSet(particle::RtcEvent::CLOCK_SOURCE_EXTERNAL_FAILURE) || e.isSet(particle::RtcEvent::CALIBRATION_FAILURE))"),
        "latch-plain-bool": rep("std::atomic<bool> &oscillatorFaultSeenSinceBind() { static std::atomic<bool> seen{false}; return seen; }", "bool &oscillatorFaultSeenSinceBind() { static bool seen = false; return seen; }").replace(".store(true, std::memory_order_relaxed)", " = true"),
        "latch-volatile-bool": rep("std::atomic<bool> &oscillatorFaultSeenSinceBind() { static std::atomic<bool> seen{false}; return seen; }", "volatile bool &oscillatorFaultSeenSinceBind() { static volatile bool seen = false; return seen; }").replace(".store(true, std::memory_order_relaxed)", " = true"),
    }
    bad = 0
    for name, text in hmut.items():
        ok, _ = build_and_run(text)
        print(("OK" if not ok else "FAIL"), f"mutation {name} is caught")
        bad += ok
    main_text, rc, pub = MAIN.read_text(), (SRC / "ResetCause.h").read_text(), (SRC / "cloud" / "DeviceStatusPublisher.cpp").read_text()
    smut = {
        "readback-before-set": (main_text, rc, pub, hdr.replace("hal_rtc_set_time(&tv, &opt) != 0) return false;\n  time_t back = 0;\n  return get(back)", "time_t back = 0; get(back);\n  if (hal_rtc_set_time(&tv, &opt) != 0) return false;\n  return true && get(back)", 1)),
        "setup-left-in": (main_text.replace("ExternalRtc::ensureBound(Am18x5", "ab1805.withFOUT(WKP).setup(); ExternalRtc::ensureBound(Am18x5", 1), rc, pub),
        "guard-kept": (main_text + "\nRESET_CAUSE_EXRTC_BINDING_DELETE", rc, pub),
        "msom-pin-restored": (main_text.replace(".i2c(Wire)\n      .capabilities", ".i2c(Wire).interruptPin(WKP)\n      .capabilities", 1), rc, pub),
        "pin-restored": (main_text.replace(".interruptPin(WKP)", ".interruptPin(WKP).watchdogPin(WATCHDOG_DONE_PIN)", 1), rc, pub),
        "wrong-pin": (main_text.replace("interruptPin(WKP)", "interruptPin(D4)", 1), rc, pub),
        "no-fallback-cap": (main_text.replace(".capabilities(particle::RtcCap::AUTO_CLOCK_SOURCE_INTERNAL_ON_FAIL)", ".capabilities(particle::RtcCap::NONE)", 1), rc, pub),
        "no-clock-source": (main_text.replace(".clockSource(particle::RtcClockSource::EXTERNAL)", "", 1), rc, pub),
        "cause8-kept": (main_text, rc + "\nRESET_CAUSE_EXRTC_BINDING_DELETE = 8,", pub),
        "latch-registration-time-check-removed": (main_text.replace("if (startupOscUsingRC) ExternalRtc::oscillatorFaultSeenSinceBind() = true;", "", 1), rc, pub),
        "latch-cleared-by-later-read": (main_text.replace("if (startupOscUsingRC) ExternalRtc::oscillatorFaultSeenSinceBind() = true;", "ExternalRtc::oscillatorFaultSeenSinceBind() = startupOscUsingRC;", 1), rc, pub),
        "latch-callback-before-bind": (main_text.replace("ExternalTime.onEvent(ExternalRtc::onOscillatorEvent);", "", 1).replace("ExternalRtc::ensureBound(Am18x5", "ExternalTime.onEvent(ExternalRtc::onOscillatorEvent); ExternalRtc::ensureBound(Am18x5", 1), rc, pub),
        "latch-callback-before-clocksource-read": (main_text.replace("ExternalTime.onEvent(ExternalRtc::onOscillatorEvent);", "", 1).replace("startupOscUsingRC = Am18x5.status()", "ExternalTime.onEvent(ExternalRtc::onOscillatorEvent); startupOscUsingRC = Am18x5.status()", 1), rc, pub),
        "latch-registered-twice": (main_text.replace("ExternalTime.onEvent(ExternalRtc::onOscillatorEvent);", "ExternalTime.onEvent(ExternalRtc::onOscillatorEvent); ExternalTime.onEvent(ExternalRtc::onOscillatorEvent);", 1), rc, pub),
        "latch-persisted": (main_text + "\ncurrent.set_oscFault(ExternalRtc::oscillatorFaultSeenSinceBind());", rc, pub),
        "schema-2": (main_text, rc, pub.replace("kLedgerSchemaVersion = 3", "kLedgerSchemaVersion = 2")),
    }
    for name, tup in smut.items():
        a, b, c = tup[:3]
        caught = bool(structural(a, tup[3] if len(tup) > 3 else hdr, b, c))
        print(("OK" if caught else "FAIL"), f"mutation {name} is caught")
        bad += not caught
    if bad:
        sys.exit(1)
    print("external_rtc_structural_test: all checks passed")


main()
