"""Génère toutes les ressources brutes du laboratoire dans RawAssets/.

    python Tools/gen/build_all.py

Produit : planches de sprites, textures, atlas de végétation, maillages .glb et
RawAssets/manifest.json (lu par Scripts/Unreal/vs_assets.py et par l'aperçu).
Le résultat est déterministe (graines fixes).
"""
from __future__ import annotations

import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import gen_enemy_fx  # noqa: E402
import gen_hero  # noqa: E402
import gen_meshes  # noqa: E402
import gen_textures  # noqa: E402
import layouts  # noqa: E402
from pixel import save_png  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
RAW = os.path.join(ROOT, 'RawAssets')

# Matériau de surface -> instance de matériau Unreal (+ texture, paramètres)
MATERIALS = {
    'cobble':  {'mi': 'MI_Cobble', 'parent': 'M_VSEnvironment', 'texture': 'T_Cobble', 'roughness': 0.85},
    'stone':   {'mi': 'MI_StoneWall', 'parent': 'M_VSEnvironment', 'texture': 'T_StoneWall', 'roughness': 0.9},
    'plaster': {'mi': 'MI_Plaster', 'parent': 'M_VSEnvironment', 'texture': 'T_Plaster', 'roughness': 0.95},
    'timber':  {'mi': 'MI_Timber', 'parent': 'M_VSEnvironment', 'texture': 'T_Timber', 'roughness': 0.8},
    'roof':    {'mi': 'MI_Roof', 'parent': 'M_VSEnvironment', 'texture': 'T_Roof', 'roughness': 0.8},
    'planks':  {'mi': 'MI_Planks', 'parent': 'M_VSEnvironment', 'texture': 'T_Planks', 'roughness': 0.85},
    'window':  {'mi': 'MI_Window', 'parent': 'M_VSEnvironment', 'texture': 'T_Window', 'roughness': 0.3, 'emissive': 1.6},
    'glow':    {'mi': 'MI_LanternGlow', 'parent': 'M_VSEnvironment', 'texture': 'T_Window', 'roughness': 0.3, 'emissive': 8.0},
    'metal':   {'mi': 'MI_Metal', 'parent': 'M_VSEnvironment', 'texture': 'T_Metal', 'roughness': 0.5},
    'grass':   {'mi': 'MI_Grass', 'parent': 'M_VSEnvironment', 'texture': 'T_Grass', 'roughness': 0.95},
    'dirt':    {'mi': 'MI_Dirt', 'parent': 'M_VSEnvironment', 'texture': 'T_Dirt', 'roughness': 0.95},
    'fabric':  {'mi': 'MI_Fabric', 'parent': 'M_VSEnvironment', 'texture': 'T_Fabric', 'roughness': 0.9},
    'dark':    {'mi': 'MI_DarkInterior', 'parent': 'M_VSEnvironment', 'texture': 'T_Metal', 'roughness': 1.0, 'tint': [0.12, 0.1, 0.1]},
    'foliage': {'mi': 'MI_Foliage', 'parent': 'M_VSFoliage', 'texture': 'T_FoliageAtlas', 'roughness': 0.9},
}


def main():
    for sub in ('Sprites', 'Textures', 'Meshes'):
        os.makedirs(os.path.join(RAW, sub), exist_ok=True)

    sprites = {
        'T_Hero_Sheet': gen_hero.build_sheet(),
        'T_Ronceux_Sheet': gen_enemy_fx.build_ronceux(),
        'T_FX_Sheet': gen_enemy_fx.build_fx(),
    }
    for name, img in sprites.items():
        save_png(os.path.join(RAW, 'Sprites', name + '.png'), img)

    textures = {}
    for name, (fn, tile) in gen_textures.TEXTURES.items():
        img = fn()
        save_png(os.path.join(RAW, 'Textures', name + '.png'), img)
        textures[name] = {'file': f'Textures/{name}.png', 'tile_cm': tile, 'kind': 'environment', 'size': list(img.shape[1::-1])}
    atlas, regions = gen_textures.foliage_atlas()
    save_png(os.path.join(RAW, 'Textures', 'T_FoliageAtlas.png'), atlas)
    textures['T_FoliageAtlas'] = {'file': 'Textures/T_FoliageAtlas.png', 'kind': 'foliage', 'size': [256, 256]}
    for name, img in sprites.items():
        textures[name] = {'file': f'Sprites/{name}.png', 'kind': 'sprite', 'size': list(img.shape[1::-1])}

    meshes = {}
    for name, (mb, meta) in gen_meshes.build_all(regions).items():
        path = os.path.join(RAW, 'Meshes', name + '.glb')
        mb.write_glb(path, gen_meshes.PREVIEW_COLORS)
        lo, hi = mb.bounds()
        meshes[name] = {
            'file': f'Meshes/{name}.glb',
            'materials': sorted(mb.prims.keys()),
            'bounds_min': [round(float(v), 1) for v in lo],
            'bounds_max': [round(float(v), 1) for v in hi],
            'triangles': mb.tri_count(),
            **meta,
        }

    manifest = {
        'note': 'Généré par Tools/gen/build_all.py — ne pas modifier à la main.',
        'texel_density_px_per_m': 32,
        'sprite_pixel_cm': 4,
        'textures': textures,
        'materials': MATERIALS,
        'foliage_regions': regions,
        'meshes': meshes,
    }
    with open(os.path.join(RAW, 'manifest.json'), 'w', encoding='utf-8') as f:
        json.dump(manifest, f, indent=2, ensure_ascii=False)
    layouts.main()
    tris = sum(m['triangles'] for m in meshes.values())
    print(f"{len(sprites)} planches, {len(textures)} textures, {len(meshes)} maillages ({tris} triangles) -> {RAW}")


if __name__ == '__main__':
    main()
