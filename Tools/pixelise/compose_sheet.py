"""Empile des planches d'une rangée (sorties de pixelise_sheet.py) en une planche de personnage.

Chaque entrée devient une rangée, dans l'ordre donné ; les cellules doivent avoir la même taille.
La planche finale a autant de colonnes que la rangée la plus longue (cases vides transparentes).

  python Tools/pixelise/compose_sheet.py --cell 64 --out <dossier>/T_Aren_Hero_64.png marche.png attente.png
"""
from __future__ import annotations

import argparse
import json
import os

import numpy as np
from PIL import Image


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('rows', nargs='+', help='planches d\'une rangée, de haut en bas')
    ap.add_argument('--cell', type=int, required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()

    imgs = [np.array(Image.open(p).convert('RGBA')) for p in a.rows]
    for p, im in zip(a.rows, imgs):
        if im.shape[0] != a.cell or im.shape[1] % a.cell:
            raise SystemExit(f'{p} : {im.shape[1]}x{im.shape[0]} ne correspond pas à des cellules de {a.cell} px')
    cols = max(im.shape[1] // a.cell for im in imgs)
    sheet = np.zeros((a.cell * len(imgs), a.cell * cols, 4), np.uint8)
    layout = []
    for r, (p, im) in enumerate(zip(a.rows, imgs)):
        sheet[r * a.cell:(r + 1) * a.cell, :im.shape[1]] = im
        layout.append({'row': r, 'source': os.path.basename(p), 'frames': im.shape[1] // a.cell})
    Image.fromarray(sheet, 'RGBA').save(a.out)
    info = {'cell': a.cell, 'columns': cols, 'rows': len(imgs), 'layout': layout}
    with open(os.path.splitext(a.out)[0] + '.json', 'w', encoding='utf-8') as f:
        json.dump(info, f, indent=2, ensure_ascii=False)
    print(json.dumps(info, ensure_ascii=False))


if __name__ == '__main__':
    main()
