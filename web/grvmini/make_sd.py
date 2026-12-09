#!/usr/bin/env python3
"""La carte SD de la version web (web/grvmini/sd/, embarquée par build.sh) : des samples ORIGINAUX, joués par le synthé lui-même.

    python3 web/grvmini/make_sd.py

Le runner HWV2 (simulator/build_hwv2/grvep_sim --test) joue les pads de DRUMS (ses modèles METAL et MACHINE), des notes de quelques instruments de FM1,
des boucles à 120 BPM, et enregistre chaque son (`wav`) ; ce script les passe en mono, coupe le silence, normalise à -1 dBFS et les range :
SAMPLES/PERCUS_METAL, SAMPLES/PERCUS_MACHINE, SAMPLES/NOTES_FM1, SAMPLES/BOUCLES_120BPM, SAMPLES/TEXTURES. Aucun son d'un tiers.
"""
import array, os, re, shutil, subprocess, sys, tempfile, wave

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SIM = os.path.join(ROOT, "simulator", "build_hwv2", "grvep_sim")
OUT = os.path.join(ROOT, "web", "grvmini", "sd", "SAMPLES")
BEAT = 500  # ms, 120 BPM

FM1 = [1, 3, 6, 9, 13, 18, 24, 30, 35, 40, 48, 55, 62, 70, 80, 90, 100, 110]   # instruments (1-based) sampled: a C note held


def script(tmp):
    """The runner's script, and the list (file, kind) of what it records."""
    L, rec = ["seq16", "outboost 0", "knob VOL 0.5916"], []

    def take(name, kind, body):
        path = os.path.join(tmp, f"{len(rec):03d}.wav")
        rec.append((name, kind, path))
        L.append(f"wav start {path}")
        L.extend(body)
        L.append("wav stop")

    L += ["mode DRUMS", "wait 400"]   # (METAL and MACHINE live in DRUMS since 2026-12-09: its first bank, then MACHINE's models on it)
    for folder in ("PERCUS_METAL", "PERCUS_MACHINE"):
        if folder == "PERCUS_MACHINE":
            for i in range(8):
                L += [f"hwpad {2 + i // 4} {i % 4} press", f"drumsmodel {15 + i}"]
            L += ["wait 2000"]
        for i in range(8):
            r, c = 2 + i // 4, i % 4
            take(f"{folder}/{folder.split('_')[1]}_{i + 1:02d}", "hit", [f"hwpad {r} {c} press 60", "wait 1600"])
        # a 2-bar beat on 8ths (pads 1 kick, 2/3 snare-ish, 4-8 hats / colours), recorded 4 bars: the 2nd pass is kept (tails included)
        pat = [0, 4, 3, 4, 1, 4, 3, 5, 0, 4, 0, 4, 1, 6, 3, 7]
        body = []
        for _ in range(2):
            for p in pat:
                body += [f"hwpad {2 + p // 4} {p % 4} down", "wait 40", f"hwpad {2 + p // 4} {p % 4} up", f"wait {BEAT // 2 - 40 - 40}"]
        take(f"BOUCLES_120BPM/{folder.split('_')[1]}_BEAT", "loop", body + ["wait 50"])

    L += ["mode FM1", "wait 400"]
    for n in FM1:
        L.append(f"fm1inst {n}")
        take(f"NOTES_FM1/FM1_{n:03d}", f"fm1 {n}", ["wait 100", "hwpad 3 0 down", "wait 1200", "hwpad 3 0 up", "wait 1500"])
    # a bass riff and a lead line on the keys (in fourths: row 3 the lowest), 2 bars at 120 BPM
    riff = [(3, 0), None, (3, 0), (2, 0), None, (3, 0), (3, 3), (2, 1), (3, 0), None, (3, 0), (2, 0), (3, 2), None, (2, 3), (2, 1)]
    for inst, name in ((1, "FM1_BASSE"), (25, "FM1_LIGNE")):
        body = [f"fm1inst {inst}", "wait 300"]
        for _ in range(2):
            for k in riff:
                if k:
                    body += [f"hwpad {k[0]} {k[1]} down", f"wait {BEAT // 2 - 60}", f"hwpad {k[0]} {k[1]} up", "wait 20"]
                else:
                    body += [f"wait {BEAT // 2 - 40}"]
        take(f"BOUCLES_120BPM/{name}", "loop", body + ["wait 50"])
    # long sounds for GRANU / SLICER: a held chord on a pad, then a slow arpeggio
    take("TEXTURES/NAPPE", "tex", ["fm1inst 7", "wait 200", "hwpad 3 0 down", "hwpad 2 1 down", "hwpad 1 2 down", "wait 5000",
                                   "hwpad 3 0 up", "hwpad 2 1 up", "hwpad 1 2 up", "wait 2500"])
    arp = []
    for i, k in enumerate([(3, 0), (2, 1), (1, 2), (0, 3), (1, 1), (2, 2), (3, 1), (2, 3)] * 2):
        arp += [f"hwpad {k[0]} {k[1]} press 200", "wait 150"]
    take("TEXTURES/ARPEGE", "tex", ["fm1inst 9", "wait 200"] + arp + ["wait 1500"])
    return "\n".join(L) + "\n", rec


