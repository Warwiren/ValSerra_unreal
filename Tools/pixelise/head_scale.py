"""Réduit la tête des personnages d'une planche source (avant pixelisation), sans redessiner.

Cas d'usage : ChatGPT dessine parfois une tête plus grosse dans une vue que dans les autres (Ilya : marche de
profil contre vues de face). Une retouche par ChatGPT risque de changer la pose ; ici on déforme seulement le haut
du personnage, en haute définition, puis la planche passe dans pixelise_sheet.py comme d'habitude.

Déformation « en cône », pour ne laisser aucune couture au cou :
- la tête occupe le haut du personnage, jusqu'au bas des cheveux et de la peau (cherché dans --head-frac de sa hauteur) ;
- au bas de cette zone, l'échelle vaut 1 (le cou et le col ne bougent pas) ;
- au sommet, elle vaut --scale, en largeur comme en hauteur ; entre les deux, elle varie linéairement.

Usage :
  python Tools/pixelise/head_scale.py <planche.png> --frames 8 --scale 0.85 --out <planche_tete.png>
"""
from __future__ import annotations

import argparse

import numpy as np
from PIL import Image

from pixelise_sheet import find_frames


def head_bottom(rgba: np.ndarray, box, frac: float) -> int:
    """Bas de la tête : rangée la plus basse de cheveux clairs ou de peau dans le haut du personnage."""
    x0, y0, x1, y1 = box
    zone = rgba[y0:y0 + int((y1 - y0) * frac), x0:x1 + 1].astype(int)
    r, g, b, a = zone[..., 0], zone[..., 1], zone[..., 2], zone[..., 3]
    hair = (np.minimum(np.minimum(r, g), b) > 150) & ((np.maximum(np.maximum(r, g), b) - np.minimum(np.minimum(r, g), b)) < 50)
    skin = (r > 170) & (r > g + 15) & (g > b) & (b > 90)
    rows = np.nonzero(((hair | skin) & (a > 128)).any(axis=1))[0]
    return y0 + int(rows.max())


def scale_head(rgba: np.ndarray, box, scale: float, frac: float) -> np.ndarray:
    x0, y0, x1, y1 = box
    hb = head_bottom(rgba, box, frac)
    top = y0
    h = hb - top
    if h <= 4:
        return rgba
    alpha = rgba[top:hb + 1, x0:x1 + 1, 3] > 128
    xs = np.nonzero(alpha.any(axis=0))[0]
    cx = x0 + (xs.min() + xs.max()) / 2
    out = rgba.copy()
    out[top:hb + 1, x0:x1 + 1] = 0
    # Correspondance verticale : une rangée de sortie à la distance d au-dessus du bas vient de la rangée source à
    # la distance u, avec d = u * s(u) et s(u) = 1 - (1 - scale) * u / h (cône).
    us = np.linspace(0, h, 4 * h + 1)
    ds = us * (1 - (1 - scale) * us / h)
    for yo in range(top, hb + 1):
        d = hb - yo
        if d > ds[-1]:
            continue
        u = float(np.interp(d, ds, us))
        s = 1 - (1 - scale) * u / h
        ys = int(round(hb - u))
        for xo in range(x0, x1 + 1):
            xsrc = cx + (xo - cx) / s
            xi = int(round(xsrc))
            if x0 <= xi <= x1:
                out[yo, xo] = rgba[ys, xi]
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('input')
    ap.add_argument('--frames', type=int, required=True)
    ap.add_argument('--scale', type=float, default=0.85, help='échelle au sommet de la tête (1 = inchangé)')
    ap.add_argument('--head-frac', type=float, default=0.32, help='fraction haute du personnage où chercher le bas de la tête')
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    rgba = np.array(Image.open(a.input).convert('RGBA'))
    boxes = find_frames(rgba[..., 3] > 128, a.frames)
    for b in boxes:
        rgba = scale_head(rgba, b, a.scale, a.head_frac)
    Image.fromarray(rgba).save(a.out)
    print(f'{len(boxes)} têtes réduites (x{a.scale}) -> {a.out}')


if __name__ == '__main__':
    main()
