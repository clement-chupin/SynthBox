#!/usr/bin/env python3
"""The GRV-mini (HWV2) presentation videos (2026-12-05, the owner: "créer des animations à partir de ce visuel pour présenter les
différents modes [...] avec l'écran, les touches et les potards, et le son").

    python3 tools/anim/grvanim.py svg                       # docs/hwv2_agencement.svg, from LAYOUT below
    python3 tools/anim/grvanim.py video tools/anim/fm1.txt  # docs/videos/fm1.mp4
    python3 tools/anim/grvanim.py habillage                 # tools/anim/habillage/: the elements' SVGs (the missing ones)
    python3 tools/anim/grvanim.py video tools/anim/fm1.txt --habillage DIR   # with another skin
    python3 tools/anim/grvanim.py simpack                   # simulator/skin/: the simulator's skin (same drawing, interactive)

The board's drawing is made from one LAYOUT (SVG units): `svg` writes it as docs/hwv2_agencement.svg (each control a <g> named as
in the code), `video` renders the same drawing without its lit parts (inkscape), plays a tests/sim-style script in the HWV2
simulator (simulator/build_hwv2/grvep_sim --test) whose "film DIR FPS" records each frame (the screen, the chain's LEDs, the
knobs, the keys, the buttons, the encoders, the joystick: sim_test.cpp's filmFrame()) and the sound, then draws every frame over
the board (Pillow) and joins them with the sound (ffmpeg). "film note TEXT" in the script = the caption from there on.
The board in the videos is the skin's SVGs (tools/anim/habillage/, 2026-12-08: one file an element, their places in planche.svg's
"reperes"; see its LISEZMOI.txt), the owner's to redraw.
"""
import math, os, re, subprocess, sys, shutil, tempfile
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


# ---- the skin ("habillage", 2026-12-08, the owner: "je veux que grvanim.py se base sur un maximum de .svg dans un dossier à côté, afin
# que je puisse customiser ces .svg afin de personnaliser ces animations") ----
# tools/anim/habillage/ holds one SVG per element; `python3 tools/anim/grvanim.py habillage [DIR]` writes the default ones (never over
# an existing file), `video SCRIPT --habillage DIR` films with another folder. In each element, {COULEUR} is the control's colour
# (a knob's ring, an F key's letter) and {NOM} its name; a "lumiere" element is drawn in white and tinted with the LED's colour of
# the frame; a "aiguille" / "repere" points up and is turned. Every element is stretched to its control's box (preserveAspectRatio
# "none"). The places: planche.svg's hidden group "reperes" (a rect or a circle a control, id "pos_NAME"), moved in Inkscape.
HAB_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "habillage")

_DEFS = ('<defs><linearGradient id="key" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#3c3f50"/><stop offset="1" stop-color="#2d2f3c"/></linearGradient>'
         '<radialGradient id="cap" cx="0.4" cy="0.35" r="0.7"><stop offset="0" stop-color="#5a5d6c"/><stop offset="1" stop-color="#2a2c36"/></radialGradient></defs>')


def _el(w, h, body, note):
    return (f'<?xml version="1.0" encoding="UTF-8"?>\n<!-- {note} -->\n'
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" preserveAspectRatio="none" '
            f'font-family="DejaVu Sans, sans-serif">\n{_DEFS}\n{body}\n</svg>\n')


def _reperes():
    """The places, as planche.svg's hidden group (LAYOUT's values)."""
    o = ['<g id="reperes" style="display:none">']
    sx, sy, sw, sh = SCREEN
    o.append(f'  <rect id="pos_ecran" x="{sx}" y="{sy}" width="{sw}" height="{sh}"/>')
    vx, vy, vw, vh = VU
    for i in range(6):
        o.append(f'  <circle id="pos_vu_{i}" cx="{vx + vw / 2}" cy="{vy + 12 + i * 16}" r="4.5"/>')
    for n in KNOB_ORDER:
        cx, cy, kr, _ = KNOBS[n]
        o.append(f'  <circle id="pos_{n}" cx="{cx}" cy="{cy}" r="{kr + 3}"/>')
        o.append(f'  <circle id="pos_led_{n}" cx="{cx}" cy="{cy + kr + 9}" r="3"/>')
    for i, (x, y, w, h) in enumerate(FN):
        o.append(f'  <rect id="pos_F{i + 1}" x="{x}" y="{y}" width="{w}" height="{h}"/>')
    for r in range(4):
        for c in range(4):
            x, y, w, h = PAD(r, c)
            o.append(f'  <rect id="pos_pad_{r}_{c}" x="{x}" y="{y}" width="{w}" height="{h}"/>')
    for e, (cx, cy, er) in enumerate(ENC):
        o.append(f'  <circle id="pos_ENC_{"AB"[e]}" cx="{cx}" cy="{cy}" r="{er + 4}"/>')
    for n, (x, y, w, h) in [("PLAY", PLAY)] + [(f"B{i + 1}", b) for i, b in enumerate(BTN)]:
        o.append(f'  <rect id="pos_{n}" x="{x}" y="{y}" width="{w}" height="{h}"/>')
    jx, jy, jr = JOY
    o.append(f'  <circle id="pos_joystick" cx="{jx}" cy="{jy}" r="{jr}"/>')
    o.append('</g>')
    return "\n".join(o)


