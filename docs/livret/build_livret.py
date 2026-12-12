#!/usr/bin/env python3
"""Generates docs/livret/livret_grv-mini.svg (Inkscape, 8 A5 pages) and its PDF.

Run once to (re)create the document: after that, the SVG is the master, edited in Inkscape
(running this again overwrites the edits). PDF: inkscape livret_grv-mini.svg --export-type=pdf
Fonts: Ubuntu Sans / Ubuntu Sans Mono (free). Images: linked from images/ (replace a file, or
Inkscape > Object properties on an image, to swap a photo)."""
import os, subprocess
from xml.sax.saxutils import escape

HERE = os.path.dirname(os.path.abspath(__file__))
W, H, GAP, M = 148.0, 210.0, 20.0, 14.0          # A5, mm
NPAGES = 8
INK, GREY, LIGHT, PAPER, WHITE = "#1c1e22", "#6b6f78", "#e6e3dc", "#faf8f4", "#ffffff"
RED, YEL, GRN, BLU, CYA, VIO, PNK = "#e8344e", "#f2bf2a", "#2db86a", "#3b6fe0", "#2ec4dd", "#8e4de0", "#e2559a"
KNOBS = [RED, YEL, GRN, BLU, CYA, VIO, PNK]
SANS, MONO = "'Ubuntu Sans'", "'Ubuntu Sans Mono'"

defs, body, uid = [], [], [0]


def nid(p):
    uid[0] += 1
    return f"{p}{uid[0]}"


def ox(p):  # page p's left edge (pages side by side)
    return p * (W + GAP)


def rect(x, y, w, h, fill, rx=0, stroke=None, sw=0.3, dash=None, extra=""):
    st = f"fill:{fill};"
    st += f"stroke:{stroke};stroke-width:{sw};" if stroke else "stroke:none;"
    if dash:
        st += f"stroke-dasharray:{dash};"
    return f'<rect x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" rx="{rx}" style="{st}" {extra}/>'


def circle(cx, cy, r, fill, stroke=None, sw=0.3):
    st = f"fill:{fill};" + (f"stroke:{stroke};stroke-width:{sw};" if stroke else "")
    return f'<circle cx="{cx:.2f}" cy="{cy:.2f}" r="{r:.2f}" style="{st}"/>'


def text(x, y, s, size, weight=400, fill=INK, fam=SANS, anchor="start", ls=0.0, italic=False):
    st = (f"font-family:{fam};font-weight:{weight};font-size:{size}px;fill:{fill};text-anchor:{anchor};"
          f"letter-spacing:{ls}px;" + ("font-style:italic;" if italic else ""))
    return f'<text xml:space="preserve" x="{x:.2f}" y="{y:.2f}" style="{st}">{escape(s)}</text>'


def flow(x, y, w, h, s, size=3.5, weight=300, fill=INK, lh=1.45, fam=SANS, label="texte"):
    """A text frame (SVG2 flowed text: Inkscape rewraps it when edited)."""
    fid = nid("cadre")
    defs.append(f'<rect id="{fid}" x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}"/>')
    st = (f"font-family:{fam};font-weight:{weight};font-size:{size}px;line-height:{lh};fill:{fill};"
          f"shape-inside:url(#{fid});white-space:pre-wrap")
    return f'<text xml:space="preserve" inkscape:label="{escape(label)}" style="{st}">{escape(s)}</text>'


def image(x, y, w, h, href, slice_=True, rx=0, label="image"):
    par = "xMidYMid slice" if slice_ else "xMidYMid meet"
    out = ""
    clip = ""
    if rx or slice_:
        cid = nid("clip")
        defs.append(f'<clipPath id="{cid}"><rect x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" rx="{rx}"/></clipPath>')
        clip = f'clip-path="url(#{cid})"'
    out += (f'<image inkscape:label="{escape(label)}" x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" '
            f'preserveAspectRatio="{par}" xlink:href="images/{href}" {clip} style="image-rendering:optimizeQuality"/>')
    return out


def placeholder(x, y, w, h, label):
    """A photo to add: a light frame, a camera, its subject (replace the whole group by the photo)."""
    cx, cy = x + w / 2, y + h / 2 - 3
    g = [rect(x, y, w, h, LIGHT, rx=2), rect(x + 2, y + 2, w - 4, h - 4, "none", rx=1.5, stroke=GREY, sw=0.25, dash="1.2,1.2")]
    g.append(rect(cx - 6, cy - 3.5, 12, 8, "none", rx=1.2, stroke=GREY, sw=0.4))
    g.append(rect(cx - 2.2, cy - 5, 4.4, 1.8, "none", rx=0.5, stroke=GREY, sw=0.4))
    g.append(circle(cx, cy + 0.5, 2.3, "none", stroke=GREY, sw=0.4))
    g.append(text(cx, cy + 10, "PHOTO À AJOUTER", 2.4, 700, GREY, MONO, "middle", 0.4))
    g.append(text(cx, cy + 14, label, 2.6, 400, GREY, SANS, "middle"))
    return f'<g inkscape:label="photo à ajouter : {escape(label)}">' + "".join(g) + "</g>"


