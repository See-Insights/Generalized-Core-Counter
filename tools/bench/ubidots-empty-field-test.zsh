#!/bin/zsh
# ubidots-empty-field-test.zsh
# Question it answers (WO-2026-12-15-001, bench item 4): when GCC leaves
# "dailyoccupancy" out of a report, the Particle webhook template still sends
# "dailyoccupancy": "" to Ubidots. What does Ubidots do with that?
#
# Safe by default: without --apply it only reads (checks the token and shows
# what it would send). With --apply it posts two small reports to a TEST
# device only (never a customer device) and reads the values back.

set -euo pipefail

API="https://business.api.ubidots.com/api/v1.6"
LABEL="gcc-empty-field-test"
TOKEN_REF=""
APPLY=0

usage() {
  cat <<'EOF'
Usage:
  ubidots-empty-field-test.zsh --token-ref op://VAULT/ITEM/FIELD [--label NAME] [--apply]

  --token-ref   1Password reference to your Ubidots token (read with `op read`).
  --label       Ubidots test-device label (default: gcc-empty-field-test).
                Ubidots creates it on the first post. Never use a real device.
  --apply       Actually post. Without it the script only reads.
  -h, --help    This help.

Run `eval $(op signin)` first if 1Password asks.

What --apply sends (to the test device, with ?timestamp= empty like the webhook):
  Post A: {"occupancy":"1","dailyoccupancy":"","battery":"80.00"}   <- the case in question
  Post B: {"occupancy":"0","battery":"80.00"}                       <- field absent, for comparison
Then it reads back the last value of each variable.

Afterwards, delete the test device in Ubidots (Devices -> gcc-empty-field-test -> Delete).
EOF
}

while (( $# )); do
  case "$1" in
    --token-ref) TOKEN_REF="${2:-}"; shift 2 ;;
    --label)     LABEL="${2:-}"; shift 2 ;;
    --apply)     APPLY=1; shift ;;
    -h|--help)   usage; exit 0 ;;
    *) print -u2 "Unknown option: $1"; usage; exit 2 ;;
  esac
done

[[ -n "$TOKEN_REF" ]] || { print -u2 "Missing --token-ref"; usage; exit 2; }
[[ "$LABEL" == *test* ]] || { print -u2 "Refusing: --label must contain 'test' so a real device can't be hit."; exit 2; }

TOKEN="$(op read "$TOKEN_REF")"
[[ -n "$TOKEN" ]] || { print -u2 "Empty token from 1Password."; exit 1; }

req() {  # req METHOD PATH [BODY] -> prints "HTTP <code>" then the body
  local method="$1" endpoint="$2" body="${3:-}"
  local out code
  if [[ -n "$body" ]]; then
    out="$(curl -sS -w '\n%{http_code}' -X "$method" -H "X-Auth-Token: $TOKEN" \
      -H 'Content-Type: application/json' -d "$body" "$API$endpoint")"
  else
    out="$(curl -sS -w '\n%{http_code}' -X "$method" -H "X-Auth-Token: $TOKEN" "$API$endpoint")"
  fi
  code="${out##*$'\n'}"
  print "HTTP $code"
  print -- "${out%$'\n'*}"
}

print "== Read-only check =="
print "Token: read from 1Password (not shown)."
print "Test device '$LABEL':"
req GET "/devices/$LABEL/"
print

POST_A='{"occupancy":"1","dailyoccupancy":"","battery":"80.00"}'
POST_B='{"occupancy":"0","battery":"80.00"}'

if (( ! APPLY )); then
  print "== Would send (run again with --apply) =="
  print "POST $API/devices/$LABEL/?timestamp="
  print "  A: $POST_A"
  print "  B: $POST_B"
  print "A 404 above is fine: Ubidots creates the test device on the first post."
  exit 0
fi

print "== Post A: dailyoccupancy empty =="
req POST "/devices/$LABEL/?timestamp=" "$POST_A"
print
sleep 3
print "== Post B: dailyoccupancy absent =="
req POST "/devices/$LABEL/?timestamp=" "$POST_B"
print
sleep 3

print "== Read back last values =="
for v in occupancy dailyoccupancy battery; do
  print "-- $v"
  req GET "/devices/$LABEL/$v/lv"
done

print
print "How to read it:"
print "  Post A shows 201 for occupancy/battery AND dailyoccupancy has no value -> template is fine as is."
print "  Post A rejected, or dailyoccupancy stored as 0 or empty -> the webhook template needs changing."
print "Then delete the test device in Ubidots."
