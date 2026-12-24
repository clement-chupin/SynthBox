#!/usr/bin/env python3
"""Fail when the ESP32 firmware's static RAM grows past the recorded budget.

The ESP32-S3's internal DRAM is the project's tightest resource (CLAUDE.md, "RAM is tight
on real hardware"): ~11 KB of heap is left after boot, and both a link failure and a
silent boot-time freeze already came from it. This reads the "RAM: [...] X% (used N bytes
from M bytes)" line that `pio run` prints and compares N with tools/ram_budget.txt.

    pio run -e esp32-s3-devkitc-1 | tee build.log
    python3 tools/check_ram_budget.py build.log            # check
    python3 tools/check_ram_budget.py build.log --update   # accept the new value as baseline

The static figure alone doesn't prove the board boots healthy — after a deliberate
increase, still flash and check the free heap on the board (CLAUDE.md).
"""
import pathlib
import re
import sys

BUDGET = pathlib.Path(__file__).with_name("ram_budget.txt")
# Growth tolerated without touching the baseline: small refactors move a few bytes.
TOLERANCE_BYTES = 512


def read_used(log_text):
    # the last such line: env:hwv2 builds the transfer firmware (env:hwv2-xfer) first, its own "RAM:" line comes before the synth's
    ms = list(re.finditer(r"RAM:\s*\[[^\]]*\]\s*[\d.]+%\s*\(used (\d+) bytes from (\d+) bytes\)", log_text))
    m = ms[-1] if ms else None
    if not m:
        sys.exit("check_ram_budget: no 'RAM: ... (used N bytes from M bytes)' line found in the build log")
    return int(m.group(1)), int(m.group(2))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        sys.exit(__doc__)
    used, total = read_used(pathlib.Path(args[0]).read_text(errors="replace"))
    if "--update" in sys.argv:
        BUDGET.write_text(f"{used}\n")
        print(f"RAM baseline set to {used} bytes ({used * 100 / total:.1f}% of {total})")
        return
    baseline = int(BUDGET.read_text().split()[0])
    delta = used - baseline
    print(f"RAM used {used} bytes ({used * 100 / total:.1f}% of {total}), baseline {baseline}, delta {delta:+d}")
    if delta > TOLERANCE_BYTES:
        sys.exit(f"RAM budget exceeded by {delta} bytes (> {TOLERANCE_BYTES}). If intended, measure the free heap "
                 f"on the board, then run with --update.")


if __name__ == "__main__":
    main()
