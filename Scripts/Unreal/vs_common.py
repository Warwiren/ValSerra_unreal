"""Outils communs aux scripts d'éditeur Val'Serra (Python Editor Scripting, UE 5.6).

Ces scripts s'exécutent DANS l'éditeur Unreal (module `unreal`). Ils ne
fonctionnent pas dans un interpréteur Python ordinaire.
"""
from __future__ import annotations

import json
import os
import time

import unreal

ROOT_PKG = '/Game/ValSerra'
TEXTURES_PKG = ROOT_PKG + '/Textures'
SPRITES_PKG = ROOT_PKG + '/Sprites'
MATERIALS_PKG = ROOT_PKG + '/Materials'
MESHES_PKG = ROOT_PKG + '/Meshes'
MAPS_PKG = ROOT_PKG + '/Maps'

PROJECT_DIR = os.path.abspath(unreal.Paths.project_dir())
RAW_DIR = os.path.join(PROJECT_DIR, 'RawAssets')
REPORT_DIR = os.path.join(os.path.abspath(unreal.Paths.project_saved_dir()), 'ValSerra')

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
EAL = unreal.EditorAssetLibrary
MEL = unreal.MaterialEditingLibrary

_log_lines = []


def log(msg: str):
    line = f'[ValSerra] {msg}'
    _log_lines.append(line)
    unreal.log(line)


def warn(msg: str):
    line = f'[ValSerra][AVERTISSEMENT] {msg}'
    _log_lines.append(line)
    unreal.log_warning(line)


def error(msg: str):
    line = f'[ValSerra][ERREUR] {msg}'
    _log_lines.append(line)
    unreal.log_error(line)


def write_log_file(name: str):
    os.makedirs(REPORT_DIR, exist_ok=True)
    path = os.path.join(REPORT_DIR, name)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(time.strftime('%Y-%m-%d %H:%M:%S') + '\n')
        f.write('\n'.join(_log_lines))
    return path


def load_manifest() -> dict:
    with open(os.path.join(RAW_DIR, 'manifest.json'), encoding='utf-8') as f:
        return json.load(f)


def load_layout(map_name: str) -> dict:
    with open(os.path.join(RAW_DIR, 'Layouts', map_name + '.json'), encoding='utf-8') as f:
        return json.load(f)


def force_rebuild() -> bool:
    """VS_FORCE=1 : recrée les assets et niveaux existants (écrase les retouches manuelles !)."""
    return os.environ.get('VS_FORCE', '0') == '1'


def ensure_dir(pkg: str):
    if not EAL.does_directory_exist(pkg):
        EAL.make_directory(pkg)


def asset_path(pkg: str, name: str) -> str:
    return f'{pkg}/{name}'


def exists(pkg: str, name: str) -> bool:
    return EAL.does_asset_exist(asset_path(pkg, name))


def save(asset):
    if asset is not None:
        EAL.save_loaded_asset(asset, only_if_is_dirty=False)


def import_file(filename: str, dest_pkg: str, dest_name: str | None = None):
    """Import automatisé d'un fichier (PNG, glTF...) ; renvoie la liste des objets importés."""
    task = unreal.AssetImportTask()
    task.set_editor_property('filename', filename)
    task.set_editor_property('destination_path', dest_pkg)
    if dest_name:
        task.set_editor_property('destination_name', dest_name)
    task.set_editor_property('automated', True)
    task.set_editor_property('replace_existing', True)
    task.set_editor_property('save', True)
    asset_tools.import_asset_tasks([task])
    paths = list(task.get_editor_property('imported_object_paths') or [])
    objs = [EAL.load_asset(p) for p in paths]
    return [o for o in objs if o is not None]


def vec(v):
    return unreal.Vector(float(v[0]), float(v[1]), float(v[2]))


def rot(yaw=0.0, pitch=0.0, roll=0.0):
    return unreal.Rotator(roll=float(roll), pitch=float(pitch), yaw=float(yaw))


def color(rgb, a=255):
    return unreal.Color(r=int(rgb[0]), g=int(rgb[1]), b=int(rgb[2]), a=int(a))


def lcolor(rgb, a=1.0):
    return unreal.LinearColor(r=float(rgb[0]), g=float(rgb[1]), b=float(rgb[2]), a=float(a))


def srgb_to_linear(rgb255):
    def c(v):
        v = v / 255.0
        return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4
    return [c(x) for x in rgb255]
