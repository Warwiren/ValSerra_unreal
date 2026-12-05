"""Planches de combat en haute définition (cases de 192 px, 1,5 cm par pixel) d'Aren et d'Ilya.

Les planches ChatGPT ont une grille de pixel d'environ 3 px source. Les planches de combat de 96 px (3 cm par pixel)
en gardaient un pixel sur deux : visages écrasés, yeux réduits à un point. À 192 px, la réduction suit à peu près la
grille du dessin : yeux, bouche et expressions restent lisibles sans retouche (passe visage inutile).

Disposition commune (8 colonnes x 8 rangées de 192 px, texture 1536 x 1536), alignée sur VSSpriteLibrary.cpp
(ApplyBattleSheetHD) :
  0 garde (respiration, 4 images)    1 attaque    2 coup reçu    3 parade
  4 victoire                          5 K.O.       6-7 libres

Chaque rangée est une suite d'images choisies dans une planche pixelisée (répéter une image la tient plus longtemps :
le rythme est dans la planche, l'animation joue à cadence fixe). Palette commune à toutes les animations d'un
personnage : premier passage avec la palette propre de chaque planche, k-moyennes sur l'ensemble, second passage avec
cette palette.

Sources locales (non publiées) ; un personnage dont une source manque est ignoré.

  python Tools/pixelise/build_battle_hd.py [aren] [ilya]
"""
from __future__ import annotations

import json
import os
import subprocess
import sys

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PIXELISE = os.path.join(ROOT, 'Tools', 'pixelise', 'pixelise_sheet.py')
sys.path.insert(0, os.path.dirname(PIXELISE))
from pixelise_sheet import kmeans_palette  # noqa: E402

CELL = 192
COLUMNS = 8
ROWS = 8
COLORS = 40

# Planches pixelisées : nom -> (source, options de pixelise_sheet.py).
# Échelles : celles des planches de 96 px multipliées par 2 (Aren : garde debout 57 -> 114 ; Ilya : garde 104, soit
# 110 px debout, la taille de son exploration, 55 px à 3 cm).
AREN_DIR = os.path.join(ROOT, 'ArtSource', 'Characters', 'Aren', 'v2')
AREN_BACK = ['--anchor', 'back', '--feet-x', '52', '--keep-warm']
AREN = {
    'out': os.path.join(AREN_DIR, 'lot6_grande_epee', 'pixel_hd'),
    'name': 'T_Aren_Battle_192',
    'strips': {
        # 6B : debout (épée dans le dos, référence d'échelle retirée), puis garde.
        'stance': ('lot6_grande_epee/Aren_ge_garde.png',
                   ['--frames', '2', '--height', '114', '--ref-frame', '1', '--drop-ref', '--breath', '0,0,2,2'] + AREN_BACK),
        # 6C v2 (coup vertical) : la garde de référence est plus courte (pommeau plus bas), d'où 116,8.
        'attack': ('lot6_grande_epee/Aren_ge_attaque.png',
                   ['--frames', '8', '--height', '116.8', '--ref-frame', '1', '--drop-ref'] + AREN_BACK),
        'hurt': ('lot6_grande_epee/Aren_ge_coup.png',
                 ['--frames', '8', '--height', '100.8', '--ref-frame', '1'] + AREN_BACK),
        'guard': ('lot6_grande_epee/Aren_ge_parade.png',
                  ['--frames', '2', '--height', '100.8', '--ref-frame', '1'] + AREN_BACK),
        'victory': ('lot6_grande_epee/Aren_ge_victoire.webp',
                    ['--frames', '8', '--height', '100.8', '--ref-frame', '1'] + AREN_BACK),
        # 6G nettoyée par clean_aren_ko.py (effets retirés, épée reposée devant le corps pour tenir dans la case).
        'ko': ('lot6_grande_epee/Aren_ge_ko_nettoye.png',
               ['--frames', '4', '--height', '100.8', '--ref-frame', '1'] + AREN_BACK),
    },
    # Rangée -> suite de (planche, image depuis 0[, décalage x en px]).
    'rows': {
        0: [('stance', i) for i in range(4)],
        # Lame levée, verticale, à 45°, impact tenu deux cases (frappe à 0,30 s à 10 images/s), retour.
        1: [('attack', 1), ('attack', 3), ('attack', 4), ('attack', 5), ('attack', 5), ('attack', 6)],
        # Choc, recul, tête rejetée tenue, vacille, reprise, regard relevé, garde.
        2: [('hurt', i) for i in (1, 2, 3, 3, 4, 5, 6, 7)],
        # Parade, puis la même reculée (l'impact).
        3: [('guard', 1), ('guard', 1, -2)],
        # 6F à 8 images/s : se redresse, lame levée, cri, poing serré, épée sur l'épaule, clin d'œil (tenu),
        # regard ouvert et sourire (tenu).
        4: [('victory', i) for i in (1, 2, 3, 4, 5, 6, 6, 7)],
        # 6G à 4 images/s : genoux qui cèdent, à genoux appuyé sur l'épée (tenu), couché.
        5: [('ko', i) for i in (1, 2, 2, 3)],
    },
}

