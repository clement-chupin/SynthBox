#!/usr/bin/env python3
"""The GRV-mini drawn in five styles (2026-12-08, the owner: "des .svg de plusieurs styles du synthé et de ses modes : un style 8bit,
épuré, gameboy, année 80 et apple de : modèle 2d du synthé, modèle 3d du synthé, mode SLICER, 303S, FM1 et METAL").

    python3 tools/styles/styles.py            # docs/styles/<style>/{synthe_2d,synthe_3d,mode_slicer,mode_303s,mode_fm1,mode_metal}.svg
    python3 tools/styles/styles.py --png      # + a PNG of each (inkscape) and docs/styles/apercu.png

The board's places are grvanim.py's LAYOUT (the real board). The pixel styles (8bit, gameboy) show the real screens, captured in the
HWV2 simulator (tools/styles/captures.txt) and redrawn in their palette pixel by pixel; the others redraw each mode's screen in vectors
(the same content, their own look). The 3D model is the 2D drawing seen at an angle: an affine view (each control's top drawn through an
SVG matrix, raised by its height) over the extruded sides of the case, the keys and the knobs.
"Gameboy" and "Apple" are looks (a four-green palette; brushed aluminium and glass): no brand, logo or product name is drawn.
"""
import math, os, subprocess, sys, importlib.util

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "docs", "styles")
SIM = os.path.join(ROOT, "simulator", "build_hwv2", "grvep_sim")
_spec = importlib.util.spec_from_file_location("grvanim", os.path.join(ROOT, "tools", "anim", "grvanim.py"))
GA = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(GA)
BW, BH = GA.W, GA.H
BODY, SCREEN, BEZEL, VU, KNOBS, KNOB_ORDER = GA.BODY, GA.SCREEN, GA.BEZEL, GA.VU, GA.KNOBS, GA.KNOB_ORDER
FN, PAD, ENC, PLAY, JOY, BTN = GA.FN, GA.PAD, GA.ENC, GA.PLAY, GA.JOY, GA.BTN
MODES = ["slicer", "303s", "fm1", "metal"]
MODE_INFO = {
    "slicer": ("SLICER", "Un sample coupé sur ses attaques : 8 + 8 inversées ou 16 portions"),
    "303s": ("303S", "Une basse acide : ses 16 notes, accents et glissés"),
    "fm1": ("FM1", "Les instruments des firmwares FM-1 : 131 sons, 4 motifs"),
    "metal": ("METAL", "Percussions FM métalliques : 16 pads, 16 pas"),
}
LIT = {(0, 2): "k1", (1, 2): "k1", (2, 0): "c4", (3, 1): "c6", (2, 3): "k2"}   # the board's keys lit in the models


def esc(t):
    return t.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


# ---------------------------------------------------------------- the pixel font (3 x 5) for the pixel styles' labels
F35 = {
    "A": "010101111101101", "B": "110101110101110", "C": "011100100100011", "D": "110101101101110", "E": "111100110100111",
    "F": "111100110100100", "G": "011100101101011", "H": "101101111101101", "I": "111010010010111", "J": "001001001101010",
    "K": "101101110101101", "L": "100100100100111", "M": "101111111101101", "N": "110101101101101", "O": "010101101101010",
    "P": "110101110100100", "Q": "010101101110011", "R": "110101110101101", "S": "011100010001110", "T": "111010010010010",
    "U": "101101101101111", "V": "101101101101010", "W": "101101111111101", "X": "101101010101101", "Y": "101101010010010",
    "Z": "111001010100111", "0": "111101101101111", "1": "010110010010111", "2": "110001010100111", "3": "110001010001110",
    "4": "101101111001001", "5": "111100110001110", "6": "011100111101111", "7": "111001010010010", "8": "111101111101111",
    "9": "111101111001110", "-": "000000111000000", " ": "000000000000000", "·": "000000010000000", ".": "000000000000010",
    ">": "100010001010100", "<": "001010100010001", "/": "001001010100100", "+": "000010111010000", ":": "000010000010000",
}


def pixtext(x, y, s, px, col, anchor="start"):
    """Text in the 3 x 5 font, each dot a px square; y the top."""
    s = s.upper()
    w = len(s) * 4 * px - px
    if anchor == "middle":
        x -= w / 2
    elif anchor == "end":
        x -= w
    o = []
    for i, ch in enumerate(s):
        g = F35.get(ch, F35[" "])
        for k, b in enumerate(g):
            if b == "1":
                o.append(f'<rect x="{x + (i * 4 + k % 3) * px:.1f}" y="{y + (k // 3) * px:.1f}" width="{px}" height="{px}"/>')
    return f'<g fill="{col}">' + "".join(o) + "</g>"


# ---------------------------------------------------------------- the real screens (pixel styles)
def captures():
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "captures")   # (kept: the SVGs remade without the simulator)
    os.makedirs(d, exist_ok=True)
    if all(os.path.exists(os.path.join(d, m + ".ppm")) for m in MODES):
        return d
    src = open(os.path.join(os.path.dirname(__file__), "captures.txt")).read().replace("OUT/", d + "/")
    sp = os.path.join(d, "captures_run.txt")
    open(sp, "w").write(src)
    subprocess.run([SIM, "--test", sp], cwd=d, capture_output=True)
    return d


def read_ppm(path):
    data = open(path, "rb").read()
    parts = data.split(b"\n", 3)
    w, h = map(int, parts[1].split())
    px = parts[3]
    return w, h, [tuple(px[(y * w + x) * 3:(y * w + x) * 3 + 3]) for y in range(h) for x in range(w)]


def pixels_svg(path, x0, y0, scale, mapcol, crisp=True):
    """A captured screen as rects (runs of one colour a row)."""
    w, h, px = read_ppm(path)
    o = [f'<g shape-rendering="{"crispEdges" if crisp else "auto"}">']
    for y in range(h):
        x = 0
        while x < w:
            c = mapcol(px[y * w + x])
            e = x + 1
            while e < w and mapcol(px[y * w + e]) == c:
                e += 1
            if c is not None:
                o.append(f'<rect x="{x0 + x * scale:.2f}" y="{y0 + y * scale:.2f}" width="{(e - x) * scale:.2f}" height="{scale:.2f}" fill="{c}"/>')
            x = e
    o.append("</g>")
    return "\n".join(o)


def nearest(pal):
    rgb = [tuple(int(c[i:i + 2], 16) for i in (1, 3, 5)) for c in pal]
    cache = {}
    def f(p):
        if p not in cache:
            k = min(range(len(rgb)), key=lambda i: sum((a - b) ** 2 * wt for a, b, wt in zip(p, rgb[i], (3, 4, 2))))
            cache[p] = pal[k]
        return cache[p]
    return f


def luma4(pal4):   # dark .. light
    def f(p):
        l = 0.3 * p[0] + 0.59 * p[1] + 0.11 * p[2]
        return pal4[0] if l < 40 else pal4[1] if l < 110 else pal4[2] if l < 190 else pal4[3]
    return f


# ---------------------------------------------------------------- the modes' screens in vectors (128 x 160 units)
def wave_pts(x0, y0, w, h, n=8, seed=3):
    """SLICER's kicks: 8 decaying bursts."""
    pts_t, pts_b = [], []
    for i in range(w * 2):
        t = i / (w * 2)
        k = (t * n) % 1.0
        a = math.exp(-k * 7) * (0.55 + 0.45 * math.sin(seed + int(t * n) * 1.7) ** 2)
        osc = abs(math.sin(i * 1.9)) * 0.6 + 0.4
        v = a * osc * h / 2
        pts_t.append((x0 + i / 2, y0 + h / 2 - v))
        pts_b.append((x0 + i / 2, y0 + h / 2 + v))
    return pts_t + pts_b[::-1]


