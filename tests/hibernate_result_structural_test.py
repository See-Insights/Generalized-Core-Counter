#!/usr/bin/env python3
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ELIGIBILITY = ROOT / "src/time/HibernateEligibility.cpp"
SLEEP = ROOT / "src/state/State_Sleep.cpp"
MAIN = ROOT / "src/Generalized-Core-Counter.cpp"
PUBLISHER = ROOT / "src/cloud/DeviceStatusPublisher.cpp"
HEADER = ROOT / "src/time/HibernateCycle.h"

CODES = (
    "disabled", "device_os", "duration", "rtc_not_set", "rtc_read",
    "rtc_invalid", "wake_pin_low", "sleep_returned", "ok",
)

LOG_CALLS = (
    'Log.info("HibernateDiag: fail=disabled")',
    'Log.info("HibernateDiag: fail=device_os")',
    'Log.info("HibernateDiag: fail=duration requested=%lu", (unsigned long)requestedSleepSec)',
    'Log.info("HibernateDiag: fail=rtc_not_set")',
    'Log.info("HibernateDiag: fail=rtc_read")',
    'Log.info("HibernateDiag: fail=rtc_invalid epoch=%ld", (long)rtcNow)',
    'Log.warn("HIBERNATE bypass: wake pin held low before sleep - falling back to ULTRA_LOW_POWER")',
    'Log.warn("HIBERNATE sleep failed err=%d - falling back to ULTRA_LOW_POWER",',
    'Log.info("HibernateWake: reason=%s req=%lu actual=%lu err=%ld count=%lu",',
)


def check(texts):
    combined = "\n".join(texts.values())
    errors = []
    for code in CODES:
        if combined.count(f'recordResult("{code}"') != 1:
            errors.append(f"{code}: record call missing or duplicated")
    for call in LOG_CALLS:
        if combined.count(call) != 1:
            errors.append(f"log call changed: {call}")
    header = texts["header"]
    if "log();" not in header or "lastResult() = {code, Time.now()};" not in header:
        errors.append("recordResult does not log and store code/current epoch")
    verified = re.search(
        r"gateArm == HibernateWakeDiagnostics::GateArm::kNone\).*?"
        r'recordResult\("ok".*?\}\s*else\s*\{',
        texts["main"], re.S)
    if not verified:
        errors.append("ok is not confined to the verified wake branch")
    publisher = texts["publisher"]
    for required in ('name("hib").beginArray()', 'value(HibernateCycle::lastResult().code)',
                     'value((int)HibernateCycle::lastResult().at)', 'endArray()'):
        if required not in publisher:
            errors.append(f"publisher missing {required}")
    if 'name("hib").beginObject()' in publisher:
        errors.append("hib is still published as an object")
    for removed in ('name("firmware").value(startup.firmware)',
                    'name("deviceOS").value(startup.deviceOS)'):
        if removed in publisher:
            errors.append(f"removed startup key is still published: {removed}")
    if 'name("oscStatus")' in publisher or 'name("oscCtrl")' in publisher:
        errors.append("removed oscillator keys are still published")
    return errors


def main():
    texts = {
        "eligibility": ELIGIBILITY.read_text(),
        "sleep": SLEEP.read_text(),
        "main": MAIN.read_text(),
        "publisher": PUBLISHER.read_text(),
        "header": HEADER.read_text(),
    }
    errors = check(texts)
    if errors:
        for error in errors:
            print("FAIL:", error)
        return 1
    print("OK: all nine outcomes, log calls, verified wake, hib array, and removed startup keys")

    with tempfile.TemporaryDirectory() as directory:
        scratch = Path(directory) / "HibernateEligibility.cpp"
        mutated = texts["eligibility"].replace(
            'HibernateCycle::recordResult("disabled", [] { Log.info("HibernateDiag: fail=disabled"); });',
            'Log.info("HibernateDiag: fail=disabled");', 1)
        scratch.write_text(mutated)
        mutation_texts = dict(texts, eligibility=scratch.read_text())
        caught = any("disabled: record call missing" in error for error in check(mutation_texts))
        print(("OK" if caught else "FAIL") + ": mutation dropping disabled record call is caught")

        mutation_texts = dict(texts, publisher=texts["publisher"].replace(
            'name("hib").beginArray()', 'name("hib").beginObject()', 1).replace(
            'writerBase.endArray();', 'writerBase.endObject();', 1))
        object_caught = any("hib is still published as an object" in error for error in check(mutation_texts))
        print(("OK" if object_caught else "FAIL") + ": mutation writing hib as an object is caught")

        mutation_texts = dict(texts, publisher=texts["publisher"].replace(
            'writerBase.name("epoch").value((int)startup.epoch);',
            'writerBase.name("epoch").value((int)startup.epoch);\n'
            '    writerBase.name("deviceOS").value(startup.deviceOS);', 1))
        device_os_caught = any("startup key is still published" in error for error in check(mutation_texts))
        print(("OK" if device_os_caught else "FAIL") + ": mutation retaining startup.deviceOS is caught")
        return 0 if caught and object_caught and device_os_caught else 1


if __name__ == "__main__":
    sys.exit(main())
