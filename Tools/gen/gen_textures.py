"""Textures d'environnement « peintes au pixel », raccordables (tileables).

Densité choisie : 32 texels par mètre (3,1 cm/texel) pour les surfaces
principales, proche des 4 cm/pixel des sprites : le décor 3D et les personnages
partagent ainsi la même « grain » de pixel, principe clé du rendu HD-2D.
Toutes ces textures sont des créations originales procédurales (CC0).
"""
from __future__ import annotations

import math

import numpy as np

from pixel import Canvas, hex2rgb


def pal(*hexes):
    return np.array([hex2rgb(h) for h in hexes], np.float32)


def value_noise(w, h, cell, rng, octaves=2):
    """Bruit de valeur raccordable."""
    out = np.zeros((h, w), np.float32)
    amp, tot = 1.0, 0.0
    for o in range(octaves):
        cw, ch = max(1, w // cell), max(1, h // cell)
        g = rng.random((ch, cw)).astype(np.float32)
        ys = np.arange(h) / h * ch
        xs = np.arange(w) / w * cw
        y0 = np.floor(ys).astype(int); x0 = np.floor(xs).astype(int)
        fy = (ys - y0)[:, None]; fx = (xs - x0)[None, :]
        fy = fy * fy * (3 - 2 * fy); fx = fx * fx * (3 - 2 * fx)
        a = g[y0 % ch][:, x0 % cw]; b = g[y0 % ch][:, (x0 + 1) % cw]
        c = g[(y0 + 1) % ch][:, x0 % cw]; d = g[(y0 + 1) % ch][:, (x0 + 1) % cw]
        out += amp * (a * (1 - fx) * (1 - fy) + b * fx * (1 - fy) + c * (1 - fx) * fy + d * fx * fy)
        tot += amp
        amp *= 0.5
        cell = max(1, cell // 2)
    return out / tot


BAYER4 = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]], np.float32) / 16.0


