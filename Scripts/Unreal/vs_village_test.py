"""Niveau de test HD-2D sur le décor d'Advanced Village Pack (pack Fab, NON versionné).

Copie la carte vitrine du pack (l'original reste intact) vers
/Game/ThirdPartyLocal/Tests/L_VillageTest, puis y ajoute les éléments Val'Serra :
mode de jeu d'exploration (héroïne en sprite), PlayerStart au cœur du village,
caméra HD-2D AVSExplorationCamera (mêmes réglages que L_Exploration).
Les caméras cinématiques du pack sont supprimées de la copie.

Idempotent : si la copie existe, elle est conservée (VS_FORCE=1 pour la recréer).
Rapport : Saved/ValSerra/village_test.json
"""
from __future__ import annotations

import json
import math
import os

import unreal

SRC = '/Game/AdvancedVillagePack/Maps/AdvancedVillagePack_Showcase'
DST = '/Game/ThirdPartyLocal/Tests/L_VillageTest'
EAL = unreal.EditorAssetLibrary
LES = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
OUT = os.path.join(os.path.abspath(unreal.Paths.project_saved_dir()), 'ValSerra', 'village_test.json')
report = {'log': []}


def log(m):
    report['log'].append(m)
    unreal.log(f'[ValSerra][Village] {m}')


def ground_z(world, x, y):
    hit = unreal.SystemLibrary.line_trace_single(world, unreal.Vector(x, y, 5000.0), unreal.Vector(x, y, -5000.0),
                                                 unreal.TraceTypeQuery.TRACE_TYPE_QUERY1, False, [],
                                                 unreal.DrawDebugTrace.NONE, True)
    if hit is None:
        return None
    t = hit.to_tuple()
    blocking, loc = t[0], t[4]
    return loc.z if blocking else None


def current_package():
    return unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world().get_path_name().split('.')[0]


def main():
    """Deux passages (deux lancements de l'éditeur), pour ne jamais toucher à l'original :
    1. la copie n'existe pas : ouvrir l'original, l'enregistrer sous DST, s'arrêter ;
       (save_map écrit la copie mais laisse l'ORIGINAL ouvert : aucune modification ici.
        duplicate_asset + load_level, lui, fait planter l'éditeur.)
    2. la copie existe : l'ouvrir et l'aménager si ce n'est pas déjà fait.
    """
    if not EAL.does_asset_exist(DST):
        LES.load_level(SRC)
        world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
        if not unreal.EditorLoadingAndSavingUtils.save_map(world, DST):
            raise RuntimeError(f'enregistrement de {SRC} sous {DST} impossible')
        report['phase'] = 'copie'
        log(f'copie {SRC} -> {DST} écrite ; relancer le script pour l\'aménager')
    else:
        LES.load_level(DST)
        if current_package() != DST:
            raise RuntimeError(f'niveau ouvert inattendu : {current_package()}')
        if any(a.get_actor_label() == 'ValSerra_PlayerStart' for a in EAS.get_all_level_actors()):
            report['phase'] = 'déjà aménagé'
            log(f'{DST} déjà aménagé : conservé (supprimer le fichier pour recommencer)')
        else:
            build()
            # Garde-fou : on ne sauvegarde que la copie de test, jamais une carte du pack.
            if current_package() != DST:
                raise RuntimeError(f'sauvegarde refusée : niveau ouvert {current_package()}')
            LES.save_current_level()
            report['phase'] = 'aménagé'
            log('niveau aménagé et sauvegardé')
    with open(OUT, 'w', encoding='utf-8') as f:
        json.dump(report, f, indent=1, ensure_ascii=False)