class Scr:
    """A vector screen: the style's colours and shapes for the modes' content (128 x 160 units)."""
    def __init__(self, st):
        self.st = st
        self.o = []

    def col(self, role):
        return self.st.scr[role]

    def rect(self, x, y, w, h, role, fill=True, r=None, width=1.0, op=1.0):
        r = self.st.scr_r if r is None else r
        c = self.col(role)
        if fill:
            self.o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{c}" fill-opacity="{op}"{self.st.scr_glow(role)}/>')
        else:
            self.o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="none" stroke="{c}" stroke-width="{width}" stroke-opacity="{op}"{self.st.scr_glow(role)}/>')

    def text(self, x, y, s, size, role, anchor="start", bold=False):
        fw = ' font-weight="bold"' if bold else ""
        self.o.append(f'<text x="{x}" y="{y}" font-size="{size}" fill="{self.col(role)}" text-anchor="{anchor}"{fw}{self.st.scr_glow(role)}>{esc(s)}</text>')

    def line(self, x1, y1, x2, y2, role, w=0.8, op=1.0):
        self.o.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{self.col(role)}" stroke-width="{w}" stroke-opacity="{op}" stroke-linecap="round"{self.st.scr_glow(role)}/>')

    def poly(self, pts, role, fill=True, w=0.8, op=1.0):
        p = " ".join(f"{x:.1f},{y:.1f}" for x, y in pts)
        if fill:
            self.o.append(f'<polygon points="{p}" fill="{self.col(role)}" fill-opacity="{op}"{self.st.scr_glow(role)}/>')
        else:
            self.o.append(f'<polyline points="{p}" fill="none" stroke="{self.col(role)}" stroke-width="{w}" stroke-opacity="{op}" stroke-linejoin="round"{self.st.scr_glow(role)}/>')

    def bar(self, x, y, w, h, frac, role):
        self.rect(x, y, w, h, "track", r=h / 2 if self.st.scr_r else 0)
        self.rect(x, y, max(h, w * frac), h, role, r=h / 2 if self.st.scr_r else 0)

    def header(self, left, right):
        self.rect(0, 0, 128, 12, "head", r=0)
        self.text(4, 8.6, left, 7, "headtxt", bold=True)
        self.text(124, 8.6, right, 6, "headtxt", anchor="end")

    def strip(self, b1, b2, b3):
        self.line(0, 131, 128, 131, "dim", 0.6)
        self.text(4, 142, "100 BPM", 6.5, "fg")
        self.poly([(46, 136), (46, 144), (52, 140)], "accent")
        for i, (t, r) in enumerate([(b1, "k1"), (b2, "k4"), (b3, "k2")]):
            if t:
                self.text(4 + i * 42, 155, t, 5.5, r)

    def done(self):
        return "\n".join(self.o)


def scr_slicer(g):
    g.header("k8.wav", "AUTO 8")
    g.rect(2, 15, 124, 44, "panel", r=g.st.scr_r)
    cuts = [0.02, 0.14, 0.265, 0.39, 0.515, 0.64, 0.765, 0.89]
    g.rect(2 + cuts[2] * 124, 15, (cuts[3] - cuts[2]) * 124, 44, "sel", op=0.35, r=0)
    g.poly(wave_pts(3, 17, 122, 40), "wave", op=0.9)
    for i, c in enumerate(cuts):
        x = 3 + c * 122
        g.line(x, 16, x, 58, "accent" if i == 2 else "dim", 0.7 if i != 2 else 1.1)
        g.text(x + 1.5, 57, str(i + 1), 5, "accent" if i == 2 else "dim")
    g.text(4, 67, "MANUEL", 5.5, "dim")
    g.text(124, 67, "T3  1.10 s  500 ms", 5.5, "fg", anchor="end")
    for k, (n, v) in enumerate([("DEBUT", "1.099 s"), ("FIN", "1.599 s"), ("VIT", "x1.00"), ("PITCH", "+0")]):
        g.text(4 + (k & 1) * 64, 76 + (k >> 1) * 8, f"K{k + 1} {n} {v}", 5.5, f"k{k + 1}")
    for i, t in enumerate(["PLAY", "FICH", "FX", "OPT."]):
        g.rect(1 + i * 32, 86, 30, 9, "cell", fill=False, width=0.8)
        g.text(16 + i * 32, 92.6, f"F{i + 1} {t}", 5, "fg", anchor="middle")
    for r in range(4):
        for c in range(4):
            s = (r & 1) * 4 + c
            rev = r >= 2
            on = r == 0 and c == 2
            g.rect(1 + c * 32, 97 + r * 8.2, 30, 7.4, "cellon" if on else ("rev" if rev else "fwd"), fill=on, width=0.7)
            g.text(16 + c * 32, 102.6 + r * 8.2, (f"<{s + 1}" if rev else f"{s + 1}>"), 5, "bg" if on else ("rev" if rev else "fwd"), anchor="middle")
    g.strip("B1 1 FOIS", "B2 8+8", "B3 SUIVANT")


def scr_303(g):
    g.header("303S  >  100 BPM", "SAW")
    notes = [0, 0, 12, 0, 3, 0, 7, 12, 0, 5, 0, 3, 10, 0, 7, 15]
    acc = {2, 7, 12}
    sl = {6, 13}
    g.rect(2, 15, 124, 44, "panel")
    for i in range(1, 16):
        g.line(3 + i * 7.6, 16, 3 + i * 7.6, 58, "dim", 0.3, 0.6)
    for i, n in enumerate(notes):
        x = 4 + i * 7.6
        y = 54 - n * 2.4
        g.rect(x, y - 2, 6.2, 3.6, "k2" if i in acc else "accent", r=1 if g.st.scr_r else 0)
        if i in sl and i + 1 < 16:
            g.line(x + 6.2, y, x + 7.6, 54 - notes[i + 1] * 2.4, "k3", 1.2)
    g.rect(4 + 4 * 7.6 - 0.8, 15.5, 7.8, 43, "sel", op=0.25, r=0)
    g.text(4, 67, "ACCENT", 5, "k2")
    g.text(30, 67, "GLISSE", 5, "k3")
    g.text(124, 67, "PAS 5/16", 5, "dim", anchor="end")
    for k, (n, v) in enumerate([("CUTOFF", 0.62), ("RESO", 0.78), ("ENVMOD", 0.45), ("DECAY", 0.3)]):
        cx, cy = 16 + k * 32, 82
        a0, a1 = math.radians(135), math.radians(135 + 270 * v)
        pts = [(cx + 10 * math.cos(math.radians(135 + t * 2.7)), cy + 10 * math.sin(math.radians(135 + t * 2.7))) for t in range(0, 101, 5)]
        g.poly(pts, "track", fill=False, w=2.2)
        pts = [(cx + 10 * math.cos(a0 + (a1 - a0) * t / 20), cy + 10 * math.sin(a0 + (a1 - a0) * t / 20)) for t in range(21)]
        g.poly(pts, f"k{k + 1}", fill=False, w=2.2)
        g.text(cx, cy + 2, f"{int(v * 100)}", 5.5, "fg", anchor="middle")
        g.text(cx, cy + 18, n, 4.6, f"k{k + 1}", anchor="middle")
    g.rect(2, 104, 124, 24, "panel")
    pts = [(3 + i, 116 - 9 * math.sin(i / 3.2) * (1 - (i % 30) / 30.0)) for i in range(122)]
    g.poly(pts, "wave", fill=False, w=0.9)
    g.strip("B1 TOUCH 1/2", "", "")


