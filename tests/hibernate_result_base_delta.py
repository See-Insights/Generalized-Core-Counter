#!/usr/bin/env python3
"""Normalise the approved HIBERNATE result wrappers for older sleep base checks."""

import re


PATTERN = re.compile(
    r'HibernateCycle::recordResult\("(?:sleep_returned|wake_pin_low)", '
    r'\[(?:&)?\] \{ (Log\.warn\(.*?\);) \}\);',
    re.DOTALL,
)


def sleep_current(text):
    normalized, count = PATTERN.subn(r"\1", text)
    if count != 2:
        raise SystemExit(f"expected two HIBERNATE result wrappers, found {count}")
    return normalized


if __name__ == "__main__":
    sample = (
        'HibernateCycle::recordResult("sleep_returned", [&] { Log.warn("a", 1); });\n'
        'HibernateCycle::recordResult("wake_pin_low", [] { Log.warn("b"); });\n'
    )
    assert sleep_current(sample) == 'Log.warn("a", 1);\nLog.warn("b");\n'
    print("hibernate_result_base_delta: ok")
