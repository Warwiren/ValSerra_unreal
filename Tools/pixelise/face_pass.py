"""Passe « visage » sur une planche pixelisée : rend l'œil lisible.

À 52-57 px de haut, le visage d'un personnage ne fait que 4 x 3 pixels de peau. La réduction automatique
change l'œil en un pixel gris, noyé sous la frange (Docs/PERSONNAGE_PILOTE_AREN.md § 21). Cette passe
fait ce que ferait un pixel artiste :
  - repère la tache de peau claire du visage dans le haut du personnage (profil tourné vers la droite) ;
  - place l'œil à 2 pixels derrière le bord avant du visage, sur les deux premières rangées de peau :
    ouvert = trait vertical sombre de 1 x 2 px, fermé = trait horizontal de 2 x 1 px ;
  - nettoie la peau autour (pixels gris ou blancs de l'œil réduit, remplacés par la peau).

Entrée : planche + JSON { "cases": { "rangée,colonne": "open" | "closed" | "skip" (suffixe « +mouth » : bouche ouverte) }, "skin": "f5c8a1",
"eye": "241108" }. Une case absente n'est pas touchée. Le décalage manuel « open@dx,dy » corrige une case.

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


def apply_face(cell: np.ndarray, mode: str, skin: np.ndarray, eye: np.ndarray) -> str:
    dx = dy = 0
    mouth = mode.endswith('+mouth')
    mode = mode.removesuffix('+mouth')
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
    for _ in range(4):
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
    ex, ey = front - 2 + dx, top + dy
    if mode == 'open':
        pts = [(ey, ex), (ey + 1, ex)]
    elif mode == 'closed':
        pts = [(ey + 1, ex - 1), (ey + 1, ex)]
    else:
        raise SystemExit(f'mode inconnu : {mode}')
    if mouth:
        # Bouche ouverte (cri) : un pixel sombre au bord avant du visage, deux rangées sous l'œil.
        pts.append((ey + 3, front))
    for y, x in pts:
        if cell[y, x, 3] > 0:
            cell[y, x, :3] = eye
    return f'{mode}{" + bouche" if mouth else ""} œil x={ex} y={ey}'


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
        print(f'case {key} : {apply_face(cell, mode, skin, eye)}')
    Image.fromarray(sheet, 'RGBA').save(a.out)


if __name__ == '__main__':
    main()