def scr_fm1(g):
    g.header("FM1  BASS", "6/131")
    g.text(4, 33, "ACID 303", 15, "fg", bold=True)
    g.text(124, 22, "GLIDE", 5.5, "dim", anchor="end")
    g.text(124, 29, "VA", 5.5, "dim", anchor="end")
    for k, (n, v) in enumerate([("CUT", 20), ("RES", 88), ("ENV", 55), ("DCY", 60)]):
        y = 42 + k * 9
        g.text(4, y + 5, f"K{k + 1} {n}", 5.5, f"k{k + 1}")
        g.text(48, y + 5, str(v), 5.5, f"k{k + 1}")
        g.bar(64, y, 60, 5.5, v / 100, f"k{k + 1}")
    g.line(0, 80, 128, 80, "dim", 0.5)
    on = {0, 3, 6, 8, 10, 13}
    for i in range(16):
        x = 3 + i * 7.7
        if i == 0:
            g.rect(x - 1, 84, 7, 7, "accent", fill=False, width=0.9)
        g.rect(x + 0.6, 85.6, 3.8, 3.8, "accent" if i in on else "track", r=0.8 if g.st.scr_r else 0)
    g.line(3, 94, 9, 94, "accent", 0.9)
    g.text(4, 104, "STOP  P1  8 PAS  100 BPM", 5.5, "dim")
    g.text(4, 114, "PAS 1 : -     JOY <> PAS", 5.5, "dim")
    g.strip("B1 <PAT", "B2 PAT>", "B3 SUPPR")


def scr_metal(g):
    g.header("METAL  100", "P1")
    for i, t in enumerate(["PLAY", "REC", "FX", "MOTIF"]):
        g.text(16 + i * 32, 19, t, 4.8, "dim", anchor="middle")
    on = {0, 2, 4, 8, 11, 14}
    for s in range(16):
        x, y = 1 + (s % 8) * 16, 21 + (s // 8) * 14
        g.rect(x, y, 14, 12, "pad0" if s in on else "pad0", fill=s in on, width=0.8)
    names = ["KIC", "RIM", "SNA", "CLA", "SPA", "LOW", "CL.", "FL.", "FED", "MID", "OF.", "LAT", "HAT", "CRA", "HIT", "RID"]
    for p in range(16):
        x, y = (p % 8) * 16, 50 + (p // 8) * 9
        role = f"c{p % 8}"
        g.rect(x + 0.5, y, 15, 8, role, fill=p == 0, width=0.7)
        g.text(x + 8, y + 6, names[p], 4.6, "bg" if p == 0 else role, anchor="middle")
    g.text(3, 79, "1  KICK  KICK", 8, "fg", bold=True)
    g.rect(94, 71, 32, 9, "pad0", r=3 if g.st.scr_r else 0)
    g.text(110, 77.5, "SON", 5.5, "bg", anchor="middle", bold=True)
    for k, (n, v) in enumerate([("TUNE", "-5 DEMI"), ("DECAY", "280 MS"), ("NIVEAU", "100 %"), ("MODELE", "KICK")]):
        g.text(3, 90 + k * 8, f"K{k + 1}  {n}", 5.8, f"k{k + 1}")
        g.text(66, 90 + k * 8, v, 5.8, f"k{k + 1}")
    g.text(124, 124, "JOY <> HAUTEUR   ^v DUREE", 4.6, "dim", anchor="end")
    g.strip("", "B2 PAD1-8", "B3 SON")


SCR = {"slicer": scr_slicer, "303s": scr_303, "fm1": scr_fm1, "metal": scr_metal}


# ---------------------------------------------------------------- the styles
class Style:
    name = title = ""
    pixel = False
    font = "DejaVu Sans, sans-serif"
    scr_r = 1.5
    scr = {}
    bg = "#ffffff"

    def scr_glow(self, role):
        return ""

    def defs(self):
        return ""

    # the controls, drawn at their board places (2D top views); `lit` a key's colour role or None
    def body(self, x, y, w, h, r):
        return ""

    def bezel(self, bx, by, bw, bh, br):
        return f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br}" fill="#111"/>'

    def screen(self, mode, sx, sy, sw, sh):
        if self.pixel:
            d = captures()
            return pixels_svg(os.path.join(d, mode + ".ppm"), sx, sy, sw / 128.0, self.pixmap)
        g = Scr(self)
        SCR[mode](g)
        return (f'<g transform="translate({sx},{sy}) scale({sw / 128.0})" font-family="{self.scr_font}">'
                f'<rect width="128" height="160" fill="{self.scr["bg"]}"/>{g.done()}</g>')

    scr_font = "DejaVu Sans Mono, monospace"

    def key(self, x, y, w, h, lit, fn=None):
        return ""

    def knob(self, name, cx, cy, r, col):
        return ""

    def led(self, cx, cy, col, on):
        return ""

    def encoder(self, cx, cy, r, label):
        return ""

    def button(self, x, y, w, h, label, play=False):
        return ""

    def joystick(self, cx, cy, r):
        return ""

    def label(self, x, y, s, size=8, anchor="middle", role="label"):
        return f'<text x="{x}" y="{y}" font-size="{size}" fill="{self.ink[role]}" text-anchor="{anchor}">{esc(s)}</text>'

    def vu(self, x, y, w, h):
        o = [f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="4" fill="{self.ink["well"]}"/>']
        cols = ["c0", "c1", "c1", "c3", "c3", "c3"]
        for i in range(6):
            o.append(self.led(x + w / 2, y + 12 + i * 16, self.lit_col(cols[i]), i >= 3))
        return "".join(o)

    def logo(self, x, y):
        return f'<text x="{x}" y="{y}" font-size="15" font-weight="bold" letter-spacing="3" fill="{self.ink["logo"]}">GRV·MINI</text>'

    def lit_col(self, role):
        return self.scr.get(role, "#ffffff")

    # 3D: the colours of the sides
    side = "#333333"
    side_dark = "#222222"
    key_side = "#202020"
    knob_side = "#2a2a2a"
    shadow = "#000000"
    pv = (math.radians(30), 0.55)      # the view: rotation, vertical squash


class Epure(Style):
    name, title = "epure", "Épuré"
    font = "Helvetica Neue, Inter, Arial, sans-serif"
    scr_font = "Helvetica Neue, Inter, Arial, sans-serif"
    bg = "#f6f5f2"
    ink = {"label": "#8a8a8a", "well": "#ebeae6", "logo": "#1d1d1d"}
    scr = {"bg": "#fbfbf9", "fg": "#1d1d1d", "dim": "#9a9a9a", "head": "#fbfbf9", "headtxt": "#1d1d1d", "accent": "#ff5a36",
           "panel": "#f0efeb", "wave": "#1d1d1d", "sel": "#ff5a36", "track": "#e4e3df", "cell": "#cfcfcb", "cellon": "#ff5a36",
           "fwd": "#1d1d1d", "rev": "#9a9a9a", "pad0": "#1d1d1d",
           "k1": "#e4572e", "k2": "#d9a400", "k3": "#2a9d5c", "k4": "#2f6fdb",
           "c0": "#e4572e", "c1": "#f08a24", "c2": "#d9a400", "c3": "#7cb518", "c4": "#20a39e", "c5": "#2f6fdb", "c6": "#7b5cd6", "c7": "#d6457a"}
    side, side_dark, key_side, knob_side = "#dcdad4", "#c9c7c0", "#d8d6d0", "#cfcdc6"

    def body(self, x, y, w, h, r):
        return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="#fbfaf7" stroke="#d6d4ce" stroke-width="1"/>'

    def bezel(self, bx, by, bw, bh, br):
        return f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br}" fill="#ffffff" stroke="#d6d4ce"/>'

    def key(self, x, y, w, h, lit, fn=None):
        c = self.scr[lit] if lit else "#ffffff"
        o = f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{min(w, h) * 0.18}" fill="{c}" stroke="{"none" if lit else "#d6d4ce"}"/>'
        if fn:
            o += f'<text x="{x + w / 2}" y="{y + h / 2 + 3.5}" font-size="9" fill="#1d1d1d" text-anchor="middle">{fn}</text>'
        return o

    def knob(self, name, cx, cy, r, col):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="#ffffff" stroke="#cfcdc6"/>'
                f'<line x1="{cx}" y1="{cy - r * 0.35}" x2="{cx}" y2="{cy - r + 3}" stroke="#1d1d1d" stroke-width="1.6" stroke-linecap="round" transform="rotate(-30 {cx} {cy})"/>'
                f'<circle cx="{cx}" cy="{cy + r + 9}" r="2.2" fill="{col}"/>')

    def led(self, cx, cy, col, on):
        return f'<circle cx="{cx}" cy="{cy}" r="3.2" fill="{col if on else "#dcdad4"}"/>'

    def encoder(self, cx, cy, r, label):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r + 3}" fill="#ffffff" stroke="#cfcdc6"/>'
                f'<circle cx="{cx}" cy="{cy}" r="{r - 6}" fill="none" stroke="#e4e3df"/>'
                f'<circle cx="{cx}" cy="{cy - r + 5}" r="1.6" fill="#1d1d1d"/>')

    def button(self, x, y, w, h, label, play=False):
        return (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{h / 2}" fill="{"#1d1d1d" if play else "#ffffff"}" stroke="#cfcdc6"/>'
                f'<text x="{x + w / 2}" y="{y + h / 2 + 3}" font-size="8" fill="{"#ffffff" if play else "#1d1d1d"}" text-anchor="middle">{label}</text>')

    def joystick(self, cx, cy, r):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="#f0efeb" stroke="#d6d4ce"/>'
                f'<circle cx="{cx}" cy="{cy}" r="14" fill="#ffffff" stroke="#cfcdc6"/><circle cx="{cx}" cy="{cy}" r="3" fill="#ff5a36"/>')

    def logo(self, x, y):
        return (f'<text x="{x}" y="{y}" font-size="13" font-weight="300" letter-spacing="6" fill="#1d1d1d">grv mini</text>'
                f'<circle cx="{x + 104}" cy="{y - 4}" r="3" fill="#ff5a36"/>')


