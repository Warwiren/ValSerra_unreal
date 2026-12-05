"""Nettoyage de la planche 6G d'Aren (K.O. à la grande épée) avant pixelisation.

  1. image 2 : retire les traits de mouvement (petites taches détachées) et la poussière à gauche de la botte,
     effets dessinés malgré la consigne ;
  2. image 4 (couché) : l'épée tombée devant la tête dépassait la case de 192 px (196 px depuis le talon). Elle est
     reposée au sol devant le corps, au premier plan, la pointe toujours vers l'ennemi.

  python Tools/pixelise/clean_aren_ko.py <Aren_ge_ko.webp> <sortie.png>
"""
from __future__ import annotations

import sys

import numpy as np
from PIL import Image

FRAME2_X = (455, 915)                # image 2 dans la source 2000 x 667
SPECK = 2000                         # taches détachées plus petites : traits de mouvement
DUST = (456, 486, 528, 552)          # poussière, à gauche du contour de la botte
SWORD_CUT_X = 1659                   # entre la main et le pommeau (image 4)
SWORD_BOX = (SWORD_CUT_X, 470, 2000, 560)
SWORD_SHIFT = (-207, 6)              # pointe à 489 px source du talon (190 px dans la case), au-dessus du sol des pieds (sinon le talon serait pris sur le pommeau)


def components(mask: np.ndarray) -> list[list[tuple[int, int]]]:
    """Taches connexes (8-voisinage), listes de pixels."""
    h, w = mask.shape
    seen = np.zeros_like(mask)
    out = []
    for sy, sx in zip(*np.nonzero(mask)):
        if seen[sy, sx]:
            continue
        seen[sy, sx] = True
        stack, comp = [(sy, sx)], []
        while stack:
            y, x = stack.pop()
            comp.append((y, x))
            for ny in (y - 1, y, y + 1):
                for nx in (x - 1, x, x + 1):
                    if 0 <= ny < h and 0 <= nx < w and mask[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True
                        stack.append((ny, nx))
        out.append(comp)
    return out


def main() -> None:
    src, out = sys.argv[1], sys.argv[2]
    a = np.array(Image.open(src).convert('RGBA'))
    x0, x1 = FRAME2_X
    for comp in components(a[:, x0:x1, 3] > 8):
        if len(comp) < SPECK:
            ys, xs = zip(*comp)
            a[np.array(ys), np.array(xs) + x0] = 0
    x0, y0, x1, y1 = DUST
    for y in range(y0, y1):
        row = a[y, x0:x1]
        luma = row[:, :3].astype(int).mean(axis=1)
        dark = np.nonzero((row[:, 3] > 128) & (luma < 45))[0]
        stop = dark[0] if len(dark) else x1 - x0
        a[y, x0:x0 + stop] = 0
    x0, y0, x1, y1 = SWORD_BOX
    sword = a[y0:y1, x0:x1].copy()
    a[y0:y1, x0:x1] = 0
    dx, dy = SWORD_SHIFT
    layer = np.zeros_like(a)
    layer[y0 + dy:y1 + dy, x0 + dx:x1 + dx] = sword
    img = Image.fromarray(a, 'RGBA')
    img.alpha_composite(Image.fromarray(layer, 'RGBA'))
    img.save(out)
    print(out)


if __name__ == '__main__':
    main()
