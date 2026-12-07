#!/usr/bin/env python3
"""Assembles GRV·MINI's press kit: docs/presse/GRV-MINI_dossier_de_presse/ and its .zip.

    python3 docs/presse/build_presse.py              # the kit (the communiqué's SVG is created only if missing)
    python3 docs/presse/build_presse.py --communique # also recreates communique_grv-mini.svg (overwrites its edits)
    python3 docs/presse/build_presse.py --no-video   # without the demo reel (ffmpeg)

The communiqué (2 A4 pages) is an Inkscape document: once created, communique_grv-mini.svg is the master, edited in
Inkscape; each run exports its PDF again. The screens come from the HWV2 simulator (simulator/build_hwv2/grvep_sim:
`cd simulator && ./build.sh hwv2`), each mode entered and captured (`screen ppm`), 6 x nearest; DJ, SLICER and SAMPL
come from the booklet's images (a sound loaded). The videos are docs/videos/ (tools/anim/grvanim.py), the demo reel
their concatenation. Needs inkscape, ffmpeg, Pillow. Fonts: Ubuntu Sans / Ubuntu Sans Mono."""
import os, shutil, subprocess, sys, tempfile, zipfile
from xml.sax.saxutils import escape
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(HERE, "GRV-MINI_dossier_de_presse")
LIVRET = os.path.join(ROOT, "docs", "livret")
SIM = os.path.join(ROOT, "simulator", "build_hwv2", "grvep_sim")

INK, GREY, LIGHT, PAPER, WHITE = "#1c1e22", "#6b6f78", "#e6e3dc", "#faf8f4", "#ffffff"
RED, YEL, GRN, BLU, CYA, VIO, PNK = "#e8344e", "#f2bf2a", "#2db86a", "#3b6fe0", "#2ec4dd", "#8e4de0", "#e2559a"
KNOBS = [RED, YEL, GRN, BLU, CYA, VIO, PNK]
SANS, MONO = "'Ubuntu Sans'", "'Ubuntu Sans Mono'"

# ------------------------------------------------------------------ SVG helpers (as docs/livret/build_livret.py)
defs, uid = [], [0]


def nid(p):
    uid[0] += 1
    return f"{p}{uid[0]}"


def rect(x, y, w, h, fill, rx=0, stroke=None, sw=0.3):
    st = f"fill:{fill};" + (f"stroke:{stroke};stroke-width:{sw};" if stroke else "stroke:none;")
    return f'<rect x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" rx="{rx}" style="{st}"/>'


def circle(cx, cy, r, fill):
    return f'<circle cx="{cx:.2f}" cy="{cy:.2f}" r="{r:.2f}" style="fill:{fill}"/>'


def text(x, y, s, size, weight=400, fill=INK, fam=SANS, anchor="start", ls=0.0, italic=False):
    st = (f"font-family:{fam};font-weight:{weight};font-size:{size}px;fill:{fill};text-anchor:{anchor};"
          f"letter-spacing:{ls}px;" + ("font-style:italic;" if italic else ""))
    return f'<text xml:space="preserve" x="{x:.2f}" y="{y:.2f}" style="{st}">{escape(s)}</text>'


def flow(x, y, w, h, s, size=3.5, weight=300, fill=INK, lh=1.45, fam=SANS, label="texte"):
    fid = nid("cadre")
    defs.append(f'<rect id="{fid}" x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}"/>')
    st = (f"font-family:{fam};font-weight:{weight};font-size:{size}px;line-height:{lh};fill:{fill};"
          f"shape-inside:url(#{fid});white-space:pre-wrap")
    return f'<text xml:space="preserve" inkscape:label="{escape(label)}" style="{st}">{escape(s)}</text>'


def image(x, y, w, h, href, slice_=True, label="image"):
    cid = nid("clip")
    defs.append(f'<clipPath id="{cid}"><rect x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}"/></clipPath>')
    par = "xMidYMid slice" if slice_ else "xMidYMid meet"
    return (f'<image inkscape:label="{escape(label)}" x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" '
            f'preserveAspectRatio="{par}" xlink:href="images/{href}" clip-path="url(#{cid})"/>')