class Apple(Style):
    name, title = "apple", "Apple (aluminium et verre)"
    font = "SF Pro Display, -apple-system, Helvetica Neue, Arial, sans-serif"
    scr_font = "SF Pro Text, -apple-system, Helvetica Neue, Arial, sans-serif"
    scr_r = 2.5
    bg = "#e9eaee"
    ink = {"label": "#6e6e73", "well": "#1c1c1e", "logo": "#3a3a3c"}
    scr = {"bg": "#000000", "fg": "#f5f5f7", "dim": "#8e8e93", "head": "#1c1c1e", "headtxt": "#f5f5f7", "accent": "#0a84ff",
           "panel": "#1c1c1e", "wave": "#0a84ff", "sel": "#0a84ff", "track": "#2c2c2e", "cell": "#3a3a3c", "cellon": "#0a84ff",
           "fwd": "#64d2ff", "rev": "#ff9f0a", "pad0": "#ff9f0a",
           "k1": "#ff375f", "k2": "#ffd60a", "k3": "#30d158", "k4": "#0a84ff",
           "c0": "#ff375f", "c1": "#ff9f0a", "c2": "#ffd60a", "c3": "#30d158", "c4": "#64d2ff", "c5": "#0a84ff", "c6": "#bf5af2", "c7": "#ff2d55"}
    side, side_dark, key_side, knob_side = "#b9bbc1", "#a3a5ab", "#c4c6cc", "#9fa1a7"

    def defs(self):
        return ('<linearGradient id="alu" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#f1f2f4"/><stop offset="1" stop-color="#d4d6da"/></linearGradient>'
                '<linearGradient id="glass" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#ffffff" stop-opacity="0.16"/><stop offset="0.45" stop-color="#ffffff" stop-opacity="0.03"/><stop offset="1" stop-color="#ffffff" stop-opacity="0"/></linearGradient>'
                '<radialGradient id="knob" cx="0.4" cy="0.35" r="0.75"><stop offset="0" stop-color="#fafafa"/><stop offset="0.7" stop-color="#d9dadd"/><stop offset="1" stop-color="#b8babf"/></radialGradient>'
                '<linearGradient id="keyg" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fdfdfd"/><stop offset="1" stop-color="#e6e7ea"/></linearGradient>'
                '<filter id="soft" x="-30%" y="-30%" width="160%" height="170%"><feGaussianBlur in="SourceAlpha" stdDeviation="2.2"/><feOffset dy="2.2"/><feComponentTransfer><feFuncA type="linear" slope="0.22"/></feComponentTransfer><feMerge><feMergeNode/><feMergeNode in="SourceGraphic"/></feMerge></filter>')

    def body(self, x, y, w, h, r):
        return (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r + 8}" fill="url(#alu)" stroke="#c3c5ca" filter="url(#soft)"/>'
                f'<rect x="{x + 1.5}" y="{y + 1.5}" width="{w - 3}" height="{h - 3}" rx="{r + 7}" fill="none" stroke="#ffffff" stroke-opacity="0.7"/>')

    def bezel(self, bx, by, bw, bh, br):
        return f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br + 6}" fill="#0b0b0c" stroke="#9ea0a6" stroke-width="0.8"/>'

    def screen(self, mode, sx, sy, sw, sh):
        return super().screen(mode, sx, sy, sw, sh) + f'<rect x="{sx}" y="{sy}" width="{sw}" height="{sh}" fill="url(#glass)"/>'

    def key(self, x, y, w, h, lit, fn=None):
        o = f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{min(w, h) * 0.24}" fill="url(#keyg)" stroke="#c8cace" filter="url(#soft)"/>'
        if lit:
            o += f'<rect x="{x + 3}" y="{y + h - 6}" width="{w - 6}" height="3" rx="1.5" fill="{self.scr[lit]}"/>'
        if fn:
            o += f'<text x="{x + w / 2}" y="{y + h / 2 + 2}" font-size="8.5" fill="#3a3a3c" text-anchor="middle">{fn}</text>'
        return o

    def knob(self, name, cx, cy, r, col):
        rings = "".join(f'<circle cx="{cx}" cy="{cy}" r="{r * k / 6:.1f}" fill="none" stroke="#ffffff" stroke-opacity="0.25" stroke-width="0.4"/>' for k in range(2, 6))
        return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="url(#knob)" stroke="#a9abb0" filter="url(#soft)"/>{rings}'
                f'<circle cx="{cx}" cy="{cy - r + 4}" r="1.6" fill="#3a3a3c" transform="rotate(-30 {cx} {cy})"/>'
                f'<circle cx="{cx}" cy="{cy + r + 9}" r="2.2" fill="{col}"/>')

    def led(self, cx, cy, col, on):
        return f'<circle cx="{cx}" cy="{cy}" r="3.4" fill="{col if on else "#2c2c2e"}"/>'

    def encoder(self, cx, cy, r, label):
        teeth = "".join(f'<line x1="{cx + (r + 1) * math.cos(k * math.pi / 18):.1f}" y1="{cy + (r + 1) * math.sin(k * math.pi / 18):.1f}" x2="{cx + (r + 3) * math.cos(k * math.pi / 18):.1f}" y2="{cy + (r + 3) * math.sin(k * math.pi / 18):.1f}" stroke="#9ea0a6" stroke-width="0.8"/>' for k in range(36))
        return f'{teeth}<circle cx="{cx}" cy="{cy}" r="{r}" fill="url(#knob)" stroke="#a9abb0" filter="url(#soft)"/>'

    def button(self, x, y, w, h, label, play=False):
        return (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{h / 2}" fill="url(#keyg)" stroke="#c8cace" filter="url(#soft)"/>'
                f'<text x="{x + w / 2}" y="{y + h / 2 + 3}" font-size="8" fill="{"#30d158" if play else "#3a3a3c"}" text-anchor="middle" font-weight="600">{label}</text>')

    def joystick(self, cx, cy, r):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="#1c1c1e" stroke="#9ea0a6"/>'
                f'<circle cx="{cx}" cy="{cy}" r="16" fill="url(#knob)" filter="url(#soft)"/>')

    def logo(self, x, y):
        return f'<text x="{x}" y="{y}" font-size="13" font-weight="500" letter-spacing="1.5" fill="#3a3a3c">grv mini</text>'


