#!/usr/bin/env python3
"""The GRV-mini (HWV2) presentation videos (2026-12-05, the owner: "créer des animations à partir de ce visuel pour présenter les
différents modes [...] avec l'écran, les touches et les potards, et le son").

    python3 tools/anim/grvanim.py svg                       # docs/hwv2_agencement.svg, from LAYOUT below
    python3 tools/anim/grvanim.py video tools/anim/fm1.txt  # docs/videos/fm1.mp4

The board's drawing is made from one LAYOUT (SVG units): `svg` writes it as docs/hwv2_agencement.svg (each control a <g> named as
in the code), `video` renders the same drawing without its lit parts (inkscape), plays a tests/sim-style script in the HWV2
simulator (simulator/build_hwv2/grvep_sim --test) whose "film DIR FPS" records each frame (the screen, the chain's LEDs, the
knobs, the keys, the buttons, the encoders, the joystick: sim_test.cpp's filmFrame()) and the sound, then draws every frame over
the board (Pillow) and joins them with the sound (ffmpeg). "film note TEXT" in the script = the caption from there on.
"""
import math, os, subprocess, sys, shutil, tempfile
from PIL import Image, ImageDraw, ImageFont, ImageFilter

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SIM = os.path.join(ROOT, "simulator", "build_hwv2", "grvep_sim")
FONT = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
FONT_B = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"

# ---- the board (SVG units; the real places, from the owner's docs/hwv2_agencement.svg of 2026-12-04, aligned) ----
W, H = 560, 520
BODY = (10, 10, 540, 500, 26)
SCREEN = (400, 44, 128, 160)               # the panel (128 x 160 pixels: 1 unit a pixel)
BEZEL = (390, 34, 148, 180, 8)
VU = (28, 44, 14, 104)                     # 6 LEDs, LED 5 at the top .. 10 at the bottom
KNOBS = {                                  # name: (cx, cy, r, colour); the order of the code (VOLUME, K1..K4, R1..R3)
    "VOLUME": (98, 92, 22, "#f2f2f2"),
    "K1": (176, 84, 17, "#ff3355"), "K2": (219, 138, 17, "#ffd21f"), "K3": (262, 84, 17, "#22dd66"), "K4": (305, 138, 17, "#3d7bff"),
    "R1": (418, 266, 15, "#33d6ff"), "R2": (461, 240, 15, "#a855ff"), "R3": (504, 266, 15, "#ff5fb4"),
}
KNOB_ORDER = ["VOLUME", "K1", "K2", "K3", "K4", "R1", "R2", "R3"]
KNOB_LED = [4, 3, 2, 1, 0, 18, 16, 17]
FN = [(163 + i * 53, 226, 48, 26) for i in range(4)]
FN_COL = ["#22dd66", "#ff3355", "#3d7bff", "#ffd21f"]
PAD = lambda r, c: (163 + c * 53, 262 + r * 53, 48, 48)
KEY_LED = [[12, 13, 14, 15], [22, 21, 20, 19], [23, 24, 25, 26], [30, 29, 28, 27], [31, 32, 33, 34]]   # F row, then the 4 x 4
ENC = [(72, 292, 18), (72, 372, 18)]
PLAY = (52, 438, 40, 22)
JOY = (461, 340, 38)
BTN = [(404 + i * 42, 404, 36, 22) for i in range(3)]


