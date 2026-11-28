"""Adversaire provisoire « Ronceux » (64x64, 6x4) et planche d'effets (64x64, 8x3).

Créations originales procédurales (CC0). Voir Docs/ASSETS_ET_LICENCES.md.

Ronceux :  ligne 0 idle (4)   ligne 1 attack (6)   ligne 2 hurt (3)   ligne 3 ko (6)
Effets  :  ligne 0 burst (8)  ligne 1 slash (6)    ligne 2 claw (6)
"""
from __future__ import annotations

import math
from dataclasses import dataclass

import numpy as np

from pixel import Canvas, hex2rgb

E = {k: hex2rgb(v) for k, v in {
    'outline': '#1b1f17',
    'leaf_d': '#2c4527', 'leaf': '#456b35', 'leaf_h': '#76a046', 'leaf_hh': '#a8c95c',
    'vine': '#5b3b29', 'vine_h': '#83583a',
    'thorn': '#e3d3a4',
    'mask': '#d8c79c', 'mask_s': '#9f8a63', 'mask_d': '#5d4b35',
    'eye': '#ffbe3d', 'eye_h': '#fff2b0', 'eye_dim': '#8a5a2a',
    'berry': '#b2343d',
}.items()}

RCELL = 64


@dataclass
class RPose:
    lean: float = 0
    bob: float = 0
    sy: float = 1.0
    arm: tuple = (50, 46)
    eyes: str = 'open'      # open | closed | dim
    sink: float = 0
    scatter: float = 0
    whip: bool = False


def draw_ronceux(p: RPose, seed=7) -> Canvas:
    rng = np.random.default_rng(seed)
    c = Canvas(RCELL, RCELL)
    cx, base = 30 + p.lean, 61 + p.sink

    def Y(y):  # écrasement vertical autour de la base
        return base - (base - y) * p.sy + p.bob

    # Racines / pattes
    for dx in (-10, -3, 6, 12):
        c.line(cx + dx, Y(52), cx + dx + rng.integers(-2, 3), base, E['vine'], width=2)
    # Corps : amas de buissons
    blobs = [(0, 44, 17, 14), (-9, 40, 10, 10), (9, 39, 10, 11), (-3, 33, 11, 9), (5, 30, 8, 7), (-12, 48, 7, 6), (12, 48, 8, 6)]
    for (dx, y, rx, ry) in blobs:
        c.ellipse(cx + dx, Y(y), rx, ry * p.sy, E['leaf_d'])
    # Épines sur le pourtour
    m = c.mask()
    ys, xs = np.nonzero(m)
    for _ in range(26):
        k = rng.integers(0, len(xs))
        x, y = xs[k], ys[k]
        vx, vy = x - cx, y - Y(42)
        n = math.hypot(vx, vy) or 1
        if n < 12:
            continue
        tx, ty = x + vx / n * 3, y + vy / n * 3
        c.line(x, y, tx, ty, E['thorn'])
    # Feuillage en couches (clair en haut à gauche)
    for _ in range(70):
        dx, dy = rng.normal(0, 9), rng.normal(0, 8)
        x, y = cx + dx, Y(40 + dy)
        if not (0 <= int(x) < RCELL and 0 <= int(y) < RCELL) or not m[int(y), int(x)]:
            continue
        light = -(dx + dy) / 14
        col = E['leaf_h'] if light > 0.5 else (E['leaf'] if light > -0.4 else E['leaf_d'])
        c.ellipse(x, y, 1.6, 1.2, col)
        if light > 1.0:
            c.put(x - 1, y - 1, E['leaf_hh'])
    # Lianes brunes
    for k in range(5):
        a = rng.uniform(0, math.pi)
        x0, y0 = cx + math.cos(a) * 12, Y(42 + math.sin(a) * 6)
        c.line(x0, y0, x0 + rng.uniform(-6, 6), y0 + rng.uniform(-4, 5), E['vine_h'])
    # Baies
    for _ in range(4):
        x, y = cx + rng.uniform(-12, 10), Y(42 + rng.uniform(-8, 8))
        c.put(x, y, E['berry'])
    # Bois / ramure au sommet
    for sgn in (-1, 1):
        x0, y0 = cx + 3 + sgn * 3, Y(27)
        x1, y1 = x0 + sgn * 6, y0 - 8
        c.line(x0, y0, x1, y1, E['vine'], width=2)
        c.line(x1, y1, x1 + sgn * 4, y1 - 3, E['vine_h'])
        c.line(x1 - sgn, y1 + 3, x1 - sgn * 4, y1 - 2, E['vine_h'])
    # Bras-liane vers la cible
    ax, ay = p.arm
    sx, sy0 = cx + 12, Y(40)
    mx, my = (sx + ax) / 2 + 2, min(sy0, ay) - 4
    pts = [(sx + (mx - sx) * t * 2, sy0 + (my - sy0) * t * 2) if t < .5 else
           (mx + (ax - mx) * (t - .5) * 2, my + (ay - my) * (t - .5) * 2) for t in np.linspace(0, 1, 9)]
    for (x0, y0), (x1, y1) in zip(pts[:-1], pts[1:]):
        c.line(x0, y0, x1, y1, E['vine'], width=2)
    for (x0, y0) in pts[2::2]:
        c.put(x0, y0 - 2, E['thorn'])
    # Griffes d'épines
    c.line(ax, ay, ax + 3, ay + 3, E['thorn'])
    c.line(ax, ay, ax + 4, ay - 1, E['thorn'])
    c.line(ax, ay, ax + 1, ay + 4, E['thorn'])
    if p.whip:
        for i in range(3):
            c.line(ax - 12 + i * 2, ay - 8 + i * 5, ax - 2, ay - 4 + i * 4, E['eye_h'])
    # Masque de bois pâle
    mxc, myc = cx + 7, Y(33)
    c.ellipse(mxc, myc, 7, 8 * p.sy, E['mask_s'])
    c.ellipse(mxc - 0.6, myc - 0.8, 6.2, 7.2 * p.sy, E['mask'])
    c.line(mxc - 3, myc + 5 * p.sy, mxc + 4, myc + 5 * p.sy, E['mask_d'])
    for ex in (mxc - 3, mxc + 3):
        if p.eyes == 'closed':
            c.rect(ex - 1, myc, ex + 1, myc, E['mask_d'])
        else:
            c.rect(ex - 1, myc - 1, ex + 1, myc + 1, E['mask_d'])
            col = E['eye'] if p.eyes == 'open' else E['eye_dim']
            c.rect(ex - 1, myc - 1, ex, myc, col)
            if p.eyes == 'open':
                c.put(ex - 1, myc - 1, E['eye_h'])
    c.outline(E['outline'], darken_from_neighbor=0.3)
    # Dispersion (KO) : feuilles qui s'envolent
    if p.scatter > 0:
        rng2 = np.random.default_rng(11)
        px = c.px.copy()
        out = Canvas(RCELL, RCELL)
        ys, xs = np.nonzero(px[:, :, 3])
        keep = rng2.random(len(xs)) > p.scatter * 0.8
        for x, y, k in zip(xs, ys, keep):
            if k:
                out.px[y, x] = px[y, x]
            elif rng2.random() < 0.08:
                nx = x + rng2.normal(0, 6 * p.scatter)
                ny = y - abs(rng2.normal(0, 8 * p.scatter))
                out.put(nx, ny, E['leaf_h'] if rng2.random() < .5 else E['leaf'])
        c = out
    return c