class Eighties(Style):
    name, title = "annees80", "Années 80 (synthwave)"
    font = "DejaVu Sans, sans-serif"
    scr_font = "DejaVu Sans Mono, monospace"
    scr_r = 0
    bg = "#12021f"
    ink = {"label": "#ff8bf0", "well": "#0b0015", "logo": "#00f0ff"}
    scr = {"bg": "#07000f", "fg": "#ffe9ff", "dim": "#8a5bb8", "head": "#2a0640", "headtxt": "#ff2bd6", "accent": "#00f0ff",
           "panel": "#12001f", "wave": "#ff2bd6", "sel": "#00f0ff", "track": "#2c0b45", "cell": "#6a2fa0", "cellon": "#00f0ff",
           "fwd": "#00f0ff", "rev": "#ff2bd6", "pad0": "#ffe600",
           "k1": "#ff2bd6", "k2": "#ffe600", "k3": "#39ff88", "k4": "#00f0ff",
           "c0": "#ff2bd6", "c1": "#ff7a2b", "c2": "#ffe600", "c3": "#39ff88", "c4": "#00f0ff", "c5": "#3d7bff", "c6": "#b44bff", "c7": "#ff4f8b"}
    side, side_dark, key_side, knob_side = "#2b0a4a", "#1a0530", "#3a0f63", "#26073f"
    shadow = "#ff2bd6"

    def scr_glow(self, role):
        return ' filter="url(#neon)"' if role in ("accent", "wave", "k1", "k2", "k3", "k4", "headtxt", "fwd", "rev", "sel", "cellon") else ""

    def defs(self):
        return ('<linearGradient id="sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1b0433"/><stop offset="0.6" stop-color="#3b0a5e"/><stop offset="1" stop-color="#7a1167"/></linearGradient>'
                '<linearGradient id="sun" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffe600"/><stop offset="1" stop-color="#ff2bd6"/></linearGradient>'
                '<linearGradient id="chrome" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#e8fbff"/><stop offset="0.48" stop-color="#5fd3ff"/><stop offset="0.52" stop-color="#2a0640"/><stop offset="1" stop-color="#ff8bf0"/></linearGradient>'
                '<filter id="neon" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="1.1" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>'
                '<filter id="neonbig" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="3" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>')

    def body(self, x, y, w, h, r):
        cid = f"bc{int(w)}x{int(h)}"
        o = [f'<clipPath id="{cid}"><rect x="{x}" y="{y}" width="{w}" height="{h}" rx="18"/></clipPath>',
             f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="18" fill="url(#sky)"/>', f'<g clip-path="url(#{cid})">']
        o.append(f'<circle cx="{x + w * 0.62}" cy="{y + h * 0.56}" r="120" fill="url(#sun)" opacity="0.35"/>')
        for k in range(6):
            o.append(f'<rect x="{x}" y="{y + h * 0.56 + k * 14 - 6}" width="{w}" height="{3 + k}" fill="#3b0a5e" opacity="0.6"/>')
        hy = y + h * 0.7
        for k in range(12):
            yy = hy + (k * k) * 1.1
            o.append(f'<line x1="{x}" y1="{yy:.1f}" x2="{x + w}" y2="{yy:.1f}" stroke="#ff2bd6" stroke-opacity="0.35" stroke-width="0.8"/>')
        for k in range(-12, 13):
            o.append(f'<line x1="{x + w / 2 + k * 14:.1f}" y1="{hy}" x2="{x + w / 2 + k * 70:.1f}" y2="{y + h}" stroke="#ff2bd6" stroke-opacity="0.3" stroke-width="0.8"/>')
        o.append("</g>")
        o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="18" fill="none" stroke="#00f0ff" stroke-width="2" filter="url(#neonbig)"/>')
        return "".join(o)

    def bezel(self, bx, by, bw, bh, br):
        return f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="2" fill="#05000a" stroke="#ff2bd6" stroke-width="1.5" filter="url(#neon)"/>'

    def key(self, x, y, w, h, lit, fn=None):
        c = self.scr[lit] if lit else "#00f0ff"
        o = (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="3" fill="{c if lit else "#16022a"}" fill-opacity="{0.85 if lit else 0.9}" '
             f'stroke="{c}" stroke-width="{1.6 if lit else 1}" stroke-opacity="{1 if lit else 0.55}" filter="url(#neon)"/>')
        if fn:
            o += f'<text x="{x + w / 2}" y="{y + h / 2 + 3.5}" font-size="9" font-weight="bold" fill="#ffe600" text-anchor="middle" filter="url(#neon)">{fn}</text>'
        return o

    def knob(self, name, cx, cy, r, col):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r + 3}" fill="none" stroke="{col}" stroke-width="2" filter="url(#neon)"/>'
                f'<circle cx="{cx}" cy="{cy}" r="{r - 1}" fill="#1a0530" stroke="#6a2fa0"/>'
                f'<line x1="{cx}" y1="{cy}" x2="{cx}" y2="{cy - r + 3}" stroke="#ffe9ff" stroke-width="2" stroke-linecap="round" transform="rotate(-30 {cx} {cy})" filter="url(#neon)"/>'
                f'<circle cx="{cx}" cy="{cy + r + 9}" r="2.6" fill="{col}" filter="url(#neon)"/>')

    def led(self, cx, cy, col, on):
        flt = ' filter="url(#neon)"' if on else ""
        return f'<circle cx="{cx}" cy="{cy}" r="3.6" fill="{col if on else "#2c0b45"}"{flt}/>'

    def encoder(self, cx, cy, r, label):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r + 3}" fill="#12001f" stroke="#00f0ff" stroke-width="1.4" filter="url(#neon)"/>'
                f'<circle cx="{cx}" cy="{cy}" r="{r - 4}" fill="#1a0530" stroke="#6a2fa0"/>')

    def button(self, x, y, w, h, label, play=False):
        c = "#39ff88" if play else "#ff2bd6"
        return (f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="3" fill="#16022a" stroke="{c}" stroke-width="1.3" filter="url(#neon)"/>'
                f'<text x="{x + w / 2}" y="{y + h / 2 + 3}" font-size="8" font-weight="bold" fill="{c}" text-anchor="middle" filter="url(#neon)">{label}</text>')

    def joystick(self, cx, cy, r):
        return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="#0b0015" stroke="#b44bff" stroke-width="1.4" filter="url(#neon)"/>'
                f'<circle cx="{cx}" cy="{cy}" r="15" fill="#2a0640" stroke="#00f0ff" stroke-width="1.4" filter="url(#neon)"/>')

    def logo(self, x, y):
        return (f'<text x="{x}" y="{y}" font-size="19" font-weight="bold" font-style="italic" letter-spacing="2" fill="url(#chrome)" stroke="#ff2bd6" stroke-width="0.4">GRV·MINI</text>')