def logo(x, y, s=1.0, outline=INK):
    c, g = 3.2 * s, []
    for r in range(4):
        for k in range(4):
            px, py = x + k * (c + 0.9 * s), y + r * (c + 0.9 * s)
            if r == 0:
                g.append(rect(px, py, c, c, [GRN, RED, BLU, YEL][k], rx=0.7 * s))
            else:
                g.append(rect(px, py, c, c, "none", rx=0.7 * s, stroke=outline, sw=0.35 * s))
    return '<g inkscape:label="logo">' + "".join(g) + "</g>"


def svg_doc(w, h, pages, body, title):
    nv = "".join(f'<inkscape:page x="{px:.1f}" y="0" width="{w}" height="{h}" id="page{i + 1}" inkscape:label="{escape(n)}"/>'
                 for i, (n, px) in enumerate(pages))
    return f'''<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink"
     xmlns:inkscape="http://www.inkscape.org/namespaces/inkscape"
     xmlns:sodipodi="http://sodipodi.sourceforge.net/DTD/sodipodi-0.dtd"
     width="{w}mm" height="{h}mm" viewBox="0 0 {w} {h}">
<sodipodi:namedview id="vue" inkscape:document-units="mm" pagecolor="#ffffff" inkscape:pageopacity="0">{nv}</sodipodi:namedview>
<title>{escape(title)}</title>
<defs>{"".join(defs)}</defs>
{body}
</svg>
'''


