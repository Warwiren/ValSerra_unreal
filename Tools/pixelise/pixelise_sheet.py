"""Pixelisation d'une planche générée (ChatGPT, etc.) vers le format de UVSSpriteComponent.

Entrée : une planche RGBA à fond transparent, personnages disposés en grille (même irrégulière),
pieds alignés par rangée. Sortie : une planche d'une seule rangée de cellules carrées,
pivot aux pieds, palette commune, aucun agrandissement ni lissage.

Étapes :
  1. repérage des personnages par occupation des colonnes et des rangées (alpha) ;
  2. ancrage : pieds = bas du personnage, axe = centre de la tête (stable d'une image à l'autre) ;
  3. réduction par blocs avec la même échelle pour toutes les images :
     couverture < 50 % => transparent ; sinon pixel source le plus proche de la médiane du bloc,
     avec priorité au contour sombre s'il occupe assez du bloc (sinon les traits disparaissent) ;
  4. palette commune par k-moyennes déterministes (24 à 32 couleurs).

Usage (venv local : numpy + pillow) :
  python Tools/pixelise/pixelise_sheet.py <planche.png> --frames 8 --cell 48 --height 44 --out <dossier> --name T_Aren_Walk_48
"""
from __future__ import annotations

import argparse
import json
import os

import numpy as np
from PIL import Image


def spans(occ: np.ndarray, min_count: int = 2, min_len: int = 20) -> list[tuple[int, int]]:
    out, start = [], -1
    for i, v in enumerate(occ):
        if v > min_count and start < 0:
            start = i
        elif v <= min_count and start >= 0:
            out.append((start, i - 1))
            start = -1
    if start >= 0:
        out.append((start, len(occ) - 1))
    return [s for s in out if s[1] - s[0] > min_len]


def find_frames(mask: np.ndarray, expected: int) -> list[tuple[int, int, int, int]]:
    rows = spans(mask.sum(axis=1))
    boxes = []
    for y0, y1 in rows:
        band = mask[y0:y1 + 1]
        for x0, x1 in spans(band.sum(axis=0)):
            sub = band[:, x0:x1 + 1]
            ys, xs = np.nonzero(sub)
            boxes.append((x0 + xs.min(), y0 + ys.min(), x0 + xs.max(), y0 + ys.max()))
    if len(boxes) != expected:
        # Repli : une arme qui déborde sur la colonne de la case voisine fusionne deux personnages dans la même
        # bande de colonnes. On sépare alors chaque rangée en taches connexes.
        boxes = []
        for y0, y1 in rows:
            boxes += component_boxes(mask[y0:y1 + 1], y0)
    if len(boxes) != expected:
        raise SystemExit(f'{len(boxes)} personnages trouvés, {expected} attendus : vérifier la planche (fond transparent ?)')
    return boxes


def component_boxes(band: np.ndarray, y_off: int, keep: float = 0.05) -> list[tuple[int, int, int, int]]:
    """Boîtes des taches connexes (8-voisinage) d'une rangée, de gauche à droite. Les petites taches (mèche,
    éclat détaché, moins de `keep` fois la plus grande) rejoignent la boîte la plus proche."""
    h, w = band.shape
    label = np.zeros((h, w), np.int32)
    comps = []
    for sy, sx in zip(*np.nonzero(band)):
        if label[sy, sx]:
            continue
        n = len(comps) + 1
        label[sy, sx] = n
        stack, area = [(sy, sx)], 0
        bx0, by0, bx1, by1 = sx, sy, sx, sy
        while stack:
            y, x = stack.pop()
            area += 1
            bx0, by0, bx1, by1 = min(bx0, x), min(by0, y), max(bx1, x), max(by1, y)
            for ny in (y - 1, y, y + 1):
                for nx in (x - 1, x, x + 1):
                    if 0 <= ny < h and 0 <= nx < w and band[ny, nx] and not label[ny, nx]:
                        label[ny, nx] = n
                        stack.append((ny, nx))
        comps.append([area, bx0, by0, bx1, by1])
    big = max(c[0] for c in comps)
    main = [c for c in comps if c[0] >= keep * big]
    for c in comps:
        if c[0] >= keep * big:
            continue
        cx, cy = (c[1] + c[3]) / 2, (c[2] + c[4]) / 2
        m = min(main, key=lambda b: abs((b[1] + b[3]) / 2 - cx) + abs((b[2] + b[4]) / 2 - cy))
        m[1:] = [min(m[1], c[1]), min(m[2], c[2]), max(m[3], c[3]), max(m[4], c[4])]
    main.sort(key=lambda b: b[1])
    return [(b[1], b[2] + y_off, b[3], b[4] + y_off) for b in main]