def build_ronceux() -> np.ndarray:
    cols, rows = 6, 4
    sheet = np.zeros((rows * RCELL, cols * RCELL, 4), np.uint8)

    def place(r, col, canvas):
        sheet[r * RCELL:(r + 1) * RCELL, col * RCELL:(col + 1) * RCELL] = canvas.px

    idle = [RPose(sy=1.0), RPose(sy=1.02, bob=-1), RPose(sy=1.04, bob=-1, arm=(50, 45)), RPose(sy=1.02)]
    for i, pz in enumerate(idle):
        place(0, i, draw_ronceux(pz))
    attack = [
        RPose(lean=-3, bob=-1, sy=1.05, arm=(40, 22)),
        RPose(lean=-5, bob=1, sy=0.92, arm=(34, 20)),
        RPose(lean=4, sy=1.0, arm=(61, 40), whip=True),
        RPose(lean=5, sy=0.98, arm=(62, 46), whip=True),
        RPose(lean=2, sy=1.0, arm=(55, 47)),
        RPose(lean=0, sy=1.0, arm=(51, 46)),
    ]
    for i, pz in enumerate(attack):
        place(1, i, draw_ronceux(pz))
    hurt = [RPose(lean=-4, sy=0.88, eyes='closed', arm=(46, 50)),
            RPose(lean=-3, sy=0.93, eyes='closed', arm=(47, 49)),
            RPose(lean=-1, sy=0.98, arm=(49, 47))]
    for i, pz in enumerate(hurt):
        place(2, i, draw_ronceux(pz))
    for i in range(6):
        t = i / 5
        place(3, i, draw_ronceux(RPose(lean=-2 * t, sy=1 - 0.35 * t, sink=0, eyes='dim' if i < 3 else 'closed',
                                       arm=(48, 50 + 4 * t), scatter=max(0, t - 0.2))))
    return sheet