def logo(x, y, s=1.0, outline=INK):
    """The mark: the 4 x 4 keypad, its top row in F1-F4's colours."""
    c = 3.2 * s
    g = []
    cols = [GRN, RED, BLU, YEL]
    for r in range(4):
        for k in range(4):
            px, py = x + k * (c + 0.9 * s), y + r * (c + 0.9 * s)
            if r == 0:
                g.append(rect(px, py, c, c, cols[k], rx=0.7 * s))
            else:
                g.append(rect(px, py, c, c, "none", rx=0.7 * s, stroke=outline, sw=0.35 * s))
    return '<g inkscape:label="logo">' + "".join(g) + "</g>"


def dots(x, y, r=1.3, step=4.2):
    return '<g inkscape:label="pastilles">' + "".join(circle(x + i * step, y, r, c) for i, c in enumerate(KNOBS)) + "</g>"


def header(p, num, label, title, tsize=8.0):
    x = ox(p) + M
    return (text(x, 24, f"{num} — {label}", 2.6, 700, GREY, MONO, ls=0.6)
            + rect(x, 27, 10, 0.8, KNOBS[(int(num) - 1) % 7])
            + flow(x, 31, W - 2 * M, 30, title, tsize, 700, INK, 1.12, label="titre"))


def footer(p):
    x = ox(p)
    return (text(x + M, H - 8, "GRV·MINI", 2.3, 700, GREY, MONO, ls=0.8)
            + text(x + W - M, H - 8, f"{p + 1:02d}", 2.3, 700, GREY, MONO, "end", 0.8))


pages = []

# ---- 1. Cover ----
p = 0; x = ox(p)
pg = [rect(x, 0, W, H, PAPER)]
pg.append(logo(x + M, 16, 1.0))
pg.append(text(x + W - M, 19, "DOSSIER DE PRÉSENTATION", 2.4, 700, GREY, MONO, "end", 0.6))
pg.append(text(x + W - M, 23, "RÉSIDENCES ARTISTIQUES", 2.4, 700, GREY, MONO, "end", 0.6))
pg.append(text(x + M - 0.8, 60, "GRV·MINI", 23, 800, INK, SANS, ls=0.6))
pg.append(flow(x + M, 66, 112, 30, "Un instrument de musique électronique libre, à fabriquer, à jouer et à transformer.", 5.6, 300, INK, 1.3, label="sous-titre"))
pg.append(image(x, 96, W, 82, "photo_prototype.jpg", label="photo de couverture"))
pg.append(text(x + W - M, 182, "Premier prototype, 32 touches", 2.3, 400, GREY, SANS, "end", italic=True))
tags = [("OPEN SOURCE", GRN), ("DIY", RED), ("ACCESSIBLE", BLU)]
tx = x + M
for t, c in tags:
    pg.append(circle(tx + 1.3, 191.1, 1.3, c))
    pg.append(text(tx + 4, 192, t, 3.0, 700, INK, MONO, ls=0.6))
    tx += 9 + len(t) * 2.15
pg.append(text(x + W - M, 192, "[Nom / collectif] · 2026", 2.8, 400, PNK, SANS, "end"))
pages.append(("Couverture", pg))

# ---- 2. The project ----
p = 1; x = ox(p)
pg = [rect(x, 0, W, H, WHITE), header(p, "01", "LE PROJET", "Rythmes, synthés, sampler : un instrument à construire soi-même.", 7.2)]
pg.append(flow(x + M, 62, W - 2 * M, 80,
               "GRV·MINI est un instrument électronique portable : seize touches lumineuses, huit potards colorés, un écran "
               "et un petit processeur (ESP32-S3) qui fabrique le son en temps réel. Il se joue seul, sans ordinateur.\n\n"
               "Il réunit plus de trente façons de jouer : boîtes à rythmes, synthétiseurs, un échantillonneur qui enregistre les "
               "sons alentour, deux platines DJ, des effets, et des modes génératifs où la musique se joue presque toute seule.\n\n"
               "Le projet est né d'un instrument personnel, GrvEP, puis s'est construit à deux : le moteur sonore et le prototype "
               "matériel d'un ami, sevenist, avec l'interface de GrvEP par-dessus. Tout est ouvert : le code, les plans, la "
               "documentation.", 3.5, 300, INK, 1.5, label="présentation"))