def habillage_defaut():
    """The default elements (name -> SVG text): the drawing of svg(), cut into its parts."""
    x, y, w, h, r = BODY
    bx, by, bw, bh, br = BEZEL
    sx, sy, sw, sh = SCREEN
    vx, vy, vw, vh = VU
    pl = [f'<?xml version="1.0" encoding="UTF-8"?>\n<!-- La planche : le boîtier et ce qui ne bouge jamais (les commandes sont les autres fichiers).',
          '     Les emplacements des commandes : le groupe caché "reperes" (Objets > afficher "reperes", déplacer, recacher). -->',
          f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="DejaVu Sans, sans-serif">',
          '<defs><linearGradient id="body" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#353848"/><stop offset="1" stop-color="#23252f"/></linearGradient></defs>',
          f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="url(#body)" stroke="#4a4d5e" stroke-width="1.5"/>',
          f'<rect x="{x + 6}" y="{y + 6}" width="{w - 12}" height="{h - 12}" rx="{r - 5}" fill="none" stroke="#ffffff" stroke-opacity="0.04"/>',
          f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br}" fill="#101116" stroke="#555a6a"/>',
          f'<rect x="{sx}" y="{sy}" width="{sw}" height="{sh}" fill="#000000"/>',
          f'<rect x="{vx}" y="{vy}" width="{vw}" height="{vh}" rx="4" fill="#111217" stroke="#4a4d5e"/>',
          f'<text x="{vx + vw / 2}" y="{vy + vh + 13}" fill="#8c8c9c" font-size="8" text-anchor="middle">VU</text>']
    for n in KNOB_ORDER:
        cx, cy, kr, _ = KNOBS[n]
        pl.append(f'<text x="{cx}" y="{cy + kr + 21}" fill="#9a9db0" font-size="{7 if n == "VOLUME" else 8}" text-anchor="middle">{n}</text>')
    for e, (cx, cy, er) in enumerate(ENC):
        pl.append(f'<text x="{cx}" y="{cy + er + 16}" fill="#9a9db0" font-size="8" text-anchor="middle">ENC {"AB"[e]}</text>')
    pl.append(f'<text x="{x + 22}" y="{y + h - 18}" fill="#c9ccd8" font-size="15" font-weight="bold" letter-spacing="3">GRV·MINI</text>')
    pl.append(f'<text x="{x + w - 22}" y="{y + h - 18}" fill="#6c6f80" font-size="8" text-anchor="end" letter-spacing="1">GrvEP-fusion</text>')
    pl.append(_reperes())
    pl.append('</svg>')
    E = {"planche.svg": "\n".join(pl) + "\n"}
    E["touche.svg"] = _el(48, 48, '<rect x="1" y="1" width="46" height="46" rx="7" fill="url(#key)" stroke="#555869" stroke-width="1.2"/>',
                          "Une touche de la grille, éteinte (48 x 48).")
    E["touche_lumiere.svg"] = _el(48, 48, '<rect x="1" y="1" width="46" height="46" rx="7" fill="#ffffff"/>'
                                  '<rect x="5" y="4" width="38" height="12" rx="5" fill="#ffffff" fill-opacity="0.35"/>',
                                  "Sa lumière : dessinée en blanc, teintée de la couleur de sa LED (le blanc = la couleur pleine).")
    E["touche_appuyee.svg"] = _el(48, 48, '<rect x="2" y="2" width="44" height="44" rx="7" fill="#000000" fill-opacity="0.2" stroke="#ffffff" stroke-width="2"/>',
                                  "Par-dessus une touche tenue.")
    E["fonction.svg"] = _el(48, 26, '<rect x="1" y="1" width="46" height="24" rx="6" fill="url(#key)" stroke="#4a4d5e" stroke-width="1.5"/>',
                            "Une touche F1-F4, éteinte (48 x 26).")
    E["fonction_lumiere.svg"] = _el(48, 26, '<rect x="1" y="1" width="46" height="24" rx="6" fill="#ffffff"/>',
                                    "Sa lumière (teintée de sa LED).")
    E["fonction_texte.svg"] = _el(48, 26, '<text x="6" y="12" fill="#c8c8d2" font-size="9">{NOM}</text>',
                                  "Son nom par-dessus ({NOM} = F1..F4, {COULEUR} = sa couleur).")
    E["fonction_appuyee.svg"] = _el(48, 26, '<rect x="2" y="2" width="44" height="22" rx="6" fill="#000000" fill-opacity="0.2" stroke="#ffffff" stroke-width="2"/>',
                                    "Par-dessus une touche F tenue.")
    E["potard.svg"] = _el(40, 40, '<circle cx="20" cy="20" r="18.5" fill="none" stroke="{COULEUR}" stroke-width="3" stroke-opacity="0.35"/>'
                          '<circle cx="20" cy="20" r="15.5" fill="url(#cap)"/>',
                          "Un potard (son cercle de repère : 40 = le diamètre du bouton + 6) ; {COULEUR} = sa couleur.")
    E["potard_aiguille.svg"] = _el(40, 40, '<line x1="20" y1="16" x2="20" y2="7" stroke="#ffffff" stroke-width="2.2" stroke-linecap="round"/>',
                                   "Son aiguille, vers le haut (tournée de -135 à +135 degrés).")
    E["led.svg"] = _el(10, 10, '<circle cx="5" cy="5" r="4.6" fill="#ffffff"/><circle cx="4" cy="3.6" r="1.4" fill="#ffffff" fill-opacity="0.6"/>',
                       "Une LED (potards, VU-mètre) : en blanc, teintée de sa couleur ; éteinte, presque noire.")
    E["encodeur.svg"] = _el(44, 44, '<circle cx="22" cy="22" r="21.5" fill="#1a1b22" stroke="#4a4d5e"/>'
                            + "".join(f'<line x1="{22 + 18.5 * math.cos(k * math.pi / 8):.1f}" y1="{22 + 18.5 * math.sin(k * math.pi / 8):.1f}" '
                                      f'x2="{22 + 21 * math.cos(k * math.pi / 8):.1f}" y2="{22 + 21 * math.sin(k * math.pi / 8):.1f}" stroke="#5a5d6c"/>' for k in range(16))
                            + '<circle cx="22" cy="22" r="15.5" fill="url(#cap)"/>',
                            "Un encodeur (son cercle de repère : 44).")
    E["encodeur_repere.svg"] = _el(44, 44, '<circle cx="22" cy="10" r="2.2" fill="#e1e1e1"/>', "Son repère, en haut (tourné d'un cran sur 16).")
    E["encodeur_pousse.svg"] = _el(44, 44, '<circle cx="22" cy="22" r="17" fill="none" stroke="#ffdc5a" stroke-width="2"/><circle cx="22" cy="10" r="2.2" fill="#ffdc5a"/>',
                                   "Par-dessus un encodeur poussé.")
    E["bouton.svg"] = _el(40, 22, '<rect x="1" y="1" width="38" height="20" rx="6" fill="#3a3d4c" stroke="#5a5d6c"/>'
                          '<text x="20" y="14.5" fill="#d0d2dc" font-size="9" font-weight="bold" text-anchor="middle">{NOM}</text>',
                          "Un bouton (B1-B3 ; PLAY : bouton_PLAY.svg s'il existe) ; {NOM} son nom.")
    E["bouton_PLAY.svg"] = _el(40, 22, '<rect x="1" y="1" width="38" height="20" rx="6" fill="#2a3a30" stroke="#5a5d6c"/>'
                               '<text x="20" y="14.5" fill="#7fe0a0" font-size="9" font-weight="bold" text-anchor="middle">PLAY</text>',
                               "Le bouton PLAY.")
    E["bouton_appuye.svg"] = _el(40, 22, '<rect x="1.5" y="1.5" width="37" height="19" rx="6" fill="none" stroke="#ffffff" stroke-width="2"/>',
                                 "Par-dessus un bouton tenu.")
    E["joystick_socle.svg"] = _el(76, 76, '<circle cx="38" cy="38" r="37" fill="#16171d" stroke="#4a4d5e" stroke-width="1.5"/>'
                                  '<circle cx="38" cy="38" r="30" fill="none" stroke="#2c2e38"/>',
                                  "Le socle du joystick (son cercle de repère).")
    E["joystick.svg"] = _el(32, 32, '<circle cx="16" cy="16" r="15.5" fill="#464856" stroke="#787b8c"/><circle cx="16" cy="16" r="9" fill="#585b6a"/>',
                            "Son chapeau (32 x 32), déplacé avec le joystick.")
    E["joystick_clic.svg"] = _el(32, 32, '<circle cx="16" cy="16" r="15.5" fill="#786e3c" stroke="#787b8c"/><circle cx="16" cy="16" r="9" fill="#585b6a"/>',
                                 "Son chapeau cliqué.")
    E["bandeau.svg"] = _el(560, 46, '<rect width="560" height="46" fill="#0e0f14"/>',
                           "Le bandeau du titre, au-dessus de la planche (560 x 46) ; le titre et la légende y sont écrits.")
    return E


