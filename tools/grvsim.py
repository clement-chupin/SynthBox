#!/usr/bin/env python3
"""Le simulateur du GRV-mini en Python, dessiné comme les vidéos de présentation (2026-12-08, le propriétaire : « les vidéos générés
par tools/anim/grvanim.py : un simulateur sous la même forme [...] sous la forme d'un script python »).

    python3 tools/grvsim.py                 # le simulateur (fenêtre redimensionnable, le son par la carte son)
    python3 tools/grvsim.py --carte DOSSIER # la « carte SD » du simulateur (par défaut : ~/Music, comme grvep_sim)

Il faut pygame (`pip install pygame`, ou un venv : `python3 -m venv ~/.venvs/grvsim && ~/.venvs/grvsim/bin/pip install pygame`).
Le cœur est le vrai firmware, en C++ (src/), compilé en bibliothèque (simulator/build_hwv2/libgrvsim.so ; grvsim.dll sous Windows) :
le script la compile au premier lancement s'il ne la trouve pas (cmake, comme simulator/build.sh hwv2). Le dessin est l'habillage
de tools/anim/habillage/, rendu par `python3 tools/anim/grvanim.py simpack` dans simulator/skin/ (le même que celui des vidéos et de
l'exécutable) : la planche, puis à chaque image l'écran, les touches éclairées par leur LED, tenues, les LEDs, les aiguilles des
potards, les repères des encodeurs, PLAY / B1-B3, le chapeau du joystick.

Souris : une touche / un bouton tenu tant que le clic l'est ; un potard tiré vers le haut / le bas (ou la molette) ; un encodeur
tiré (un cran par 24 px) ou la molette, un clic sans tirer = son poussoir ; le joystick tiré (il revient au centre), un clic sur son
chapeau = son poussoir. Clavier (par position, l'AZERTY marche aussi) : les 4 x 4 = 1 2 3 4 / Q W E R / A S D F / Z X C V, F1-F4,
PLAY B1 B2 B3 = 7 8 9 0, le joystick = les flèches, son poussoir = Entrée, l'encodeur A = [ ], l'encodeur B = ; '.
"""
import ctypes, os, subprocess, sys, time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
SKIN = os.path.join(ROOT, "simulator", "skin")
BUILD = os.path.join(ROOT, "simulator", "build_hwv2")
LIB = os.path.join(BUILD, "grvsim.dll" if os.name == "nt" else "libgrvsim.so")

try:
    import pygame
except ImportError:
    sys.exit("pygame manque : pip install pygame (ou ~/.venvs/grvsim/bin/python tools/grvsim.py)")


def build_lib():
    """La bibliothèque du cœur (le firmware), compilée si elle manque."""
    if os.path.exists(LIB):
        return
    print("Première fois : compilation du cœur (quelques minutes)...")
    if not os.path.exists(os.path.join(BUILD, "CMakeCache.txt")):
        os.makedirs(BUILD, exist_ok=True)
        subprocess.run(["cmake", "..", "-DCMAKE_BUILD_TYPE=Release", "-DGRVEP_HWV2=ON"], cwd=BUILD, check=True)
    subprocess.run(["cmake", "--build", ".", "--target", "grvsim", "-j", str(os.cpu_count() or 4)], cwd=BUILD, check=True)


