#!/usr/bin/env python3
"""Play tests/sim scripts on the real board, over its USB serial port, output muted.

The owner (2026-11-22): "fais en sorte de pouvoir tester par toi-même via l'usb le clavier ... un peu comme tester avec
le simulateur, mais directement sur la plateforme hardware" -- "en n'oubliant pas de mute le clavier".

The firmware's side is src/hw_test.cpp (built in by default: -DGRVEP_HW_TEST). Each script line becomes one command,
"T> VERB ARGS", answered by "T< ok [VALUE]" / "T< err WHY". The board mutes its output at the first command and the
measures are taken before the mute; "end" (always sent, even after an error or Ctrl-C) unmutes it, releases the keys the
test held, centres the joystick and stops the transport. 60 s without a command does the same on the board.

Timing lives here: wait / sleep / tap / click / a slow turn are real time on the computer, so a "wait 500" lets the
board run for half a second (the simulator's virtual time is ~50x faster: the same script takes its real duration here).
Script verbs that only make sense in the simulator (sdgen, sdmp3, wav, sdlatency, arenahold) are skipped with a note:
the board's card is the owner's own, never written by a test.

Usage (pyserial: the PlatformIO Python has it):
    ~/.platformio/penv/bin/python tools/hw_test.py tests/sim/52_alea.txt [more.txt ...]
    options: --port /dev/ttyACM1   --reset (reboot the board first: a fresh state, as the simulator's runs)
             --verbose (every command and the board's own log lines)
Exit code 0 only when every expect passed.
"""
import argparse
import glob
import math
import os
import sys
import time

try:
    import serial
except ImportError:
    sys.exit("pyserial missing: run with ~/.platformio/penv/bin/python tools/hw_test.py ...")

SIM_ONLY = {"sdgen", "sdmp3", "wav", "sdlatency", "arenahold", "realtime", "outboost"}   # outboost: the board has its own +10 dB


def find_port():
    # The board's UART bridge (CH343: "USB Single Serial"); the native USB is the MIDI device, no tty.
    for dev in sorted(glob.glob("/dev/ttyACM*") + glob.glob("/dev/ttyUSB*")):
        try:
            with open("/sys/class/tty/%s/device/../product" % os.path.basename(dev)) as f:
                if "Single Serial" in f.read():
                    return dev
        except OSError:
            pass
    ports = sorted(glob.glob("/dev/ttyACM*") + glob.glob("/dev/ttyUSB*"))
    return ports[0] if ports else None


class Board:
    def __init__(self, port, verbose):
        self.verbose = verbose
        self.s = serial.Serial()
        self.s.port, self.s.baudrate, self.s.timeout = port, 115200, 0.05
        self.s.dtr = False
        self.s.rts = False          # opening must not reset the board (RTS is wired to EN)
        self.s.open()
        self.buf = b""
        self.log = []               # the board's own lines ([AUDIO], [SMP] ...)
        self.rate = 44100
        self.seq = 0
        self.t0 = time.time()

    def reset(self):
        self.s.rts = True
        time.sleep(0.15)
        self.s.rts = False
        self.readline_until(lambda l: l.strip() == "Ready", 25.0)
        time.sleep(1.0)

    def _lines(self, timeout):
        end = time.time() + timeout
        while time.time() < end:
            chunk = self.s.read(4096)
            if chunk:
                self.buf += chunk
            while b"\n" in self.buf:
                line, self.buf = self.buf.split(b"\n", 1)
                yield line.decode(errors="replace").rstrip("\r")

    def readline_until(self, pred, timeout):
        for line in self._lines(timeout):
            if pred(line):
                return line
            if not line.startswith("T< "):
                self.log.append(line)
                if self.verbose:
                    print("%6.1f | %s" % (time.time() - self.t0, line))
        return None

    def hello(self):
        # Linux raises DTR / RTS when the port opens, before pyserial can hold them: that often reboots the board.
        # Ask until it answers (a boot takes ~5 s).
        end = time.time() + 30.0
        while time.time() < end:
            try:
                return self.cmd("hello", timeout=1.0)
            except RuntimeError:
                pass
        raise RuntimeError("the board never answered 'hello' (is GRVEP_HW_TEST built in?)")

    def cmd(self, text, timeout=3.0):
        if self.verbose:
            print("%6.1f > %s" % (time.time() - self.t0, text))
        self.seq += 1
        tag = "T< #%d " % self.seq
        self.s.write(("T> #%d %s\n" % (self.seq, text)).encode())
        line = self.readline_until(lambda l: l.startswith(tag), timeout)   # (a late answer to an earlier try: skipped)
        if line is None:
            raise RuntimeError("no answer from the board to '%s'" % text)
        ans = line[len(tag):]
        if ans.startswith("err"):
            raise ValueError(ans[4:])
        return ans[3:].strip() if len(ans) > 2 else ""


