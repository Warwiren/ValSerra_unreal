"""Inspection d'un ou plusieurs niveaux : classes d'acteurs, lumières (mobilité, intensité),
boîte englobante du décor, sol, maillages les plus grands. Sans modification.

Variable VS_MAPS : chemins de niveaux séparés par « ; ».
Rapport : Saved/ValSerra/inspect_<nom>.json
"""
from __future__ import annotations

import json
import os
from collections import Counter

import unreal

LES = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
OUT = os.path.join(os.path.abspath(unreal.Paths.project_saved_dir()), 'ValSerra')


def v(x):
    return [round(x.x), round(x.y), round(x.z)]


def inspect(path):
    LES.load_level(path)
    actors = EAS.get_all_level_actors()
    classes = Counter(a.get_class().get_name() for a in actors)
    lights, meshes = [], []
    lo, hi = [1e9] * 3, [-1e9] * 3
    for a in actors:
        for c in a.get_components_by_class(unreal.LightComponent):
            lights.append({'actor': a.get_actor_label(), 'class': c.get_class().get_name(),
                           'mobility': str(c.get_editor_property('mobility')), 'intensity': round(c.get_editor_property('intensity'), 2),
                           'loc': v(a.get_actor_location()), 'rot': [round(a.get_actor_rotation().pitch), round(a.get_actor_rotation().yaw)]})
        for c in a.get_components_by_class(unreal.SkyLightComponent):
            lights.append({'actor': a.get_actor_label(), 'class': 'SkyLight', 'mobility': str(c.get_editor_property('mobility')),
                           'intensity': round(c.get_editor_property('intensity'), 2)})
        if isinstance(a, unreal.StaticMeshActor):
            comp = a.static_mesh_component
            sm = comp.static_mesh
            if sm is None:
                continue
            origin, ext = a.get_actor_bounds(False)
            for i, (o, e) in enumerate(zip(v(origin), v(ext))):
                lo[i] = min(lo[i], o - e)
                hi[i] = max(hi[i], o + e)
            meshes.append({'label': a.get_actor_label(), 'mesh': sm.get_name(), 'loc': v(a.get_actor_location()),
                           'size': [round(2 * e) for e in v(ext)]})
    meshes.sort(key=lambda m: -m['size'][0] * m['size'][1])
    ws = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world().get_world_settings()
    gm = ws.get_editor_property('default_game_mode')
    rep = {'map': path, 'actors': len(actors), 'classes': dict(classes.most_common(25)), 'lights': lights[:40],
           'n_lights': len(lights), 'bounds_min': lo, 'bounds_max': hi, 'largest_meshes': meshes[:40],
           'mesh_usage': dict(Counter(m['mesh'] for m in meshes).most_common(40)), 'game_mode': gm.get_name() if gm else None}
    name = path.rsplit('/', 1)[-1]
    with open(os.path.join(OUT, f'inspect_{name}.json'), 'w', encoding='utf-8') as f:
        json.dump(rep, f, indent=1, ensure_ascii=False)
    unreal.log(f'[ValSerra] inspecté {path} : {len(actors)} acteurs')


for p in os.environ.get('VS_MAPS', '').split(';'):
    if p.strip():
        inspect(p.strip())
