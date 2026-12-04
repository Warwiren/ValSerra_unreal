"""Passe « visage » sur une planche pixelisée : rend l'œil lisible.

À 52-57 px de haut, le visage d'un personnage ne fait que 4 x 3 pixels de peau. La réduction automatique
change l'œil en un pixel gris, noyé sous la frange (Docs/PERSONNAGE_PILOTE_AREN.md § 21). Cette passe
fait ce que ferait un pixel artiste :
  - repère la tache de peau claire du visage dans le haut du personnage (profil tourné vers la droite) ;
  - place l'œil à 2 pixels derrière le bord avant du visage, sur les deux premières rangées de peau :
    ouvert = trait vertical sombre de 1 x 2 px, fermé = trait horizontal de 2 x 1 px ;
  - nettoie la peau autour (pixels gris ou blancs de l'œil réduit, remplacés par la peau).

Entrée : planche + JSON { "cases": { "rangée,colonne": "open" | "closed" | "happy" | "skip" (suffixes : « +mouth » bouche
ouverte d'un pixel, « +shout » cri sur deux pixels, « +smile » sourire ; « happy » : œil fermé en arc, rire ou fierté) }, "skin": "f5c8a1",
"eye": "241108", "clean": true }. « clean »: false pour des cheveux blancs ou gris (le nettoyage les prendrait pour l'œil
réduit). Mode « front » : vue de face, deux yeux symétriques (sprites d'exploration). Une case absente n'est pas touchée. Le décalage manuel « open@dx,dy » corrige une case.

  python Tools/pixelise/face_pass.py <planche.png> <visage.json> --out <planche_visage.png>
"""
from __future__ import annotations

import argparse
import json

import numpy as np
from PIL import Image


def hexrgb(s: str) -> np.ndarray:
    return np.array([int(s[i:i + 2], 16) for i in (0, 2, 4)], np.uint8)