# ---------------------------------------------------------------------------
# Effets (dessinés en blanc/chaud : la teinte finale vient du paramètre Tint)
# ---------------------------------------------------------------------------

FX = {k: hex2rgb(v) for k, v in {'core': '#ffffff', 'hot': '#fff1b8', 'warm': '#ffc565', 'edge': '#ff8a3a'}.items()}


def fx_burst(i, n=8) -> Canvas:
    c = Canvas(64, 64)
    t = (i + 1) / n
    rng = np.random.default_rng(3)
    cx = cy = 32
    # Étoile à pointes
    if i < 5:
        r_out = 8 + 22 * t
        r_in = 3 + 6 * t
        pts = []
        for k in range(16):
            a = k / 16 * 2 * math.pi + 0.2
            r = r_out * (1.0 if k % 2 == 0 else 0.35) * (1.0 if k % 4 == 0 else 0.75)
            pts.append((cx + math.cos(a) * r, cy + math.sin(a) * r))
        c.poly(pts, FX['warm'])
        c.ellipse(cx, cy, r_in * 1.6, r_in * 1.6, FX['hot'])
        c.ellipse(cx, cy, r_in, r_in, FX['core'])
    # Anneau
    rr = 6 + 26 * t
    th = max(1.0, 3.5 * (1 - t))
    for y in range(64):
        for x in range(64):
            d = math.hypot(x + .5 - cx, y + .5 - cy)
            if abs(d - rr) < th:
                c.put(x, y, FX['hot'] if i < 4 else FX['edge'])
    # Étincelles
    for k in range(14):
        a = rng.uniform(0, 2 * math.pi)
        sp = rng.uniform(14, 30)
        d = sp * t * 1.2
        x, y = cx + math.cos(a) * d, cy + math.sin(a) * d + 6 * t * t
        if i < 7:
            c.line(x, y, x - math.cos(a) * 3 * (1 - t), y - math.sin(a) * 3 * (1 - t), FX['hot'] if k % 3 else FX['warm'])
    return c


def fx_slash(i, n=6) -> Canvas:
    c = Canvas(64, 64)
    t = (i + 1) / n
    a0, a1 = 140, -40
    head = a0 + (a1 - a0) * min(1, t * 1.6)
    tail = a0 + (a1 - a0) * max(0, t * 1.6 - 0.7)
    steps = 60
    for k in range(steps + 1):
        u = k / steps
        a = math.radians(tail + (head - tail) * u)
        width = 1 + 4 * math.sin(u * math.pi) * (1 - max(0, t - 0.6))
        for w in np.arange(0, width, 0.5):
            r = 24 - w
            col = FX['core'] if w < width * 0.4 else (FX['hot'] if w < width * 0.75 else FX['warm'])
            c.put(32 + math.cos(a) * r, 34 - math.sin(a) * r, col)
    return c


def fx_claw(i, n=6) -> Canvas:
    c = Canvas(64, 64)
    t = (i + 1) / n
    for k in range(3):
        ox = -10 + k * 10
        x0, y0 = 20 + ox, 12 + k * 2
        x1, y1 = 44 + ox, 52 - k * 2
        L = min(1, t * 2)
        fade = max(0, t - 0.5) * 2
        xe, ye = x0 + (x1 - x0) * L, y0 + (y1 - y0) * L
        xs, ys = x0 + (x1 - x0) * fade, y0 + (y1 - y0) * fade
        c.line(xs, ys, xe, ye, FX['hot'], width=3 if t < .7 else 2)
        c.line(xs, ys, xe, ye, FX['core'], width=1)
    return c


def build_fx() -> np.ndarray:
    sheet = np.zeros((3 * 64, 8 * 64, 4), np.uint8)
    for i in range(8):
        sheet[0:64, i * 64:(i + 1) * 64] = fx_burst(i).px
    for i in range(6):
        sheet[64:128, i * 64:(i + 1) * 64] = fx_slash(i).px
        sheet[128:192, i * 64:(i + 1) * 64] = fx_claw(i).px
    return sheet


if __name__ == '__main__':
    import sys
    from pixel import save_png, upscale
    d = sys.argv[1] if len(sys.argv) > 1 else '.'
    r = build_ronceux()
    save_png(f'{d}/T_Ronceux_Sheet.png', r)
    save_png(f'{d}/T_Ronceux_Sheet_preview.png', upscale(r, 2))
    f = build_fx()
    save_png(f'{d}/T_FX_Sheet.png', f)
    save_png(f'{d}/T_FX_Sheet_preview.png', upscale(f, 2, bg=(10, 10, 16)))
