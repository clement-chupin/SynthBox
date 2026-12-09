#!/usr/bin/env python3
"""Builds a GrvEP colour theme (HWV2's screen) from a folder: theme.txt (its 16 colours) and an optional fond.png (128 x 160).

    python3 tools/theme_build.py docs/themes/MONTHEME            -> build/themes/MONTHEME/{theme.txt, fond.bin}: copy that folder to
                                                                    the SD card as /THEMES/MONTHEME/ (PARAM's THEME card lists it)
    python3 tools/theme_build.py docs/themes/MONTHEME --flash    -> include/themes/MONTHEME.h too: a theme built into the firmware
                                                                    (add it to kBuiltinThemes[] in main.cpp's "THEMES" block)

theme.txt: NAV= (or BASE=) the navigation: MINIMALISTE (the grid), STANDARD (the world map), INDUSTRIEL, LISTE, CARROUSEL, DONJON,
PLATEFORME, ESPACE, PLATEAU (MINIMALISTE if absent); ONGLET=NAME:LABEL,LABEL,... (as many lines as tabs, 8 at most: the first one
replaces the factory tabs; the labels are the modes' names on screen: FM1, DRUMS, SIREN...; the recents stay the first tab);
COLONNES=2..4 (the grid's columns); one "KEY=RRGGBB" a
line for the 16 colours (BLACK WHITE GREY DARK RED ORANGE YELLOW LIME GREEN TEAL CYAN BLUE VIOLET PINK SAND;
a missing one keeps the standard colour), NAME=... (12 characters at most). fond.png: each pixel takes the nearest of the theme's 16
colours; a transparent pixel (alpha < 128) or magenta FF00FF is "no background" (the screen's own black there). fond.bin: 128 x 160,
4 bits a pixel, two pixels a byte (x even: the low nibble), 0 = no background, 1..15 = the colours in the order above.
sprites/*.png: one sprite each (64 x 64 at most), named after its role (docs/themes/README.md: heros.png, mode_fm1.png, coffre.png...),
its colours brought to the theme's 16 like the background (transparent: alpha < 128 or FF00FF) -> sprites.bin (48 KB at most).
Needs Pillow (pip install pillow, or apt install python3-pil).
"""
import os
import sys

KEYS = ["BLACK", "WHITE", "GREY", "DARK", "RED", "ORANGE", "YELLOW", "LIME", "GREEN", "TEAL", "CYAN", "BLUE", "VIOLET", "PINK", "SAND"]
STANDARD = {  # src/hwv2/color_hwv2.cpp's kGrvPalette
    "BLACK": 0x000000, "WHITE": 0xF2F2F2, "GREY": 0x8C8C9C, "DARK": 0x2E3146, "RED": 0xFF3355, "ORANGE": 0xFF8A1E,
    "YELLOW": 0xFFE436, "LIME": 0xA8F040, "GREEN": 0x2ED26A, "TEAL": 0x1FB8A6, "CYAN": 0x44D8FF, "BLUE": 0x3C74FF,
    "VIOLET": 0xA866FF, "PINK": 0xFF6EC4, "SAND": 0xE8C878,
}


NAVS = ("MINIMALISTE", "GRILLE", "STANDARD", "JEU", "CARTE", "INDUSTRIEL", "LISTE", "CARROUSEL", "DONJON", "PLATEFORME", "ESPACE",
        "PLATEAU", "METRO")