def quantize(values, palette, dither=0.5):
    """values in [0,1] -> indices de palette avec tramage ordonné."""
    h, w = values.shape
    b = np.tile(BAYER4, (h // 4 + 1, w // 4 + 1))[:h, :w]
    v = np.clip(values + (b - 0.5) * dither / len(palette), 0, 0.9999)
    return palette[(v * len(palette)).astype(int)]


def to_rgba(rgb):
    h, w = rgb.shape[:2]
    out = np.empty((h, w, 4), np.uint8)
    out[:, :, :3] = np.clip(rgb, 0, 255).astype(np.uint8)
    out[:, :, 3] = 255
    return out


# ---------------------------------------------------------------------------

def cobble(size=128, cells=11, seed=1):
    rng = np.random.default_rng(seed)
    pts = []
    for gy in range(cells):
        for gx in range(cells):
            pts.append(((gx + 0.5 + rng.uniform(-0.33, 0.33)) / cells * size,
                        (gy + 0.5 + rng.uniform(-0.33, 0.33)) / cells * size))
    pts = np.array(pts)
    tones = [pal('#4f4945', '#6a635c', '#837a71', '#9a9084', '#ada396'),
             pal('#514840', '#6c6052', '#867763', '#9c8c74', '#ae9f86'),
             pal('#4a4a4c', '#626265', '#7a797c', '#908f91', '#a4a3a4'),
             pal('#544642', '#6e5d57', '#87736b', '#9c877d', '#ae998e')]
    stone_tone = rng.integers(0, len(tones), len(pts))
    stone_var = rng.uniform(-0.12, 0.12, len(pts))
    ys, xs = np.mgrid[0:size, 0:size] + 0.5
    d1 = np.full((size, size), 1e9); d2 = np.full((size, size), 1e9); idx = np.zeros((size, size), int)
    for i, (px, py) in enumerate(pts):
        for ox in (-size, 0, size):
            for oy in (-size, 0, size):
                d = np.hypot(xs - px - ox, ys - py - oy)
                closer = d < d1
                d2 = np.where(closer, d1, np.minimum(d2, d))
                idx = np.where(closer, i, idx)
                d1 = np.where(closer, d, d1)
    edge = d2 - d1
    # Hauteur bombée de chaque pavé, éclairée en haut à gauche
    height = np.clip(edge / 5.0, 0, 1) ** 0.6
    gy, gx = np.gradient(height)
    shade = np.clip(0.55 + (-gx - gy) * 2.2 + (height - 0.5) * 0.25, 0, 1)
    noise = value_noise(size, size, 8, rng, 3)
    rgb = np.zeros((size, size, 3), np.float32)
    for t in range(len(tones)):
        m = stone_tone[idx] == t
        v = np.clip(shade + stone_var[idx] + (noise - 0.5) * 0.25, 0, 1)
        q = quantize(v, tones[t], 0.8)
        rgb[m] = q[m]
    mortar = edge < 1.4
    mortar_col = quantize(noise * 0.6, pal('#2b2522', '#3a322c', '#4a4038'), 0.6)
    rgb[mortar] = mortar_col[mortar]
    moss = mortar & (value_noise(size, size, 16, rng, 2) > 0.62) & (rng.random((size, size)) > 0.35)
    rgb[moss] = pal('#3e5a2e', '#557a37')[rng.integers(0, 2, moss.sum())]
    return to_rgba(rgb)


def stone_wall(size=64, seed=2):
    rng = np.random.default_rng(seed)
    tones = pal('#5d5650', '#7a716a', '#958b80', '#aea395', '#c2b8a8')
    rgb = np.zeros((size, size, 3), np.float32)
    noise = value_noise(size, size, 8, rng, 3)
    y = 0
    rows = [11, 10, 11, 10, 11, 11]
    for r, h in enumerate(rows):
        x = rng.integers(0, 10)
        while x < size + 20:
            w = int(rng.integers(13, 22))
            var = rng.uniform(-0.15, 0.15)
            for yy in range(y, y + h):
                for xx in range(x, x + w):
                    X, Y = xx % size, yy % size
                    edge_l, edge_t = xx - x, yy - y
                    edge_r, edge_b = x + w - 1 - xx, y + h - 1 - yy
                    if min(edge_l, edge_t, edge_r, edge_b) == 0:
                        rgb[Y, X] = (43, 37, 33)
                        continue
                    v = 0.55 + var + (noise[Y, X] - 0.5) * 0.35
                    if edge_t == 1 or edge_l == 1:
                        v += 0.25
                    if edge_b == 1 or edge_r == 1:
                        v -= 0.25
                    rgb[Y, X] = tones[int(np.clip(v, 0, 0.999) * len(tones))]
            x += w
        y += h
    return to_rgba(rgb)


def plaster(size=64, seed=3):
    rng = np.random.default_rng(seed)
    tones = pal('#b49f7e', '#cbb894', '#dccaa6', '#e8d9b8', '#f1e6cb')
    n = value_noise(size, size, 16, rng, 3)
    rgb = quantize(np.clip(n * 0.9 + 0.15, 0, 1), tones, 1.2)
    # Fissures fines
    for _ in range(3):
        x, y = rng.uniform(0, size, 2)
        a = rng.uniform(0, math.pi)
        for k in range(int(rng.integers(5, 11))):
            a += rng.uniform(-0.6, 0.6)
            x, y = x + math.cos(a), y + math.sin(a)
            rgb[int(y) % size, int(x) % size] = (138, 118, 92)
    # Enduit tombé : briques apparentes
    for _ in range(1):
        bx, by = rng.integers(4, size - 10, 2)
        for yy in range(by, by + 6):
            for xx in range(bx, bx + 9):
                brick_row = (yy - by) // 3
                mortar = (yy - by) % 3 == 2 or ((xx - bx + brick_row * 2) % 5 == 4)
                rgb[yy, xx] = (110, 92, 78) if mortar else ((168, 92, 66) if (xx + yy) % 3 else (148, 80, 58))
        # liseré d'ombre en haut
        rgb[by - 1 if by > 0 else 0, bx:bx + 9] = (150, 130, 102)
    # Coulures sombres vers le bas
    for _ in range(4):
        x = rng.integers(0, size)
        for y in range(rng.integers(40, 56), size):
            if rng.random() < 0.7:
                rgb[y, x] = rgb[y, x] * 0.86
    return to_rgba(rgb)


def timber(w=32, h=32, seed=4):
    rng = np.random.default_rng(seed)
    tones = pal('#2f1e15', '#432b1d', '#5a3a26', '#6f4a30', '#87603d')
    ys, xs = np.mgrid[0:h, 0:w].astype(np.float32)
    n = value_noise(w, h, 8, rng, 2)
    grain = 0.5 + 0.28 * np.sin(ys * 1.3 + n * 5.0) + (n - 0.5) * 0.4
    rgb = quantize(np.clip(grain, 0, 1), tones, 0.8)
    for _ in range(2):  # nœuds
        kx, ky = rng.integers(2, w - 2), rng.integers(2, h - 2)
        rgb[ky, kx - 1:kx + 2] = tones[0]
        rgb[ky - 1, kx] = tones[1]
    return to_rgba(rgb)


def roof(size=64, seed=5):
    rng = np.random.default_rng(seed)
    tones = pal('#5a2a1e', '#7d3a26', '#9b4c2f', '#b6623c', '#cf7d4e')
    rgb = np.zeros((size, size, 3), np.float32)
    row_h, tile_w = 8, 8
    for r in range(size // row_h):
        off = (r % 2) * tile_w // 2
        for t in range(-1, size // tile_w + 1):
            var = rng.uniform(-0.18, 0.18)
            x0 = t * tile_w + off
            for yy in range(row_h):
                for xx in range(tile_w):
                    X, Y = (x0 + xx) % size, (r * row_h + yy) % size
                    # tuile canal : bombée horizontalement, ombre en bas de rangée
                    u = (xx + 0.5) / tile_w
                    bulge = math.sin(u * math.pi)
                    v = 0.25 + 0.55 * bulge + var - (0.35 if yy >= row_h - 2 else 0) + (0.12 if yy == 0 else 0)
                    if xx == 0:
                        v -= 0.3
                    rgb[Y, X] = tones[int(np.clip(v, 0, 0.999) * len(tones))]
    moss = (value_noise(size, size, 16, rng, 2) > 0.74) & (rng.random((size, size)) > 0.55)
    rgb[moss] = pal('#4f6a32', '#6b8a3d', '#839b48')[rng.integers(0, 3, moss.sum())]
    return to_rgba(rgb)


def planks(size=64, seed=6):
    rng = np.random.default_rng(seed)
    tones = pal('#3b281c', '#56392a', '#6e4a33', '#86603f', '#9c754e')
    rgb = np.zeros((size, size, 3), np.float32)
    n = value_noise(size, size, 8, rng, 2)
    pw = 8
    for p in range(size // pw):
        var = rng.uniform(-0.15, 0.15)
        for yy in range(size):
            for xx in range(pw):
                X = p * pw + xx
                if xx == 0:
                    rgb[yy, X] = (34, 22, 16)
                    continue
                v = 0.5 + var + 0.22 * math.sin(yy * 0.9 + n[yy, X] * 6) + (0.15 if xx == 1 else 0) - (0.15 if xx == pw - 1 else 0)
                rgb[yy, X] = tones[int(np.clip(v, 0, 0.999) * len(tones))]
        for ny in (6, 38):
            rgb[ny, p * pw + 4] = (40, 38, 40)
    return to_rgba(rgb)


def window(w=32, h=32, seed=7):
    """Vitrail losangé, lumière chaude intérieure (sert aussi d'émissif)."""
    rgb = np.zeros((h, w, 3), np.float32)
    glass = pal('#5b3a2a', '#9a6a3a', '#d9a352', '#f4cf7c')
    for y in range(h):
        for x in range(w):
            lead = ((x + y) % 8 == 0) or ((x - y) % 8 == 0)
            if lead:
                rgb[y, x] = (38, 30, 28)
            else:
                v = 0.45 + 0.45 * (1 - y / h) + 0.1 * ((x // 4 + y // 4) % 2)
                rgb[y, x] = glass[int(np.clip(v, 0, 0.999) * len(glass))]
    return to_rgba(rgb)


def metal(size=16, seed=8):
    rng = np.random.default_rng(seed)
    return to_rgba(quantize(value_noise(size, size, 4, rng, 2), pal('#24242a', '#34343c', '#45464f', '#5b5d66'), 1.0))


def grass(size=64, seed=9):
    rng = np.random.default_rng(seed)
    tones = pal('#2d4a24', '#3e622c', '#527a35', '#6c9640', '#8db054')
    n = value_noise(size, size, 16, rng, 3)
    rgb = quantize(np.clip(n * 0.8 + 0.1, 0, 1), tones[:4], 1.0)
    for _ in range(140):  # brins
        x, y = rng.integers(0, size, 2)
        L = rng.integers(2, 4)
        for k in range(L):
            rgb[(y - k) % size, x] = tones[min(4, 2 + k)]
    for _ in range(10):  # fleurs
        x, y = rng.integers(0, size, 2)
        rgb[y, x] = hex2rgb(['#f2e6c0', '#e8a0b4', '#f0d060'][rng.integers(0, 3)])
    return to_rgba(rgb)


def dirt(size=64, seed=10):
    rng = np.random.default_rng(seed)
    tones = pal('#4e3a2a', '#654b35', '#7c5f43', '#937352', '#a98a64')
    n = value_noise(size, size, 16, rng, 3)
    rgb = quantize(n, tones, 1.0)
    for _ in range(40):
        x, y = rng.integers(0, size, 2)
        rgb[y, x] = tones[4]
        rgb[(y + 1) % size, x] = tones[0]
    return to_rgba(rgb)


def fabric(w=32, h=32):
    rgb = np.zeros((h, w, 3), np.float32)
    for x in range(w):
        col = hex2rgb('#a8343a') if (x // 8) % 2 == 0 else hex2rgb('#e9dcbc')
        shade = hex2rgb('#7e2329') if (x // 8) % 2 == 0 else hex2rgb('#c2b393')
        for y in range(h):
            rgb[y, x] = shade if (x % 8 in (0, 7)) else col
    return to_rgba(rgb)


# ---------------------------------------------------------------------------
# Atlas de végétation (alpha découpé). Régions exportées dans le manifeste.
# ---------------------------------------------------------------------------

LEAF = {k: hex2rgb(v) for k, v in {
    'o': '#1c2a17', 'd': '#2f4a26', 'm': '#466b31', 'l': '#6a9a3c', 'h': '#9cc45a',
    'pink': '#e78fae', 'pink_d': '#b45a7c', 'white': '#f4eed8', 'yellow': '#efcf5a',
    'trunk': '#4c3324', 'trunk_l': '#6e4c34', 'ivy_d': '#284526', 'ivy': '#3f6b32', 'ivy_l': '#62953f',
}.items()}


def leafy_cluster(c: Canvas, x0, y0, w, h, rng, density=1.0, flowers=None, light_bias=0.0):
    cx, cy = x0 + w / 2, y0 + h * 0.58
    # silhouette en grappes
    blobs = []
    for _ in range(int(9 * density + 4)):
        r = rng.uniform(w * 0.12, w * 0.2)
        bx = float(np.clip(cx + rng.normal(0, w * 0.18), x0 + r, x0 + w - r))
        by = float(np.clip(cy + rng.normal(0, h * 0.15), y0 + r * 0.85, y0 + h - r * 0.85))
        blobs.append((bx, by, r))
    for bx, by, r in blobs:
        c.ellipse(bx, by, r, r * 0.85, LEAF['d'])
    m = c.mask()
    # feuilles éclairées depuis le haut-gauche
    for _ in range(int(w * h * 0.12 * density)):
        x, y = rng.uniform(x0, x0 + w), rng.uniform(y0, y0 + h)
        if not (0 <= int(x) < c.w and 0 <= int(y) < c.h) or not m[int(y), int(x)]:
            continue
        light = (-(x - cx) / w - (y - cy) / h) * 2.2 + light_bias + rng.normal(0, 0.3)
        col = LEAF['h'] if light > 0.9 else LEAF['l'] if light > 0.2 else LEAF['m'] if light > -0.5 else LEAF['d']
        c.ellipse(x, y, 1.8, 1.3, col, mask=m)
    if flowers:
        for _ in range(int(w * h * 0.012)):
            x, y = rng.uniform(x0, x0 + w), rng.uniform(y0, y0 + h * 0.8)
            if 0 <= int(x) < c.w and 0 <= int(y) < c.h and m[int(y), int(x)]:
                col = LEAF[flowers]
                c.put(x, y, col); c.put(x + 1, y, col); c.put(x, y + 1, LEAF.get(flowers + '_d', col))


def foliage_atlas(seed=11):
    size = 256
    atlas = np.zeros((size, size, 4), np.uint8)
    regions = {}

    def region(name, x, y, w, h, painter):
        c = Canvas(w, h)
        painter(c, np.random.default_rng(seed + len(regions)))
        c.outline(LEAF['o'], darken_from_neighbor=0.3)
        atlas[y:y + h, x:x + w] = c.px
        regions[name] = [x / size, y / size, (x + w) / size, (y + h) / size]

    region('bush', 0, 0, 96, 72, lambda c, r: leafy_cluster(c, 4, 6, 88, 64, r))
    region('bush_flower', 96, 0, 96, 72, lambda c, r: leafy_cluster(c, 4, 6, 88, 64, r, flowers='pink'))
    region('canopy', 0, 72, 128, 112, lambda c, r: leafy_cluster(c, 4, 4, 120, 104, r, density=1.6, flowers=None))

    def ivy(c, r):
        for k in range(7):
            x = 6 + k * 8 + r.integers(-2, 3)
            L = r.integers(50, 120)
            xx = float(x)
            for y in range(2, int(L)):
                xx += r.uniform(-0.6, 0.6)
                c.put(xx, y, LEAF['trunk'])
                if y % 3 == 0:
                    side = 1 if (y // 3) % 2 else -1
                    col = [LEAF['ivy_d'], LEAF['ivy'], LEAF['ivy_l']][r.integers(0, 3)]
                    c.ellipse(xx + side * 2, y, 2.2, 1.6, col)
    region('ivy', 192, 0, 64, 128, ivy)

    def tuft(c, r):
        for k in range(22):
            x = r.uniform(4, 44)
            h = r.uniform(10, 26)
            lean = r.uniform(-5, 5)
            col = [LEAF['m'], LEAF['l'], LEAF['h']][r.integers(0, 3)]
            c.line(x, 31, x + lean, 31 - h, col)
        for _ in range(4):
            c.put(r.uniform(8, 40), r.uniform(8, 18), LEAF['white'])
    region('grass_tuft', 128, 72, 48, 32, tuft)

    def flowers(c, r):
        leafy_cluster(c, 2, 4, 44, 26, r, density=0.6, flowers='yellow', light_bias=0.3)
    region('flowers', 176, 136, 48, 32, flowers)

    def pot_flowers(c, r):
        leafy_cluster(c, 2, 2, 60, 26, r, density=0.7, flowers='pink', light_bias=0.4)
    region('box_flowers', 128, 104, 64, 32, pot_flowers)

    def tree_trunk_bark(c, r):
        for y in range(c.h):
            for x in range(c.w):
                v = 0.5 + 0.3 * math.sin(x * 1.7 + r.uniform(-.3, .3)) + r.normal(0, 0.1)
                c.put(x, y, LEAF['trunk_l'] if v > 0.6 else LEAF['trunk'])
    region('bark', 224, 136, 32, 32, tree_trunk_bark)
    return atlas, regions


TEXTURES = {
    # nom : (fonction, taille du motif dans le monde en cm)
    'T_Cobble': (cobble, 400),
    'T_StoneWall': (stone_wall, 200),
    'T_Plaster': (plaster, 200),
    'T_Timber': (timber, 100),
    'T_Roof': (roof, 200),
    'T_Planks': (planks, 200),
    'T_Window': (window, 100),
    'T_Metal': (metal, 50),
    'T_Grass': (grass, 200),
    'T_Dirt': (dirt, 200),
    'T_Fabric': (fabric, 100),
}


if __name__ == '__main__':
    import sys
    from pixel import save_png, upscale
    d = sys.argv[1] if len(sys.argv) > 1 else '.'
    previews = []
    for name, (fn, _) in TEXTURES.items():
        img = fn()
        save_png(f'{d}/{name}.png', img)
        tiled = np.tile(img, (2, 2, 1))
        previews.append(upscale(tiled[:128, :128], 2))
    atlas, _ = foliage_atlas()
    save_png(f'{d}/T_FoliageAtlas.png', atlas)
    save_png(f'{d}/T_FoliageAtlas_preview.png', upscale(atlas, 2))
    row = np.concatenate([np.pad(p, ((0, 256 - p.shape[0]), (0, 256 - p.shape[1]), (0, 0))) for p in previews[:6]], axis=1)
    row2 = np.concatenate([np.pad(p, ((0, 256 - p.shape[0]), (0, 256 - p.shape[1]), (0, 0))) for p in previews[6:]] +
                          [np.zeros((256, 256, 4), np.uint8)], axis=1)
    save_png(f'{d}/textures_preview.png', np.concatenate([row, row2], axis=0))
