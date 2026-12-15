#!/usr/bin/env bash
#
# mayhem/test.sh — run Celestia's own doctest suites (test/unit, test/integration), built by
# mayhem/build.sh in build-tests/ with the project's normal flags. The suites assert known values
# (date/astro conversions, tokenizer/parser output, stellar classes, CMOD binary<->ASCII round
# trips, 3DS loading of test/data/icosphere.3ds, .cel command parsing, ...). Counts come from
# doctest's "[doctest] test cases:" summary line; a runner with no summary counts as failed.
set -uo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${MAYHEM_JOBS:=$(nproc)}"
cd "$SRC"

emit_ctrf() {
  local tool="$1" passed="$2" failed="$3" skipped="${4:-0}" pending="${5:-0}" other="${6:-0}"
  local tests=$(( passed + failed + skipped + pending + other ))
  cat > "${CTRF_REPORT:-$SRC/ctrf-report.json}" <<JSON
{
  "results": {
    "tool": { "name": "$tool" },
    "summary": {
      "tests": $tests,
      "passed": $passed,
      "failed": $failed,
      "pending": $pending,
      "skipped": $skipped,
      "other": $other
    }
  }
}
JSON
  printf 'CTRF {"results":{"tool":{"name":"%s"},"summary":{"tests":%d,"passed":%d,"failed":%d,"pending":%d,"skipped":%d,"other":%d}}}\n' \
    "$tool" "$tests" "$passed" "$failed" "$pending" "$skipped" "$other"
  [ "$failed" -eq 0 ]
}

passed=0; failed=0; skipped=0
for t in unit integration; do
  dir="$SRC/build-tests/test/$t"
  bin="$dir/$t"
  if [ ! -x "$bin" ]; then
    echo "missing test runner $bin (mayhem/build.sh should have built it)" >&2
    failed=$((failed + 1)); continue
  fi
  out=$(cd "$dir" && "$bin" --no-colors=true 2>&1); rc=$?
  echo "$out" | tail -n 5
  line=$(echo "$out" | grep -E '^\[doctest\] test cases:' | tail -n 1)
  if [ -z "$line" ]; then
    echo "$t: no doctest summary (rc=$rc)" >&2
    failed=$((failed + 1)); continue
  fi
  p=$(echo "$line" | sed -E 's/.*\|[[:space:]]*([0-9]+) passed.*/\1/')
  f=$(echo "$line" | sed -E 's/.*\|[[:space:]]*([0-9]+) failed.*/\1/')
  s=$(echo "$line" | sed -E 's/.*\|[[:space:]]*([0-9]+) skipped.*/\1/')
  case "$s" in ''|*[!0-9]*) s=0 ;; esac
  passed=$((passed + p)); failed=$((failed + f)); skipped=$((skipped + s))
  if [ "$rc" -ne 0 ] && [ "$f" -eq 0 ]; then
    echo "$t: exited $rc with no failed test case" >&2
    failed=$((failed + 1))
  fi
done

emit_ctrf "doctest" "$passed" "$failed" "$skipped"
