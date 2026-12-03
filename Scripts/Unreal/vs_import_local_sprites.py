"""Importe des planches de sprites LOCALES (non publiables) dans /Game/ArtLocal/<Personnage>.

Les illustrations générées des personnages sont la propriété du jeu et restent hors du dépôt
public : leurs PNG sont dans ArtSource/Characters/*/v*/ (ignoré par Git) et leurs .uasset dans
Content/ArtLocal (ignoré aussi, seul Content/ValSerra est versionné).

Variable d'environnement VS_LOCAL_SPRITES : liste « fichier.png=/Game/ArtLocal/Dossier » séparée par « ; ».
Par défaut : les planches pixelisées d'Aren (lot 4).
Un fichier dont le nom contient « _Portrait_ » est une illustration d'interface (portrait de dialogue ou de
victoire) : filtrage lissé et mips (texture en puissance de deux), au lieu du filtrage « pixel » des sprites.

  Scripts\\Windows\\RunPython.bat Scripts\\Unreal\\vs_import_local_sprites.py
"""
from __future__ import annotations

import glob
import os

import unreal

from vs_assets import _configure_texture
from vs_common import error, import_file, log, save

PROJECT = os.path.abspath(unreal.Paths.project_dir())


def default_entries():
    pixel = os.path.join(PROJECT, 'ArtSource', 'Characters', 'Aren', 'v2', 'lot4_exploration', 'pixel')
    return [(f, '/Game/ArtLocal/Aren') for f in sorted(glob.glob(os.path.join(pixel, 'T_*.png')))
            if not f.endswith('_apercu.png')]


def entries():
    raw = os.environ.get('VS_LOCAL_SPRITES', '').strip()
    if not raw:
        return default_entries()
    out = []
    for item in raw.split(';'):
        if '=' in item:
            f, pkg = item.split('=', 1)
            out.append((f.strip(), pkg.strip()))
    return out


def configure_portrait(tex):
    tex.set_editor_property('filter', unreal.TextureFilter.TF_TRILINEAR)
    tex.set_editor_property('compression_settings', unreal.TextureCompressionSettings.TC_EDITOR_ICON)
    tex.set_editor_property('srgb', True)
    tex.set_editor_property('lod_group', unreal.TextureGroup.TEXTUREGROUP_UI)
    tex.set_editor_property('mip_gen_settings', unreal.TextureMipGenSettings.TMGS_SIMPLE_AVERAGE)
    tex.set_editor_property('never_stream', True)
    save(tex)


def main():
    items = entries()
    if not items:
        error('Aucune planche locale à importer.')
        return
    for filename, pkg in items:
        name = os.path.splitext(os.path.basename(filename))[0]
        objs = import_file(filename, pkg, name)
        tex = next((o for o in objs if isinstance(o, unreal.Texture2D)), None)
        if tex is None:
            error(f'Import échoué : {filename}')
            continue
        if '_Portrait_' in name:
            configure_portrait(tex)
        else:
            _configure_texture(tex, 'sprite')
        log(f'Planche locale importée : {pkg}/{name} ({tex.blueprint_get_size_x()}x{tex.blueprint_get_size_y()})')


main()