def inkscape(*args):
    subprocess.run(["inkscape", *args], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


# ------------------------------------------------------------------ the communiqué (2 A4 pages)
W, H, GAP, M = 210.0, 297.0, 20.0, 18.0


def communique_svg():
    defs.clear()
    img = os.path.join(HERE, "images")
    os.makedirs(img, exist_ok=True)
    for f in ["photo_prototype.jpg", "ecran_drums.png", "ecran_fm1.png", "ecran_metal.png", "ecran_micro.png",
              "ecran_slicer.png", "ecran_dj.png"]:
        shutil.copy(os.path.join(LIVRET, "images", f), img)

    # page 1: the press release
    x = 0.0
    p1 = [rect(x, 0, W, H, WHITE), logo(x + M, 18, 1.2)]
    p1.append(text(x + W - M, 21.5, "COMMUNIQUÉ DE PRESSE", 3.0, 700, GREY, MONO, "end", 0.8))
    p1.append(text(x + W - M, 27, "[Ville], le [date]", 3.2, 400, PNK, SANS, "end"))
    p1.append(text(x + M, 50, "INSTRUMENT DE MUSIQUE · OPEN SOURCE · DIY", 2.8, 700, GREY, MONO, ls=0.7))
    p1.append(rect(x + M, 53, 12, 0.9, GRN))
    p1.append(flow(x + M, 57, W - 2 * M, 40, "GRV·MINI, l'instrument de musique électronique qu'on fabrique soi-même",
                   11, 800, INK, 1.1, label="titre"))
    p1.append(flow(x + M, 98, W - 2 * M, 28,
                   "Seize touches lumineuses, huit potards, un écran : GRV·MINI est à la fois une boîte à rythmes, un "
                   "synthétiseur et un échantillonneur portable, entièrement libre. Ses plans et son code sont publics, pour "
                   "que chacun puisse le construire, le comprendre et le transformer.", 4.6, 400, INK, 1.4, label="chapô"))
    p1.append(image(x + M, 129, W - 2 * M, 60, "photo_prototype.jpg", label="photo"))
    p1.append(text(x + W - M, 193, "Premier prototype, 32 touches · © [crédit photo]", 2.5, 400, GREY, SANS, "end", italic=True))
    cw = (W - 2 * M - 8) / 2
    col1 = ("Un instrument complet, sans ordinateur. GRV·MINI réunit plus de trente façons de jouer : boîtes à rythmes, "
            "synthétiseurs FM et acid, sirène dub, un échantillonneur qui enregistre les sons alentour par son entrée micro, "
            "un découpeur de samples, deux platines DJ, seize effets combinables et des modes génératifs. Tout tourne en "
            "temps réel sur un petit processeur ESP32-S3.\n\n"
            "Un projet ouvert. Né d'un instrument personnel, GrvEP, le projet s'est construit à deux : le moteur sonore et le "
            "prototype matériel de sevenist, l'interface et les modes de jeu de [Nom]. Le code est public et documenté en "
            "français ; il s'appuie sur d'autres projets libres (Felucca, Mutable Instruments, SOPHIE).")
    col2 = ("Accessible. Un simulateur fait tourner le même programme sur un ordinateur, un téléphone Android ou dans un "
            "navigateur : on découvre l'instrument avant de le fabriquer. Sons, thèmes graphiques et personnages se changent "
            "sans écrire de code, en déposant des fichiers sur la carte SD.\n\n"
            "En résidence. GRV·MINI se prête aux ateliers de fabrication, à la collecte sonore d'un lieu et à la performance "
            "live : chaque résidence peut repartir avec ses propres instruments, ses sons et sa documentation, publiés "
            "librement.")
    p1.append(flow(x + M, 200, cw, 74, col1, 3.1, 300, INK, 1.45, label="texte colonne 1"))
    p1.append(flow(x + M + cw + 8, 200, cw, 56, col2, 3.1, 300, INK, 1.45, label="texte colonne 2"))
    p1.append(rect(x + M + cw + 8, 259, 1.2, 12, PNK))
    p1.append(flow(x + M + cw + 12, 260, cw - 4, 14, "« [Une phrase de l'auteur·rice sur l'intention du projet.] »",
                   3.6, 400, PNK, 1.35, label="citation"))
    p1.append(rect(x + M, H - 20, W - 2 * M, 0.3, LIGHT))
    p1.append(text(x + M, H - 13, "CONTACT", 2.5, 700, GREY, MONO, ls=0.6))
    p1.append(text(x + M + 18, H - 13, "[Nom Prénom] · [e-mail] · [téléphone]", 3.0, 400, PNK))
    p1.append(text(x + W - M, H - 13, "GRV·MINI  1/2", 2.5, 700, GREY, MONO, "end", 0.8))

    # page 2: the fact sheet
    x = W + GAP
    p2 = [rect(x, 0, W, H, PAPER), logo(x + M, 18, 1.2)]
    p2.append(text(x + W - M, 21.5, "FICHE TECHNIQUE", 3.0, 700, GREY, MONO, "end", 0.8))
    p2.append(text(x + M, 50, "EN BREF", 2.8, 700, GREY, MONO, ls=0.7))
    p2.append(rect(x + M, 53, 12, 0.9, BLU))
    p2.append(text(x + M, 66, "GRV·MINI", 12, 800, INK))
    specs = [("TYPE", "Instrument électronique portable : boîte à rythmes, synthétiseur, échantillonneur"),
             ("PROCESSEUR", "ESP32-S3 (Espressif)"),
             ("COMMANDES", "16 touches lumineuses + F1 à F4, 8 potards à LED, 2 encodeurs cliquables, joystick, 4 boutons"),
             ("ÉCRAN", "TFT couleur 128 × 160"),
             ("AUDIO", "Codec stéréo 44,1 kHz ; casque, jack, haut-parleur ; entrée micro / ligne"),
             ("MIDI", "USB (appareil MIDI) et prise MIDI"),
             ("STOCKAGE", "Carte micro SD : sons WAV / MP3, projets, thèmes"),
             ("MODES", "Plus de 30 : rythmes, synthés, samples, DJ, effets, génératif"),
             ("SIMULATEUR", "Linux, Windows, Android, navigateur web"),
             ("CODE", "C++, public et documenté : github.com/clement-chupin/SynthBox"),
             ("LICENCE", "CC BY-NC-SA 4.0, vente permise si tout est ouvert"),
             ("STATUT", "Second prototype fonctionnel, 2026")]
    lw = 104
    y = 78
    for k, v in specs:
        p2.append(text(x + M, y + 3, k, 2.5, 700, GREY, MONO, ls=0.5))
        lines = 2 if len(v) > 58 else 1
        p2.append(flow(x + M + 26, y, lw - 26, 5.2 * lines + 1, v, 3.2, 400 if k != "LICENCE" else 400,
                       PNK if v.startswith("[") else INK, 1.4, label=k.lower()))
        y += 5.2 * lines + 3.2
        p2.append(rect(x + M, y - 1.6, lw, 0.25, LIGHT))
    rx_ = x + M + lw + 8
    rw = W - 2 * M - lw - 8
    p2.append(text(rx_, 81, "LE DOSSIER", 2.5, 700, GREY, MONO, ls=0.6))
    p2.append(flow(rx_, 83, rw, 52,
                   "1. Communiqué\n2. Livret et tutoriel\n3. Photos\n4. Logo\n5. Plan de l'instrument\n6. Écrans des modes "
                   "et menus\n7. Vidéos et bande démo", 3.0, 400, INK, 1.5, label="contenu"))
    p2.append(text(rx_, 136, "DROITS", 2.5, 700, GREY, MONO, ls=0.6))
    p2.append(flow(rx_, 138, rw, 26, "Visuels libres pour la presse et la présentation du projet, avec la mention © [Nom] / "
                   "GRV·MINI.", 3.0, 400, INK, 1.4, label="droits"))
    p2.append(text(rx_, 168, "CONTACT", 2.5, 700, GREY, MONO, ls=0.6))
    p2.append(flow(rx_, 170, rw, 20, "[Nom Prénom]\n[e-mail]\n[site, Instagram]", 3.0, 400, PNK, 1.45, label="contact"))
    # a strip of screens
    shots = [("drums", "DRUMS"), ("fm1", "FM1"), ("metal", "METAL"), ("micro", "SAMPL"), ("slicer", "SLICER"), ("dj", "DJ")]
    sw_, sh_ = 26.0, 32.5
    gap = (W - 2 * M - 6 * sw_) / 5
    p2.append(text(x + M, 222, "À L'ÉCRAN", 2.5, 700, GREY, MONO, ls=0.6))
    for i, (f, n) in enumerate(shots):
        sx = x + M + i * (sw_ + gap)
        sy = 226
        p2.append(rect(sx - 0.8, sy - 0.8, sw_ + 1.6, sh_ + 1.6, INK, rx=1.2))
        p2.append(image(sx, sy, sw_, sh_, f"ecran_{f}.png", slice_=False, label=f"écran {n}"))
        p2.append(text(sx, sy + sh_ + 5, n, 2.6, 700, INK, MONO, ls=0.4))
    p2.append(rect(x + M, H - 20, W - 2 * M, 0.3, LIGHT))
    p2.append(text(x + M, H - 13, "github.com/clement-chupin/SynthBox", 2.8, 700, INK, MONO))
    p2.append(text(x + W - M, H - 13, "GRV·MINI  2/2", 2.5, 700, GREY, MONO, "end", 0.8))

    body = (f'<g inkscape:groupmode="layer" id="calque1" inkscape:label="Communiqué">{"".join(p1)}</g>'
            f'<g inkscape:groupmode="layer" id="calque2" inkscape:label="Fiche technique">{"".join(p2)}</g>')
    return svg_doc(W, H, [("Communiqué", 0.0), ("Fiche technique", W + GAP)], body, "GRV·MINI — communiqué de presse")


# ------------------------------------------------------------------ the logo files
def logo_files(dst):
    os.makedirs(dst, exist_ok=True)
    variants = {"logo": (INK, False), "logo_fond-sombre": (WHITE, False),
                "logo_complet": (INK, True), "logo_complet_fond-sombre": (WHITE, True)}
    for name, (ink, word) in variants.items():
        defs.clear()
        body = logo(0, 0, 1.0, outline=ink)
        if word:
            body += text(19.5, 12.6, "GRV·MINI", 13, 800, ink, SANS, ls=0.3)
        src = svg_doc(90 if word else 16, 16, [], body, "GRV·MINI")
        tmp = os.path.join(dst, name + ".src.svg")
        open(tmp, "w", encoding="utf-8").write(src)
        inkscape(tmp, "--export-area-drawing", "--export-margin=1", "--export-text-to-path", "--export-plain-svg",
                 f"--export-filename={os.path.join(dst, name + '.svg')}")
        inkscape(tmp, "--export-area-drawing", "--export-margin=1", "--export-width=2000",
                 f"--export-filename={os.path.join(dst, name + '.png')}")
        os.remove(tmp)


# ------------------------------------------------------------------ the screens (HWV2 simulator)
MODES = [("DRUMS", "drums", True), ("METAL", "metal", True), ("MACHN", "machine", True), ("TRIG", "trig", True),
         ("ALEA", "alea", True), ("EUCLI", "eucli", True), ("SIREN", "siren", True), ("FM1", "fm1", True),
         ("303S", "303s", True), ("I303", "i303", True), ("RACK", "rack", True), ("MASTER", "master", True),
         ("GEST", "gest", False), ("LOOP", "loop", False), ("DUO", "duo", False), ("LIFE", "life", False),
         ("SWARM", "swarm", False), ("GEN", "gen", False), ("MOD", "mod", False), ("OMNI", "omni", False),
         ("NOISE", "noise", False), ("LPLY", "lightplay", False), ("PARAM", "param", False), ("INPUT", "input", False)]
NAVS = [("classic", "minimaliste"), ("game", "standard"), ("indus", "industriel"), ("list", "liste"),
        ("carousel", "carrousel"), ("dungeon", "donjon"), ("platform", "plateforme"), ("space", "espace"),
        ("board", "plateau")]


def screens(dst):
    modes, menus = os.path.join(dst, "modes"), os.path.join(dst, "menus")
    os.makedirs(modes, exist_ok=True)
    os.makedirs(menus, exist_ok=True)
    for f, n in [("dj", "dj"), ("slicer", "slicer"), ("micro", "sampl"), ("fx", "effets"), ("rec", "rec")]:
        shutil.copy(os.path.join(LIVRET, "images", f"ecran_{f}.png"), os.path.join(modes, f"ecran_{n}.png"))
    if not os.path.exists(SIM):
        print("!! no HWV2 simulator (cd simulator && ./build.sh hwv2): the screens from the booklet only")
        return
    tmp = tempfile.mkdtemp(prefix="presse_")
    lines = []
    for m, n, seq in MODES:
        lines += [f"mode {m}", "wait 400"] + (["hwfn 1 press", "wait 1500"] if seq else ["wait 1100"])
        lines += [f"screen ppm {tmp}/m_{n}.ppm"] + (["hwfn 1 press", "wait 200"] if seq else [])
    for u, n in NAVS:
        lines += ["mode FM1", "wait 300", f"ui {u}", "wait 100", "encpush A", "wait 1500", f"screen ppm {tmp}/n_{n}.ppm"]
    open(os.path.join(tmp, "s.txt"), "w").write("\n".join(lines) + "\n")
    subprocess.run([SIM, "--test", os.path.join(tmp, "s.txt")], cwd=ROOT, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    for f in sorted(os.listdir(tmp)):
        if f.endswith(".ppm"):
            im = Image.open(os.path.join(tmp, f))
            im = im.resize((im.width * 6, im.height * 6), Image.NEAREST)
            d, n = (modes, "ecran_") if f.startswith("m_") else (menus, "menu_")
            im.save(os.path.join(d, n + f[2:-4] + ".png"), optimize=True)
    shutil.rmtree(tmp)


# ------------------------------------------------------------------ the videos
VIDEOS = [("fm1", "modes", "01_fm1_synthe-fm"), ("303s", "modes", "02_303s_basse-acid"), ("metal", "modes", "03_metal_percussions"),
          ("nav_minimaliste", "navigations", "01_minimaliste"), ("nav_standard", "navigations", "02_standard"),
          ("nav_industriel", "navigations", "03_industriel"), ("nav_liste", "navigations", "04_liste"),
          ("nav_carrousel", "navigations", "05_carrousel"), ("nav_donjon", "navigations", "06_donjon"),
          ("nav_plateforme", "navigations", "07_plateforme"), ("nav_espace", "navigations", "08_espace"),
          ("nav_plateau", "navigations", "09_plateau"), ("nav_chateau", "navigations", "10_theme-chateau")]
REEL = ["fm1", "303s", "metal", "nav_standard", "nav_donjon", "nav_industriel"]


def videos(dst, reel=True):
    src = os.path.join(ROOT, "docs", "videos")
    thumbs = os.path.join(dst, "vignettes")
    os.makedirs(thumbs, exist_ok=True)
    for f, sub, n in VIDEOS:
        os.makedirs(os.path.join(dst, sub), exist_ok=True)
        shutil.copy(os.path.join(src, f + ".mp4"), os.path.join(dst, sub, n + ".mp4"))
        subprocess.run(["ffmpeg", "-y", "-v", "error", "-ss", "6", "-i", os.path.join(src, f + ".mp4"), "-frames:v", "1",
                        "-q:v", "3", os.path.join(thumbs, f"{sub}_{n}.jpg")], check=True)
    if not reel:
        return
    args = ["ffmpeg", "-y", "-v", "error"]
    for f in REEL:
        args += ["-i", os.path.join(src, f + ".mp4")]
    fl = "".join(f"[{i}:v][{i}:a]" for i in range(len(REEL))) + f"concat=n={len(REEL)}:v=1:a=1[v][a0];[a0]loudnorm=I=-16[a]"
    args += ["-filter_complex", fl, "-map", "[v]", "-map", "[a]", "-c:v", "libx264", "-crf", "22", "-pix_fmt", "yuv420p",
             "-c:a", "aac", "-b:a", "160k", "-ar", "44100", "-movflags", "+faststart",
             os.path.join(dst, "00_GRV-MINI_bande-demo.mp4")]
    subprocess.run(args, check=True)


# ------------------------------------------------------------------ the kit
def main():
    svg = os.path.join(HERE, "communique_grv-mini.svg")
    if "--communique" in sys.argv or not os.path.exists(svg):
        open(svg, "w", encoding="utf-8").write(communique_svg())
        print("wrote", svg)
    pdf = os.path.join(HERE, "communique_grv-mini.pdf")
    inkscape(svg, "--export-type=pdf", f"--export-filename={pdf}")
    print("wrote", pdf)

    if os.path.exists(OUT):
        shutil.rmtree(OUT)
    d = lambda *p: os.path.join(OUT, *p)
    os.makedirs(d("01_communique"))
    shutil.copy(pdf, d("01_communique", "GRV-MINI_communique.pdf"))
    os.makedirs(d("02_livret"))
    shutil.copy(os.path.join(LIVRET, "livret_grv-mini.pdf"), d("02_livret", "GRV-MINI_livret.pdf"))
    tuto = os.path.join(ROOT, "docs", "tuto", "TUTO.pdf")
    if os.path.exists(tuto):
        shutil.copy(tuto, d("02_livret", "GRV-MINI_tutoriel.pdf"))
    os.makedirs(d("03_photos"))
    Image.open(os.path.join(ROOT, "images", "image.png")).convert("RGB").save(
        d("03_photos", "01_prototype-32-touches.jpg"), quality=93)
    shutil.copy(os.path.join(ROOT, "docs", "images", "hero.jpg"), d("03_photos", "02_prototype-32-touches_montage.jpg"))
    rendu = os.path.expanduser("~/projects/SevenistSynth_RitualMachine/docs/images/hero.png")
    if os.path.exists(rendu):
        shutil.copy(rendu, d("03_photos", "03_rendu-3d_sevenist.png"))
    logo_files(d("04_logo"))
    os.makedirs(d("05_instrument"))
    plan = os.path.join(ROOT, "docs", "hwv2_agencement.svg")
    inkscape(plan, "--export-text-to-path", "--export-plain-svg", f"--export-filename={d('05_instrument', 'GRV-MINI_plan.svg')}")
    inkscape(plan, "--export-width=3000", "--export-background=#ffffff", "--export-background-opacity=0",
             f"--export-filename={d('05_instrument', 'GRV-MINI_plan.png')}")
    screens(d("06_ecrans"))
    videos(d("07_videos"), reel="--no-video" not in sys.argv)
    shutil.copy(os.path.join(HERE, "LISEZMOI.txt"), d("00_LISEZMOI.txt"))

    z = OUT + ".zip"
    with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as zf:
        for base, _, files in os.walk(OUT):
            for f in sorted(files):
                p = os.path.join(base, f)
                zf.write(p, os.path.relpath(p, HERE))
    n = sum(len(f) for _, _, f in os.walk(OUT))
    print(f"wrote {OUT} ({n} files) and {z} ({os.path.getsize(z) / 1e6:.1f} MB)")


if __name__ == "__main__":
    main()