def habillage_ecrire(d, force=False):
    os.makedirs(d, exist_ok=True)
    n = 0
    for name, txt in habillage_defaut().items():
        p = os.path.join(d, name)
        if force or not os.path.exists(p):
            open(p, "w").write(txt)
            n += 1
    readme = os.path.join(d, "LISEZMOI.txt")
    if force or not os.path.exists(readme):
        open(readme, "w").write(LISEZMOI)
    return n


LISEZMOI = """L'habillage des vidéos (tools/anim/grvanim.py)
================================================

Chaque fichier .svg dessine une partie du synthé dans les vidéos. Les modifier (Inkscape, un éditeur de texte), puis refaire la
vidéo : python3 tools/anim/grvanim.py video tools/anim/fm1.txt

  planche.svg            le boîtier et tout ce qui ne bouge pas (textes, cadres, fond de l'écran). Son groupe caché "reperes"
                         donne la place de chaque commande (pos_K1, pos_pad_0_0, pos_F1, pos_ENC_A, pos_joystick, pos_ecran...) :
                         le déplacer / redimensionner y déplace la commande dans la vidéo.
  touche*.svg            une touche de la grille : éteinte, sa lumière, tenue
  fonction*.svg          une touche F1-F4 : éteinte, sa lumière, son nom, tenue
  potard.svg             un potard ; potard_aiguille.svg son aiguille (vers le haut, tournée)
  led.svg                une LED (sous les potards, le VU-mètre)
  encodeur*.svg          un encodeur, son repère (vers le haut, tourné), poussé
  bouton*.svg            B1-B3 (bouton_PLAY.svg : PLAY), tenu
  joystick*.svg          le socle, le chapeau, le chapeau cliqué
  bandeau.svg            le bandeau du titre au-dessus

Règles :
  - chaque élément est étiré à la place de sa commande (son repère) ;
  - {COULEUR} est remplacé par la couleur de la commande (le cercle d'un potard), {NOM} par son nom (F1, B2...) ;
  - les "lumiere" et led.svg sont dessinés en BLANC : la vidéo les teinte de la couleur de la LED à chaque image ;
  - un fichier supprimé est refait par défaut avec : python3 tools/anim/grvanim.py habillage
  - un autre habillage : copier le dossier, le modifier, puis : ... video tools/anim/fm1.txt --habillage MON_DOSSIER
"""


def reperes_lire(planche):
    """pos_NAME -> ("rect", x, y, w, h) | ("circle", cx, cy, r), from planche.svg's elements (any group)."""
    import xml.etree.ElementTree as ET
    out = {}
    for el in ET.parse(planche).getroot().iter():
        i = el.get("id") or ""
        if not i.startswith("pos_"):
            continue
        tag = el.tag.split("}")[-1]
        f = lambda k: float(el.get(k, 0))
        if tag == "rect":
            out[i[4:]] = ("rect", f("x"), f("y"), f("width"), f("height"))
        elif tag in ("circle", "ellipse"):
            out[i[4:]] = ("circle", f("cx"), f("cy"), f("r") if tag == "circle" else f("rx"))
    return out