class Pixel(Style):
    """The pixel styles: everything on a grid of U units, outlined, a small palette."""
    pixel = True
    U = 4

    def q(self, v):
        return round(v / self.U) * self.U

    def prect(self, x, y, w, h, fill, outline=None, cut=1):
        """A pixel rectangle, its corners cut by `cut` cells."""
        U = self.U
        x, y, w, h = self.q(x), self.q(y), max(U, self.q(w)), max(U, self.q(h))
        o = []
        if outline:
            o.append(self._cutrect(x - U, y - U, w + 2 * U, h + 2 * U, outline, cut + 1))
        o.append(self._cutrect(x, y, w, h, fill, cut))
        return "".join(o)

    def _cutrect(self, x, y, w, h, fill, cut):
        U = self.U
        if cut <= 0 or w < 4 * U or h < 4 * U:
            return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{fill}"/>'
        c = cut * U
        pts = [(x + c, y), (x + w - c, y), (x + w - c, y + U), (x + w - U, y + U), (x + w - U, y + c), (x + w, y + c), (x + w, y + h - c),
               (x + w - U, y + h - c), (x + w - U, y + h - U), (x + w - c, y + h - U), (x + w - c, y + h), (x + c, y + h), (x + c, y + h - U),
               (x + U, y + h - U), (x + U, y + h - c), (x, y + h - c), (x, y + c), (x + U, y + c), (x + U, y + U), (x + c, y + U)] if cut >= 2 else \
              [(x + U, y), (x + w - U, y), (x + w - U, y + U), (x + w, y + U), (x + w, y + h - U), (x + w - U, y + h - U), (x + w - U, y + h),
               (x + U, y + h), (x + U, y + h - U), (x, y + h - U), (x, y + U), (x + U, y + U)]
        return f'<polygon points="{" ".join(f"{a},{b}" for a, b in pts)}" fill="{fill}"/>'

    def pcircle(self, cx, cy, r, fill, outline=None):
        U = self.U
        o = []
        for rr, col in ([(r + U, outline)] if outline else []) + [(r, fill)]:
            cells = []
            n = int(math.ceil(rr / U))
            for j in range(-n, n):
                yy = (j + 0.5) * U
                if abs(yy) > rr:
                    continue
                half = math.sqrt(max(0.0, rr * rr - yy * yy))
                k = int(round(half / U))
                if k > 0:
                    cells.append(f'<rect x="{self.q(cx) - k * U}" y="{self.q(cy) + j * U}" width="{2 * k * U}" height="{U}" fill="{col}"/>')
            o.append("".join(cells))
        return "".join(o)

    def label(self, x, y, s, size=8, anchor="middle", role="label"):
        px = 2 if size <= 9 else 3
        return pixtext(self.q(x) if anchor != "middle" else x, y - 5 * px + 7, s, px, self.ink[role], anchor)   # (under the LEDs)

    def logo(self, x, y):
        return pixtext(x, y - 15, "GRV·MINI", 3, self.ink["logo"])

    def vu(self, x, y, w, h):
        o = [self.prect(x, y, w, h, self.ink["well"], self.ink["line"], 1)]
        cols = [self.scr["c0"], self.scr["c1"], self.scr["c1"], self.scr["c3"], self.scr["c3"], self.scr["c3"]]
        for i in range(6):
            o.append(self.led(x + w / 2, y + 12 + i * 16, cols[i], i >= 3))
        return "".join(o)


class EightBit(Pixel):
    name, title = "8bit", "8 bits (pixel art)"
    PAL = ["#000000", "#1d2b53", "#7e2553", "#008751", "#ab5236", "#5f574f", "#c2c3c7", "#fff1e8",
           "#ff004d", "#ffa300", "#ffec27", "#00e436", "#29adff", "#83769c", "#ff77a8", "#ffccaa"]
    bg = "#1d2b53"
    ink = {"label": "#c2c3c7", "well": "#000000", "logo": "#ffec27", "line": "#000000"}
    scr = {"c0": "#ff004d", "c1": "#ffa300", "c2": "#ffec27", "c3": "#00e436", "c4": "#29adff", "c5": "#83769c", "c6": "#ff77a8", "c7": "#ffccaa",
           "k1": "#ff004d", "k2": "#ffec27", "k3": "#00e436", "k4": "#29adff"}
    side, side_dark, key_side, knob_side = "#5f574f", "#000000", "#1d2b53", "#5f574f"
    pv = (math.radians(45), 0.5)

    def __init__(self):
        self.pixmap = nearest(self.PAL)

    def body(self, x, y, w, h, r):
        return self.prect(x, y, w, h, "#83769c", "#000000", 3) + self.prect(x + 8, y + 8, w - 16, 8, "#c2c3c7", None, 0)

    def bezel(self, bx, by, bw, bh, br):
        return self.prect(bx, by, bw, bh, "#5f574f", "#000000", 1)

    def key(self, x, y, w, h, lit, fn=None):
        c = self.scr[lit] if lit else "#c2c3c7"
        o = self.prect(x, y, w, h, c, "#000000", 1) + self.prect(x, y + h - 8, w, 8, "#5f574f" if not lit else "#7e2553", None, 1)
        if fn:
            o += pixtext(x + w / 2, y + 6, fn, 2, "#000000", "middle")
        return o

    def knob(self, name, cx, cy, r, col):
        return (self.pcircle(cx, cy, r + 4, col, "#000000") + self.pcircle(cx, cy, r - 2, "#5f574f")
                + f'<rect x="{self.q(cx) - 4}" y="{self.q(cy - r + 2)}" width="4" height="{self.q(r * 0.6)}" fill="#fff1e8"/>'
                + self.pcircle(cx, cy + r + 10, 4, col, "#000000"))

    def led(self, cx, cy, col, on):
        return f'<rect x="{self.q(cx) - 4}" y="{self.q(cy) - 4}" width="8" height="8" fill="{col if on else "#000000"}"/>'

    def encoder(self, cx, cy, r, label):
        return self.pcircle(cx, cy, r + 4, "#5f574f", "#000000") + self.pcircle(cx, cy, r - 4, "#c2c3c7") + f'<rect x="{self.q(cx) - 4}" y="{self.q(cy - r + 4)}" width="4" height="8" fill="#000000"/>'

    def button(self, x, y, w, h, label, play=False):
        return self.prect(x, y, w, h, "#00e436" if play else "#ff004d", "#000000", 1) + pixtext(x + w / 2, y + h / 2 - 5, label, 2, "#000000", "middle")

    def joystick(self, cx, cy, r):
        return self.pcircle(cx, cy, r, "#000000") + self.pcircle(cx, cy, 16, "#ff004d", "#000000") + self.pcircle(cx - 4, cy - 4, 4, "#ff77a8")