def face_patch(cell: np.ndarray, skin: np.ndarray):
    """Plus grande tache de peau claire dans le tiers haut du personnage."""
    alpha = cell[..., 3] > 0
    ys, xs = np.nonzero(alpha)
    top, bottom = ys.min(), ys.max()
    zone = np.zeros_like(alpha)
    zone[top:top + max(6, int((bottom - top) * 0.4))] = True
    m = alpha & zone & np.all(cell[..., :3] == skin, -1)
    if m.sum() < 3:
        return None
    # composante connexe la plus grande (4-voisinage), par remplissage simple
    seen = np.zeros_like(m)
    best = []
    for y, x in zip(*np.nonzero(m)):
        if seen[y, x]:
            continue
        stack, comp = [(y, x)], []
        seen[y, x] = True
        while stack:
            cy, cx = stack.pop()
            comp.append((cy, cx))
            for ny, nx in ((cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)):
                if 0 <= ny < m.shape[0] and 0 <= nx < m.shape[1] and m[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True
                    stack.append((ny, nx))
        if len(comp) > len(best):
            best = comp
    return np.array(best)


def apply_face(cell: np.ndarray, mode: str, skin: np.ndarray, eye: np.ndarray, clean: bool = True) -> str:
    dx = dy = 0
    mouth = ''
    for m in ('mouth', 'shout', 'smile'):
        if mode.endswith('+' + m):
            mouth, mode = m, mode.removesuffix('+' + m)
    if '@' in mode:
        mode, off = mode.split('@')
        dx, dy = (int(v) for v in off.split(','))
    if mode == 'skip':
        return 'ignorée'
    patch = face_patch(cell, skin)
    if patch is None:
        return 'pas de peau trouvée'
    # Nettoyage : pixels clairs peu saturés (œil réduit) dans la boîte du visage -> peau, puis nouvelle mesure
    # (la tache grandit quand l'œil réduit la coupait en deux : on répète jusqu'à stabilité).
    for _ in range(4 if clean else 0):
        y0, y1 = patch[:, 0].min() - 1, patch[:, 0].max() + 1
        x0, x1 = patch[:, 1].min(), patch[:, 1].max() + 1
        for y in range(max(y0, 0), y1):
            for x in range(max(x0, 0), x1):
                if cell[y, x, 3] == 0:
                    continue
                r, g, b = (int(v) for v in cell[y, x, :3])
                if max(r, g, b) - min(r, g, b) < 40 and (r + g + b) / 3 > 100:
                    cell[y, x, :3] = skin
        grown = face_patch(cell, skin)
        if len(grown) == len(patch):
            break
        patch = grown
    top = patch[:, 0].min()
    front = patch[:, 1].max()
    if mode == 'front':
        return front_eyes(cell, patch, skin, eye, dx, dy)
    ex, ey = front - 2 + dx, top + dy
    if mode == 'open':
        pts = [(ey, ex), (ey + 1, ex)]
    elif mode == 'closed':
        pts = [(ey + 1, ex - 1), (ey + 1, ex)]
    elif mode == 'happy':
        # Œil fermé joyeux (rire, fierté) : petit arc « ^ » au lieu du trait plat, qui se lit comme du sommeil.
        pts = [(ey + 1, ex - 1), (ey, ex), (ey + 1, ex + 1)]
    else:
        raise SystemExit(f'mode inconnu : {mode}')
    shade = None
    if mouth == 'mouth':
        # Bouche ouverte : un pixel sombre au bord avant du visage, deux rangées sous l'œil.
        pts.append((ey + 3, front))
    elif mouth == 'shout':
        # Cri : bouche grande ouverte, deux pixels sombres en hauteur au bord avant.
        pts += [(ey + 3, front), (ey + 4, front)]
    elif mouth == 'smile':
        # Sourire de profil : un pixel de peau ombrée remontant vers la joue, sous l'œil.
        shade = (ey + 3, front - 1)
    for y, x in pts:
        if 0 <= y < cell.shape[0] and 0 <= x < cell.shape[1] and cell[y, x, 3] > 0:
            cell[y, x, :3] = eye
    if shade and cell[shade[0], shade[1], 3] > 0:
        cell[shade[0], shade[1], :3] = (skin.astype(int) * 0.62).astype(np.uint8)
    return f'{mode}{" + " + mouth if mouth else ""} œil x={ex} y={ey}'


def front_eyes(cell: np.ndarray, patch: np.ndarray, skin: np.ndarray, eye: np.ndarray, dx: int, dy: int) -> str:
    """Vue de face : deux yeux de 1 x 2 px, symétriques, sur les deux rangées de peau sous la frange.

    Les rangées de peau les plus hautes sont souvent plus étroites (mèches) : on prend la première rangée d'au
    moins 4 pixels de peau. Les pixels sombres isolés entre deux pixels de peau sur ces rangées (œil réduit,
    souvent d'un seul côté) redeviennent de la peau avant de poser les yeux.
    """
    rows = {}
    for y, x in patch:
        rows.setdefault(int(y), []).append(int(x))
    ys = sorted(rows)
    ey = next((y for y in ys if len(rows[y]) >= 4), ys[0]) + dy
    xs = rows.get(ey, rows[ys[0]])
    x0, x1 = min(xs), max(xs)
    for y in (ey, ey + 1):
        for x in range(x0 + 1, x1):
            if (not np.all(cell[y, x, :3] == skin) and cell[y, x, 3] > 0
                    and np.all(cell[y, x - 1, :3] == skin) and np.all(cell[y, x + 1, :3] == skin)):
                cell[y, x, :3] = skin
    w = x1 - x0 + 1
    # Écart entre les yeux : 2 px de peau pour un visage de 5 à 6 px, 3 au-delà ; centré sur le visage.
    gap = 2 if w <= 6 else 3
    left = x0 + (w - gap - 2) // 2 + dx
    right = left + gap + 1
    for x in (left, right):
        for y in (ey, ey + 1):
            if cell[y, x, 3] > 0:
                cell[y, x, :3] = eye
    return f'face, yeux x={left} et {right}, y={ey} (visage de {w} px)'


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('sheet')
    ap.add_argument('spec')
    ap.add_argument('--cell', type=int, default=96)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    sheet = np.array(Image.open(a.sheet).convert('RGBA'))
    with open(a.spec, encoding='utf-8') as f:
        spec = json.load(f)
    skin = hexrgb(spec.get('skin', 'f5c8a1'))
    eye = hexrgb(spec.get('eye', '241108'))
    for key, mode in spec['cases'].items():
        r, c = (int(v) for v in key.split(','))
        cell = sheet[r * a.cell:(r + 1) * a.cell, c * a.cell:(c + 1) * a.cell]
        print(f'case {key} : {apply_face(cell, mode, skin, eye, spec.get("clean", True))}')
    Image.fromarray(sheet, 'RGBA').save(a.out)


if __name__ == '__main__':
    main()