def planche_taille(planche):
    """planche.svg's size in units (its viewBox, else width / height), LAYOUT's W x H when it has none."""
    import xml.etree.ElementTree as ET
    r = ET.parse(planche).getroot()
    vb = (r.get("viewBox") or "").replace(",", " ").split()
    if len(vb) == 4:
        return float(vb[2]), float(vb[3])
    num = lambda v: float(re.match(r"[\d.]+", v).group(0)) if v and re.match(r"[\d.]+", v) else None
    return num(r.get("width")) or W, num(r.get("height")) or H


def box_of(p):   # a place as (x, y, w, h)
    return (p[1], p[2], p[3], p[4]) if p[0] == "rect" else (p[1] - p[3], p[2] - p[3], 2 * p[3], 2 * p[3])


class Habillage:
    """The skin's elements rendered once (Inkscape, one process) at their places' sizes."""
    def __init__(self, d, scale, tmp):
        self.d, self.S = d, scale
        habillage_ecrire(d)   # (a file missing: its default)
        self.pos = {k: v for k, v in _defaults_pos().items()}
        self.pos.update(reperes_lire(os.path.join(d, "planche.svg")))
        self.W, self.H = planche_taille(os.path.join(d, "planche.svg"))   # (a phone's planche is taller than the board's)
        self.tmp = os.path.join(tmp, "hab")
        os.makedirs(self.tmp, exist_ok=True)
        self.img = {}
        self._jobs = []

    def want(self, key, name, w, h, couleur="#ffffff", nom=""):
        """Element `name` at w x h board units, its placeholders filled: rendered by render()."""
        p = os.path.join(self.d, name)
        if not os.path.exists(p):
            return
        src = open(p).read().replace("{COULEUR}", couleur).replace("{NOM}", nom)
        sv = os.path.join(self.tmp, f"{len(self._jobs)}.svg")
        open(sv, "w").write(src)
        self._jobs.append((key, sv, max(1, int(round(w * self.S))), max(1, int(round(h * self.S)))))

    def render(self):
        cmds = []
        for key, sv, w, h in self._jobs:
            cmds += [f"file-open:{sv}", f"export-width:{w}", f"export-height:{h}", f"export-filename:{sv[:-4]}.png", "export-do", "file-close"]
        subprocess.run(["inkscape", "--shell"], input="\n".join(cmds + ["quit"]) + "\n", text=True, capture_output=True)
        for key, sv, w, h in self._jobs:
            png = sv[:-4] + ".png"
            if os.path.exists(png):
                self.img[key] = Image.open(png).convert("RGBA")
        self._jobs = []


def _defaults_pos():
    """LAYOUT's places, for a planche.svg without some of its reperes."""
    import re
    return {m.group(1): (("rect", *map(float, m.group(2, 3, 4, 5))) if m.group(2) else ("circle", *map(float, m.group(6, 7, 8))))
            for m in re.finditer(r'id="pos_([^"]+)"(?: x="([^"]+)" y="([^"]+)" width="([^"]+)" height="([^"]+)"| cx="([^"]+)" cy="([^"]+)" r="([^"]+)")', _reperes())}


