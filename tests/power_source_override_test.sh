#!/bin/zsh
set -euo pipefail

repo_root="${0:A:h:h}"
binary="$TMPDIR/power_source_override_test"

clang++ -std=c++17 -Wall -Wextra -pedantic \
  -include "$repo_root/tests/stubs/power_source_override_overrides/FirmwareVersionTest.h" \
  -I"$repo_root/tests/stubs/power_source_override_overrides" -I"$repo_root/src" \
  "$repo_root/tests/power_source_override_test.cpp" \
  "$repo_root/src/power/PowerManager.cpp" \
  "$repo_root/src/cloud/DeviceStatusPublisher.cpp" \
  "$repo_root/tests/stubs/power_source_override_overrides/cloud/CloudTestShim.cpp" \
  -o "$binary"

output="$("$binary")"
print -r -- "$output"
OUTPUT="$output" python3 - <<'PY'
import json
import os

lines = os.environ["OUTPUT"].splitlines()
prefix = "WORST_JSON_AFTER="
line = next(line for line in lines if line.startswith(prefix))
payload = json.loads(line[len(prefix):])
assert payload["hib"] == ["sleep_returned", 1796955111]
assert "firmware" not in payload["startup"]
assert "deviceOS" not in payload["startup"]
print("Worst-case status JSON has hib array and removed startup keys")
after = int(next(line.split("=", 1)[1] for line in lines if line.startswith("WORST_CASE_AFTER=")))
if after >= 896:
    raise SystemExit(f"Worst-case status payload exceeds cap: {after}/896")
PY