def head_center_x(mask: np.ndarray, box) -> float:
    x0, y0, x1, y1 = box
    head = mask[y0:y0 + max(4, int((y1 - y0) * 0.15)), x0:x1 + 1]
    xs = np.nonzero(head)[1]
    return float(x0 + xs.mean())


def feet_center_x(mask: np.ndarray, box) -> float:
    """Milieu des pieds : bande du bas du personnage (6 % de sa hauteur), du pied arrière au pied avant."""
    x0, y0, x1, y1 = box
    band = mask[max(y0, y1 - max(3, int((y1 - y0) * 0.06))):y1 + 1, x0:x1 + 1]
    xs = np.nonzero(band)[1]
    return float(x0 + (xs.min() + xs.max()) / 2)


def back_foot(mask: np.ndarray, box) -> tuple[float, int]:
    """Talon du pied arrière d'un personnage tourné vers la droite, et son sol. Le sol est le bas des pieds,
    mesuré sur les 40 % gauches du personnage : une grande épée dont la pointe descend plus bas que les pieds,
    devant lui, n'y compte pas. Le talon est le pixel le plus à gauche de la bande des pieds au-dessus de ce sol."""
    x0, y0, x1, y1 = box
    left = mask[y0:y1 + 1, x0:x0 + max(1, int((x1 - x0 + 1) * 0.4))]
    ground = y0 + int(np.nonzero(left.any(axis=1))[0].max())
    band = mask[max(y0, ground - max(3, int((y1 - y0) * 0.06))):ground + 1, x0:x1 + 1]
    return float(x0 + np.nonzero(band)[1].min()), ground + 1


def back_anchors(mask: np.ndarray, boxes, ref: int, scale: float, pivot_x: float,
                 feet_x: float | None) -> list[tuple[float, float]]:
    """Ancrage par le talon arrière (arme posée au sol devant le personnage) : talon immobile et posé sur le sol
    dans chaque image, même si la pointe de l'arme dépasse sous les pieds."""
    feet = [back_foot(mask, b) for b in boxes]
    offset = head_center_x(mask, boxes[ref]) - feet[ref][0] if feet_x is None else (pivot_x - feet_x) * scale
    return [(fx + offset, g) for fx, g in feet]


def feet_anchors(mask: np.ndarray, boxes, ref: int, scale: float, pivot_x: float,
                 feet_x: float | None) -> list[tuple[float, float]]:
    """Ancrage par les pieds (planches d'une rangée où ChatGPT ne place pas les personnages au même endroit de
    leur case) : les pieds restent immobiles d'une image à l'autre. Par défaut l'image de référence garde la place
    qu'elle aurait avec l'ancrage par la tête ; --feet-x place le milieu des pieds à une colonne donnée de la case,
    pour aligner plusieurs planches. Sol commun aux personnages d'une même rangée (le plus bas des pieds)."""
    fx = [feet_center_x(mask, b) for b in boxes]
    if feet_x is None:
        offset = head_center_x(mask, boxes[ref]) - fx[ref]
    else:
        offset = (pivot_x - feet_x) * scale
    out = []
    for b, f in zip(boxes, fx):
        ground = max(o[3] + 1 for o in boxes if o[1] <= b[3] and b[1] <= o[3])
        out.append((f + offset, ground))
    return out