figs = [("30+", "modes de jeu", GRN), ("20", "touches", RED), ("8", "potards colorés", YEL), ("4", "plateformes : carte, PC,\nAndroid, navigateur", BLU)]
for i, (n, l, c) in enumerate(figs):
    fx = x + M + (i % 2) * 62
    fy = 152 + (i // 2) * 24
    pg.append(rect(fx, fy - 8.5, 1.2, 18, c))
    pg.append(text(fx + 4, fy, n, 9, 800, INK))
    pg.append(flow(fx + 4, fy + 2.2, 52, 10, l, 2.9, 400, GREY, 1.3, label="chiffre"))
pg.append(footer(p))
pages.append(("01 Le projet", pg))

# ---- 3. The instrument ----
p = 2; x = ox(p)
pg = [rect(x, 0, W, H, WHITE), header(p, "02", "L'INSTRUMENT", "Tout tient sous les doigts.")]
pg.append(image(x + M, 46, W - 2 * M, 111.4, "grv-mini.png", slice_=False, label="plan de l'instrument"))
legend = [("16 touches", "les notes, les pas, les sons", INK),
          ("F1 à F4", "lecture, enregistrement, effets, options", GRN),
          ("8 potards", "leur couleur se retrouve à l'écran", RED),
          ("2 encodeurs", "le tempo, la navigation", BLU),
          ("Joystick", "moduler le son en direct", VIO),
          ("Écran couleur", "interfaces et thèmes personnalisables", CYA),
          ("Entrée micro / ligne", "enregistrer le monde autour", PNK),
          ("Sorties et MIDI", "casque, jack, haut-parleur, USB, prise MIDI", YEL)]
for i, (a, b, c) in enumerate(legend):
    lx = x + M + (i % 2) * 61
    ly = 166 + (i // 2) * 8.6
    pg.append(circle(lx + 1, ly - 1, 1, c))
    pg.append(text(lx + 3.5, ly, a, 2.9, 700, INK))
    pg.append(text(lx + 3.5, ly + 3.4, b, 2.5, 300, GREY))
pg.append(footer(p))
pages.append(("02 L'instrument", pg))

# ---- 4. The modes ----
p = 3; x = ox(p)
pg = [rect(x, 0, W, H, WHITE), header(p, "03", "LES MODES", "Trente façons de jouer.")]
shots = [("drums", "DRUMS", "boîte à rythmes"), ("fm1", "FM1", "synthé FM"), ("rack", "RACK", "synthé modulaire"),
         ("siren", "SIREN", "sirène dub"), ("micro", "SAMPL", "enregistrer, rejouer"), ("slicer", "SLICER", "découper un son"),
         ("dj", "DJ", "deux platines"), ("menu", "MENU", "naviguer comme un jeu")]
sw_, sh_ = 26.0, 32.5
for i, (f, n, d) in enumerate(shots):
    sx = x + M + (i % 4) * (sw_ + 4)
    sy = 48 + (i // 4) * (sh_ + 14)
    pg.append(rect(sx - 0.8, sy - 0.8, sw_ + 1.6, sh_ + 1.6, INK, rx=1.2))
    pg.append(image(sx, sy, sw_, sh_, f"ecran_{f}.png", slice_=False, label=f"écran {n}"))
    pg.append(text(sx, sy + sh_ + 5, n, 2.8, 700, INK, MONO, ls=0.4))
    pg.append(text(sx, sy + sh_ + 8.6, d, 2.4, 300, GREY))
fam = [("Rythmes", "DRUMS, POLY, EUCLI, BEAT", RED),
       ("Synthés", "FM1 / FM2, 303, RACK modulaire, SIREN", YEL),
       ("Sons du monde", "SAMPL, SLICER, STONE, GRANU, LOOP, DUO, DJ", GRN),
       ("Effets", "16 effets combinables, FX Punch, automations", BLU),
       ("Génératif", "GEN, MOD, NOOB…", VIO)]
for i, (a, b, c) in enumerate(fam):
    fy = 152 + i * 8
    pg.append(rect(x + M, fy - 3, 1.2, 4.4, c))
    pg.append(text(x + M + 4, fy, a, 3.0, 700, INK))
    pg.append(text(x + M + 30, fy, b, 2.9, 300, INK))
pg.append(footer(p))
pages.append(("03 Les modes", pg))

# ---- 5. Open source ----
p = 4; x = ox(p)
pg = [rect(x, 0, W, H, PAPER), header(p, "04", "OPEN SOURCE", "Ouvert de bout en bout.")]
pg.append(flow(x + M, 48, W - 2 * M, 62,
               "Le code de l'instrument est public et documenté, en français. Il s'appuie sur d'autres projets libres, crédités "
               "dans les sources : le moteur sonore de sevenist (RitualMachine), les moteurs FM des firmwares Felucca, les "
               "oscillateurs de Mutable Instruments d'Émilie Gillet, la percussion SOPHIE portée par Matt Estela.\n\n"
               "Rien n'est caché : chacun peut lire, comprendre, corriger, et repartir du projet pour en faire autre chose.",
               3.5, 300, INK, 1.5, label="texte open source"))
cards = [("SIMULATEUR", "Le même programme tourne sur un ordinateur, un téléphone Android ou dans un navigateur : on découvre "
          "l'instrument avant même de le fabriquer.", CYA),
         ("200 TESTS", "Chaque nouveauté est vérifiée par plus de deux cents scénarios automatiques, joués sur le simulateur puis "
          "sur la carte.", GRN),
         ("DOCUMENTÉ", "Guide d'utilisation, tutoriel illustré, plan du code : de quoi apprendre seul·e ou en atelier.", VIO)]
for i, (t, d, c) in enumerate(cards):
    cy = 112 + i * 25
    pg.append(rect(x + M, cy, W - 2 * M, 21, WHITE, rx=2))
    pg.append(circle(x + M + 7, cy + 7, 2.4, c))
    pg.append(text(x + M + 13, cy + 8, t, 2.9, 700, INK, MONO, ls=0.5))
    pg.append(flow(x + M + 13, cy + 10, W - 2 * M - 17, 11, d, 2.8, 300, INK, 1.35, label="carte"))
pg.append(text(x + M, 189, "github.com/clement-chupin/SynthBox", 3.0, 700, INK, MONO))
pg.append(text(x + M, 194, "Licence : CC BY-NC-SA 4.0 + vente permise aux produits entièrement ouverts", 2.6, 400, INK))
pg.append(footer(p))
pages.append(("04 Open source", pg))

# ---- 6. DIY ----
p = 5; x = ox(p)
pg = [rect(x, 0, W, H, WHITE), header(p, "05", "FAIT MAIN", "Fabriquer son instrument.")]
pg.append(flow(x + M, 48, W - 2 * M, 30,
               "GRV·MINI est fait de composants courants : une carte ESP32-S3, des touches de clavier mécanique, des "
               "potentiomètres, un petit écran, une carte SD et un boîtier imprimé en 3D.", 3.5, 300, INK, 1.5, label="intro DIY"))
steps = [("1", "Assembler", "souder, monter les touches et les potards", RED),
         ("2", "Installer", "copier le programme depuis un ordinateur", YEL),
         ("3", "Jouer", "trente modes, sans ordinateur", GRN),
         ("4", "Transformer", "ses sons, ses thèmes, ses modes", BLU)]
for i, (n, a, b, c) in enumerate(steps):
    sx = x + M + i * 30.5
    pg.append(circle(sx + 5, 84, 5, c))
    pg.append(text(sx + 5, 86.2, n, 5.5, 800, WHITE, SANS, "middle"))
    pg.append(text(sx, 96, a, 3.0, 700, INK))
    pg.append(flow(sx, 98, 27, 14, b, 2.5, 300, GREY, 1.3, label="étape"))
ew, eh = 39.0, 60.0                                   # the friend's exploded views (865 x 1326)
for i, (f, cap) in enumerate([("eclate_avant", "façade, carte, fond"), ("eclate_arriere", "de l'arrière : prises, batterie")]):
    ex = x + M + 14 + i * (ew + 14)
    pg.append(image(ex, 113, ew, eh, f"{f}.png", slice_=False, label=f"vue éclatée ({cap})"))
    pg.append(text(ex + ew / 2, 176.5, cap, 2.3, 400, GREY, SANS, "middle", italic=True))
pg.append(flow(x + M, 182, W - 2 * M, 18,
               "Sans écrire une ligne de code : ses propres sons (WAV, MP3) sur la carte SD, ses thèmes graphiques et ses "
               "personnages dessinés en PNG, des menus à parcourir comme un jeu vidéo.", 3.0, 300, INK, 1.45, label="personnaliser"))
pg.append(footer(p))
pages.append(("05 Fait main", pg))

# ---- 7. Residency ----
p = 6; x = ox(p)
pg = [rect(x, 0, W, H, PAPER), header(p, "06", "EN RÉSIDENCE", "Ce que le projet peut apporter à une résidence.", 7.2)]
props = [("Atelier de fabrication", "Construire des instruments avec les participant·es, du fer à souder au premier son.", RED),
         ("Atelier découverte", "Jouer, enregistrer, transformer : sans prérequis, dès [âge] ans.", YEL),
         ("Collecte sonore du lieu", "Enregistrer les sons de la résidence (voix, machines, nature) avec l'entrée micro, les "
          "découper, en faire un instrument propre au lieu.", GRN),
         ("Performance", "Un live joué sur les instruments et les sons créés pendant la résidence.", BLU),
         ("Documentation ouverte", "Tout ce qui est créé (sons, thèmes, modes, plans) publié librement.", VIO)]
for i, (a, b, c) in enumerate(props):
    cy = 50 + i * 21
    pg.append(rect(x + M, cy, W - 2 * M, 18, WHITE, rx=2))
    pg.append(rect(x + M, cy, 1.6, 18, c))
    pg.append(text(x + M + 6, cy + 6.5, a, 3.4, 700, INK))
    pg.append(flow(x + M + 6, cy + 8.5, W - 2 * M - 10, 9, b, 2.8, 300, INK, 1.35, label="proposition"))
pg.append(text(x + M, 162, "BESOINS", 2.6, 700, GREY, MONO, ls=0.6))
pg.append(flow(x + M, 164, W - 2 * M, 30,
               "[Durée souhaitée] · [espace de travail] · [sonorisation] · [postes à souder, matériel] · [public visé]",
               3.0, 400, PNK, 1.5, label="besoins"))
pg.append(footer(p))
pages.append(("06 En résidence", pg))

# ---- 8. Back cover ----
p = 7; x = ox(p)
pg = [rect(x, 0, W, H, INK)]
pg.append(logo(x + M, 30, 1.6, outline=WHITE))
pg.append(text(x + M - 0.5, 78, "GRV·MINI", 14, 800, WHITE, SANS, ls=0.5))
pg.append(flow(x + M, 84, W - 2 * M, 20, "Un instrument libre, à fabriquer, à jouer et à transformer.", 4.2, 300, "#c9ccd3", 1.3, label="rappel"))
info = [("CONTACT", "[Nom Prénom]\n[e-mail]\n[site, Instagram]"),
        ("LE CODE", "github.com/clement-chupin/SynthBox\ngithub.com/sevenist/SevenistSynth_RitualMachine\nsevenist.github.io/SevenistSynth_RitualMachine"),
        ("CRÉDITS", "Logiciel : [Nom]. Moteur sonore et prototype matériel : sevenist.\nProjets libres : Felucca, Mutable "
                    "Instruments (Émilie Gillet), SOPHIE (Matt Estela).")]
for i, (t, d) in enumerate(info):
    iy = 112 + i * 25
    pg.append(text(x + M, iy, t, 2.5, 700, "#8b909a", MONO, ls=0.6))
    pg.append(flow(x + M, iy + 2, W - 2 * M, 20, d, 3.0, 400, WHITE, 1.45, label=t.lower()))
pg.append(dots(x + M + 1.3, 196))
pages.append(("Dos", pg))

# ---- the document ----
nv = "".join(f'<inkscape:page x="{ox(i):.1f}" y="0" width="{W}" height="{H}" id="page{i + 1}" inkscape:label="{escape(pages[i][0])}"/>'
             for i in range(NPAGES))
layers = "".join(f'<g inkscape:groupmode="layer" id="calque{i + 1}" inkscape:label="{escape(n)}">{"".join(c)}</g>'
                 for i, (n, c) in enumerate(pages))
svg = f'''<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink"
     xmlns:inkscape="http://www.inkscape.org/namespaces/inkscape"
     xmlns:sodipodi="http://sodipodi.sourceforge.net/DTD/sodipodi-0.dtd"
     width="{W}mm" height="{H}mm" viewBox="0 0 {W} {H}">
<sodipodi:namedview id="vue" inkscape:document-units="mm" pagecolor="#ffffff" inkscape:pageopacity="0" showgrid="false">{nv}</sodipodi:namedview>
<title>GRV·MINI — dossier de présentation</title>
<defs>{"".join(defs)}</defs>
{layers}
</svg>
'''
out = os.path.join(HERE, "livret_grv-mini.svg")
open(out, "w", encoding="utf-8").write(svg)
print("wrote", out)
pdf = os.path.join(HERE, "livret_grv-mini.pdf")
subprocess.run(["inkscape", out, "--export-type=pdf", f"--export-filename={pdf}"], cwd=HERE, check=True,
               stderr=subprocess.DEVNULL)
print("wrote", pdf)