def load_lib():
    build_lib()
    lib = ctypes.CDLL(LIB)
    for name, args, res in [
        ("grv_start", [], ctypes.c_int), ("grv_ready", [], ctypes.c_int), ("grv_stop", [], None),
        ("grv_screen", [ctypes.POINTER(ctypes.c_uint32)], None), ("grv_leds", [ctypes.POINTER(ctypes.c_uint8)], ctypes.c_int),
        ("grv_pad", [ctypes.c_int] * 3, None), ("grv_fn", [ctypes.c_int] * 2, None), ("grv_button", [ctypes.c_int] * 2, None),
        ("grv_knob", [ctypes.c_int, ctypes.c_float], None), ("grv_knob_pos", [ctypes.c_int], ctypes.c_float),
        ("grv_enc", [ctypes.c_int] * 2, None), ("grv_enc_push", [ctypes.c_int] * 2, None), ("grv_enc_total", [ctypes.c_int], ctypes.c_int),
        ("grv_joy", [ctypes.c_float, ctypes.c_float, ctypes.c_int], None), ("grv_release_all", [], None),
        ("grv_pad_held", [ctypes.c_int] * 2, ctypes.c_int), ("grv_fn_held", [ctypes.c_int], ctypes.c_int),
        ("grv_button_held", [ctypes.c_int], ctypes.c_int), ("grv_enc_push_held", [ctypes.c_int], ctypes.c_int)]:
        f = getattr(lib, name)
        f.argtypes, f.restype = args, res
    return lib


# ---- the skin (simulator/skin/layout.txt: every place in base.png's pixels) ----
class Skin:
    def __init__(self, d):
        self.img = {}
        self.pads, self.fns, self.leds, self.knobs, self.encs, self.btns = {}, {}, [], {}, {}, {}
        for line in open(os.path.join(d, "layout.txt")):
            p = line.split()
            if not p or p[0].startswith("#"):
                continue
            k = p[0]
            if k == "base":
                self.base = self.load(d, p[1]); self.W, self.H = int(p[2]), int(p[3])
            elif k == "screen":
                self.screen = pygame.Rect(*map(int, p[1:5]))
            elif k in ("pad", "fn"):
                key = dict(b=pygame.Rect(*map(int, p[2:6])), led=int(p[6]), light=self.load(d, p[7]), held=self.load(d, p[8]),
                           glow=self.load(d, p[9]), text=self.load(d, p[10]))
                (self.pads if k == "pad" else self.fns)[int(p[1])] = key
            elif k == "led":
                self.leds.append(dict(b=pygame.Rect(*map(int, p[2:6])), led=int(p[6]), img=self.load(d, p[7]), glow=self.load(d, p[8])))
            elif k == "knob":
                self.knobs[int(p[1])] = dict(b=pygame.Rect(*map(int, p[2:6])), needle=self.load(d, p[6]))
            elif k == "enc":
                self.encs[int(p[1])] = dict(b=pygame.Rect(*map(int, p[2:6])), mark=self.load(d, p[6]), push=self.load(d, p[7]))
            elif k == "btn":
                self.btns[int(p[1])] = dict(b=pygame.Rect(*map(int, p[2:6])), held=self.load(d, p[6]))
            elif k == "joy":
                self.joy = pygame.Rect(*map(int, p[1:5])); self.cap = int(p[5])
                self.joyimg, self.joyclick = self.load(d, p[6]), self.load(d, p[7])

    def load(self, d, name):
        if name == "-":
            return None
        if name not in self.img:
            self.img[name] = pygame.image.load(os.path.join(d, name)).convert_alpha()
        return self.img[name]


def seen(c):   # the chain shows code (r, g, b) as (g, b, r), dimmed by its brightness: shown x3 (grvanim.py's seen())
    r, g, b = c
    return (min(255, g * 3), min(255, b * 3), min(255, r * 3))


def tinted(img, rgb, alpha):
    """A white element in a colour (its alpha scaled), as grvanim.py's tint()."""
    out = img.copy()
    out.fill((rgb[0], rgb[1], rgb[2], int(max(0.0, min(1.0, alpha)) * 255)), special_flags=pygame.BLEND_RGBA_MULT)
    return out


def centered(img, rect):
    return img.get_rect(center=rect.center)


