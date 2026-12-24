#!/usr/bin/env python3
"""Writes tools/rack_cost/mesure.txt: RACK's modules one by one, with 4 keys held, for the board bridge (tools/hw_test.py; its output
lines "load >= 0 (is X)" after each "show NAME"). Simulator first (CLAUDE.md): tests/sim_hwv2's runner plays it the same way (muted on
the board). tools/rack_cost/parse.py turns the board's output into src/rack_prices.inc. 2026-12-12, the owner: "chaque module coute un
prix qui représente la charge CPU [...] tu devras tester chaque module affin d'approximer leur charge CPU"."""
import sys
KEYS = ["0 1", "1 1", "2 1", "3 1"]   # 4 voices (rackvoices 4)
FX_ROW = ["FL", "SA", "RS", "TR", "EQ", "RG", "PH", "FG", "CP", "GN", "DL", "RV", "CH", "SP", "CB", "ES", "HD", "GL", "ER", "GX", "D0", "TP", "SL", "DK", "CR"]
MODS = ["LF", "EN", "EG", "VL", "RD"]
# The variants (2026-12-12, the owner: "vérifie que les variantes des modules ne coûtent pas trop cher"): code, value index (rack.c's MP_),
# its values, its default (not measured again), per voice (also measured in row 1) or shared only. parse.py keeps the same list.
VARIANTS = [("FL", 0, range(10), 1, True), ("SA", 0, range(10), 1, True), ("RV", 4, range(2), 0, False), ("RV", 5, range(2), 0, False),
            ("CH", 0, range(4), 1, False), ("SP", 0, range(6), 0, False), ("GL", 0, range(3), 0, False), ("GX", 0, range(6), 5, False),
            ("ER", 0, range(3), 1, False), ("DL", 3, range(2), 0, False), ("D0", 3, range(2), 0, False)]
L = []
def chord(name, settle=2300):
    L.append("wait 400")
    for k in KEYS: L.append("key %s down" % k)
    L.append("measure")
    L.append("wait %d" % settle)
    L.append("show " + name)
    L.append("expect load >= 0")
    for k in KEYS: L.append("key %s up" % k)
    L.append("wait 600")
def base(osc=True):
    L.append("rackclear"); L.append("rackvoices 4")
    if osc: L.append("rackadd 0 OC"); L.append("rackval OC 0 3")   # (SawUp: a plain wave)
def run(suffix=""):
    base(False); chord("EMPTY" + suffix)
    base(False); L.append("rackadd 0 GN"); chord("EXCITER_GN" + suffix)
    base(); chord("OC_SAW" + suffix)
    for c in FX_ROW:
        base(); L.append("rackadd 0 %s" % c); chord("ROW1_%s%s" % (c, suffix))
        if c != "RS":                     # (the resonator stays per voice: refused in row M)
            base(); L.append("rackadd 2 %s" % c); chord("ROWM_%s%s" % (c, suffix))
    for c in MODS:
        base(); L.append("rackadd 0 %s" % c); L.append("racklink %s OC 0" % c); chord("MOD_%s%s" % (c, suffix))
    base(False); L.append("racksrc DX"); L.append("rackvoices 4"); chord("SRC_DX" + suffix)
    base(False); L.append("racksrc ST"); L.append("rackvoices 4"); chord("SRC_ST" + suffix)
    base(False); L.append("racksrc FM"); chord("SRC_FM1" + suffix)
    for c, idx, vals, dflt, voice in VARIANTS:
        for v in vals:
            if v == dflt: continue
            rows = (0, 2) if voice else (2,)
            for row in rows:
                base(); L.append("rackadd %d %s" % (row, c)); L.append("rackval %s %d %d" % (c, idx, v))
                chord("VAR_%s_%d_%d_%s%s" % (c, idx, v, "R1" if row == 0 else "RM", suffix))
L += ["realtime on", "mode RACK", "wait 1000"]
if "--eco" in sys.argv:
    L += ["rate 32000", "wait 1500"]
    run("_ECO")
    L += ["rate 0", "wait 1500"]
else:
    L += ["rate 44100", "wait 1500"]   # (the board's own quality may be ECO: rate 0 would measure at 32 kHz)
    run()
    base()
    for w in range(74):
        L.append("rackwave %d" % w); chord("WAVE_%d" % w, 2000)
    L += ["rate 0", "wait 1500"]
open(sys.argv[1], "w").write("\n".join(L) + "\n")