ILYA_DIR = os.path.join(ROOT, 'ArtSource', 'Characters', 'Ilya', 'v1')
ILYA_FEET = ['--anchor', 'feet', '--feet-x', '80', '--keep-warm']
ILYA = {
    'out': os.path.join(ILYA_DIR, 'lot5_combat', 'pixel_hd'),
    'name': 'T_Ilya_Battle_192',
    'strips': {
        # 5C, image 1 : la garde des planches 5B à 5F (5A la dessine plus serrée).
        'stance': ('lot5_combat/Ilya_combat_coup.webp',
                   ['--frames', '8', '--height', '104', '--ref-frame', '1', '--keep', '1', '--breath', '0,0,2,2'] + ILYA_FEET),
        'shot': ('lot5_combat/Ilya_combat_tir.webp',
                 ['--frames', '7', '--height', '104', '--ref-frame', '1'] + ILYA_FEET),
        'hurt': ('lot5_combat/Ilya_combat_coup.webp',
                 ['--frames', '8', '--height', '104', '--ref-frame', '1'] + ILYA_FEET),
        'guard': ('lot5_combat/Ilya_combat_parade.webp',
                  ['--frames', '3', '--height', '104', '--ref-frame', '1'] + ILYA_FEET),
        'ko': ('lot5_combat/Ilya_combat_ko.webp',
               ['--frames', '4', '--height', '104', '--ref-frame', '1'] + ILYA_FEET),
        'victory': ('lot5_combat/Ilya_combat_victoire.png',
                    ['--frames', '3', '--height', '104', '--ref-frame', '1'] + ILYA_FEET),
    },
    'rows': {
        0: [('stance', i) for i in range(4)],
        # Lève, vise, tir (recul) à 0,30 s à 10 images/s, tenu, reprise, abaisse, garde.
        1: [('shot', i) for i in (1, 2, 2, 3, 3, 4, 5, 6)],
        2: [('hurt', i) for i in (1, 2, 3, 3, 4, 5, 6, 7)],
        3: [('guard', 1), ('guard', 2)],
        # 5E à 4 images/s : main sur la hanche, pistolet en avant, puis pistolet levé (tenu, choix du créateur).
        4: [('victory', 1), ('victory', 2)],
        5: [('ko', 1), ('ko', 2), ('ko', 3)],
    },
}


def run_pixelise(src: str, opts: list[str], out: str, name: str, palette: str | None) -> np.ndarray:
    cmd = [sys.executable, PIXELISE, src, '--cell', str(CELL), '--colors', str(COLORS), '--out', out, '--name', name] + opts
    if palette:
        cmd += ['--palette-from', palette]
    subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL)
    return np.array(Image.open(os.path.join(out, name + '.png')).convert('RGBA'))


def build(char: dict, base_dir: str) -> None:
    out = char['out']
    sources = {k: os.path.join(base_dir, s) for k, (s, _) in char['strips'].items()}
    missing = [p for p in sources.values() if not os.path.exists(p)]
    if missing:
        print(f"{char['name']} : ignoré, sources absentes : {missing}")
        return
    os.makedirs(out, exist_ok=True)
    prefix = char['name'].replace('_Battle_192', '')

    # 1. Palette propre à chaque planche, puis palette commune.
    pixels = []
    for key, (_, opts) in char['strips'].items():
        im = run_pixelise(sources[key], opts, out, f'{prefix}_{key}_192', None)
        pixels.append(im[im[..., 3] > 0][:, :3])
    pal = kmeans_palette(np.concatenate(pixels), COLORS)
    pal_path = os.path.join(out, f'{prefix}_palette_192.json')
    with open(pal_path, 'w', encoding='utf-8') as f:
        json.dump({'palette': [[int(round(c)) for c in col] for col in pal]}, f)

    # 2. Planches à la palette commune.
    strips = {}
    for key, (_, opts) in char['strips'].items():
        im = run_pixelise(sources[key], opts, out, f'{prefix}_{key}_192', pal_path)
        strips[key] = [im[:, i * CELL:(i + 1) * CELL] for i in range(im.shape[1] // CELL)]

    sheet = np.zeros((CELL * ROWS, CELL * COLUMNS, 4), np.uint8)
    layout = []
    for row, seq in char['rows'].items():
        for col, item in enumerate(seq):
            key, idx = item[0], item[1]
            cell = strips[key][idx]
            if len(item) > 2 and item[2]:
                cell = np.roll(cell, item[2], axis=1)
            sheet[row * CELL:(row + 1) * CELL, col * CELL:(col + 1) * CELL] = cell
        layout.append({'row': row, 'frames': len(seq), 'cells': [list(i) for i in seq]})
    path = os.path.join(out, char['name'] + '.png')
    Image.fromarray(sheet, 'RGBA').save(path)
    info = {'cell': CELL, 'columns': COLUMNS, 'rows': ROWS, 'pixel_cm': 1.5, 'pivot': [CELL / 2, CELL - 3],
            'colors': COLORS, 'layout': layout}
    with open(os.path.splitext(path)[0] + '.json', 'w', encoding='utf-8') as f:
        json.dump(info, f, indent=1, ensure_ascii=False)
    print(f'{path} : ' + ', '.join(f"rangée {l['row']} = {l['frames']}" for l in layout))


def main() -> None:
    which = [w.lower() for w in sys.argv[1:]] or ['aren', 'ilya']
    if 'aren' in which:
        build(AREN, AREN_DIR)
    if 'ilya' in which:
        build(ILYA, ILYA_DIR)


if __name__ == '__main__':
    main()
