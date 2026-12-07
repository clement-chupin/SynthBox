#!/usr/bin/env python3
"""docs/tuto/TUTO.md -> docs/tuto/TUTO.pdf (and TUTO.html), with its style below.

Needs markdown and weasyprint: on Ubuntu / Debian `sudo apt install python3-markdown weasyprint` (pip refuses the system
Python there, PEP 668; a venv with `pip install markdown weasyprint` works too).
The screens in img/ come from the HWV2 simulator (`screen ppm`, 2x), the board from docs/hwv2_agencement.svg (tools/anim/grvanim.py).
"""
import os
import markdown
from weasyprint import HTML

HERE = os.path.dirname(os.path.abspath(__file__))

CSS = """
@page { size: A4; margin: 14mm 13mm 14mm 13mm;
        @bottom-right { content: counter(page) " / " counter(pages); font: 8pt 'DejaVu Sans'; color: #8a8d9c; } }
:root { --ink: #1c1e27; --soft: #5b5e6e; --line: #e3e5ec; --k1: #ff3355; --k2: #e6b800; --k3: #1fbf5a; --k4: #3d7bff;
        --r1: #22bfe6; --r2: #9a4dff; --r3: #ff5fb4; --vol: #9a9db0; }
body { font-family: 'DejaVu Sans', sans-serif; font-size: 9.6pt; color: var(--ink); line-height: 1.38; }
h1 { font-size: 26pt; letter-spacing: 1px; margin: 0 0 2mm 0; }
h2 { font-size: 13pt; margin: 6mm 0 3mm 0; padding: 1.6mm 3mm; color: #fff; border-radius: 2mm;
     background: linear-gradient(90deg, #2b2d3a, #4a3d7a); break-after: avoid; }
h3 { font-size: 11.5pt; margin: 0 0 2mm 0; }
.cover { text-align: center; }
.cover img { width: 112mm; margin-top: 2mm; }
.sub { color: var(--soft); font-size: 10.5pt; margin: 0; }
table { border-collapse: collapse; width: 100%; font-size: 8.8pt; }
td, th { padding: 1.4mm 2mm; border-bottom: 1px solid var(--line); vertical-align: middle; text-align: left; }
th { color: var(--soft); font-weight: normal; font-size: 8pt; }
.legend td:first-child { width: 22mm; white-space: nowrap; }
.legend td:nth-child(2) { width: 33mm; }
.dot { display: inline-block; width: 3.4mm; height: 3.4mm; border-radius: 50%; margin-right: 0.8mm; border: 0.6mm solid #2b2d3a; vertical-align: middle; }
.dot.vol { background: #f2f2f2; } .dot.k1 { background: var(--k1); } .dot.k2 { background: var(--k2); } .dot.k3 { background: var(--k3); }
.dot.k4 { background: var(--k4); } .dot.r1 { background: var(--r1); } .dot.r2 { background: var(--r2); } .dot.r3 { background: var(--r3); }
.tag { display: inline-block; padding: 0.3mm 1.6mm; border-radius: 1.2mm; font-size: 7.4pt; font-weight: bold; color: #fff; background: #3a3d4c; }
.tag.f { background: linear-gradient(90deg, #1fbf5a, #ff3355, #3d7bff, #e6b800); }
.tag.b { background: #565a6e; } .tag.p { background: #2f6b45; } .tag.rec { background: #d62844; }
.tip { margin-top: 3mm; padding: 2.2mm 3mm; background: #f3f1fb; border-left: 1.2mm solid #7a5cff; border-radius: 1.2mm; font-size: 8.8pt; color: #3a3550; }
.mode { display: flex; gap: 5mm; align-items: flex-start; margin: 0 0 3mm 0; padding: 2.6mm; border: 1px solid var(--line);
        border-radius: 2.5mm; break-inside: avoid; background: #fbfbfd; }
.shot { flex: 0 0 30mm; }
.shot img { width: 30mm; border-radius: 1.6mm; border: 1.2mm solid #15161c; display: block; }
.shot p, .txt p { margin: 0; }
.txt { flex: 1; }
.txt ul { margin: 0; padding-left: 4.5mm; }
.txt li { margin: 0 0 1.1mm 0; }
.logo { display: inline-block; width: 6.4mm; height: 6.4mm; line-height: 6.4mm; border-radius: 1.6mm; color: #fff; text-align: center;
        font-size: 9pt; margin-right: 1.5mm; vertical-align: 0.3mm; }
.l-menu { background: #2fa36b; } .l-synth { background: var(--k1); } .l-acid { background: #f08a1c; } .l-drum { background: #d62844; }
.l-metal { background: #8c5cff; } .l-siren { background: #e65aa8; } .l-dj { background: #22a6c9; } .l-mic { background: #e0b400; }
.l-mix { background: #5b6075; } .l-fx { background: #7a4cff; } .l-rec { background: #d62844; } .l-param { background: #6c7085; }
strong { color: #111; }
code { font-size: 8.4pt; background: #eef0f5; padding: 0 1mm; border-radius: 1mm; }
.foot { margin-top: 6mm; text-align: center; color: var(--soft); font-size: 8pt; }
"""


def main():
    md = open(os.path.join(HERE, "TUTO.md"), encoding="utf-8").read()
    body = markdown.markdown(md, extensions=["md_in_html", "tables"])
    html = f'<!doctype html><html lang="fr"><head><meta charset="utf-8"><title>GRV·MINI — prise en main</title><style>{CSS}</style></head><body>{body}</body></html>'
    open(os.path.join(HERE, "TUTO.html"), "w", encoding="utf-8").write(html)
    HTML(string=html, base_url=HERE).write_pdf(os.path.join(HERE, "TUTO.pdf"))
    print(os.path.join(HERE, "TUTO.pdf"))


if __name__ == "__main__":
    main()
