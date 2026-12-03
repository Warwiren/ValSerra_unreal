"""Validation du contenu dans l'éditeur : écrit Saved/ValSerra/validation_report.json.

Contrôles (sans lancer le jeu) :
  - présence des textures, matériaux, instances, maillages, niveaux ;
  - réglages des planches de sprites (Nearest, sans mips, dimensions) ;
  - matériaux assignés à tous les emplacements, collision du décor ;
  - orientation des maillages importés (rapport de vs_assets) ;
  - contenu des niveaux (caméra, départ, rencontre, directeur, combattants, soleil).
Ces contrôles complètent les tests d'automatisation C++ (ValSerra.*).
"""
from __future__ import annotations

import json
import os

import unreal

from vs_assets import load_corrections
from vs_common import (EAL, MAPS_PKG, MATERIALS_PKG, MESHES_PKG, REPORT_DIR, SPRITES_PKG, TEXTURES_PKG, error, load_manifest,
                       log, warn)


class Report:
    def __init__(self):
        self.checks = []

    def check(self, name, ok, detail=''):
        self.checks.append({'test': name, 'ok': bool(ok), 'detail': detail})
        (log if ok else error)(f"{'OK ' if ok else 'ÉCHEC'} {name} {detail}")
        return ok

    def summary(self):
        n_ok = sum(c['ok'] for c in self.checks)
        return {'passed': n_ok, 'failed': len(self.checks) - n_ok, 'total': len(self.checks)}


def _count(actors, cls):
    return sum(1 for a in actors if isinstance(a, cls))


def _texture_size(tex):
    """Taille importée. Juste après l'ouverture, la texture peut encore être en compilation
    (taille provisoire 32x32) : on attend sa fin, puis on lit l'étiquette « Dimensions » au besoin."""
    try:
        unreal.AssetCompilingManager.get().finish_all_compilation()
    except Exception:
        pass
    size = (tex.blueprint_get_size_x(), tex.blueprint_get_size_y())
    if size == (32, 32):
        try:
            data = unreal.AssetRegistryHelpers.get_asset_registry().get_asset_by_object_path(tex.get_path_name())
            dims = str(data.get_tag_value('Dimensions') or '')
            if 'x' in dims:
                a, b = dims.split('x')[:2]
                size = (int(a), int(b))
        except Exception as e:  # noqa: BLE001
            unreal.log_warning(f'[ValSerra] Dimensions de {tex.get_name()} illisibles : {e}')
    return size


def run():
    m = load_manifest()
    r = Report()

    for name, d in m['textures'].items():
        pkg = SPRITES_PKG if d['kind'] == 'sprite' else TEXTURES_PKG
        tex = EAL.load_asset(f'{pkg}/{name}')
        if not r.check(f'texture {name}', tex is not None):
            continue
        r.check(f'{name} filtrage Nearest', tex.get_editor_property('filter') == unreal.TextureFilter.TF_NEAREST)
        if d['kind'] == 'sprite':
            w, h = d['size']
            size = _texture_size(tex)
            r.check(f'{name} dimensions {w}x{h}', size == (w, h), f'{size[0]}x{size[1]}')
            r.check(f'{name} sans mipmaps', tex.get_editor_property('mip_gen_settings') == unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)

    for mat in ('M_VSSprite', 'M_VSFX', 'M_VSBlobShadow', 'M_VSEnvironment', 'M_VSFoliage'):
        r.check(f'matériau {mat}', EAL.does_asset_exist(f'{MATERIALS_PKG}/{mat}'))
    for d in m['materials'].values():
        r.check(f"instance {d['mi']}", EAL.does_asset_exist(f"{MATERIALS_PKG}/{d['mi']}"))

    corrections = load_corrections()
    for name, d in m['meshes'].items():
        mesh = EAL.load_asset(f'{MESHES_PKG}/{name}/{name}')
        if not r.check(f'maillage {name}', mesh is not None):
            continue
        slots = mesh.get_editor_property('static_materials')
        missing = [str(s.get_editor_property('material_slot_name')) for s in slots
                   if s.get_editor_property('material_interface') is None
                   or not s.get_editor_property('material_interface').get_path_name().startswith(MATERIALS_PKG)]
        r.check(f'{name} matériaux Val\'Serra assignés', not missing, ', '.join(missing))
        body = mesh.get_editor_property('body_setup')
        flag = body.get_editor_property('collision_trace_flag') if body else None
        if d.get('collision', True):
            r.check(f'{name} collision complexe', flag == unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE, str(flag))
        c = corrections.get(name)
        r.check(f'{name} orientation importée', c is not None and c.get('ok'), (c or {}).get('detail', 'non vérifiée'))

    les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    expectations = {
        'L_Exploration': [('VSExplorationCamera', 1), ('VSEncounterActor', 1)],
        'L_Battle': [('VSBattleDirector', 1), ('VSHeroCombatant', 1), ('VSRonceuxCombatant', 1)],
    }
    for map_name, exp in expectations.items():
        path = f'{MAPS_PKG}/{map_name}'
        if not r.check(f'niveau {map_name}', EAL.does_asset_exist(path)):
            continue
        les.load_level(path)
        actors = eas.get_all_level_actors()
        r.check(f'{map_name} soleil', _count(actors, unreal.DirectionalLight) >= 1)
        r.check(f'{map_name} post-process', _count(actors, unreal.PostProcessVolume) >= 1)
        for cls_name, n in exp:
            cls = unreal.load_class(None, f'/Script/ValSerraHD2D.{cls_name}')
            got = sum(1 for a in actors if cls is not None and a.get_class() == cls)
            r.check(f'{map_name} {cls_name} x{n}', got == n, f'trouvés : {got}')
        if map_name == 'L_Exploration':
            r.check(f'{map_name} PlayerStart', _count(actors, unreal.PlayerStart) >= 1)
            buildings = [a for a in actors if unreal.Name('VSBuilding') in list(a.get_editor_property('tags'))]
            r.check(f'{map_name} façades étiquetées VSBuilding', len(buildings) >= 3, f'{len(buildings)}')
        world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
        gm = world.get_world_settings().get_editor_property('default_game_mode')
        r.check(f'{map_name} GameMode', gm is not None, str(gm.get_name() if gm else None))
    les.load_level(f'{MAPS_PKG}/L_Exploration')

    os.makedirs(REPORT_DIR, exist_ok=True)
    out = os.path.join(REPORT_DIR, 'validation_report.json')
    with open(out, 'w', encoding='utf-8') as f:
        json.dump({'summary': r.summary(), 'checks': r.checks}, f, indent=2, ensure_ascii=False)
    s = r.summary()
    (log if s['failed'] == 0 else warn)(f"Validation : {s['passed']}/{s['total']} contrôles réussis -> {out}")
    return s


if __name__ == '__main__':
    run()