def compare(v, op, ref):
    return {">": v > ref, "<": v < ref, ">=": v >= ref, "<=": v <= ref, "==": v == ref, "!=": v != ref}.get(op, False)


def oled_pbm(ans):
    tw_s, hexs = ans.split(" ", 1)
    tw = int(tw_s)
    b = bytes.fromhex(hexs.strip())
    rows = ["P1", "%d 128" % (tw * 8)]
    for y in range(128):
        rows.append("".join("1" if (b[(y // 8) * tw * 8 + x] >> (y & 7)) & 1 else "0" for x in range(tw * 8)))
    return "\n".join(rows) + "\n"


class Runner:
    def __init__(self, board):
        self.b = board
        self.ok = self.fail = self.skip = 0

    def report(self, good, no, text):
        print("  %s l.%-3d %s" % ("ok  " if good else "FAIL", no, text))
        if good:
            self.ok += 1
        else:
            self.fail += 1

    def audio(self):
        f = self.b.cmd("get audio").split()
        sum_sq, diff_sq, peak, jump, clips, up, count = (int(x) for x in f[:7])
        fine = 100.0 * int(f[7]) / count if len(f) > 7 and count else 0.0   # % of samples below 8 bits (the punch crusher)
        rms = math.sqrt(sum_sq / count) if count else 0.0
        bright = math.sqrt(diff_sq / sum_sq) if count and sum_sq > 0 else 0.0
        hz = up * self.b.rate / count if count else 0.0
        return {"rms": rms, "peak": peak, "clip": clips, "bright": bright, "hz": hz, "jump": jump, "fine": fine, "_count": count}

    def run_line(self, no, text, script_dir):
        a = text.split()
        c = a[0]
        b = self.b
        if c in SIM_ONLY:
            print("  ~~   l.%-3d %s  (simulateur seulement : ignoré)" % (no, text))
            self.skip += 1
            return
        if c == "print":
            print("  ..   " + text[6:])
        elif c in ("wait", "sleep"):            # the board's log read meanwhile (its timestamps stay right)
            b.readline_until(lambda l: False, float(a[1]) / 1000.0)
        elif c == "tap":
            b.cmd("key %s %s down" % (a[1], a[2]))
            time.sleep((float(a[3]) if len(a) > 3 else 200.0) / 1000.0)
            b.cmd("key %s %s up" % (a[1], a[2]))
        elif c in ("hwpad", "hwfn", "hwbtn"):   # HWV2's controls: a press = down, its time (ms, after it), up
            n = 3 if c == "hwpad" else 2
            head, how = " ".join(a[:n]), a[n]
            hold = float(a[n + 1]) / 1000.0 if len(a) > n + 1 else 0.1
            if how == "press":
                b.cmd(head + " down"); time.sleep(hold); b.cmd(head + " up")
            else:
                b.cmd(head + " " + how)
            time.sleep(0.03)
        elif c == "encpush":
            b.cmd("encpush %s 1" % a[1]); time.sleep(0.08); b.cmd("encpush %s 0" % a[1]); time.sleep(0.08)
        elif c in ("knob", "enc"):
            b.cmd(text); time.sleep(0.03)
        elif c == "click":
            b.cmd("joysw 1"); time.sleep(0.08); b.cmd("joysw 0"); time.sleep(0.08)
        elif c == "turn" and len(a) >= 4:       # spread over MS, 20 ms slices (the pots' speed matters)
            ms = float(a[3]); n = max(1, int(ms / 20))
            for _ in range(n):
                b.cmd("turn %s %g" % (a[1], float(a[2]) / n)); time.sleep(ms / 1000.0 / n)
        elif c == "midiclock":                  # midiclock BPM QUARTERS, 24 ticks a quarter
            per = 60.0 / (float(a[1]) * 24.0); t = time.time()
            for _ in range(int(round(float(a[2]) * 24))):
                b.cmd("midi 0xF8 0 0"); t += per
                time.sleep(max(0.0, t - time.time()))
        elif c == "padleds":                    # the 16 keys' LEDs, raw, rows from the top
            time.sleep(0.05)
            print("  ..   l.%-3d padleds %s" % (no, b.cmd("padleds")))
        elif c == "keyled":
            time.sleep(0.05)
            rgb = int(b.cmd("keyled %s %s" % (a[1], a[2])))
            r, g, bl = (rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255
            white = rgb != 0 and max(r, g, bl) - min(r, g, bl) <= 12
            ok = white if a[3] == "white" else (rgb != 0 and not white) if a[3] == "color" else (rgb != 0) == (a[3] == "on")
            self.report(ok, no, "keyled %s %s %s  (is #%06X)" % (a[1], a[2], a[3], rgb))
        elif c == "keynote":
            n = int(b.cmd(text))
            print("  ..   l.%-3d key %s %s = MIDI %d (%.1f Hz)" % (no, a[1], a[2], n, 440.0 * 2 ** ((n - 69) / 12.0)))
        elif c == "ls":                         # ls PATH (spaces as '|'): the board's card, never written
            n0 = len(b.log)
            total = b.cmd(text, timeout=20.0)
            for l in b.log[n0:]:
                if l.startswith("T~ "):
                    print("       " + l[3:])
            b.log[n0:] = [l for l in b.log[n0:] if not l.startswith("T~ ")]
            print("  ..   l.%-3d %s: %s entries" % (no, a[1], total))
        elif c in ("hcreport", "nvsstat", "sdcat"):     # (sdcat PATH: a text file of the card, read only) HP's speaker report, from the board's flash (read only: nothing played)
            n0 = len(b.log)
            b.cmd(text, timeout=10.0)
            for l in b.log[n0:]:
                if l.startswith("T~ "):
                    print("       " + l[3:])
            b.log[n0:] = [l for l in b.log[n0:] if not l.startswith("T~ ")]
        elif c == "rate":                       # rate 16000|44100|0: the audio's rate live (ECO); the measures follow it
            r = b.cmd(text, timeout=10.0)
            try:
                b.rate = int(r)
            except ValueError:
                pass
        elif c == "pulses":                     # pulses PIN: the intervals between a pin's edges (us)
            print("  ..   l.%d: pulses %s: %s" % (no, a[1], b.cmd(text, timeout=10.0)))
        elif c == "midisniff":                  # midisniff PIN MS INV: the bytes a pin receives as a 31250-baud UART
            ms = int(a[2]) if len(a) > 2 else 10000
            print("  ..   l.%d: midisniff %s: %s" % (no, " ".join(a[1:]), b.cmd(text, timeout=ms / 1000.0 + 5.0)))
        elif c == "midiprobe":                  # midiprobe MS: the free GPIOs' edges while an instrument plays into the MIDI jack
            ms = int(a[1]) if len(a) > 1 else 10000
            print("  ..   l.%d: midiprobe (pin:rest level/edges): %s" % (no, b.cmd(text, timeout=ms / 1000.0 + 5.0)))
        elif c in ("sdbench", "sdbench2", "sdwbench", "sdfat", "sdfatscan", "sdstable"):    # sdbench PATH: a card read's cost (read only), us per 4 KB read
            print("  ..   l.%d: %s %s: %s" % (no, c, " ".join(a[1:]), b.cmd(text, timeout=60.0)))
        elif c in ("stacks", "cpu", "fesplit", "prof", "mixinfo", "sdfree", "fsize", "sdremount", "sdstatus", "sdpullup", "sdrewrite"):       # board-only reports: stacks' high water (bytes), the mixer's saved gains
            print("  ..   l.%d: %s: %s" % (no, c, b.cmd(text)))
        elif c == "sdprobe":
            print("  ..   l.%d: %s = %s s" % (no, a[1], b.cmd(text)))
        elif c == "show":
            w = self.audio()
            print("  ..   l.%-3d %s  rms=%.0f peak=%d clip=%d bright=%.3f hz=%.1f jump=%d" % (
                no, text[5:], w["rms"], w["peak"], w["clip"], w["bright"], w["hz"], w["jump"]))
        elif c == "oled":
            path = a[2] if a[2].startswith("/") else os.path.join(script_dir, a[2])
            cur = oled_pbm(b.cmd("oled", timeout=5.0))
            if a[1] == "save":
                open(path, "w").write(cur)
            elif not os.path.exists(path):
                print("  ..   l.%-3d oled check %s: no golden (written to %s.board.pbm)" % (no, a[2], path))
                open(path + ".board.pbm", "w").write(cur)
            else:
                ref = open(path).read()
                diff = sum(1 for x, y in zip(cur, ref) if x != y) + abs(len(cur) - len(ref))
                if diff:
                    open(path + ".board.pbm", "w").write(cur)
                self.report(diff == 0, no, "oled check %s  (%d pixel(s) differ%s)" % (
                    a[2], diff, ", see .board.pbm" if diff else ""))
        elif c == "expect":
            what, op, ref = a[1], a[2], a[3]
            if what in ("mode", "fxorder"):
                v = b.cmd("get " + what)
                good = (op == "==") == (v.lower() == ref.lower())    # (an empty FX order: "-" on both sides)
                self.report(good, no, "%s %s %s  (is %s)" % (what, op, ref, v))
                return
            if what in ("rms", "peak", "clip", "bright", "hz", "jump", "fine"):
                w = self.audio()
                if not w["_count"]:
                    self.report(False, no, what + ": empty measure window (wait after measure)")
                    return
                v = w[what]
            else:
                v = float(b.cmd("get " + what))
            self.report(compare(v, op, float(ref)), no, "%s %s %s  (is %.4g)" % (what, op, ref, v))
        else:
            b.cmd(text)                         # mode, key, pot, turn, btn, joy, fx, fxparam, measure, menu, midi...

    def run_script(self, path):
        print("== " + path)
        script_dir = os.path.dirname(os.path.abspath(path))
        for no, raw in enumerate(open(path), 1):
            text = raw.split("#", 1)[0].strip()
            if not text:
                continue
            try:
                self.run_line(no, text, script_dir)
            except ValueError as e:
                print("  !!   l.%d: %s -> %s" % (no, text, e))
                self.fail += 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scripts", nargs="+")
    ap.add_argument("--port")
    ap.add_argument("--reset", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    args = ap.parse_args()
    port = args.port or find_port()
    if not port:
        sys.exit("no serial port found (is the board plugged in?)")
    board = Board(port, args.verbose)
    runner = Runner(board)
    t0 = time.time()
    try:
        for path in args.scripts:
            if args.reset:
                board.reset()
            hello = board.hello()               # the first command: the board mutes its output
            if "rate" in hello:
                board.rate = int(hello.split("rate")[1])
            runner.run_script(path)
    except KeyboardInterrupt:
        print("  !!   interrupted")
        runner.fail += 1
    except RuntimeError as e:
        print("  !!   %s" % e)
        runner.fail += 1
    finally:
        try:
            board.cmd("end")
        except Exception:
            board.s.write(b"T> end\n")
        bad = [l for l in board.log if ("[AUDIO]" in l and (" 0 dropouts" not in l or ", 0 late" not in l))
               or l.startswith("[SMP]")]
        for l in bad[:10]:
            print("  ..   board: " + l.strip())
    print("  --   %d ok, %d failed, %d skipped  |  %.1f s on the board" % (runner.ok, runner.fail, runner.skip,
                                                                         time.time() - t0))
    sys.exit(1 if runner.fail else 0)


if __name__ == "__main__":
    main()