def read_mono(path):
    with wave.open(path, "rb") as w:
        ch, sr, n = w.getnchannels(), w.getframerate(), w.getnframes()
        a = array.array("h", w.readframes(n))
    if ch == 2:
        a = array.array("h", [(a[i] + a[i + 1]) // 2 for i in range(0, len(a) - 1, 2)])
    return a, sr


def write_mono(path, a, sr):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with wave.open(path, "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(sr)
        w.writeframes(a.tobytes())


def process(a, sr, kind):
    thr = 30
    first = next((i for i, v in enumerate(a) if abs(v) > thr), 0)
    if kind == "loop":
        # the 2-bar pattern played twice: keep the 2nd pass (the 1st one's tails in it, as a loop has), 2 bars long
        bar2 = 8 * BEAT * sr // 1000
        start = first + bar2
        a = a[start:start + bar2] if len(a) >= start + bar2 else a[first:first + bar2]
    else:
        last = max((i for i in range(len(a) - 1, -1, -1) if abs(a[i]) > thr), default=len(a) - 1)
        a = a[max(0, first - 32):last + 1]
        fade = min(len(a), sr // 50)   # 20 ms
        for i in range(fade):
            a[len(a) - fade + i] = int(a[len(a) - fade + i] * (1 - i / fade))
    peak = max((abs(v) for v in a), default=0)
    if peak < 300:   # (an instrument that plays nothing on a held key: an arpeggiator waiting for the clock...)
        return array.array("h")
    if peak:
        g = 0.891 * 32767 / peak
        a = array.array("h", [max(-32767, min(32767, int(v * g))) for v in a])
    return a


def main():
    if not os.path.exists(SIM):
        sys.exit("simulator/build_hwv2/grvep_sim manque : cd simulator && ./build.sh hwv2")
    tmp = tempfile.mkdtemp(prefix="grvsd_")
    try:
        txt, rec = script(tmp)
        sp = os.path.join(tmp, "make_sd.txt")
        open(sp, "w").write(txt)
        env = dict(os.environ, GRVEP_SD_ROOT=os.path.join(tmp, "card"))
        os.makedirs(env["GRVEP_SD_ROOT"])
        r = subprocess.run([SIM, "--test", sp], env=env, capture_output=True, text=True)
        names = dict(re.findall(r"fm1inst (\d+) = (.+)", r.stdout))
        if os.path.exists(OUT):
            shutil.rmtree(OUT)
        n = 0
        for name, kind, path in rec:
            if not os.path.exists(path):
                print("manque", name, file=sys.stderr); continue
            a, sr = read_mono(path)
            if kind.startswith("fm1"):
                inst = kind.split()[1]
                nm = re.sub(r"[^A-Z0-9]+", "_", names.get(inst, "").upper()).strip("_")
                if nm:
                    name = f"{name}_{nm}"
            a = process(a, sr, kind.split()[0])
            if len(a) < sr // 50:
                print("silence ?", name, file=sys.stderr); continue
            write_mono(os.path.join(OUT, name + ".wav"), a, sr); n += 1
        size = sum(os.path.getsize(os.path.join(d, f)) for d, _, fs in os.walk(OUT) for f in fs)
        print(f"{n} samples dans {os.path.relpath(OUT, ROOT)} ({size / 1e6:.1f} Mo)")
        if r.returncode:
            print(r.stdout[-2000:], file=sys.stderr)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