def build():
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    actors = EAS.get_all_level_actors()

    # Caméras cinématiques du pack : elles prendraient la main sur notre caméra de jeu.
    for a in actors:
        if isinstance(a, unreal.CameraActor):
            EAS.destroy_actor(a)

    # Cœur du village : le puits, sinon le barycentre des maisons.
    houses = [a for a in actors if a.get_class().get_name().startswith('BP_House')]
    well = next((a for a in actors if a.get_class().get_name() == 'BP_Well_C'), None)
    if well is not None:
        c = well.get_actor_location()
    elif houses:
        xs = [h.get_actor_location() for h in houses]
        c = unreal.Vector(sum(p.x for p in xs) / len(xs), sum(p.y for p in xs) / len(xs), 0.0)
    else:
        c = unreal.Vector(0.0, 0.0, 0.0)
    report['center'] = [round(c.x), round(c.y), round(c.z)]
    report['houses'] = [[round(h.get_actor_location().x), round(h.get_actor_location().y)] for h in houses]

    # Départ du joueur : 4 m devant le puits côté caméra (-X), posé sur le sol.
    sx, sy = c.x - 400.0, c.y
    z = ground_z(world, sx, sy)
    if z is None:
        z = c.z
        log('AVERTISSEMENT : sol introuvable sous le départ, Z du puits utilisé')
    start = unreal.Vector(sx, sy, z + 100.0)
    ps = EAS.spawn_actor_from_class(unreal.PlayerStart, start, unreal.Rotator(0.0, 0.0, 0.0))
    ps.set_actor_label('ValSerra_PlayerStart')
    ps.set_folder_path('ValSerra')
    report['player_start'] = [round(start.x), round(start.y), round(start.z)]

    cam_cls = unreal.load_class(None, '/Script/ValSerraHD2D.VSExplorationCamera')
    cam = EAS.spawn_actor_from_class(cam_cls, unreal.Vector(sx, sy, z), unreal.Rotator(0.0, 0.0, 0.0))
    cam.set_actor_label('ValSerra_CameraHD2D')
    cam.set_folder_path('ValSerra')
    for k, val in {'pitch': -28.0, 'distance': 5000.0, 'field_of_view': 26.0, 'focus_height': 330.0}.items():
        cam.set_editor_property(k, val)
    cam.get_editor_property('focus_bounds').set_box_extent(unreal.Vector(BOUNDS, BOUNDS, 200.0), False)

    ws = world.get_world_settings()
    ws.set_editor_property('default_game_mode', unreal.load_class(None, '/Script/ValSerraHD2D.VSExplorationGameMode'))

    replace_lighting()
    clear_line_of_sight(cam, BOUNDS)
    log(f'puits/centre {report["center"]}, départ {report["player_start"]}, {len(houses)} maisons')


BOUNDS = 1500.0  # demi-côté (cm) de la zone que la caméra peut viser


def replace_lighting():
    """Cycle jour/nuit du pack -> éclairage fixe de L_Exploration (comparaison à lumière égale)."""
    import sys
    here = os.path.join(os.path.abspath(unreal.Paths.project_dir()), 'Scripts', 'Unreal')
    if here not in sys.path:
        sys.path.insert(0, here)
    import vs_common
    import vs_levels
    removed = []
    for a in EAS.get_all_level_actors():
        n = a.get_class().get_name()
        if n in ('BP_Misc_DayNight_Cycle_C', 'AtmosphericFog', 'SkyLight', 'PostProcessVolume', 'ExponentialHeightFog',
                 'DirectionalLight', 'SkyAtmosphere', 'BP_Sky_Sphere_C'):
            removed.append(n)
            EAS.destroy_actor(a)
    # Éclairages nocturnes du pack (lanternes, fenêtres : spots de 80 000) éteints : scène de jour.
    off = 0
    for a in EAS.get_all_level_actors():
        if a.get_folder_path() and str(a.get_folder_path()).startswith('ValSerra'):
            continue
        for comp in a.get_components_by_class(unreal.LocalLightComponent):
            comp.set_editor_property('intensity', 0.0)
            comp.set_editor_property('visible', False)
            off += 1
    report['pack_lights_off'] = off
    vs_levels._subsystems()
    vs_levels._lighting(vs_common.load_layout('L_Exploration')['lighting'], folder='ValSerra/Eclairage')
    report['lighting_removed'] = removed
    log(f'éclairage remplacé (retirés : {", ".join(removed)})')


def clear_line_of_sight(cam, half):
    """Supprime de la copie les arbres qui coupent la ligne de visée caméra -> héroïne,
    pour tous les points visés possibles dans la zone de jeu (grille de 5 m)."""
    pitch = math.radians(cam.get_editor_property('pitch'))
    dist = cam.get_editor_property('distance')
    fh = cam.get_editor_property('focus_height')
    c = cam.get_actor_location()
    rays = []
    steps = [-half + i * 500.0 for i in range(int(2 * half / 500.0) + 1)]
    for fx in steps:
        for fy in steps:
            f = (c.x + fx, c.y + fy, c.z + fh)
            cam_pos = (f[0] - math.cos(pitch) * dist, f[1], f[2] - math.sin(pitch) * dist)
            # On ne teste que les 40 derniers mètres avant le point visé (le reste passe très haut).
            rays.append((cam_pos, f))
    removed = 0
    for a in EAS.get_all_level_actors():
        if a.get_class().get_name() != 'BP_Tree_C':
            continue
        o, e = a.get_actor_bounds(False)
        lo = (o.x - e.x * 0.85, o.y - e.y * 0.85, o.z - e.z)
        hi = (o.x + e.x * 0.85, o.y + e.y * 0.85, o.z + e.z)
        hit = False
        for p0, p1 in rays:
            for k in range(1, 60):
                t = k / 60.0
                p = [p0[i] + (p1[i] - p0[i]) * t for i in range(3)]
                if all(lo[i] <= p[i] <= hi[i] for i in range(3)):
                    hit = True
                    break
            if hit:
                break
        if hit:
            EAS.destroy_actor(a)
            removed += 1
    report['trees_removed'] = removed
    log(f'{removed} arbre(s) retiré(s) de la ligne de visée')


main()