class Sim:
    def __init__(self, lib, skin):
        self.lib, self.s = lib, skin
        self.scr = (ctypes.c_uint32 * (128 * 160))()
        self.leds = (ctypes.c_uint8 * (35 * 3))()
        self.ptr = None            # what the mouse holds: (kind, idx, lastY, acc, moved)
        self.kb = [False] * 4      # left right up down

    def led(self, i):
        return seen((self.leds[i * 3], self.leds[i * 3 + 1], self.leds[i * 3 + 2]))

    # ---- drawing (grvanim.py's Painter.frame(), in the same order) ----
    def draw(self, surf):
        L, s = self.lib, self.s
        L.grv_screen(self.scr)
        L.grv_leds(self.leds)
        surf.blit(s.base, (0, 0))
        raw = bytes(self.scr)   # 0x00RRGGBB, little endian: B G R 0
        shot = pygame.image.frombuffer(raw, (128, 160), "BGRA").convert()
        surf.blit(pygame.transform.scale(shot, s.screen.size), s.screen.topleft)
        def key(k, held):
            c = self.led(k["led"])
            lum = max(c) / 255.0
            if lum > 0.12 and k["glow"]:
                surf.blit(tinted(k["glow"], c, 120 / 255), centered(k["glow"], k["b"]))
            if k["light"]:
                surf.blit(tinted(k["light"], c, min(1.0, 0.1 + lum * 1.2)), k["b"].topleft)
            if held and k["held"]:
                surf.blit(k["held"], k["b"].topleft)
        for i in range(4):
            key(s.fns[i], L.grv_fn_held(i))
            if s.fns[i]["text"]:
                surf.blit(s.fns[i]["text"], s.fns[i]["b"].topleft)
        for i in range(16):
            key(s.pads[i], L.grv_pad_held(i // 4, i % 4))
        for d in s.leds:
            c = self.led(d["led"])
            if sum(c) > 30 and d["glow"]:
                surf.blit(tinted(d["glow"], c, 200 / 255), centered(d["glow"], d["b"]))
            if d["img"]:
                surf.blit(tinted(d["img"], tuple(int(29 + v * 0.88) for v in c), 1.0), d["b"].topleft)
        for k, kn in s.knobs.items():
            if kn["needle"]:
                im = pygame.transform.rotozoom(kn["needle"], 135 - 270 * L.grv_knob_pos(k), 1.0)
                surf.blit(im, centered(im, kn["b"]))
        for e, en in s.encs.items():
            if en["mark"]:
                im = pygame.transform.rotozoom(en["mark"], -L.grv_enc_total(e) * 360 / 16, 1.0)
                surf.blit(im, centered(im, en["b"]))
            if L.grv_enc_push_held(e) and en["push"]:
                surf.blit(en["push"], en["b"].topleft)
        for i, bt in s.btns.items():
            if L.grv_button_held(i) and bt["held"]:
                surf.blit(bt["held"], bt["b"].topleft)
        r = s.joy.w / 2 - s.cap
        jx, jy, click = self.joy
        cx, cy = s.joy.centerx + jx * r, s.joy.centery - jy * r
        im = s.joyclick if click and s.joyclick else s.joyimg
        if im:
            surf.blit(im, (cx - s.cap, cy - s.cap))

    # ---- input (sim_window_hwv2.cpp's) ----
    joy = (0.0, 0.0, 0)

    def set_joy(self, x, y, click):
        self.joy = (max(-1.0, min(1.0, x)), max(-1.0, min(1.0, y)), click)
        self.lib.grv_joy(self.joy[0], self.joy[1], click)

    def joy_keys(self):
        self.set_joy((1 if self.kb[1] else 0) - (1 if self.kb[0] else 0), (1 if self.kb[2] else 0) - (1 if self.kb[3] else 0), self.joy[2])

    @staticmethod
    def in_circle(rect, x, y):
        return (x - rect.centerx) ** 2 + (y - rect.centery) ** 2 <= (rect.w / 2) ** 2

    def joy_point(self, x, y):
        r = self.s.joy.w / 2 - self.s.cap
        self.set_joy((x - self.s.joy.centerx) / r, -(y - self.s.joy.centery) / r, self.joy[2])

    def down(self, x, y):
        L, s = self.lib, self.s
        for k, kn in s.knobs.items():
            if self.in_circle(kn["b"], x, y):
                self.ptr = ["knob", k, y, 0, False]; return
        for e, en in s.encs.items():
            if self.in_circle(en["b"], x, y):
                self.ptr = ["enc", e, y, 0, False]; return
        for i, f in s.fns.items():
            if f["b"].collidepoint(x, y):
                L.grv_fn(i, 1); self.ptr = ["fn", i, y, 0, False]; return
        for i, p in s.pads.items():
            if p["b"].collidepoint(x, y):
                L.grv_pad(i // 4, i % 4, 1); self.ptr = ["pad", i, y, 0, False]; return
        for i, b in s.btns.items():
            if b["b"].collidepoint(x, y):
                L.grv_button(i, 1); self.ptr = ["btn", i, y, 0, False]; return
        if self.in_circle(s.joy, x, y):
            r = s.joy.w / 2 - s.cap
            cx, cy = s.joy.centerx + self.joy[0] * r, s.joy.centery - self.joy[1] * r
            onCap = (x - cx) ** 2 + (y - cy) ** 2 <= s.cap ** 2
            self.ptr = ["joy", 1 if onCap else 0, y, 0, False]
            if not onCap:
                self.joy_point(x, y)

    def move(self, x, y):
        p = self.ptr
        if not p:
            return
        dy = y - p[2]
        if p[0] == "knob":
            self.lib.grv_knob(p[1], self.lib.grv_knob_pos(p[1]) - dy / 300.0); p[2] = y
        elif p[0] == "enc":
            p[3] += -dy; p[2] = y
            while p[3] >= 24: self.lib.grv_enc(p[1], 1); p[3] -= 24; p[4] = True
            while p[3] <= -24: self.lib.grv_enc(p[1], -1); p[3] += 24; p[4] = True
        elif p[0] == "joy":
            if p[1] == 1 and abs(dy) > 8:
                p[1] = 0
            if p[1] == 0:
                self.joy_point(x, y)

    def up(self):
        p, L = self.ptr, self.lib
        self.ptr = None
        if not p:
            return
        if p[0] == "enc" and not p[4]:
            L.grv_enc_push(p[1], 1); time.sleep(0.06); L.grv_enc_push(p[1], 0)
        elif p[0] == "fn":
            L.grv_fn(p[1], 0)
        elif p[0] == "pad":
            L.grv_pad(p[1] // 4, p[1] % 4, 0)
        elif p[0] == "btn":
            L.grv_button(p[1], 0)
        elif p[0] == "joy":
            if p[1] == 1:
                self.set_joy(self.joy[0], self.joy[1], 1); time.sleep(0.06)
            self.set_joy(0, 0, 0); self.joy_keys()

    def wheel(self, x, y, d):
        for k, kn in self.s.knobs.items():
            if self.in_circle(kn["b"], x, y):
                self.lib.grv_knob(k, self.lib.grv_knob_pos(k) + d * 0.02); return
        for e, en in self.s.encs.items():
            if self.in_circle(en["b"], x, y):
                self.lib.grv_enc(e, d); return

    KEYS = {}

    def key(self, sc, down):
        L = self.lib
        pads = ["1234", "qwer", "asdf", "zxcv"]
        name = pygame.key.name(pygame.key.get_keycode(sc)) if hasattr(pygame.key, "get_keycode") else None
        # (by position: the scancodes of a QWERTY board)
        qwerty = {30: "1", 31: "2", 32: "3", 33: "4", 20: "q", 26: "w", 8: "e", 21: "r", 4: "a", 22: "s", 7: "d", 9: "f",
                  29: "z", 27: "x", 6: "c", 25: "v", 36: "7", 37: "8", 38: "9", 39: "0"}
        ch = qwerty.get(sc)
        for r, row in enumerate(pads):
            if ch and ch in row:
                L.grv_pad(r, row.index(ch), down); return
        if ch in ("7", "8", "9", "0"):
            L.grv_button("7890".index(ch), down); return
        fkeys = {58: 0, 59: 1, 60: 2, 61: 3}   # F1..F4
        if sc in fkeys:
            L.grv_fn(fkeys[sc], down); return
        arrows = {80: 0, 79: 1, 82: 2, 81: 3}  # left right up down
        if sc in arrows:
            self.kb[arrows[sc]] = down; self.joy_keys(); return
        if sc == 40:                           # Enter
            self.set_joy(self.joy[0], self.joy[1], 1 if down else 0); return
        if down:
            enc = {47: (0, -1), 48: (0, 1), 51: (1, -1), 52: (1, 1)}   # [ ] ; '
            if sc in enc:
                L.grv_enc(*enc[sc])


def main():
    args = sys.argv[1:]
    if "--carte" in args:
        os.environ["GRVEP_SD_ROOT"] = os.path.abspath(args[args.index("--carte") + 1])
    lib = load_lib()
    pygame.init()
    info = pygame.display.Info()
    wh = min(int(1132 * 2 / 3), int(info.current_h * 0.85)) if info.current_h > 0 else 755
    win = pygame.display.set_mode((wh * 1120 // 1132, wh), pygame.RESIZABLE)
    pygame.display.set_caption("GRV-mini - simulateur (Python)")
    skin = Skin(SKIN)
    canvas = pygame.Surface((skin.W, skin.H))
    lib.grv_start()
    sim = Sim(lib, skin)
    clock = pygame.time.Clock()

    def logical(pos):   # window pixels -> base.png's (letterboxed)
        ww, wh = win.get_size()
        s = min(ww / skin.W, wh / skin.H)
        return int((pos[0] - (ww - skin.W * s) / 2) / s), int((pos[1] - (wh - skin.H * s) / 2) / s)

    running = True
    while running:
        for e in pygame.event.get():
            if e.type == pygame.QUIT:
                running = False
            elif e.type == pygame.VIDEORESIZE:
                win = pygame.display.set_mode(e.size, pygame.RESIZABLE)
            elif e.type == pygame.MOUSEBUTTONDOWN and e.button == 1:
                sim.down(*logical(e.pos))
            elif e.type == pygame.MOUSEMOTION:
                sim.move(*logical(e.pos))
            elif e.type == pygame.MOUSEBUTTONUP and e.button == 1:
                sim.up()
            elif e.type == pygame.MOUSEWHEEL:
                sim.wheel(*logical(pygame.mouse.get_pos()), e.y)
            elif e.type in (pygame.KEYDOWN, pygame.KEYUP):
                if e.type == pygame.KEYDOWN and e.key == pygame.K_ESCAPE:
                    running = False
                else:
                    sim.key(e.scancode, 1 if e.type == pygame.KEYDOWN else 0)
            elif e.type == pygame.WINDOWFOCUSLOST if hasattr(pygame, "WINDOWFOCUSLOST") else False:
                lib.grv_release_all()
        sim.draw(canvas)
        ww, wh = win.get_size()
        s = min(ww / skin.W, wh / skin.H)
        w, h = int(skin.W * s), int(skin.H * s)
        win.fill((14, 15, 20))
        win.blit(pygame.transform.smoothscale(canvas, (w, h)), ((ww - w) // 2, (wh - h) // 2))
        pygame.display.flip()
        if os.environ.get("GRVSIM_SHOT") and pygame.time.get_ticks() > int(os.environ.get("GRVSIM_SHOT_MS", "4000")):
            pygame.image.save(win, os.environ["GRVSIM_SHOT"]); running = False   # (a picture of the window, then quit: checked headless)
        clock.tick(30)
    lib.grv_stop()
    pygame.quit()
    os._exit(0)   # (the firmware's threads stay in their waits: not joined)


if __name__ == "__main__":
    main()
