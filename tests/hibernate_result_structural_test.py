#!/usr/bin/env python3
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.environ.get("HIBERNATE_RESULT_ROOT", Path(__file__).resolve().parent.parent))

PATHS = {
    "eligibility": "src/time/HibernateEligibility.cpp",
    "sleep": "src/state/State_Sleep.cpp",
    "main": "src/Generalized-Core-Counter.cpp",
    "publisher": "src/cloud/DeviceStatusPublisher.cpp",
    "header": "src/time/HibernateCycle.h",
}

CODES = (
    "disabled", "device_os", "duration", "rtc_not_set", "rtc_read",
    "rtc_invalid", "wake_pin_low", "sleep_returned", "ok",
)

REPLACED_LOGS = (
    'Log.info("HibernateDiag: fail=disabled");',
    'Log.info("HibernateDiag: fail=device_os");',
    'Log.info("HibernateDiag: fail=rtc_not_set");',
    'Log.info("HibernateDiag: fail=rtc_read");',
    'Log.warn("HIBERNATE bypass: wake pin held low before sleep - falling back to ULTRA_LOW_POWER");',
)

KEPT_LOGS = {
    "duration": (
        "eligibility",
        'Log.info("HibernateDiag: fail=duration requested=%lu", (unsigned long)requestedSleepSec);',
    ),
    "rtc_invalid": (
        "eligibility",
        'Log.info("HibernateDiag: fail=rtc_invalid epoch=%ld", (long)rtcNow);',
    ),
    "sleep_returned": (
        "sleep",
        'Log.warn("HIBERNATE sleep failed err=%d - falling back to ULTRA_LOW_POWER",\n'
        '                 (int)hibernateResult.error());',
    ),
    "ok": (
        "main",
        'Log.info("HibernateWake: reason=%s req=%lu actual=%lu err=%ld count=%lu",\n'
        '               startupHibernateWakeReason,\n'
        '               (unsigned long)wakeVerdict.requestedSleepSec,\n'
        '               (unsigned long)startupHibernateActualSleepSec,\n'
        '               (long)startupHibernateSleepErrorSec,\n'
        '               (unsigned long)wakeVerdict.hibernateCount);',
    ),
}


def log_call(text, expected):
    start = text.find(expected.splitlines()[0])
    if start < 0:
        return None
    end = text.find(");", start)
    return text[start:end + 2] if end >= 0 else None


def check(texts, check_base=False):
    combined = "\n".join(texts.values())
    errors = []

    for code in CODES:
        call = f'HibernateCycle::recordResult("{code}");'
        if combined.count(call) != 1:
            errors.append(f"{code}: record call missing or duplicated")

    header = texts["header"]
    if 'Log.info("HIBERNATE: result=%s", code);' not in header:
        errors.append("recordResult does not log HIBERNATE: result=<code>")
    if "inline const char *lastResultCode = nullptr;" not in header:
        errors.append("inline result code storage is missing")
    if "inline time_t lastResultAt = 0;" not in header:
        errors.append("inline result timestamp storage is missing")
    if "lastResultCode = code;" not in header or "lastResultAt = Time.now();" not in header:
        errors.append("recordResult does not store code/current epoch")
    if "struct Result" in header or "lastResult()" in header:
        errors.append("old Result/accessor storage remains")
    if "template <typename LogFn>" in header or re.search(r"\[\s*[=&]?\s*\]\s*\{", header):
        errors.append("lambda/template result wrapper remains")

    for old_log in REPLACED_LOGS:
        if old_log in combined:
            errors.append(f"replaced log remains: {old_log}")

    for code, (key, expected) in KEPT_LOGS.items():
        actual = log_call(texts[key], expected)
        if actual != expected:
            errors.append(f"{code}: kept log differs from 7c9bacf")
            continue
        if texts[key].find(expected) > texts[key].find(f'HibernateCycle::recordResult("{code}");'):
            errors.append(f"{code}: record call precedes kept log")

    eligibility = texts["eligibility"]
    for expected in (
        'Log.info("HibernateDiag: check enabled=%d requested=%lu",\n'
        '           SystemConfig::get_enableHibernateSleep() ? 1 : 0,\n'
        '           (unsigned long)requestedSleepSec);',
        'Log.info("HibernateDiag: pass epoch=%ld", (long)rtcNow);',
    ):
        if expected not in eligibility:
            errors.append("HibernateDiag check/pass log changed")

    main = texts["main"]
    ensure_bound = main.find("ExternalRtc::ensureBound(")
    classify = main.find("HibernateCycle::classifyWake(")
    ok = main.find('HibernateCycle::recordResult("ok");')
    if min(ensure_bound, classify, ok) < 0 or not (ensure_bound < ok and classify < ok):
        errors.append("ok record must follow ensureBound and classifyWake")
    verified = re.search(
        r"gateArm == HibernateWakeDiagnostics::GateArm::kNone\).*?"
        r'HibernateCycle::recordResult\("ok"\);.*?\}\s*else\s*\{',
        main,
        re.S,
    )
    if not verified:
        errors.append("ok is not confined to the verified wake branch")

    publisher = texts["publisher"]
    for required in (
        'name("hib").beginArray()',
        "value(HibernateCycle::lastResultCode)",
        "value((int)HibernateCycle::lastResultAt)",
        "endArray()",
    ):
        if required not in publisher:
            errors.append(f"publisher missing {required}")
    if 'name("hib").beginObject()' in publisher:
        errors.append("hib is still published as an object")
    for removed in (
        'name("firmware").value(startup.firmware)',
        'name("deviceOS").value(startup.deviceOS)',
    ):
        if removed in publisher:
            errors.append(f"removed startup key is still published: {removed}")
    if 'name("oscStatus")' in publisher or 'name("oscCtrl")' in publisher:
        errors.append("removed oscillator keys are still published")

    if check_base:
        for key in ("eligibility", "sleep", "main"):
            result = subprocess.run(
                ["git", "-C", str(ROOT), "show", f"7c9bacf:{PATHS[key]}"],
                capture_output=True,
                text=True,
            )
            if result.returncode != 0:
                errors.append("base 7c9bacf unavailable for kept-log comparison")
                break
            for code, (log_key, expected) in KEPT_LOGS.items():
                if log_key == key and log_call(result.stdout, expected) != expected:
                    errors.append(f"{code}: pinned kept log does not match 7c9bacf")

    return errors


