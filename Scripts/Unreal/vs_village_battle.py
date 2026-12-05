"""Carte de combat tirée d'une carte d'exploration : <carte>_Battle (convention lue par VSPlayerController).

Le combat se joue dans le décor de l'exploration (même qualité, même éclairage) : la carte est dupliquée, puis
seule la copie est modifiée. L'exploration n'est jamais touchée.
  1. copie de la carte, par « enregistrer sous » (VS_FORCE=1 pour la refaire ; sinon une copie existante, peut-être retouchée, est gardée) ;
  2. retrait des acteurs propres à l'exploration (départ du joueur, caméra d'exploration, rencontres) ;
  3. arène : directeur, Ronceux et Aren placés comme dans L_Battle autour d'un point (le départ du joueur par défaut,
     VS_BATTLE_SPOT="x,y[,z]" sinon), posés sur le sol par des tracés verticaux ;
  4. dégagement : les petits objets et le feuillage peint dans l'aire de combat, et ceux qui masquent les combattants vus de la caméra de
     combat (rayons contre les boîtes englobantes), sont retirés de la copie ; un grand objet qui masque est
     seulement signalé ;
  5. mode de jeu du combat (VSBattleGameMode), sauvegarde.

  Scripts\\Windows\\RunPython.bat Scripts\\Unreal\\vs_village_battle.py
  (VS_SOURCE_MAP=/Game/ThirdPartyLocal/Tests/L_VillageTest par défaut)

La carte du village (pack Fab) est locale : ce script ne fait rien dans un clone public.
"""
import math
import os

import unreal

SOURCE = os.environ.get('VS_SOURCE_MAP', '/Game/ThirdPartyLocal/Tests/L_VillageTest')
TARGET = SOURCE + '_Battle'
GAME_MODE = '/Script/ValSerraHD2D.VSBattleGameMode'

# Disposition de L_Battle (RawAssets/Layouts/L_Battle.json) et cadrage du directeur (VSBattleDirector.h).
ENEMY_OFFSET = (40.0, -290.0)
HERO_OFFSET = (-30.0, 300.0)
COMPANION_OFFSET = (130.0, 120.0)  # par rapport au héros
CAMERA_PITCH = -12.0
CAMERA_DISTANCE = 2600.0
FOCUS_HEIGHT = 160.0

# Aire de combat (cm, autour du point) : bonds, recul, compagne et effets.
ARENA_X = (-300.0, 200.0)  # le fond (+X) reste habillé : le puits de la place du village sert de toile de fond
ARENA_Y = (-620.0, 680.0)
SMALL_PROP = 450.0      # demi-étendue max d'un objet retiré dans l'aire
CORRIDOR_PROP = 400.0   # demi-étendue max d'un objet retiré entre la caméra et les combattants (une maison est gardée)
FLAT = 12.0             # objets plats (dalles, chemin) gardés : ils habillent le sol

EAL = unreal.EditorAssetLibrary
LES = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
UES = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)

EXPLORATION_ONLY = ('PlayerStart', 'VSExplorationCamera', 'VSEncounterActor', 'VSHeroCharacter', 'VSPartyFollower')
KEEP_CLASSES = ('WorldSettings', 'DirectionalLight', 'SkyLight', 'SkyAtmosphere', 'ExponentialHeightFog',
                'VolumetricCloud', 'PostProcessVolume', 'Landscape', 'LandscapeStreamingProxy', 'Brush',
                'VSBattleDirector', 'VSHeroCombatant', 'VSRonceuxCombatant', 'VSAmbientMotes')


def log(msg):
    unreal.log(f'[ValSerra] {msg}')


def warn(msg):
    unreal.log_warning(f'[ValSerra] {msg}')


def hit_actor(hit):
    for v in hit.to_tuple():
        if isinstance(v, unreal.Actor):
            return v
    return None


def ground_z(world, x, y, ignore):
    hits = unreal.SystemLibrary.line_trace_multi(world, unreal.Vector(x, y, 5000.0), unreal.Vector(x, y, -5000.0),
                                                 unreal.TraceTypeQuery.TRACE_TYPE_QUERY1, True, ignore,
                                                 unreal.DrawDebugTrace.NONE, True)
    for h in hits or []:
        a = hit_actor(h)
        if a is None:
            continue
        o, e = a.get_actor_bounds(False)
        if max(e.x, e.y) > 300.0 or e.z <= FLAT or a.get_class().get_name().startswith('Landscape'):
            return h.to_tuple()[5].z  # impact_point
    return None