def luma(rgb: np.ndarray) -> np.ndarray:
    return rgb[..., 0] * 0.299 + rgb[..., 1] * 0.587 + rgb[..., 2] * 0.114


def reduce_frame(rgba: np.ndarray, mask: np.ndarray, box, anchor_x: float, scale: float,
                 cell: int, pivot_x: float, pivot_y: int, dark_luma: float, dark_share: float,
                 feet: float | None = None) -> np.ndarray:
    out = np.zeros((cell, cell, 4), np.uint8)
    if feet is None:
        feet = box[3] + 1  # bord inférieur exclusif du personnage
    h, w = mask.shape
    for oy in range(cell):
        sy0 = feet - (pivot_y - oy) * scale
        sy1 = sy0 + scale
        iy0, iy1 = int(round(sy0)), int(round(sy1))
        if iy1 <= 0 or iy0 >= h:
            continue
        iy0, iy1 = max(iy0, 0), min(iy1, h)
        for ox in range(cell):
            sx0 = anchor_x + (ox - pivot_x) * scale
            ix0, ix1 = int(round(sx0)), int(round(sx0 + scale))
            if ix1 <= 0 or ix0 >= w:
                continue
            ix0, ix1 = max(ix0, 0), min(ix1, w)
            m = mask[iy0:iy1, ix0:ix1]
            if m.size == 0 or m.mean() < 0.5:
                continue
            px = rgba[iy0:iy1, ix0:ix1, :3][m].astype(np.float32)
            lum = luma(px)
            dark = lum < dark_luma
            if dark.mean() >= dark_share:
                px = px[dark]
            med = np.median(px, axis=0)
            pick = px[np.argmin(((px - med) ** 2).sum(axis=1))]
            out[oy, ox, :3] = pick.astype(np.uint8)
            out[oy, ox, 3] = 255
    return out