def svg(video=False):
    """The drawing. video: without its lit parts (LEDs off, keys dark, the screen black, no knob pointer): the frames draw them."""
    o = []
    a = o.append
    a('<?xml version="1.0" encoding="UTF-8"?>')
    a('<!-- Le GRV-mini (HWV2, 20 touches), d\'après la disposition réelle relevée par le propriétaire (2026-12-04), alignée.')
    a('     Fichier généré par tools/anim/grvanim.py (LAYOUT) : le modifier là, puis "python3 tools/anim/grvanim.py svg".')
    a('     Chaque commande est un groupe <g> nommé comme dans le code ; couleurs des potards = celles de leurs LED et de l\'écran. -->')
    a(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="DejaVu Sans, sans-serif">')
    a('<defs>')
    a('  <linearGradient id="body" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#353848"/><stop offset="1" stop-color="#23252f"/></linearGradient>')
    a('  <radialGradient id="cap" cx="0.4" cy="0.35" r="0.7"><stop offset="0" stop-color="#5a5d6c"/><stop offset="1" stop-color="#2a2c36"/></radialGradient>')
    a('  <linearGradient id="key" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#3c3f50"/><stop offset="1" stop-color="#2d2f3c"/></linearGradient>')
    a('  <filter id="shadow" x="-20%" y="-20%" width="140%" height="150%"><feGaussianBlur in="SourceAlpha" stdDeviation="1.8"/><feOffset dy="2" result="b"/><feComponentTransfer><feFuncA type="linear" slope="0.45"/></feComponentTransfer><feMerge><feMergeNode/><feMergeNode in="SourceGraphic"/></feMerge></filter>')
    a('</defs>')
    x, y, w, h, r = BODY
    a(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="url(#body)" stroke="#4a4d5e" stroke-width="1.5" id="boitier"/>')
    a(f'<rect x="{x + 6}" y="{y + 6}" width="{w - 12}" height="{h - 12}" rx="{r - 5}" fill="none" stroke="#ffffff" stroke-opacity="0.04"/>')
    # the screen
    bx, by, bw, bh, br = BEZEL
    sx, sy, sw, sh = SCREEN
    a('<g id="ecran">')
    a(f'  <rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br}" fill="#101116" stroke="#555a6a" filter="url(#shadow)"/>')
    a(f'  <rect x="{sx}" y="{sy}" width="{sw}" height="{sh}" fill="#000000"/>')
    if not video:
        a(f'  <text x="{sx + sw / 2}" y="{sy + 76}" fill="#44d8ff" font-size="11" text-anchor="middle">ÉCRAN</text>')
        a(f'  <text x="{sx + sw / 2}" y="{sy + 90}" fill="#44d8ff" font-size="8" text-anchor="middle">128 × 160 couleur</text>')
        a(f'  <line x1="{sx}" y1="{sy + 136}" x2="{sx + sw}" y2="{sy + 136}" stroke="#333"/>')
        a(f'  <text x="{sx + sw / 2}" y="{sy + 150}" fill="#8c8c9c" font-size="7" text-anchor="middle">bande d\'état</text>')
    a('</g>')
    # the VU meter
    vx, vy, vw, vh = VU
    vu_cols = ["#ff3355", "#ff8a1f", "#ff8a1f", "#22dd66", "#22dd66", "#22dd66"]
    a('<g id="vumetre">')
    a(f'  <rect x="{vx}" y="{vy}" width="{vw}" height="{vh}" rx="4" fill="#111217" stroke="#4a4d5e"/>')
    for i in range(6):
        a(f'  <circle cx="{vx + vw / 2}" cy="{vy + 12 + i * 16}" r="4.5" fill="{"#1d1e25" if video else vu_cols[i]}"/>')
    a(f'  <text x="{vx + vw / 2}" y="{vy + vh + 13}" fill="#8c8c9c" font-size="8" text-anchor="middle">VU</text>')
    a('</g>')
    # the knobs: a ring in its colour, the cap, its LED under it
    for name in KNOB_ORDER:
        cx, cy, kr, col = KNOBS[name]
        a(f'<g id="{name}">')
        a(f'  <circle cx="{cx}" cy="{cy}" r="{kr + 3}" fill="none" stroke="{col}" stroke-width="3" stroke-opacity="{0.35 if video else 0.9}"/>')
        a(f'  <circle cx="{cx}" cy="{cy}" r="{kr}" fill="url(#cap)" filter="url(#shadow)"/>')
        if not video:
            a(f'  <line x1="{cx}" y1="{cy}" x2="{cx}" y2="{cy - kr + 3}" stroke="#ffffff" stroke-width="2" stroke-linecap="round"/>')
        a(f'  <circle cx="{cx}" cy="{cy + kr + 9}" r="3" fill="{"#1d1e25" if video else col}"/>')
        a(f'  <text x="{cx}" y="{cy + kr + 21}" fill="#9a9db0" font-size="{7 if name == "VOLUME" else 8}" text-anchor="middle">{name}</text>')
        a('</g>')
    # the encoders
    for e, (cx, cy, er) in enumerate(ENC):
        nm = "AB"[e]
        a(f'<g id="encodeur_{nm}">')
        a(f'  <circle cx="{cx}" cy="{cy}" r="{er + 4}" fill="#1a1b22" stroke="#4a4d5e"/>')
        for k in range(16):
            t = k * math.pi / 8
            a(f'  <line x1="{cx + (er + 1) * math.cos(t):.1f}" y1="{cy + (er + 1) * math.sin(t):.1f}" x2="{cx + (er + 3.5) * math.cos(t):.1f}" y2="{cy + (er + 3.5) * math.sin(t):.1f}" stroke="#5a5d6c"/>')
        a(f'  <circle cx="{cx}" cy="{cy}" r="{er - 2}" fill="url(#cap)" filter="url(#shadow)"/>')
        if not video:
            a(f'  <circle cx="{cx}" cy="{cy - er + 6}" r="2" fill="#dddddd"/>')
        a(f'  <text x="{cx}" y="{cy + er + 16}" fill="#9a9db0" font-size="8" text-anchor="middle">ENC {nm}</text>')
        a('</g>')
    # PLAY, B1-B3
    def button(id_, box, label, col="#3a3d4c", text="#d0d2dc"):
        bx, by, bw, bh = box
        a(f'<g id="{id_}"><rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="6" fill="{col}" stroke="#5a5d6c" filter="url(#shadow)"/>')
        a(f'  <text x="{bx + bw / 2}" y="{by + bh / 2 + 3.5}" fill="{text}" font-size="9" font-weight="bold" text-anchor="middle">{label}</text></g>')
    button("PLAY", PLAY, "PLAY", "#2a3a30", "#7fe0a0")
    for i, b in enumerate(BTN):
        button(f"B{i + 1}", b, f"B{i + 1}")
    # the joystick
    jx, jy, jr = JOY
    a('<g id="joystick">')
    a(f'  <circle cx="{jx}" cy="{jy}" r="{jr}" fill="#16171d" stroke="#4a4d5e" stroke-width="1.5"/>')
    a(f'  <circle cx="{jx}" cy="{jy}" r="{jr - 8}" fill="none" stroke="#2c2e38"/>')
    if not video:
        a(f'  <circle cx="{jx}" cy="{jy}" r="15" fill="url(#cap)" filter="url(#shadow)"/>')
    a('</g>')
    # F1-F4 and the 4 x 4
    a('<g id="rangee_fonctions">')
    for i, (fx, fy, fw, fh) in enumerate(FN):
        a(f'  <rect x="{fx}" y="{fy}" width="{fw}" height="{fh}" rx="6" fill="url(#key)" stroke="{"#4a4d5e" if video else FN_COL[i]}" stroke-width="1.5" filter="url(#shadow)"/>')
        if not video:
            a(f'  <text x="{fx + fw / 2}" y="{fy + fh / 2 + 4}" fill="{FN_COL[i]}" font-size="10" text-anchor="middle">F{i + 1}</text>')
    a('</g>')
    a('<g id="grille_4x4">')
    for r in range(4):
        for c in range(4):
            px, py, pw, ph = PAD(r, c)
            a(f'  <rect x="{px}" y="{py}" width="{pw}" height="{ph}" rx="7" fill="url(#key)" stroke="#555869" stroke-width="1.2" filter="url(#shadow)"/>')
    a('</g>')
    # the name
    a(f'<text x="{x + 22}" y="{y + h - 18}" fill="#c9ccd8" font-size="15" font-weight="bold" letter-spacing="3">GRV·MINI</text>')
    a(f'<text x="{x + w - 22}" y="{y + h - 18}" fill="#6c6f80" font-size="8" text-anchor="end" letter-spacing="1">GrvEP-fusion</text>')
    a('</svg>')
    return "\n".join(o) + "\n"


# ---- the frames ----
def hexrgb(h):
    return tuple(int(h[i:i + 2], 16) for i in (1, 3, 5))


def seen(led):    # the chain shows code (r, g, b) as (g, b, r), dimmed by its brightness: shown x3 (as the simulator's window)
    r, g, b = led
    return tuple(min(255, v * 3) for v in (g, b, r))


def parse(path):
    frames, notes = [], {}
    for line in open(path):
        p = line.split()
        if not p:
            continue
        if p[0] == "N":
            notes[int(p[1])] = " ".join(p[2:])
            continue
        i = p.index("L")
        leds = [tuple(int(v) for v in p[i + 1 + 3 * k: i + 4 + 3 * k]) for k in range(35)]
        k = p.index("K")
        knobs = [int(v) / 1000 for v in p[k + 1: k + 9]]
        q = p.index("P")
        pads, fn, btn = int(p[q + 1]), int(p[q + 2]), int(p[q + 3])
        e = p.index("E")
        enc = [int(p[e + 1]), int(p[e + 2])]
        epush = [int(p[e + 3]), int(p[e + 4])]
        j = p.index("J")
        joy = (int(p[j + 1]) / 1000, int(p[j + 2]) / 1000, int(p[j + 3]))
        frames.append(dict(n=int(p[0]), t=float(p[1]), leds=leds, knobs=knobs, pads=pads, fn=fn, btn=btn, enc=enc, epush=epush, joy=joy))
    return frames, notes


class Painter:
    def __init__(self, base, scale, title):
        self.base, self.S, self.title = base, scale, title
        self.font = ImageFont.truetype(FONT, int(9 * scale))
        self.fcap = ImageFont.truetype(FONT, int(11 * scale))
        self.ftitle = ImageFont.truetype(FONT_B, int(15 * scale))
        self.band = int(46 * scale)

    def s(self, *v):
        return [int(round(x * self.S)) for x in v]

    def glow(self, img, box, col, rad, alpha=170):
        """A soft light around a lit key / LED (its own layer, blurred)."""
        m = int(12 * self.S)   # (the blur's reach: the layer is the box and its margin only)
        x0, y0, x1, y1 = [int(v) for v in box]
        lay = Image.new("RGBA", (x1 - x0 + 2 * m, y1 - y0 + 2 * m), (0, 0, 0, 0))
        ImageDraw.Draw(lay).rounded_rectangle((m, m, m + x1 - x0, m + y1 - y0), radius=rad, fill=col + (alpha,))
        lay = lay.filter(ImageFilter.GaussianBlur(4 * self.S))
        img.alpha_composite(lay, (x0 - m, y0 - m))

    def frame(self, f, screen, caption):
        S = self.S
        img = Image.new("RGBA", (self.base.width, self.base.height + self.band), (14, 15, 20, 255))
        img.alpha_composite(self.base, (0, self.band))
        d = ImageDraw.Draw(img)
        oy = self.band
        P = lambda x, y: (int(round(x * S)), int(round(y * S)) + oy)
        # the title band: the mode and the caption
        d.text((int(18 * S), int(8 * S)), self.title, font=self.ftitle, fill=(235, 236, 242))
        if caption:
            d.text((int(18 * S), int(27 * S)), caption, font=self.fcap, fill=(150, 200, 235))
        # the screen
        sx, sy, sw, sh = SCREEN
        img.paste(screen.resize((int(sw * S), int(sh * S)), Image.NEAREST), P(sx, sy))
        # the keys: their LED's colour (a little light always, so a key never vanishes), held: pressed in, a white edge
        def key(box, led, held, rad):
            x, y, w, h = box
            c = seen(f["leds"][led])
            lit = sum(c) > 30
            fill = tuple(int(28 + v * 0.85) for v in c)
            x0, y0 = P(x, y)
            x1, y1 = P(x + w, y + h)
            if held:
                x0 += S; y0 += S; x1 -= S; y1 -= S
                fill = tuple(int(v * 0.8) for v in fill)
            if lit:
                self.glow(img, (x0, y0, x1, y1), c, int(rad * S), 120)
            d2 = ImageDraw.Draw(img)
            d2.rounded_rectangle((x0, y0, x1, y1), radius=int(rad * S), fill=fill,
                                 outline=(255, 255, 255) if held else (95, 98, 115), width=max(1, int(S * (1.6 if held else 1))))
            return d2
        for i, b in enumerate(FN):
            d2 = key(b, KEY_LED[0][i], f["fn"] >> i & 1, 6)
            d2.text((P(b[0] + 4, b[1] + 3)), f"F{i + 1}", font=self.font, fill=(20, 20, 24) if sum(seen(f["leds"][KEY_LED[0][i]])) > 200 else (200, 200, 210))
        for r in range(4):
            for c in range(4):
                key(PAD(r, c), KEY_LED[1 + r][c], f["pads"] >> (r * 4 + c) & 1, 7)
        d = ImageDraw.Draw(img)
        # the VU meter
        vx, vy, vw, vh = VU
        for i in range(6):
            c = seen(f["leds"][5 + i])
            cx, cy = P(vx + vw / 2, vy + 12 + i * 16)
            if sum(c) > 30:
                self.glow(img, (cx - 5 * S, cy - 5 * S, cx + 5 * S, cy + 5 * S), c, int(5 * S), 200)
                d = ImageDraw.Draw(img)
            d.ellipse((cx - 4.5 * S, cy - 4.5 * S, cx + 4.5 * S, cy + 4.5 * S), fill=tuple(int(29 + v * 0.88) for v in c))
        # the knobs: the pointer where the knob sits (-135..+135 degrees), the LED under it
        for k, name in enumerate(KNOB_ORDER):
            cx, cy, kr, col = KNOBS[name]
            a = math.radians(-135 + 270 * f["knobs"][k]) - math.pi / 2
            x0, y0 = P(cx, cy)
            x1, y1 = P(cx + (kr - 3) * math.cos(a), cy + (kr - 3) * math.sin(a))
            d.line((x0 + (x1 - x0) * 0.25, y0 + (y1 - y0) * 0.25, x1, y1), fill=(255, 255, 255), width=int(2.2 * S))
            c = seen(f["leds"][KNOB_LED[k]])
            lx, ly = P(cx, cy + kr + 9)
            if sum(c) > 30:
                self.glow(img, (lx - 4 * S, ly - 4 * S, lx + 4 * S, ly + 4 * S), c, int(4 * S), 230)
                d = ImageDraw.Draw(img)
            d.ellipse((lx - 3 * S, ly - 3 * S, lx + 3 * S, ly + 3 * S), fill=tuple(int(29 + v * 0.88) for v in c))
        # the encoders: their mark turned a detent at a time (16 a turn), pushed: lit
        for e, (cx, cy, er) in enumerate(ENC):
            a = f["enc"][e] * 2 * math.pi / 16 - math.pi / 2
            x0, y0 = P(cx + (er - 6) * math.cos(a), cy + (er - 6) * math.sin(a))
            col = (255, 220, 90) if f["epush"][e] else (225, 225, 225)
            if f["epush"][e]:
                c0 = P(cx - er + 2, cy - er + 2); c1 = P(cx + er - 2, cy + er - 2)
                d.ellipse((c0[0], c0[1], c1[0], c1[1]), outline=(255, 220, 90), width=int(2 * S))
            d.ellipse((x0 - 2.2 * S, y0 - 2.2 * S, x0 + 2.2 * S, y0 + 2.2 * S), fill=col)
        # PLAY, B1-B3 held
        for i, b in enumerate([PLAY] + BTN):
            if f["btn"] >> i & 1:
                x0, y0 = P(b[0], b[1]); x1, y1 = P(b[0] + b[2], b[1] + b[3])
                d.rounded_rectangle((x0, y0, x1, y1), radius=int(6 * S), outline=(255, 255, 255), width=int(2 * S))
        # the joystick's cap where it is pushed
        jx, jy, jr = JOY
        x, y, click = f["joy"]
        cx, cy = P(jx + x * (jr - 16), jy - y * (jr - 16))
        d.ellipse((cx - 16 * S, cy - 16 * S, cx + 16 * S, cy + 16 * S), fill=(70, 72, 86) if not click else (120, 110, 60), outline=(120, 123, 140), width=int(S))
        d.ellipse((cx - 9 * S, cy - 9 * S, cx + 9 * S, cy + 9 * S), fill=(88, 91, 106))
        return img.convert("RGB")


_PT = _TMP = None
def _paint(job):
    f, cap = job
    scr = Image.open(os.path.join(_TMP, "film", f"s{f['n']:05d}.ppm")).convert("RGB")
    _PT.frame(f, scr, cap).save(os.path.join(_TMP, "out", f"f{f['n']:05d}.png"), compress_level=1)


def video(script, out=None, scale=2, fps=30):
    name = os.path.splitext(os.path.basename(script))[0]
    out = out or os.path.join(ROOT, "docs", "videos", name + ".mp4")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="grvanim_")
    try:
        # the script, its "film" pointed at our folder
        src = open(script).read().replace("@FILM", os.path.join(tmp, "film")).replace("@FPS", str(fps))
        # (the runner reads "sdcopy SRC DST"'s SRC from the script's folder: the copy below sits elsewhere)
        sdir = os.path.dirname(os.path.abspath(script))
        src = "\n".join("sdcopy " + os.path.normpath(os.path.join(sdir, l.split()[1])) + " " + " ".join(l.split()[2:])
                        if l.startswith("sdcopy ") and len(l.split()) >= 3 and not os.path.isabs(l.split()[1]) else l for l in src.splitlines()) + "\n"
        title = next((l[8:].strip() for l in src.splitlines() if l.startswith("# TITRE ")), name.upper())
        sp = os.path.join(tmp, "script.txt")
        open(sp, "w").write(src)
        env = dict(os.environ, GRVEP_SD_ROOT=os.path.join(tmp, "sd"))
        os.makedirs(env["GRVEP_SD_ROOT"])
        r = subprocess.run([SIM, "--test", sp], cwd=os.path.dirname(os.path.abspath(script)), env=env, capture_output=True, text=True)
        bad = [l for l in r.stdout.splitlines() if l.strip().startswith(("FAIL", "!!"))]
        if bad:
            print("\n".join(bad))
        # the board without its lit parts
        sv = os.path.join(tmp, "base.svg")
        open(sv, "w").write(svg(video=True))
        bp = os.path.join(tmp, "base.png")
        subprocess.run(["inkscape", sv, "--export-type=png", f"--export-filename={bp}", f"--export-width={W * scale}"], check=True, capture_output=True)
        base = Image.open(bp).convert("RGBA")
        frames, notes = parse(os.path.join(tmp, "film", "frames.txt"))
        global _PT, _TMP
        _PT, _TMP = Painter(base, scale, title), tmp
        cap = ""
        os.makedirs(os.path.join(tmp, "out"))
        jobs = []
        for f in frames:
            cap = notes.get(f["n"], cap)
            jobs.append((f, cap))
        import multiprocessing
        with multiprocessing.get_context("fork").Pool() as pool:   # (the frames drawn on every core)
            pool.map(_paint, jobs, chunksize=8)
        subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-framerate", str(fps), "-i", os.path.join(tmp, "out", "f%05d.png"),
                        "-i", os.path.join(tmp, "film", "audio.wav"), "-c:v", "libx264", "-pix_fmt", "yuv420p", "-crf", "18",
                        "-vf", "pad=ceil(iw/2)*2:ceil(ih/2)*2", "-af", "loudnorm=I=-16:TP=-1.5:LRA=11", "-ar", "44100", "-c:a", "aac", "-b:a", "192k", "-shortest", out], check=True)
        print(f"{out}: {len(frames)} frames, {len(frames) / fps:.1f} s")
    finally:
        if os.environ.get("GRVANIM_KEEP"):
            print("kept:", tmp)
        else:
            shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    if len(sys.argv) >= 2 and sys.argv[1] == "svg":
        p = os.path.join(ROOT, "docs", "hwv2_agencement.svg")
        open(p, "w").write(svg())
        print(p)
    elif len(sys.argv) >= 3 and sys.argv[1] == "video":
        video(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
    else:
        print(__doc__)