def is_keeper(actor):
    return actor.get_class().get_name() in KEEP_CLASSES


def main():
    if not EAL.does_asset_exist(SOURCE):
        warn(f'{SOURCE} absente (village local) : rien à faire')
        return
    forced = os.environ.get('VS_FORCE') == '1'
    if forced or not EAL.does_asset_exist(TARGET):
        # « Enregistrer sous » : la carte source est chargée puis enregistrée sous le nouveau nom, puis la copie est
        # rouverte. (Dupliquer l'asset puis l'ouvrir laisse l'ancien monde en mémoire et fait planter l'éditeur.)
        LES.load_level(SOURCE)
        if EAL.does_asset_exist(TARGET) and not EAL.delete_asset(TARGET):
            unreal.log_error(f'[ValSerra] {TARGET} : suppression impossible')
            return
        if not unreal.EditorLoadingAndSavingUtils.save_map(UES.get_editor_world(), TARGET):
            unreal.log_error(f'[ValSerra] copie de {SOURCE} impossible')
            return
        unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
        unreal.SystemLibrary.collect_garbage()
    LES.load_level(TARGET)
    world = UES.get_editor_world()
    if world.get_outermost().get_name() != TARGET:
        unreal.log_error(f"[ValSerra] {TARGET} n'a pas pu être ouverte : arrêt")
        return
    if any(x.get_class().get_name() == 'VSBattleDirector' for x in EAS.get_all_level_actors()):
        log(f'{TARGET} est déjà aménagée : conservée (VS_FORCE=1 pour la refaire, retouches perdues)')
        return

    actors = EAS.get_all_level_actors()
    start = None
    for a in actors:
        if a.get_class().get_name() == 'PlayerStart' and start is None:
            start = a.get_actor_location()
    spot = os.environ.get('VS_BATTLE_SPOT')
    if spot:
        v = [float(c) for c in spot.split(',')]
        sx, sy = v[0], v[1]
    elif start is not None:
        sx, sy = start.x, start.y
    else:
        unreal.log_error('[ValSerra] ni VS_BATTLE_SPOT ni départ du joueur')
        return

    removed = []
    for a in list(actors):
        if a.get_class().get_name() in EXPLORATION_ONLY:
            removed.append(f'{a.get_actor_label()} (exploration)')
            EAS.destroy_actor(a)
    actors = EAS.get_all_level_actors()

    # Aire de combat : petits objets en relief retirés.
    for a in list(actors):
        if is_keeper(a):
            continue
        o, e = a.get_actor_bounds(False)
        if e.z <= FLAT or max(e.x, e.y, e.z) > SMALL_PROP or max(e.x, e.y, e.z) <= 0.0:
            continue
        dx, dy = o.x - sx, o.y - sy
        if ARENA_X[0] - e.x <= dx <= ARENA_X[1] + e.x and ARENA_Y[0] - e.y <= dy <= ARENA_Y[1] + e.y:
            removed.append(f'{a.get_actor_label()} (aire)')
            EAS.destroy_actor(a)

    sz = ground_z(world, sx, sy, [])
    if sz is None:
        sz = float(spot.split(',')[2]) if spot and spot.count(',') >= 2 else (start.z - 100.0 if start else 0.0)
        warn(f'sol introuvable sous le point : z = {sz}')

    # Masques entre la caméra et les combattants. Les objets décoratifs des packs n'ont souvent pas de collision : les
    # tracés physiques ne les voient pas. Test géométrique sur les boîtes englobantes : une grille de rayons, de la
    # caméra de combat vers l'aire (combattants, bonds, effets), et chaque petit objet qu'un rayon traverse avant
    # l'aire est retiré.
    pitch = math.radians(CAMERA_PITCH)
    cam = (sx - math.cos(pitch) * CAMERA_DISTANCE, sy, sz + FOCUS_HEIGHT - math.sin(pitch) * CAMERA_DISTANCE)
    targets = [(sx + 40.0, sy + ty, sz + tz) for ty in range(-520, 600, 80) for tz in (20.0, 90.0, 170.0, 250.0)]

    def crosses(o, e):
        lo = (o.x - e.x, o.y - e.y, o.z - e.z)
        hi = (o.x + e.x, o.y + e.y, o.z + e.z)
        for t in targets:
            t0, t1 = 0.0, 1.0
            for k in range(3):
                d = t[k] - cam[k]
                if abs(d) < 1e-6:
                    if cam[k] < lo[k] or cam[k] > hi[k]:
                        break
                    continue
                a0, a1 = (lo[k] - cam[k]) / d, (hi[k] - cam[k]) / d
                if a0 > a1:
                    a0, a1 = a1, a0
                t0, t1 = max(t0, a0), min(t1, a1)
                if t0 > t1:
                    break
            else:
                if t0 < 0.95:
                    return True
        return False

    big = set()
    for a in list(EAS.get_all_level_actors()):
        if a.get_class().get_name() in KEEP_CLASSES:
            continue
        o, e = a.get_actor_bounds(False)
        size = max(e.x, e.y, e.z)
        if size <= 0.0 or e.z <= FLAT or not crosses(o, e):
            continue
        if size > CORRIDOR_PROP:
            big.add(f'{a.get_actor_label()} ({a.get_class().get_name()}, demi-étendue {size:.0f})')
            continue
        removed.append(f'{a.get_actor_label()} (axe caméra)')
        EAS.destroy_actor(a)

    # Feuillage peint (herbe haute) : les touffes de l'aire de combat cachaient les pieds. Retirées de la copie seulement,
    # avec une marge du côté de la caméra.
    grass = 0
    for ifa in [x for x in EAS.get_all_level_actors() if x.get_class().get_name() == 'InstancedFoliageActor']:
        for comp in ifa.get_components_by_class(unreal.InstancedStaticMeshComponent):
            doomed = []
            for i in range(comp.get_instance_count()):
                loc = comp.get_instance_transform(i, True).translation
                dx, dy = loc.x - sx, loc.y - sy
                if ARENA_X[0] - 150.0 <= dx <= ARENA_X[1] and ARENA_Y[0] <= dy <= ARENA_Y[1]:
                    doomed.append(i)
            if doomed:
                comp.remove_instances(doomed)
                grass += len(doomed)
    if grass:
        removed.append(f'{grass} touffes de feuillage (aire)')

    def place(path, x, y, label):
        cls = unreal.load_class(None, path)
        z = ground_z(world, x, y, []) or sz
        a = EAS.spawn_actor_from_class(cls, unreal.Vector(x, y, z), unreal.Rotator(0, 0, 0))
        a.set_actor_label(label)
        a.set_folder_path('Combat')
        return a, z

    director, _ = place('/Script/ValSerraHD2D.VSBattleDirector', sx, sy, 'Directeur_Combat')
    director.set_actor_location(unreal.Vector(sx, sy, sz), False, False)
    _, ez = place('/Script/ValSerraHD2D.VSRonceuxCombatant', sx + ENEMY_OFFSET[0], sy + ENEMY_OFFSET[1], 'Ennemi_Ronceux')
    hero, hz = place('/Script/ValSerraHD2D.VSHeroCombatant', sx + HERO_OFFSET[0], sy + HERO_OFFSET[1], 'Heros')
    cz = ground_z(world, sx + HERO_OFFSET[0] + COMPANION_OFFSET[0], sy + HERO_OFFSET[1] + COMPANION_OFFSET[1], [])
    if cz is not None and abs(cz - hz) > 2.0:
        director.set_editor_property('companion_offset', unreal.Vector(COMPANION_OFFSET[0], COMPANION_OFFSET[1], cz - hz))
    director.set_editor_property('exploration_map_name', SOURCE.rsplit('/', 1)[-1])

    ws = world.get_world_settings()
    ws.set_editor_property('default_game_mode', unreal.load_class(None, GAME_MODE))

    if not unreal.EditorLoadingAndSavingUtils.save_map(world, TARGET):
        unreal.log_error(f'[ValSerra] sauvegarde de {TARGET} échouée')
        return
    log(f'Carte de combat créée : {TARGET}, point ({sx:.0f}, {sy:.0f}, {sz:.0f}), sol ennemi {ez:.0f}, héros {hz:.0f}')
    log(f'{len(removed)} acteur(s) retiré(s) de la copie : ' + ', '.join(removed))
    for b in sorted(big):
        warn(f'grand objet entre la caméra et les combattants, gardé : {b}')


main()