def grid_anchors(mask: np.ndarray, boxes, grid: str, ref: int) -> list[tuple[float, float]]:
    """Ancrage par case de la grille source (poses de combat) : chaque image garde, dans sa case,
    la position horizontale de la tête de l'image de référence, et la ligne de sol de sa rangée. Un pied planté
    reste ainsi immobile pendant une fente, et un personnage couché garde le niveau du sol."""
    cols, rows = (int(v) for v in grid.lower().split('x'))
    h, w = mask.shape
    cw, ch = w / cols, h / rows

    def cell_of(b):
        return int(((b[0] + b[2]) / 2) // cw), int(((b[1] + b[3]) / 2) // ch)

    r = boxes[ref]
    rc, rr = cell_of(r)
    dx = head_center_x(mask, r) - rc * cw
    # Ligne de sol propre à chaque rangée (ChatGPT ne la place pas toujours au même niveau d'une rangée à l'autre) :
    # le plus bas des pieds de la rangée.
    ground = {}
    for bx in boxes:
        row = cell_of(bx)[1]
        ground[row] = max(ground.get(row, 0), bx[3] + 1)
    return [(c * cw + dx, ground[rw]) for c, rw in (cell_of(bx) for bx in boxes)]


def kmeans_palette(colors: np.ndarray, k: int, iters: int = 30, seed: int = 7) -> np.ndarray:
    rng = np.random.default_rng(seed)
    colors = colors.astype(np.float32)
    uniq = np.unique(colors, axis=0)
    if len(uniq) <= k:
        return uniq
    # k-means++ déterministe
    cent = [uniq[rng.integers(len(uniq))]]
    for _ in range(1, k):
        d = np.min(((uniq[:, None, :] - np.array(cent)[None]) ** 2).sum(-1), axis=1)
        cent.append(uniq[rng.choice(len(uniq), p=d / d.sum())])
    cent = np.array(cent)
    for _ in range(iters):
        lab = np.argmin(((colors[:, None, :] - cent[None]) ** 2).sum(-1), axis=1)
        new = np.array([colors[lab == i].mean(0) if np.any(lab == i) else cent[i] for i in range(k)])
        if np.allclose(new, cent, atol=0.5):
            break
        cent = new
    return np.round(cent).clip(0, 255)


def add_outline(sheet: np.ndarray, factor: float) -> np.ndarray:
    """Contour extérieur « sélectif » : chaque pixel transparent touchant le personnage (4 voisins)
    prend la moyenne des voisins opaques multipliée par `factor`. Détache la silhouette d'un décor
    de même teinte sans la noircir uniformément."""
    op = sheet[..., 3] > 0
    rgb = sheet[..., :3].astype(np.float32)
    acc = np.zeros_like(rgb)
    cnt = np.zeros(op.shape, np.float32)
    for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        sh_op = np.roll(op, (dy, dx), axis=(0, 1))
        sh_rgb = np.roll(rgb, (dy, dx), axis=(0, 1))
        acc += sh_rgb * sh_op[..., None]
        cnt += sh_op
    edge = (~op) & (cnt > 0)
    out = sheet.copy()
    out[edge, :3] = np.clip(acc[edge] / cnt[edge][:, None] * factor, 0, 255).astype(np.uint8)
    out[edge, 3] = 255
    return out


def tint_edge_line(sheet: np.ndarray, factor: float, dark_luma: float, radius: int = 3) -> np.ndarray:
    """Trait du bord teinté (« sel-out ») : les pixels sombres du trait source situés au bord de la
    silhouette (voisins transparents) prennent la couleur claire la plus proche vers l'intérieur,
    multipliée par `factor`. Le bord reste d'1 px et lisible, mais coloré au lieu de noir."""
    op = sheet[..., 3] > 0
    lum = luma(sheet[..., :3].astype(np.float32))
    light = op & (lum >= dark_luma)
    trans = np.zeros(op.shape, bool)
    for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        trans |= np.roll(~op, (dy, dx), axis=(0, 1))
    edge = op & trans & (lum < dark_luma)
    out = sheet.copy()
    h, w = op.shape
    for y, x in zip(*np.nonzero(edge)):
        for r in range(1, radius + 1):
            y0, y1, x0, x1 = max(y - r, 0), min(y + r + 1, h), max(x - r, 0), min(x + r + 1, w)
            m = light[y0:y1, x0:x1]
            if m.any():
                col = sheet[y0:y1, x0:x1, :3][m].astype(np.float32).mean(0)
                out[y, x, :3] = np.clip(col * factor, 0, 255).astype(np.uint8)
                break
    return out


def breath_frames(frame: np.ndarray, pivot_y: int, height: int, split: float, pattern: list[int]) -> list[np.ndarray]:
    """Respiration d'attente : le haut du corps (au-dessus de `split` x hauteur, mesuré depuis les pieds)
    descend de `pattern[i]` pixels ; les jambes ne bougent pas. Technique classique du pixel art."""
    cut = pivot_y - int(round(split * height))
    out = []
    for k in pattern:
        f = frame.copy()
        if k > 0:
            f[k:cut] = frame[0:cut - k]
            f[:k] = 0
        out.append(f)
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('input')
    ap.add_argument('--frames', type=int, required=True, help='nombre de personnages dans la planche source')
    ap.add_argument('--cell', type=int, default=48, help='taille de la cellule carrée (px)')
    ap.add_argument('--height', type=float, default=44, help="hauteur du plus grand personnage, ou de l'image de référence (px)")
    ap.add_argument('--pivot-y', type=int, default=None, help='ligne des pieds dans la cellule (défaut : cell - 3)')
    ap.add_argument('--ref-frame', type=int, default=0,
                    help="image de référence (1 = première) : sa hauteur fixe l'échelle (défaut : la plus grande image)")
    ap.add_argument('--drop-ref', action='store_true', help="retire l'image de référence de la planche produite")
    ap.add_argument('--keep', default=None,
                    help='images gardées, numérotées depuis 1 dans la planche source, ex. « 3-8 » ou « 2,3 » (remplace --drop-ref)')
    ap.add_argument('--grid', default=None,
                    help='grille de la planche source, ex. « 4x2 » : ancrage par case (pied planté immobile) au lieu de la tête')
    ap.add_argument('--anchor', choices=['head', 'feet', 'back'], default='head',
                    help="sans --grid : axe de chaque image, centre de la tête (défaut), milieu des pieds (pieds immobiles) "
                         "ou talon du pied arrière (back : arme posée au sol devant le personnage)")
    ap.add_argument('--feet-x', type=float, default=None,
                    help='avec --anchor feet (ou back) : colonne du milieu des pieds (ou du talon arrière) dans la case produite (aligne plusieurs planches)')
    ap.add_argument('--keep-warm', action='store_true',
                    help='les pixels chauds et clairs (peau) ne prennent que des couleurs chaudes de la palette')
    ap.add_argument('--colors', type=int, default=32)
    ap.add_argument('--palette-from', default=None,
                    help="JSON d'une autre planche : réutilise sa palette (cohérence entre animations)")
    ap.add_argument('--dark-luma', type=float, default=55.0)
    ap.add_argument('--dark-share', type=float, default=0.3)
    ap.add_argument('--outline', type=float, default=0.0,
                    help='contour extérieur de 1 px, couleur des voisins assombrie (0 = aucun, 0.3 = contour sombre teinté)')
    ap.add_argument('--line-tint', type=float, default=0.0,
                    help='teinte le trait sombre du bord (couleur intérieure voisine x facteur, ex. 0.45) ; 0 = trait source inchangé')
    ap.add_argument('--breath', default=None,
                    help='respiration générée depuis une seule image : décalages du buste, ex. « 0,0,1,1 »')
    ap.add_argument('--breath-split', type=float, default=0.5,
                    help='hauteur de la coupe buste/jambes, en fraction de la hauteur du personnage depuis les pieds')
    ap.add_argument('--preview-scale', type=int, default=6)
    ap.add_argument('--fps', type=float, default=10.0)
    ap.add_argument('--out', required=True)
    ap.add_argument('--name', required=True)
    a = ap.parse_args()

    rgba = np.array(Image.open(a.input).convert('RGBA'))
    mask = rgba[..., 3] > 128
    boxes = find_frames(mask, a.frames)
    heights = [int(b[3] - b[1] + 1) for b in boxes]
    ref = a.ref_frame - 1 if a.ref_frame > 0 else int(np.argmax(heights))
    scale = heights[ref] / a.height
    pivot_y = a.pivot_y if a.pivot_y is not None else a.cell - 3
    pivot_x = a.cell / 2

    if a.grid:
        anchors = grid_anchors(mask, boxes, a.grid, ref)
    elif a.anchor == 'back':
        anchors = back_anchors(mask, boxes, ref, scale, pivot_x, a.feet_x)
    elif a.anchor == 'feet':
        anchors = feet_anchors(mask, boxes, ref, scale, pivot_x, a.feet_x)
    else:
        anchors = [(head_center_x(mask, b), b[3] + 1) for b in boxes]
    def own_mask(b):
        """Masque réduit à ce personnage : une grande case (combat) ne doit pas attraper ses voisins de planche."""
        m = np.zeros_like(mask)
        m[b[1]:b[3] + 1, b[0]:b[2] + 1] = mask[b[1]:b[3] + 1, b[0]:b[2] + 1]
        return m

    frames = [reduce_frame(rgba, own_mask(b), b, ax, scale, a.cell, pivot_x, pivot_y, a.dark_luma, a.dark_share, feet=fy)
              for b, (ax, fy) in zip(boxes, anchors)]
    sheet = np.concatenate(frames, axis=1)
    opaque = sheet[..., 3] > 0
    if a.palette_from:
        with open(a.palette_from, encoding='utf-8') as f:
            pal = np.array(json.load(f)['palette'], np.float32)
    else:
        pal = kmeans_palette(sheet[opaque][:, :3], a.colors)
    rgb = sheet[..., :3].reshape(-1, 3).astype(np.float32)
    dist = ((rgb[:, None, :] - pal[None]) ** 2).sum(-1)
    if a.keep_warm:
        # Peau claire : une couleur chaude (rouge > bleu) ne doit pas tomber sur un gris de l'armure.
        warm_px = (rgb[:, 0] - rgb[:, 2] > 25) & (rgb[:, 0] > 180)
        warm_pal = pal[:, 0] - pal[:, 2] > 20
        dist[np.ix_(warm_px, ~warm_pal)] = np.inf
    idx = np.argmin(dist, axis=1)
    sheet[..., :3] = pal[idx].reshape(sheet.shape[0], sheet.shape[1], 3).astype(np.uint8)
    sheet[~opaque] = 0

    cells = [sheet[:, i * a.cell:(i + 1) * a.cell] for i in range(a.frames)]
    if a.keep:
        keep = []
        for part in a.keep.split(','):
            lo, _, hi = part.partition('-')
            keep += list(range(int(lo), int(hi or lo) + 1))
        cells = [cells[i - 1] for i in keep]
    elif a.drop_ref and a.ref_frame > 0:
        del cells[ref]
    pattern = None
    if a.breath:
        if len(cells) != 1:
            raise SystemExit('--breath attend une seule image (--frames 1, ou --frames 2 --ref-frame 1 --drop-ref)')
        pattern = [int(v) for v in a.breath.split(',')]
        cells = breath_frames(cells[0], pivot_y, a.height, a.breath_split, pattern)
    if a.line_tint > 0:
        cells = [tint_edge_line(c, a.line_tint, a.dark_luma) for c in cells]
    if a.outline > 0:
        cells = [add_outline(c, a.outline) for c in cells]
    sheet = np.concatenate(cells, axis=1)
    n_out = len(cells)

    os.makedirs(a.out, exist_ok=True)
    base = os.path.join(a.out, a.name)
    Image.fromarray(sheet, 'RGBA').save(base + '.png')

    s = a.preview_scale
    bg = np.array([96, 110, 84, 255], np.uint8)
    big = np.repeat(np.repeat(sheet, s, 0), s, 1)
    canvas = np.empty_like(big)
    canvas[:] = bg
    alpha = big[..., 3:4] > 0
    canvas = np.where(alpha, big, canvas)
    Image.fromarray(canvas, 'RGBA').convert('RGB').save(base + '_apercu.png')
    gif = [Image.fromarray(canvas[:, i * a.cell * s:(i + 1) * a.cell * s], 'RGBA').convert('RGB') for i in range(n_out)]
    gif[0].save(base + '_apercu.gif', save_all=True, append_images=gif[1:], duration=int(1000 / a.fps), loop=0)

    info = {
        'source': os.path.basename(a.input), 'frames': n_out, 'cell': a.cell, 'pivot': [pivot_x, pivot_y],
        'character_height_px': a.height, 'scale_source_px_per_px': round(scale, 3),
        'colors': int(len(pal)), 'source_heights': heights, 'outline': a.outline,
        'line_tint': a.line_tint, 'dark_share': a.dark_share,
        'ref_frame': a.ref_frame or None, 'drop_ref': a.drop_ref, 'grid': a.grid, 'keep': a.keep, 'keep_warm': a.keep_warm,
        'anchor': a.anchor if not a.grid else None, 'feet_x': a.feet_x,
        'breath': pattern, 'breath_split': a.breath_split if pattern else None,
        'palette': [[int(round(c)) for c in col] for col in pal],
    }
    with open(base + '.json', 'w', encoding='utf-8') as f:
        json.dump(info, f, indent=1, ensure_ascii=False)
    print(json.dumps({k: v for k, v in info.items() if k != 'palette'}, ensure_ascii=False))


if __name__ == '__main__':
    main()