def tint(img, rgb, alpha=1.0):
    """A white element in a colour (its alpha scaled)."""
    r, g, b, a = img.split()
    out = Image.merge("RGBA", (r.point(lambda v: v * rgb[0] // 255), g.point(lambda v: v * rgb[1] // 255),
                               b.point(lambda v: v * rgb[2] // 255), a.point(lambda v: int(v * alpha))))
    return out


class Painter:
    """A frame: the board with its static elements (once), then what the frame lights, holds and turns (the skin's elements)."""
    def __init__(self, hab, scale, title, bandeau=True):
        self.h, self.S, self.title = hab, scale, title
        PW, PH = hab.W, hab.H
        self.font = ImageFont.truetype(FONT, int(9 * scale))
        self.fcap = ImageFont.truetype(FONT, int(11 * scale))
        self.ftitle = ImageFont.truetype(FONT_B, int(15 * scale))
        self.band = int(46 * scale) if bandeau else 0
        P = hab.pos
        H_ = hab
        # every element at its place's size
        H_.want("planche", "planche.svg", PW, PH)
        if bandeau:
            H_.want("bandeau", "bandeau.svg", PW, 46)
        for r in range(4):
            for c in range(4):
                b = box_of(P[f"pad_{r}_{c}"])
                for k in ("touche", "touche_lumiere", "touche_appuyee"):
                    H_.want((k, b[2], b[3]), k + ".svg", b[2], b[3])
        for i in range(4):
            b = box_of(P[f"F{i + 1}"])
            for k in ("fonction", "fonction_lumiere", "fonction_appuyee"):
                H_.want((k, b[2], b[3]), k + ".svg", b[2], b[3])
            H_.want(("fonction_texte", i), "fonction_texte.svg", b[2], b[3], FN_COL[i], f"F{i + 1}")
        for n in KNOB_ORDER:
            b = box_of(P[n])
            H_.want(("potard", n), "potard.svg", b[2], b[3], KNOBS[n][3], n)
            H_.want(("aiguille", b[2]), "potard_aiguille.svg", b[2], b[3])
        for n in [f"led_{k}" for k in KNOB_ORDER] + [f"vu_{i}" for i in range(6)]:
            b = box_of(P[n])
            H_.want(("led", b[2]), "led.svg", b[2], b[3])
        for e in "AB":
            b = box_of(P[f"ENC_{e}"])
            for k in ("encodeur", "encodeur_repere", "encodeur_pousse"):
                H_.want((k, b[2]), k + ".svg", b[2], b[3])
        for n in ["PLAY", "B1", "B2", "B3"]:
            b = box_of(P[n])
            nm = "bouton_PLAY.svg" if n == "PLAY" and os.path.exists(os.path.join(hab.d, "bouton_PLAY.svg")) else "bouton.svg"
            H_.want(("bouton", n), nm, b[2], b[3], "#d0d2dc", n)
            H_.want(("bouton_appuye", b[2], b[3]), "bouton_appuye.svg", b[2], b[3])
        b = box_of(P["joystick"])
        self.cap = b[2] * 32 / 76   # (the cap: 32 units on the board's 76-unit socle, in proportion elsewhere)
        H_.want("joystick_socle", "joystick_socle.svg", b[2], b[3])
        H_.want("joystick", "joystick.svg", self.cap, self.cap)
        H_.want("joystick_clic", "joystick_clic.svg", self.cap, self.cap)
        H_.render()
        # the board with what never changes
        img = Image.new("RGBA", (int(round(PW * scale)), int(round(PH * scale)) + self.band), (14, 15, 20, 255))
        if bandeau:
            self._put(img, "bandeau", (0, -46))
        self._put(img, "planche", (0, 0))
        for r in range(4):
            for c in range(4):
                b = box_of(P[f"pad_{r}_{c}"]); self._put(img, ("touche", b[2], b[3]), b)
        for i in range(4):
            b = box_of(P[f"F{i + 1}"]); self._put(img, ("fonction", b[2], b[3]), b)
        for n in KNOB_ORDER:
            self._put(img, ("potard", n), box_of(P[n]))
        for e in "AB":
            b = box_of(P[f"ENC_{e}"]); self._put(img, ("encodeur", b[2]), b)
        for n in ["PLAY", "B1", "B2", "B3"]:
            self._put(img, ("bouton", n), box_of(P[n]))
        self._put(img, "joystick_socle", box_of(P["joystick"]))
        self.base = img

    def P(self, x, y):
        return (int(round(x * self.S)), int(round(y * self.S)) + self.band)

    def _put(self, img, key, box, im=None):
        im = im if im is not None else self.h.img.get(key)
        if im is not None:
            img.alpha_composite(im, self.P(box[0], box[1]))

    def glow(self, img, box, col, rad, alpha=170):
        """A soft light around a lit key / LED (its own layer, blurred)."""
        m = int(12 * self.S)   # (the blur's reach: the layer is the box and its margin only)
        x0, y0, x1, y1 = [int(v) for v in box]
        lay = Image.new("RGBA", (x1 - x0 + 2 * m, y1 - y0 + 2 * m), (0, 0, 0, 0))
        ImageDraw.Draw(lay).rounded_rectangle((m, m, m + x1 - x0, m + y1 - y0), radius=rad, fill=col + (alpha,))
        lay = lay.filter(ImageFilter.GaussianBlur(4 * self.S))
        img.alpha_composite(lay, (max(0, x0 - m), max(0, y0 - m)), (max(0, m - x0), max(0, m - y0)))

    def frame(self, f, screen, caption):
        S, P, Hb = self.S, self.h.pos, self.h.img
        img = self.base.copy()
        d = ImageDraw.Draw(img)
        # the title band: the mode and the caption
        d.text((int(18 * S), int(8 * S)), self.title, font=self.ftitle, fill=(235, 236, 242))
        if caption:
            d.text((int(18 * S), int(27 * S)), caption, font=self.fcap, fill=(150, 200, 235))
        # the screen
        sx, sy, sw, sh = box_of(P["ecran"])
        img.paste(screen.resize((int(round(sw * S)), int(round(sh * S))), Image.NEAREST), self.P(sx, sy))
        # the keys: their LED's light (a little always, so a key never vanishes), held: its overlay
        def key(kind, b, led, held):
            c = seen(f["leds"][led])
            x0, y0 = self.P(b[0], b[1]); x1, y1 = self.P(b[0] + b[2], b[1] + b[3])
            lum = max(c) / 255.0
            if lum > 0.12:
                self.glow(img, (x0, y0, x1, y1), c, int(6 * S), 120)
            li = Hb.get((kind + "_lumiere", b[2], b[3]))
            if li is not None:
                img.alpha_composite(tint(li, c, min(1.0, 0.1 + lum * 1.2)), (x0, y0))
            if held:
                self._put(img, (kind + "_appuyee", b[2], b[3]), b)
        for i in range(4):
            b = box_of(P[f"F{i + 1}"])
            key("fonction", b, KEY_LED[0][i], f["fn"] >> i & 1)
            self._put(img, ("fonction_texte", i), b)
        for r in range(4):
            for c in range(4):
                key("touche", box_of(P[f"pad_{r}_{c}"]), KEY_LED[1 + r][c], f["pads"] >> (r * 4 + c) & 1)
        # the LEDs: the VU meter, under the knobs
        def led(name, idx):
            b = box_of(P[name])
            c = seen(f["leds"][idx])
            cx, cy = self.P(b[0] + b[2] / 2, b[1] + b[3] / 2)
            if sum(c) > 30:
                self.glow(img, (cx - 5 * S, cy - 5 * S, cx + 5 * S, cy + 5 * S), c, int(5 * S), 200)
            im = Hb.get(("led", b[2]))
            if im is not None:
                img.alpha_composite(tint(im, tuple(int(29 + v * 0.88) for v in c)), self.P(b[0], b[1]))
        for i in range(6):
            led(f"vu_{i}", 5 + i)
        # the knobs: the pointer where the knob sits (-135..+135 degrees)
        for k, name in enumerate(KNOB_ORDER):
            b = box_of(P[name])
            im = Hb.get(("aiguille", b[2]))
            if im is not None:
                img.alpha_composite(im.rotate(135 - 270 * f["knobs"][k], resample=Image.BICUBIC), self.P(b[0], b[1]))
            led(f"led_{name}", KNOB_LED[k])
        # the encoders: their mark turned a detent at a time (16 a turn), pushed: their overlay
        for e, nm in enumerate("AB"):
            b = box_of(P[f"ENC_{nm}"])
            im = Hb.get(("encodeur_repere", b[2]))
            if im is not None:
                img.alpha_composite(im.rotate(-f["enc"][e] * 360 / 16, resample=Image.BICUBIC), self.P(b[0], b[1]))
            if f["epush"][e]:
                self._put(img, ("encodeur_pousse", b[2]), b)
        # PLAY, B1-B3 held
        for i, n in enumerate(["PLAY", "B1", "B2", "B3"]):
            if f["btn"] >> i & 1:
                b = box_of(P[n]); self._put(img, ("bouton_appuye", b[2], b[3]), b)
        # the joystick's cap where it is pushed
        jb = box_of(P["joystick"])
        jr = jb[2] / 2
        x, y, click = f["joy"]
        cr = self.cap / 2
        cx, cy = jb[0] + jr + x * (jr - cr), jb[1] + jr - y * (jr - cr)
        self._put(img, "joystick_clic" if click else "joystick", (cx - cr, cy - cr))
        return img.convert("RGB")


_PT = _TMP = None
def _paint(job):
    f, cap = job
    scr = Image.open(os.path.join(_TMP, "film", f"s{f['n']:05d}.ppm")).convert("RGB")
    _PT.frame(f, scr, cap).save(os.path.join(_TMP, "out", f"f{f['n']:05d}.png"), compress_level=1)


# ---- the simulator's skin (2026-12-08, the owner: "les vidéos générés par tools/anim/grvanim.py : un simulateur sous la même forme") ----
# `simpack [OUT] [--scale S] [--habillage DIR]` renders the skin once (the board with what never changes, then each element that moves
# or lights) into OUT (default simulator/skin/): PNGs, layout.txt (every control's place in the base image's pixels and its images) and
# skin_pack.h (the same bytes for the C++ simulator: Linux, Windows, web, Android). tools/grvsim.py (Python) reads the folder.
SIMPACK_DIR = os.path.join(ROOT, "simulator", "skin")


def _glow_img(w, h, rad, S):
    """A soft white light around a w x h box (tinted by the simulator): (image, margin)."""
    m = int(12 * S)
    lay = Image.new("RGBA", (w + 2 * m, h + 2 * m), (0, 0, 0, 0))
    ImageDraw.Draw(lay).rounded_rectangle((m, m, m + w, m + h), radius=rad, fill=(255, 255, 255, 255))
    return lay.filter(ImageFilter.GaussianBlur(4 * S)), m


def simpack(out=None, scale=2, hab=None, bandeau=True):
    out = out or SIMPACK_DIR
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(out):
        if f.endswith(".png") or f in ("layout.txt", "skin_pack.h"):
            os.remove(os.path.join(out, f))
    tmp = tempfile.mkdtemp(prefix="grvsimpack_")
    try:
        pt = Painter(Habillage(hab or HAB_DIR, scale, tmp), scale, "GRV-mini", bandeau)
        S, P, Hb = scale, pt.h.pos, pt.h.img
        base = pt.base.copy()
        if bandeau:
            ImageDraw.Draw(base).text((int(18 * S), int(8 * S)), "GRV-mini", font=pt.ftitle, fill=(235, 236, 242))
            ImageDraw.Draw(base).text((int(18 * S), int(27 * S)), "SIMULATEUR", font=pt.fcap, fill=(150, 200, 235))
        files = {}
        def save(key, im, name):
            if key in files:
                return files[key]
            if im is None:
                return "-"
            fn = name + ".png"
            im.save(os.path.join(out, fn))
            files[key] = fn
            return fn
        def img(key, name):
            return save(key, Hb.get(key), name)
        def px(b):   # a box in the base image's pixels
            x0, y0 = pt.P(b[0], b[1]); x1, y1 = pt.P(b[0] + b[2], b[1] + b[3])
            return x0, y0, x1 - x0, y1 - y0
        def glow(w, h, rad):
            key = ("glow", w, h, rad)
            if key not in files:
                g, m = _glow_img(w, h, rad, S)
                save(key, g, f"glow_{w}x{h}_m{m}")
            return files[key]
        L = [f"# the GRV-mini simulator's skin (tools/anim/grvanim.py simpack; scale {S}): every place in base.png's pixels",
             f"base base.png {base.width} {base.height}"]
        L.append("screen %d %d %d %d" % px(box_of(P["ecran"])))
        for r in range(4):
            for c in range(4):
                b = box_of(P[f"pad_{r}_{c}"]); x, y, w, h = px(b)
                L.append(f"pad {r * 4 + c} {x} {y} {w} {h} {KEY_LED[1 + r][c]} "
                         f"{img(('touche_lumiere', b[2], b[3]), f'touche_lumiere_{w}x{h}')} {img(('touche_appuyee', b[2], b[3]), f'touche_appuyee_{w}x{h}')} "
                         f"{glow(w, h, int(6 * S))} -")
        for i in range(4):
            b = box_of(P[f"F{i + 1}"]); x, y, w, h = px(b)
            L.append(f"fn {i} {x} {y} {w} {h} {KEY_LED[0][i]} "
                     f"{img(('fonction_lumiere', b[2], b[3]), f'fonction_lumiere_{w}x{h}')} {img(('fonction_appuyee', b[2], b[3]), f'fonction_appuyee_{w}x{h}')} "
                     f"{glow(w, h, int(6 * S))} {img(('fonction_texte', i), f'fonction_texte_{i}')}")
        def led(name, idx):
            b = box_of(P[name]); x, y, w, h = px(b)
            g = glow(int(10 * S), int(10 * S), int(5 * S))
            return f"led {name} {x} {y} {w} {h} {idx} {img(('led', b[2]), f'led_{w}')} {g}"
        for i in range(6):
            L.append(led(f"vu_{i}", 5 + i))
        for k, n in enumerate(KNOB_ORDER):
            b = box_of(P[n]); x, y, w, h = px(b)
            L.append(f"knob {k} {x} {y} {w} {h} {img(('aiguille', b[2]), f'aiguille_{w}')} {n}")
            L.append(led(f"led_{n}", KNOB_LED[k]))
        for e, nm in enumerate("AB"):
            b = box_of(P[f"ENC_{nm}"]); x, y, w, h = px(b)
            L.append(f"enc {e} {x} {y} {w} {h} {img(('encodeur_repere', b[2]), f'encodeur_repere_{w}')} {img(('encodeur_pousse', b[2]), f'encodeur_pousse_{w}')}")
        for i, n in enumerate(["PLAY", "B1", "B2", "B3"]):
            b = box_of(P[n]); x, y, w, h = px(b)
            L.append(f"btn {i} {x} {y} {w} {h} {img(('bouton_appuye', b[2], b[3]), f'bouton_appuye_{w}x{h}')} {n}")
        b = box_of(P["joystick"]); x, y, w, h = px(b)
        L.append(f"joy {x} {y} {w} {h} {int(round(pt.cap / 2 * S))} {img('joystick', 'joystick')} {img('joystick_clic', 'joystick_clic')}")
        base.save(os.path.join(out, "base.png"))
        open(os.path.join(out, "layout.txt"), "w").write("\n".join(L) + "\n")
        # the same bytes for the C++ simulator (no file to ship next to it)
        names = ["layout.txt", "base.png"] + sorted(set(v for v in files.values()))
        H_ = ["// Generated by tools/anim/grvanim.py simpack: the GRV-mini simulator's skin (simulator/skin/). Do not edit.",
              "#pragma once", "#include <cstddef>", "struct SkinFile { const char* name; const unsigned char* data; size_t size; };"]
        for k, nm in enumerate(names):
            data = open(os.path.join(out, nm), "rb").read()
            hx = ",".join(str(v) for v in data)
            H_.append(f"static const unsigned char kSkin{k}[] = {{{hx}}};")
        H_.append("static const SkinFile kSkinFiles[] = {" + ", ".join(f'{{"{nm}", kSkin{k}, sizeof kSkin{k}}}' for k, nm in enumerate(names)) + "};")
        H_.append(f"static const int kSkinFileCount = {len(names)};")
        open(os.path.join(out, "skin_pack.h"), "w").write("\n".join(H_) + "\n")
        print(f"{out}: {len(names)} files, base {base.width} x {base.height}")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


# ---- The phone's skin (2026-12-08, the owner: "réorganiser la disposition des éléments afin d'utiliser au mieux le format téléphone
# [...] plus gros et lisibles [...] un .svg spécial téléphone"): a portrait planche, every control larger, the screen on top.
# `grvanim.py telephone [DIR]` writes tools/anim/habillage_telephone/ (its planche.svg, the other elements copied from habillage/);
# `grvanim.py simpack simulator/skin_tel --habillage tools/anim/habillage_telephone --scale 3 --sans-bandeau` -> the APK's skin.
TEL_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "habillage_telephone")
TW, TH = 360, 832
TEL = {
    "body": (4, 4, 352, 824, 22),
    "bezel": (70, 14, 220, 270, 10), "screen": (80, 24, 200, 250),
    "vu": (26, 40, 18, 104),
    # name: (cx, cy, r): VOLUME and the encoders in the right column, K1-K4 a row under the screen, R1-R3 beside the joystick
    "knobs": {"VOLUME": (325, 60, 24), "K1": (52, 340, 28), "K2": (136, 340, 28), "K3": (220, 340, 28), "K4": (304, 340, 28),
              "R1": (44, 438, 22), "R2": (112, 438, 22), "R3": (180, 438, 22)},
    "enc": [(325, 152, 24), (325, 238, 24)],
    "buttons": {"PLAY": (10, 158, 52, 30), "B1": (10, 194, 52, 30), "B2": (10, 230, 52, 30), "B3": (10, 266, 52, 30)},
    "joy": (284, 444, 50),
    "fn": [(14 + i * 85, 500, 77, 40) for i in range(4)],
    "pad": lambda r, c: (14 + c * 85, 550 + r * 70, 77, 62),
}


def planche_telephone():
    T = TEL
    x, y, w, h, r = T["body"]
    bx, by, bw, bh, br = T["bezel"]
    sx, sy, sw, sh = T["screen"]
    vx, vy, vw, vh = T["vu"]
    pl = ['<?xml version="1.0" encoding="UTF-8"?>',
          '<!-- La planche du TELEPHONE (portrait) : le boitier et ce qui ne bouge jamais. Les emplacements des commandes : le groupe',
          '     cache "reperes". Voir LISEZMOI.txt pour la commande qui refait le skin du telephone. -->',
          f'<svg xmlns="http://www.w3.org/2000/svg" width="{TW}" height="{TH}" viewBox="0 0 {TW} {TH}" font-family="DejaVu Sans, sans-serif">',
          '<defs><linearGradient id="body" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#353848"/><stop offset="1" stop-color="#23252f"/></linearGradient></defs>',
          f'<rect width="{TW}" height="{TH}" fill="#0e0f14"/>',
          f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="url(#body)" stroke="#4a4d5e" stroke-width="1.5"/>',
          f'<rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{br}" fill="#101116" stroke="#555a6a"/>',
          f'<rect x="{sx}" y="{sy}" width="{sw}" height="{sh}" fill="#000000"/>',
          f'<rect x="{vx}" y="{vy}" width="{vw}" height="{vh}" rx="4" fill="#111217" stroke="#4a4d5e"/>',
          f'<text x="{vx + vw / 2}" y="{vy + vh + 13}" fill="#8c8c9c" font-size="9" text-anchor="middle">VU</text>',
          f'<text x="36" y="28" fill="#c9ccd8" font-size="10" font-weight="bold" letter-spacing="1" text-anchor="middle">GRV·MINI</text>']
    for n, (cx, cy, kr) in T["knobs"].items():
        pl.append(f'<text x="{cx}" y="{cy + kr + 22}" fill="#b4b7c8" font-size="{8 if n == "VOLUME" else 11}" text-anchor="middle" '
                  f'font-weight="bold">{n}</text>')
    for e, (cx, cy, er) in enumerate(T["enc"]):
        pl.append(f'<text x="{cx}" y="{cy + er + 17}" fill="#b4b7c8" font-size="9" text-anchor="middle" font-weight="bold">ENC {"AB"[e]}</text>')
    o = ['<g id="reperes" style="display:none">', f'  <rect id="pos_ecran" x="{sx}" y="{sy}" width="{sw}" height="{sh}"/>']
    for i in range(6):
        o.append(f'  <circle id="pos_vu_{i}" cx="{vx + vw / 2}" cy="{vy + 12 + i * 16}" r="5.5"/>')
    for n, (cx, cy, kr) in T["knobs"].items():
        o.append(f'  <circle id="pos_{n}" cx="{cx}" cy="{cy}" r="{kr + 3}"/>')
        o.append(f'  <circle id="pos_led_{n}" cx="{cx}" cy="{cy + kr + 9}" r="4"/>')
    for i, (fx, fy, fw, fh) in enumerate(T["fn"]):
        o.append(f'  <rect id="pos_F{i + 1}" x="{fx}" y="{fy}" width="{fw}" height="{fh}"/>')
    for rr in range(4):
        for c in range(4):
            px_, py_, pw_, ph_ = T["pad"](rr, c)
            o.append(f'  <rect id="pos_pad_{rr}_{c}" x="{px_}" y="{py_}" width="{pw_}" height="{ph_}"/>')
    for e, (cx, cy, er) in enumerate(T["enc"]):
        o.append(f'  <circle id="pos_ENC_{"AB"[e]}" cx="{cx}" cy="{cy}" r="{er + 4}"/>')
    for n, (bx_, by_, bw_, bh_) in T["buttons"].items():
        o.append(f'  <rect id="pos_{n}" x="{bx_}" y="{by_}" width="{bw_}" height="{bh_}"/>')
    jx, jy, jr = T["joy"]
    o.append(f'  <circle id="pos_joystick" cx="{jx}" cy="{jy}" r="{jr}"/>')
    o.append('</g>')
    return "\n".join(pl + o + ['</svg>']) + "\n"


def habillage_telephone(d=None, force=False):
    """The phone's skin folder: its own planche.svg (written when missing, or forced), the other elements copied from habillage/."""
    d = d or TEL_DIR
    os.makedirs(d, exist_ok=True)
    n = 0
    p = os.path.join(d, "planche.svg")
    if force or not os.path.exists(p):
        open(p, "w").write(planche_telephone()); n += 1
    habillage_ecrire(HAB_DIR)
    for f in os.listdir(HAB_DIR):
        if f.endswith(".svg") and f not in ("planche.svg", "bandeau.svg") and not os.path.exists(os.path.join(d, f)):
            shutil.copy(os.path.join(HAB_DIR, f), d); n += 1
    lm = os.path.join(d, "LISEZMOI.txt")
    if not os.path.exists(lm):
        open(lm, "w").write(LISEZMOI_TEL); n += 1
    return n


LISEZMOI_TEL = """L'habillage du simulateur TELEPHONE (l'APK Android)
=====================================================

Comme tools/anim/habillage/ (voir son LISEZMOI.txt), mais la planche est en portrait (360 x 832) : l'écran en haut, les
commandes plus grosses. Les autres éléments (touche, potard...) sont des copies de ceux de habillage/ : les modifier ici ne change
que le téléphone.

Déplacer / agrandir une commande : ouvrir planche.svg dans Inkscape, afficher le groupe caché "reperes", bouger ses rectangles /
cercles (pos_K1, pos_pad_0_0, pos_F1, pos_ENC_A, pos_joystick, pos_ecran...), recacher le groupe. Puis :

  python3 tools/anim/grvanim.py simpack simulator/skin_tel --habillage tools/anim/habillage_telephone --scale 3 --sans-bandeau
  ./build_native_apk.sh

La planche refaite par défaut (efface vos changements) : python3 tools/anim/grvanim.py telephone --force
"""


def video(script, out=None, scale=2, fps=30, hab=None):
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
        # the board and its elements: the skin's SVGs (tools/anim/habillage/, or --habillage DIR)
        frames, notes = parse(os.path.join(tmp, "film", "frames.txt"))
        global _PT, _TMP
        _PT, _TMP = Painter(Habillage(hab or HAB_DIR, scale, tmp), scale, title), tmp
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
    elif len(sys.argv) >= 2 and sys.argv[1] == "habillage":   # habillage [DIR] [--force]: the default elements (missing ones only)
        d = next((a for a in sys.argv[2:] if not a.startswith("--")), HAB_DIR)
        print(d, habillage_ecrire(d, "--force" in sys.argv), "fichier(s) écrit(s)")
    elif len(sys.argv) >= 2 and sys.argv[1] == "simpack":   # simpack [OUT] [--scale S] [--habillage DIR]: the simulator's skin
        args = sys.argv[2:]
        sc, hab, band = 2, None, "--sans-bandeau" not in args
        args = [a for a in args if a != "--sans-bandeau"]
        if "--scale" in args:
            k = args.index("--scale"); sc = float(args[k + 1]); del args[k:k + 2]
        if "--habillage" in args:
            k = args.index("--habillage"); hab = os.path.abspath(args[k + 1]); del args[k:k + 2]
        simpack(args[0] if args else None, sc, hab, band)
    elif len(sys.argv) >= 2 and sys.argv[1] == "telephone":   # telephone [DIR] [--force]: the phone's skin folder
        d = next((a for a in sys.argv[2:] if not a.startswith("--")), None)
        print(d or TEL_DIR, habillage_telephone(d, "--force" in sys.argv), "fichier(s) écrit(s)")
    elif len(sys.argv) >= 3 and sys.argv[1] == "video":
        args = sys.argv[2:]
        hab = None
        if "--habillage" in args:
            k = args.index("--habillage"); hab = os.path.abspath(args[k + 1]); del args[k:k + 2]
        video(args[0], args[1] if len(args) > 1 else None, hab=hab)
    else:
        print(__doc__)