class GameBoy(Pixel):
    name, title = "gameboy", "Gameboy (4 verts)"
    G = ["#0f380f", "#306230", "#8bac0f", "#9bbc0f"]
    bg = "#c4cfa1"
    ink = {"label": "#306230", "well": "#0f380f", "logo": "#0f380f", "line": "#0f380f"}
    scr = {"c0": "#0f380f", "c1": "#306230", "c2": "#306230", "c3": "#306230", "c4": "#0f380f", "c5": "#306230", "c6": "#0f380f", "c7": "#306230",
           "k1": "#0f380f", "k2": "#306230", "k3": "#0f380f", "k4": "#306230"}
    side, side_dark, key_side, knob_side = "#8f9a78", "#6b745a", "#306230", "#306230"
    pv = (math.radians(45), 0.5)

    def __init__(self):
        self.pixmap = luma4(self.G)

    def body(self, x, y, w, h, r):
        return (self.prect(x, y, w, h, "#d8dcc8", "#6b745a", 3)
                + self.prect(x + 16, y + h - 52, w - 32, 4, "#b8bca8", None, 0) + self.prect(x + 16, y + h - 44, w - 32, 4, "#b8bca8", None, 0))

    def bezel(self, bx, by, bw, bh, br):
        return self.prect(bx - 8, by - 8, bw + 16, bh + 24, "#6b745a", "#4a5040", 2) + self.prect(bx, by, bw, bh, "#9bbc0f", None, 0)

    def screen(self, mode, sx, sy, sw, sh):
        return f'<rect x="{sx}" y="{sy}" width="{sw}" height="{sh}" fill="#9bbc0f"/>' + super().screen(mode, sx, sy, sw, sh)

    def key(self, x, y, w, h, lit, fn=None):
        c = {"k1": "#8b1a3a", "k2": "#5a2a6a", "c4": "#8b1a3a", "c6": "#5a2a6a"}.get(lit, "#4a5040") if lit else "#6b745a"
        o = self.prect(x, y, w, h, c, "#2a2e24", 2) + self.prect(x + 4, y + 4, w - 12, 4, "#8f9a78" if not lit else "#c04a6a", None, 0)
        if fn:
            o += pixtext(x + w / 2, y + 8, fn, 2, "#d8dcc8", "middle")
        return o

    def knob(self, name, cx, cy, r, col):
        return (self.pcircle(cx, cy, r + 2, "#4a5040", "#2a2e24") + self.pcircle(cx, cy, r - 4, "#6b745a")
                + f'<rect x="{self.q(cx) - 4}" y="{self.q(cy - r + 2)}" width="4" height="{self.q(r * 0.6)}" fill="#d8dcc8"/>'
                + self.pcircle(cx, cy + r + 10, 4, "#306230", "#2a2e24"))

    def led(self, cx, cy, col, on):
        return f'<rect x="{self.q(cx) - 4}" y="{self.q(cy) - 4}" width="8" height="8" fill="{"#c02040" if on else "#4a5040"}"/>'

    def encoder(self, cx, cy, r, label):
        return self.pcircle(cx, cy, r + 4, "#4a5040", "#2a2e24") + self.pcircle(cx, cy, r - 4, "#8f9a78") + f'<rect x="{self.q(cx) - 4}" y="{self.q(cy - r + 4)}" width="4" height="8" fill="#2a2e24"/>'

    def button(self, x, y, w, h, label, play=False):
        return self.prect(x, y, w, h, "#8b1a3a" if play else "#4a5040", "#2a2e24", 2) + pixtext(x + w / 2, y + h / 2 - 5, label, 2, "#d8dcc8", "middle")

    def joystick(self, cx, cy, r):
        # a cross pad's look for the stick's well (no brand)
        U = 4
        o = self.pcircle(cx, cy, r, "#b8bca8", "#8f9a78")
        o += self.prect(cx - 10, cy - 26, 20, 52, "#2a2e24", None, 0) + self.prect(cx - 26, cy - 10, 52, 20, "#2a2e24", None, 0)
        o += self.prect(cx - 6, cy - 6, 12, 12, "#4a5040", None, 0)
        return o


STYLES = [EightBit(), Epure(), GameBoy(), Eighties(), Apple()]


# ---------------------------------------------------------------- the board (2D), as parts (each one drawn at its board place)
def parts(st, mode="fm1"):
    """(name, depth key, height, outline for 3D, svg): the case's top first, then every control."""
    x, y, w, h, r = BODY
    out = [("body", 0, 0, ("rect", x, y, w, h, r), st.body(x, y, w, h, r))]
    bx, by, bw, bh, br = BEZEL
    sx, sy, sw, sh = SCREEN
    out.append(("screen", 1, 2, ("rect", bx, by, bw, bh, br), st.bezel(bx, by, bw, bh, br) + st.screen(mode, sx, sy, sw, sh)))
    vx, vy, vw, vh = VU
    out.append(("vu", 1, 1, ("rect", vx, vy, vw, vh, 4), st.vu(vx, vy, vw, vh) + st.label(vx + vw / 2, vy + vh + 13, "VU", 8)))
    for n in KNOB_ORDER:
        cx, cy, kr, col = KNOBS[n]
        lc = st.scr.get({"VOLUME": "fg", "K1": "k1", "K2": "k2", "K3": "k3", "K4": "k4", "R1": "c4", "R2": "c6", "R3": "c7"}[n], col)
        out.append((n, 2, 12, ("circle", cx, cy, kr), st.knob(n, cx, cy, kr, lc) + st.label(cx, cy + kr + 21, n, 7 if n == "VOLUME" else 8)))
    for e, (cx, cy, er) in enumerate(ENC):
        out.append((f"ENC{e}", 2, 9, ("circle", cx, cy, er + 2), st.encoder(cx, cy, er, "AB"[e]) + st.label(cx, cy + er + 16, f"ENC {'AB'[e]}", 8)))
    out.append(("PLAY", 2, 4, ("rect", *PLAY, 6), st.button(*PLAY, "PLAY", True)))
    for i, b in enumerate(BTN):
        out.append((f"B{i + 1}", 2, 4, ("rect", *b, 6), st.button(*b, f"B{i + 1}")))
    jx, jy, jr = JOY
    out.append(("joy", 2, 14, ("circle", jx, jy, 16), st.joystick(jx, jy, jr)))
    for i, (fx, fy, fw, fh) in enumerate(FN):
        out.append((f"F{i + 1}", 2, 5, ("rect", fx, fy, fw, fh, 6), st.key(fx, fy, fw, fh, None, f"F{i + 1}")))
    for rr in range(4):
        for c in range(4):
            px, py, pw, ph = PAD(rr, c)
            out.append((f"pad{rr}{c}", 2, 6, ("rect", px, py, pw, ph, 7), st.key(px, py, pw, ph, LIT.get((rr, c)))))
    out.append(("logo", 1, 0, None, st.logo(x + 22, y + h - 18)))
    return out


def svg_head(w, h, st, extra_defs=""):
    return (f'<?xml version="1.0" encoding="UTF-8"?>\n'
            f'<!-- GRV-mini, style {st.title} : généré par tools/styles/styles.py (le modifier là). -->\n'
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" font-family="{st.font}">\n'
            f'<defs>{st.defs()}{extra_defs}</defs>\n')


def model_2d(st):
    o = [svg_head(BW, BH, st), f'<rect width="{BW}" height="{BH}" fill="{st.bg}"/>']
    for name, _, _, _, s in parts(st):
        o.append(f'<g id="{name}">{s}</g>')
    o.append("</svg>")
    return "\n".join(o) + "\n"