def read_theme(path):
    pal, name, base, layout = dict(STANDARD), None, "MINIMALISTE", []
    for line in open(path, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if "=" not in line:
            continue
        k, v = (t.strip() for t in line.split("=", 1))
        k = k.upper()
        if k == "NAME":
            name = v.upper()[:12]
        elif k in ("BASE", "NAV"):
            base = v.upper()
            if base not in NAVS:
                sys.exit(f"{k}={base}: one of " + ", ".join(NAVS))
        elif k in ("ONGLET", "COLONNES"):
            layout.append(f"{k}={v}")
        elif k in pal:
            pal[k] = int(v.lstrip("#"), 16) & 0xFFFFFF
        else:
            print(f"  ? {k}: not a key of the theme (ignored)")
    return name, pal, base, layout


def build_bg(png, pal):
    from PIL import Image
    im = Image.open(png).convert("RGBA")
    if im.size != (128, 160):
        sys.exit(f"{png}: {im.size[0]} x {im.size[1]}, 128 x 160 expected")
    cols = [pal[k] for k in KEYS]
    out = bytearray(128 * 160 // 2)
    for y in range(160):
        for x in range(128):
            r, g, b, a = im.getpixel((x, y))
            if a < 128 or (r, g, b) == (255, 0, 255):
                idx = 0
            else:
                best, idx = None, 0
                for i, c in enumerate(cols):
                    d = (r - (c >> 16)) ** 2 + (g - ((c >> 8) & 255)) ** 2 + (b - (c & 255)) ** 2
                    if best is None or d < best:
                        best, idx = d, i + 1
            o = y * 64 + x // 2
            out[o] |= idx if x % 2 == 0 else idx << 4
    return bytes(out)


def nearest(pal, r, g, b):
    best, idx = None, 1
    for i, k in enumerate(KEYS):
        c = pal[k]
        d = (r - (c >> 16)) ** 2 + (g - ((c >> 8) & 255)) ** 2 + (b - (c & 255)) ** 2
        if best is None or d < best:
            best, idx = d, i + 1
    return idx


def build_sprites(folder, pal):
    """sprites/*.png -> sprites.bin (theme_sprites.inc): "GSP1", u16 count, u16 0, {name[16], w, h, u16 0, u32 offset} each, the pixels."""
    import struct
    from PIL import Image
    entries, data = [], bytearray()
    for fn in sorted(os.listdir(folder)):
        if not fn.lower().endswith(".png"):
            continue
        nm = os.path.splitext(fn)[0].lower()
        if len(nm) > 15:
            sys.exit(f"{fn}: a name of 15 characters at most")
        im = Image.open(os.path.join(folder, fn)).convert("RGBA")
        w, h = im.size
        if w > 64 or h > 64:
            sys.exit(f"{fn}: {w} x {h}, 64 x 64 at most")
        px = bytearray((w * h + 1) // 2)
        for y in range(h):
            for x in range(w):
                r, g, b, a = im.getpixel((x, y))
                v = 0 if a < 128 or (r, g, b) == (255, 0, 255) else nearest(pal, r, g, b)
                i = y * w + x
                px[i >> 1] |= v if i % 2 == 0 else v << 4
        entries.append((nm, w, h, len(data)))
        data += px
    out = bytearray(b"GSP1" + struct.pack("<HH", len(entries), 0))
    for nm, w, h, off in entries:
        out += nm.encode("ascii").ljust(16, b"\0") + struct.pack("<BBHI", w, h, 0, off)
    out += data
    if len(out) > 48 * 1024:
        sys.exit(f"sprites.bin: {len(out)} bytes, 48 KB at most (fewer or smaller sprites)")
    return bytes(out), [e[0] for e in entries]


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    src = sys.argv[1].rstrip("/")
    flash = "--flash" in sys.argv
    name, pal, base, layout = read_theme(os.path.join(src, "theme.txt"))
    name = name or os.path.basename(src).upper()[:12]
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    dst = os.path.join(root, "build", "themes", name)
    os.makedirs(dst, exist_ok=True)
    with open(os.path.join(dst, "theme.txt"), "w") as f:
        f.write(f"NAME={name}\nNAV={base}\n")
        for k in KEYS:
            f.write(f"{k}={pal[k]:06X}\n")
        for l in layout:
            f.write(l + "\n")
    bg = None
    png = os.path.join(src, "fond.png")
    if os.path.exists(png):
        bg = build_bg(png, pal)
        with open(os.path.join(dst, "theme.txt"), "a") as f:
            f.write("BG=fond.bin\n")
        open(os.path.join(dst, "fond.bin"), "wb").write(bg)
    sprd = os.path.join(src, "sprites")
    names = []
    if os.path.isdir(sprd):
        blob, names = build_sprites(sprd, pal)
        open(os.path.join(dst, "sprites.bin"), "wb").write(blob)
    elif os.path.exists(os.path.join(dst, "sprites.bin")):
        os.remove(os.path.join(dst, "sprites.bin"))
    print(f"{name}: {dst} ({'with' if bg else 'without'} a background, {len(names)} sprites{': ' + ' '.join(names) if names else ''})")
    if flash:
        ident = "".join(c if c.isalnum() else "_" for c in name)
        hdr = os.path.join(root, "include", "themes", f"{ident}.h")
        os.makedirs(os.path.dirname(hdr), exist_ok=True)
        with open(hdr, "w") as f:
            f.write(f"// Theme {name}, generated by tools/theme_build.py from {os.path.relpath(src, root)} (do not edit: rebuild it).\n#pragma once\n#include <stdint.h>\n")
            f.write(f"static const uint32_t kTheme_{ident}_pal[16] = {{0x000000, " + ", ".join(f"0x{pal[k]:06X}" for k in KEYS) + "};\n")
            if bg:
                f.write(f"static const uint8_t kTheme_{ident}_bg[10240] = {{\n")
                for i in range(0, len(bg), 32):
                    f.write("    " + ", ".join(str(b) for b in bg[i:i + 32]) + ",\n")
                f.write("};\n")
        print(f"  built in: {os.path.relpath(hdr, root)}")


if __name__ == "__main__":
    main()
