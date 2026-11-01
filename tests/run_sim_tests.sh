#!/usr/bin/env bash
# Runs every headless simulator test script (tests/sim/*.txt) — see tests/sim/README.md.
#   tests/run_sim_tests.sh             build the simulator, then run all tests
#   tests/run_sim_tests.sh --no-build  run with the existing simulator/build/grvep_sim
#   tests/run_sim_tests.sh 03          only the scripts whose name contains "03"
# Exit code 0 only if every script passed.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SIM="$ROOT/simulator/build/grvep_sim"

BUILD=1
FILTER=""
for a in "$@"; do
    case "$a" in
        --no-build) BUILD=0 ;;
        *) FILTER="$a" ;;
    esac
done

if [ "$BUILD" = 1 ]; then
    (cd "$ROOT/simulator" && ./build.sh > /tmp/grvep_test_build.log 2>&1) || {
        echo "Simulator build FAILED — see /tmp/grvep_test_build.log"; tail -20 /tmp/grvep_test_build.log; exit 2; }
fi
[ -x "$SIM" ] || { echo "No simulator binary at $SIM"; exit 2; }

pass=0; fail=0; failed=()
for t in "$ROOT"/tests/sim/*.txt; do
    name="$(basename "$t")"
    [ -n "$FILTER" ] && [[ "$name" != *"$FILTER"* ]] && continue
    out="$(timeout 300 "$SIM" --test "$t" 2>/dev/null)"
    rc=$?
    # Only the runner's own lines (indented), not the firmware's boot chatter.
    printf '%s\n' "$out" | grep -E '^(== |  )' | grep -vE '^  ok  '
    if [ $rc -eq 0 ]; then pass=$((pass+1)); else fail=$((fail+1)); failed+=("$name (code $rc)"); fi
done

echo
echo "Scripts: $pass passed, $fail failed"
for f in "${failed[@]+"${failed[@]}"}"; do echo "  FAILED: $f"; done
[ $fail -eq 0 ]