# ---------------------------------------------------------------- the board seen at an angle (3D)
def model_3d(st):
    t, k = st.pv
    ct, sn = math.cos(t), math.sin(t)
    # the view of the board's centre at the canvas' centre: x' = x cos t - y sin t, y' = k (x sin t + y cos t) - z
    corners = [(BODY[0], BODY[1]), (BODY[0] + BODY[2], BODY[1]), (BODY[0] + BODY[2], BODY[1] + BODY[3]), (BODY[0], BODY[1] + BODY[3])]
    thick = 34
    xs = [x * ct - y * sn for x, y in corners]
    ys = [k * (x * sn + y * ct) for x, y in corners]
    pad = 40
    ox, oy = -min(xs) + pad, -min(ys) + pad + 30
    Wc, Hc = int(max(xs) - min(xs) + 2 * pad), int(max(ys) - min(ys) + thick + 2 * pad + 40)

    def P(x, y, z=0.0):
        return (ox + x * ct - y * sn, oy + k * (x * sn + y * ct) - z)

    def mat(z):
        return f"matrix({ct:.5f},{k * sn:.5f},{-sn:.5f},{k * ct:.5f},{ox:.2f},{oy - z:.2f})"

    def outline(shape, n=28):
        if shape[0] == "circle":
            _, cx, cy, r = shape
            return [(cx + r * math.cos(2 * math.pi * i / n), cy + r * math.sin(2 * math.pi * i / n)) for i in range(n)]
        _, x, y, w, h, r = shape
        r = min(r, w / 2, h / 2)
        pts = []
        for (cx, cy, a0) in [(x + w - r, y + r, -90), (x + w - r, y + h - r, 0), (x + r, y + h - r, 90), (x + r, y + r, 180)]:
            for i in range(5):
                a = math.radians(a0 + i * 22.5)
                pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
        return pts

    def sides(shape, z0, z1, col, col2):
        """The extruded sides of a shape (z0 .. z1), the faces turned to us, shaded by their direction."""
        pts = outline(shape)
        o = []
        quads = []
        for i in range(len(pts)):
            a, b = pts[i], pts[(i + 1) % len(pts)]
            pa, pb = P(*a, z1), P(*b, z1)
            pc, pd = P(*b, z0), P(*a, z0)
            # facing us: the outward normal points down the screen
            nx, ny = b[1] - a[1], -(b[0] - a[0])
            facing = k * (nx * sn + ny * ct)
            if facing <= 0:
                continue
            shade = (nx * ct - ny * sn) / (math.hypot(nx, ny) + 1e-9)
            quads.append(((pa[1] + pb[1]) / 2, pa, pb, pc, pd, shade))
        quads.sort(key=lambda q: q[0])
        for _, pa, pb, pc, pd, shade in quads:
            c = col if shade > -0.2 else col2
            o.append(f'<polygon points="{pa[0]:.1f},{pa[1]:.1f} {pb[0]:.1f},{pb[1]:.1f} {pc[0]:.1f},{pc[1]:.1f} {pd[0]:.1f},{pd[1]:.1f}" fill="{c}" stroke="{c}" stroke-width="0.6"/>')
        return "".join(o)

    o = [svg_head(Wc, Hc, st), f'<rect width="{Wc}" height="{Hc}" fill="{st.bg}"/>']
    if not st.pixel:   # a shadow under the case
        sh = [P(x + 10, y + 16, -thick) for x, y in corners]
        o.append(f'<polygon points="{" ".join(f"{a:.1f},{b:.1f}" for a, b in sh)}" fill="{st.shadow}" fill-opacity="0.18"/>')
    body = ("rect", BODY[0], BODY[1], BODY[2], BODY[3], BODY[4])
    o.append(sides(body, -thick, 0, st.side, st.side_dark))
    ps = parts(st)
    # the case's top, then the controls far to near, each its sides then its top raised
    o.append(f'<g transform="{mat(0)}">{ps[0][4]}</g>')
    rest = ps[1:]
    rest.sort(key=lambda p: (p[1] == 1 and -1 or 0, P(*(p[3][1:3] if p[3] else (0, 0)))[1]))
    for name, _, hgt, shape, s in rest:
        if shape and hgt > 0:
            col = st.knob_side if shape[0] == "circle" else st.key_side
            o.append(sides(shape, 0, hgt, col, st.side_dark))
        o.append(f'<g id="{name}" transform="{mat(hgt)}">{s}</g>')
    o.append(f'<text x="{Wc - 20}" y="{Hc - 16}" font-size="12" fill="{st.ink["label"]}" text-anchor="end">GRV-mini · {esc(st.title)}</text>')
    o.append("</svg>")
    return "\n".join(o) + "\n"


# ---------------------------------------------------------------- a mode's card
def wrap(t, n):
    out, cur = [], ""
    for w in t.split():
        if cur and len(cur) + 1 + len(w) > n:
            out.append(cur); cur = w
        else:
            cur = (cur + " " + w).strip()
    return out + ([cur] if cur else [])


def mode_card(st, mode):
    title, sub = MODE_INFO[mode]
    Wc, Hc = 400, 560
    S = 2.25
    sw, sh = 128 * S, 160 * S
    sx, sy = (Wc - sw) / 2, 96
    o = [svg_head(Wc, Hc, st), f'<rect width="{Wc}" height="{Hc}" fill="{st.bg}"/>']
    if st.pixel:
        o.append(st.prect(sx - 16, sy - 16, sw + 32, sh + 32, st.ink["well"] if st.name == "8bit" else "#6b745a", "#000000" if st.name == "8bit" else "#2a2e24", 2))
        o.append(st.screen(mode, sx, sy, sw, sh))
        o.append(pixtext(Wc / 2, 28, title, 5, st.ink["logo"], "middle"))
        o.append(pixtext(Wc / 2, 64, "GRV-MINI", 2, st.ink["label"], "middle"))
        for i, ln in enumerate(wrap(sub, 44)):
            o.append(f'<text x="{Wc / 2}" y="{sy + sh + 48 + i * 15}" font-family="DejaVu Sans Mono, monospace" font-size="11" fill="{st.ink["label"]}" text-anchor="middle">{esc(ln)}</text>')
    else:
        o.append(st.body(16, 16, Wc - 32, Hc - 32, 18))
        o.append(st.bezel(sx - 10, sy - 10, sw + 20, sh + 20, 8))
        o.append(st.screen(mode, sx, sy, sw, sh))
        tcol = st.ink["logo"]
        flt = ' filter="url(#neon)"' if st.name == "annees80" else ""
        fill = "url(#chrome)" if st.name == "annees80" else tcol
        o.append(f'<text x="{Wc / 2}" y="62" font-size="30" font-weight="bold" letter-spacing="2" fill="{fill}" text-anchor="middle"{flt}>{esc(title)}</text>')
        o.append(f'<text x="{Wc / 2}" y="80" font-size="10" fill="{st.ink["label"]}" text-anchor="middle" letter-spacing="2">GRV-MINI</text>')
        for i, ln in enumerate(wrap(sub, 52)):
            o.append(f'<text x="{Wc / 2}" y="{sy + sh + 40 + i * 15}" font-size="11.5" fill="{st.ink["label"]}" text-anchor="middle">{esc(ln)}</text>')
    o.append("</svg>")
    return "\n".join(o) + "\n"


def main():
    png = "--png" in sys.argv
    files = []
    for st in STYLES:
        d = os.path.join(OUT, st.name)
        os.makedirs(d, exist_ok=True)
        docs = {"synthe_2d.svg": model_2d(st), "synthe_3d.svg": model_3d(st)}
        for m in MODES:
            docs[f"mode_{m}.svg"] = mode_card(st, m)
        for n, txt in docs.items():
            p = os.path.join(d, n)
            open(p, "w").write(txt)
            files.append(p)
    print(len(files), "SVG écrits dans", OUT)
    if png:
        cmds = []
        for p in files:
            cmds += [f"file-open:{p}", "export-type:png", f"export-filename:{p[:-4]}.png", "export-do", "file-close"]
        subprocess.run(["inkscape", "--shell"], input="\n".join(cmds + ["quit"]) + "\n", text=True, capture_output=True)
        print("PNG faits")


if __name__ == "__main__":
    main()
