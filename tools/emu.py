#!/usr/bin/env python3
"""Run HWV2's firmware under Espressif's QEMU and play tests/sim scripts on it, when no board is connected (2026-12-27).

The real firmware: the same Xtensa code, FreeRTOS tasks on two cores, heaps and 2 MB of PSRAM (env:hwv2-emu: what QEMU does not emulate
is replaced by emu/emu_hw.cpp: no card, no USB, no codec, the inputs through the test bridge only). What it is good for: does the
firmware boot, does the memory fit, do two tasks race, does a mode crash. What it is not: a clock. QEMU has no cache and no cycle
model: a time measured here (prof, load) compares two builds on one PC, it is never the board's.

    ~/.platformio/penv/bin/pio run -c emu/emu.ini -e hwv2-emu
    ~/.platformio/penv/bin/python tools/emu.py script.txt [...]        # as tools/hw_test.py; --log FILE keeps the serial log
    options: --seconds N (no script: boot, log N seconds)  --qemu PATH  --keep (the flash image of the last run: its NVS)
             --build ENV_DIR (default .pio/build/hwv2-emu)  --verbose

QEMU: https://github.com/espressif/qemu/releases (qemu-xtensa-softmmu-*-x86_64-linux-gnu.tar.xz), unpacked anywhere; its path in --qemu
or $GRV_QEMU. It needs libslirp0 (its folder in $GRV_QEMU_LIBS when it is not installed).
"""
import argparse
import os
import shutil
import socket
import subprocess
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import hw_test  # noqa: E402
import serial  # noqa: E402

FLASH = os.path.join(ROOT, ".pio", "emu_flash.bin")


class EmuBoard(hw_test.Board):
    def __init__(self, port, verbose, logf):
        self.verbose = verbose
        self.s = serial.serial_for_url("socket://127.0.0.1:%d" % port, timeout=0.05)
        self.buf, self.log, self.rate, self.seq, self.t0, self.logf = b"", [], 44100, 0, time.time(), logf

    def _lines(self, timeout):
        for line in super()._lines(timeout):
            if self.logf:
                self.logf.write("%7.2f %s\n" % (time.time() - self.t0, line)); self.logf.flush()
            yield line


def start(qemu, libs, build, keep):
    image = os.path.join(build, "firmware.factory.bin")
    if not os.path.exists(image):
        sys.exit("no %s: ~/.platformio/penv/bin/pio run -c emu/emu.ini -e hwv2-emu" % image)
    if not (keep and os.path.exists(FLASH)):
        shutil.copy(image, FLASH)
        os.truncate(FLASH, 16 * 1024 * 1024)
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0)); port = s.getsockname()[1]
    env = dict(os.environ)
    if libs:
        env["LD_LIBRARY_PATH"] = libs
    p = subprocess.Popen([qemu, "-nographic", "-M", "esp32s3", "-m", "2M", "-drive", "file=%s,if=mtd,format=raw" % FLASH,
                          "-global", "driver=timer.esp32s3.timg,property=wdt_disable,value=true",
                          "-serial", "tcp:127.0.0.1:%d,server=on,wait=on" % port, "-monitor", "none"],
                         env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return p, port


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scripts", nargs="*")
    ap.add_argument("--qemu", default=os.environ.get("GRV_QEMU", "qemu-system-xtensa"))
    ap.add_argument("--libs", default=os.environ.get("GRV_QEMU_LIBS", ""))
    ap.add_argument("--build", default=os.path.join(ROOT, ".pio", "build", "hwv2-emu"))
    ap.add_argument("--seconds", type=float, default=20.0)
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--log")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()
    p, port = start(a.qemu, a.libs, a.build, a.keep)
    logf = open(a.log, "w") if a.log else None
    fail = 0
    try:
        for _ in range(100):
            try:
                board = EmuBoard(port, a.verbose, logf); break
            except serial.SerialException:
                time.sleep(0.05)
        else:
            sys.exit("QEMU did not open its serial port (--qemu, --libs?)")
        if not a.scripts:
            board.readline_until(lambda l: False, a.seconds)
        else:
            if board.readline_until(lambda l: l.strip() == "Ready", 60.0) is None:
                print("\n".join(board.log[-30:])); sys.exit("the firmware never said Ready")
            runner = hw_test.Runner(board)
            board.hello()
            for s in a.scripts:
                runner.run_script(s)
            board.cmd("end")
            fail = runner.fail
            print("  --   %d ok, %d failed, %d skipped  |  emulated" % (runner.ok, runner.fail, runner.skip))
        for l in board.log:
            if any(k in l for k in ("[BOOT]", "FAILED", "abort()", "Guru", "Backtrace", "panic", "assert", "WDT", "watchdog", "CORRUPT")):
                print("  !!   " + l)
                fail += "Guru" in l or "abort()" in l or "panic" in l
        for l in board.log:
            if any(k in l for k in ("[PSRAM]", "[HEAP]", "arena:", "I2S running", "write reserve")):
                print("  ..   " + l)
        if board.verbose:
            print("\n".join(l for l in board.log if "[AUDIO]" in l))
    finally:
        p.terminate(); p.wait()
        if logf:
            logf.close()
    sys.exit(1 if fail else 0)


if __name__ == "__main__":
    main()
