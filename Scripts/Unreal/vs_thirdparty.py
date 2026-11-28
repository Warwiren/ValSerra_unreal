"""Packs tiers (Fab / Marketplace) : import des formats bruts et audit de chargement en UE 5.6.

À lancer avec Scripts/Windows/RunPython.bat Scripts/Unreal/vs_thirdparty.py

1. Import : les packs Fab téléchargés en GLB/FBX dans le cache du Launcher
   (VaultCache/FabLibrary) sont importés dans /Game/ThirdPartyLocal/<Pack>.
   Déjà importé = ignoré (supprimer le dossier pour réimporter).
2. Audit : chaque dossier de Content autre que ValSerra (packs ajoutés par le Launcher
   et ThirdPartyLocal) est chargé asset par asset ; le rapport donne, par pack, le nombre
   d'assets par classe, les niveaux et les échecs de chargement.
   Rapport : Saved/ValSerra/thirdparty_report.json

RIEN de ce contenu n'est versionné : .gitignore n'autorise que Content/ValSerra
(licences Fab incompatibles avec un dépôt public).
"""
from __future__ import annotations

import json
import os
from collections import Counter

import unreal

FAB_CACHE = r'C:\ProgramData\Epic\EpicGamesLauncher\VaultCache\FabLibrary'
LOCAL_ROOT = '/Game/ThirdPartyLocal'
# Dossier du cache -> nom du pack dans le projet
RAW_PACKS = {
    'Blacksmith_Free_Set_-f66622d7': 'BlacksmithFreeSet',
    'Stylized_Medieval_Castle_Room-8a0cf3e6': 'StylizedMedievalCastleRoom',
    'Stylized_Forest_Kit_Free_Sample-0fabe393': 'StylizedForestKitSample',
    'Medieval_Room_Kit-52610433': 'MedievalRoomKit',
}
RAW_EXT = ('.glb', '.gltf', '.fbx', '.png', '.jpg', '.jpeg', '.tga')

EAL = unreal.EditorAssetLibrary
REPORT = os.path.join(os.path.abspath(unreal.Paths.project_saved_dir()), 'ValSerra', 'thirdparty_report.json')
log_lines = []


def log(msg):
    log_lines.append(msg)
    unreal.log(f'[ValSerra][TiersPacks] {msg}')


def import_raw_packs():
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    results = {}
    for cache_dir, pack in RAW_PACKS.items():
        src_root = os.path.join(FAB_CACHE, cache_dir)
        dest_root = f'{LOCAL_ROOT}/{pack}'
        if not os.path.isdir(src_root):
            results[pack] = 'absent du cache'
            continue
        if EAL.does_directory_exist(dest_root) and EAL.list_assets(dest_root, recursive=True, include_folder=False):
            results[pack] = 'déjà importé'
            continue
        files = []
        for d, _, names in os.walk(src_root):
            for n in names:
                if n.lower().endswith(RAW_EXT) and n.lower() not in ('thumbnail.png', 'thumbnail.jpg', 'thumbnail.jpeg'):
                    files.append(os.path.join(d, n))
        # Textures d'abord (les maillages FBX peuvent les référencer).
        files.sort(key=lambda p: (not p.lower().endswith(('.png', '.jpg', '.jpeg', '.tga')), p))
        tasks = []
        for path in files:
            rel = os.path.relpath(os.path.dirname(path), src_root).replace('\\', '/')
            sub = '/'.join(''.join(c if c.isalnum() or c == '_' else '_' for c in part) for part in rel.split('/') if part not in ('.', ''))
            t = unreal.AssetImportTask()
            t.set_editor_property('filename', path)
            t.set_editor_property('destination_path', f'{dest_root}/{sub}' if sub else dest_root)
            t.set_editor_property('automated', True)
            t.set_editor_property('replace_existing', True)
            t.set_editor_property('save', True)
            tasks.append(t)
        tools.import_asset_tasks(tasks)
        n = len(EAL.list_assets(dest_root, recursive=True, include_folder=False))
        results[pack] = f'{len(files)} fichiers sources -> {n} assets'
        log(f'Import {pack} : {results[pack]}')
    return results


def audit():
    content = os.path.join(os.path.abspath(unreal.Paths.project_content_dir()))
    roots = []
    for name in sorted(os.listdir(content)):
        if name in ('ValSerra', 'Developers', 'Collections', '__ExternalActors__', '__ExternalObjects__'):
            continue
        if not os.path.isdir(os.path.join(content, name)):
            continue
        if name == 'ThirdPartyLocal':
            roots += [f'/Game/ThirdPartyLocal/{p}' for p in sorted(os.listdir(os.path.join(content, name)))
                      if os.path.isdir(os.path.join(content, name, p))]
        else:
            roots.append(f'/Game/{name}')
    report = {}
    for root in roots:
        paths = EAL.list_assets(root, recursive=True, include_folder=False)
        classes, failed, maps = Counter(), [], []
        for p in paths:
            obj = EAL.load_asset(p)
            if obj is None:
                failed.append(p)
                continue
            cls = obj.get_class().get_name()
            classes[cls] += 1
            if cls == 'World':
                maps.append(p.split('.')[0])
        report[root] = {
            'assets': len(paths), 'charges': len(paths) - len(failed), 'echecs': failed[:50],
            'classes': dict(classes.most_common()), 'niveaux': maps,
        }
        log(f'Audit {root} : {len(paths) - len(failed)}/{len(paths)} chargés, {len(maps)} niveau(x)')
    return report


def main():
    out = {'import': import_raw_packs(), 'audit': audit(), 'journal': log_lines}
    os.makedirs(os.path.dirname(REPORT), exist_ok=True)
    with open(REPORT, 'w', encoding='utf-8') as f:
        json.dump(out, f, indent=2, ensure_ascii=False)
    log(f'Rapport : {REPORT}')


main()