def mutate(texts, key, old, new=""):
    mutated = dict(texts)
    if mutated[key].count(old) != 1:
        raise RuntimeError(f"mutation anchor not unique: {old!r}")
    mutated[key] = mutated[key].replace(old, new, 1)
    return mutated


def main():
    texts = {key: (ROOT / path).read_text() for key, path in PATHS.items()}
    errors = check(texts, check_base=True)
    if errors:
        for error in errors:
            print("FAIL:", error)
        return 1
    print("OK: nine outcomes, generic log, kept logs, wake order, hib array, and removed keys")

    code_files = {
        "disabled": "eligibility",
        "device_os": "eligibility",
        "duration": "eligibility",
        "rtc_not_set": "eligibility",
        "rtc_read": "eligibility",
        "rtc_invalid": "eligibility",
        "wake_pin_low": "sleep",
        "sleep_returned": "sleep",
        "ok": "main",
    }
    all_caught = True
    for code, key in code_files.items():
        mutated = mutate(texts, key, f'HibernateCycle::recordResult("{code}");')
        caught = any(f"{code}: record call missing" in error for error in check(mutated))
        all_caught &= caught
        print(("OK" if caught else "FAIL") + f": mutation dropping {code} record is caught")

    ok_line = '      HibernateCycle::recordResult("ok");\n'
    moved = mutate(texts, "main", ok_line)
    anchor = "  const HibernateCycle::WakeVerdict wakeVerdict = HibernateCycle::classifyWake(reason);\n"
    moved = mutate(moved, "main", anchor, ok_line + anchor)
    caught = any("ok record must follow" in error for error in check(moved))
    all_caught &= caught
    print(("OK" if caught else "FAIL") + ": mutation moving ok before classifyWake is caught")

    object_mutation = mutate(
        texts,
        "publisher",
        'writerBase.name("hib").beginArray();',
        'writerBase.name("hib").beginObject();',
    )
    caught = any("hib is still published as an object" in error for error in check(object_mutation))
    all_caught &= caught
    print(("OK" if caught else "FAIL") + ": mutation writing hib as an object is caught")

    device_os_mutation = mutate(
        texts,
        "publisher",
        '    writerBase.name("epoch").value((int)startup.epoch);\n',
        '    writerBase.name("epoch").value((int)startup.epoch);\n'
        '    writerBase.name("deviceOS").value(startup.deviceOS);\n',
    )
    caught = any("startup key is still published" in error for error in check(device_os_mutation))
    all_caught &= caught
    print(("OK" if caught else "FAIL") + ": mutation retaining startup.deviceOS is caught")

    altered_log = mutate(
        texts,
        "eligibility",
        'Log.info("HibernateDiag: fail=duration requested=%lu", (unsigned long)requestedSleepSec);',
        'Log.info("HibernateDiag: fail=duration requested=%u", (unsigned)requestedSleepSec);',
    )
    caught = any("duration: kept log differs" in error for error in check(altered_log))
    all_caught &= caught
    print(("OK" if caught else "FAIL") + ": mutation altering a kept Log line is caught")

    return 0 if all_caught else 1


if __name__ == "__main__":
    sys.exit(main())
