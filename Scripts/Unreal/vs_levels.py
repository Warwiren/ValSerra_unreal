"""Création initiale des niveaux L_Exploration et L_Battle à partir de RawAssets/Layouts.

Le script ne s'exécute qu'UNE fois par niveau : si le niveau existe, il est conservé
(retouches manuelles préservées) sauf avec VS_FORCE=1. Tous les acteurs placés sont
des acteurs ordinaires, rangés dans des dossiers du World Outliner, modifiables à la main.
"""
from __future__ import annotations

import unreal

from vs_assets import load_corrections
from vs_common import (EAL, MAPS_PKG, MESHES_PKG, color, ensure_dir, error, force_rebuild, lcolor, load_layout, log,
                       rot, srgb_to_linear, vec, warn)

EAS = None
LES = None


def _subsystems():
    global EAS, LES
    EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    LES = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)


def _label(actor, label, folder):
    if label:
        actor.set_actor_label(label)
    if folder:
        actor.set_folder_path(folder)


def _spawn_class(cls, loc, yaw=0.0, pitch=0.0, label=None, folder=None):
    actor = EAS.spawn_actor_from_class(cls, vec(loc), rot(yaw=yaw, pitch=pitch))
    if actor is None:
        error(f'Impossible de créer {cls}')
        return None
    _label(actor, label, folder)
    return actor


def _place_meshes(layout, manifest, corrections):
    for p in layout['meshes']:
        mesh = EAL.load_asset(f"{MESHES_PKG}/{p['mesh']}/{p['mesh']}")
        if mesh is None:
            error(f"Maillage introuvable : {p['mesh']}")
            continue
        corr = corrections.get(p['mesh'], {'yaw': 0, 'mirror_y': False})
        actor = EAS.spawn_actor_from_object(mesh, vec(p['loc']), rot(yaw=p.get('yaw', 0) + corr.get('yaw', 0)))
        if actor is None:
            error(f"Placement impossible : {p['mesh']}")
            continue
        s = float(p.get('scale', 1.0))
        actor.set_actor_scale3d(unreal.Vector(s, -s if corr.get('mirror_y') else s, s))
        _label(actor, p.get('label'), p.get('folder'))
        meta = manifest['meshes'][p['mesh']]
        tags = []
        if meta.get('tag'):
            tags.append(unreal.Name(meta['tag']))
        if tags:
            actor.set_editor_property('tags', tags)
        comp = actor.get_component_by_class(unreal.StaticMeshComponent)
        if comp is not None and meta.get('category') in ('Foliage',) and not meta.get('collision', True):
            comp.set_editor_property('can_character_step_up_on', unreal.CanBeCharacterBase.ECB_NO)


def _lighting(L, folder='Eclairage'):
    sun = _spawn_class(unreal.DirectionalLight, (0, 0, 1000), yaw=L['sun']['yaw'], pitch=L['sun']['pitch'], label='Soleil', folder=folder)
    if sun:
        c = sun.get_component_by_class(unreal.DirectionalLightComponent)
        c.set_editor_property('mobility', unreal.ComponentMobility.MOVABLE)
        c.set_intensity(float(L['sun']['intensity']))
        c.set_light_color(lcolor(srgb_to_linear(L['sun']['color'])), True)
        c.set_editor_property('atmosphere_sun_light', True)
        c.set_editor_property('cast_shadows', True)
        c.set_editor_property('light_source_angle', 1.2)
    _spawn_class(unreal.SkyAtmosphere, (0, 0, 0), label='Atmosphere', folder=folder)
    sky = _spawn_class(unreal.SkyLight, (0, 0, 600), label='Lumiere_Ciel', folder=folder)
    if sky:
        c = sky.get_component_by_class(unreal.SkyLightComponent)
        c.set_editor_property('mobility', unreal.ComponentMobility.MOVABLE)
        c.set_editor_property('real_time_capture', True)
        c.set_intensity(float(L['sky_intensity']))
    fog = _spawn_class(unreal.ExponentialHeightFog, (0, 0, -100), label='Brume', folder=folder)
    if fog:
        f = L['fog']
        c = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
        c.set_editor_property('fog_density', float(f['density']))
        c.set_editor_property('fog_height_falloff', float(f['height_falloff']))
        c.set_editor_property('enable_volumetric_fog', bool(f['volumetric']))
        c.set_editor_property('start_distance', float(f.get('start', 0)))
        c.set_editor_property('fog_inscattering_luminance', lcolor([v * 0.6 for v in srgb_to_linear(f['color'])]))
    for pl in L.get('points', []):
        a = _spawn_class(unreal.PointLight, pl['loc'], label=pl.get('label'), folder=folder + '/Locales')
        if a:
            c = a.get_component_by_class(unreal.PointLightComponent)
            c.set_editor_property('mobility', unreal.ComponentMobility.MOVABLE)
            c.set_editor_property('intensity_units', unreal.LightUnits.CANDELAS)
            c.set_intensity(float(pl['intensity']))
            c.set_light_color(lcolor(srgb_to_linear(pl['color'])), True)
            c.set_editor_property('attenuation_radius', float(pl['radius']))
            c.set_editor_property('cast_shadows', False)
            c.set_editor_property('source_radius', 12.0)
    _post_process(L['post'], folder)


def _post_process(P, folder):
    ppv = _spawn_class(unreal.PostProcessVolume, (0, 0, 0), label='PostProcess_HD2D', folder=folder)
    if ppv is None:
        return
    ppv.set_editor_property('unbound', True)
    s = ppv.get_editor_property('settings')
    pairs = {
        'bloom_intensity': float(P['bloom']),
        'vignette_intensity': float(P['vignette']),
        'auto_exposure_bias': float(P['exposure_bias']),
        'film_grain_intensity': float(P.get('grain', 0.0)),
        'color_saturation': unreal.Vector4(P['saturation'], P['saturation'], P['saturation'], 1.0),
        'color_contrast': unreal.Vector4(P['contrast'], P['contrast'], P['contrast'], 1.0),
        'color_gain_shadows': unreal.Vector4(*P['shadow_tint'], 1.0),
        'color_gain_highlights': unreal.Vector4(*P['highlight_tint'], 1.0),
        'motion_blur_amount': 0.0,
    }
    for k, v in pairs.items():
        try:
            s.set_editor_property('override_' + k, True)
            s.set_editor_property(k, v)
        except Exception as exc:  # propriété renommée selon la version du moteur
            warn(f'PostProcess : {k} non appliqué ({exc})')
    ppv.set_editor_property('settings', s)


def _set_props(actor, props, mapping):
    for key, value in props.items():
        name = mapping.get(key, key)
        try:
            actor.set_editor_property(name, value)
        except Exception as exc:
            warn(f'{actor.get_actor_label()} : propriété {name} non appliquée ({exc})')


def _actors(layout):
    for a in layout['actors']:
        cls_name = a['class']
        if cls_name == 'PlayerStart':
            _spawn_class(unreal.PlayerStart, a['loc'], yaw=a.get('yaw', 0), label=a.get('label'), folder='Gameplay')
            continue
        cls = unreal.load_class(None, cls_name)
        if cls is None:
            error(f'Classe introuvable : {cls_name} (le module C++ est-il compilé ?)')
            continue
        actor = _spawn_class(cls, a['loc'], yaw=a.get('yaw', 0), label=a.get('label'), folder='Gameplay')
        if actor is None:
            continue
        if cls_name.endswith('VSExplorationCamera'):
            p = a.get('props', {})
            _set_props(actor, {
                'pitch': float(p.get('pitch', -28)), 'distance': float(p.get('distance', 5000)),
                'field_of_view': float(p.get('field_of_view', 26)), 'focus_height': float(p.get('focus_height', 330)),
                'depth_of_field_fstop': float(p.get('dof_fstop', 1.2)),
            }, {})
            box = actor.get_editor_property('focus_bounds')
            if box is not None and 'bounds_extent' in a:
                box.set_box_extent(vec(a['bounds_extent']), False)
        elif cls_name.endswith('VSBattleDirector'):
            p = a.get('props', {})
            _set_props(actor, {
                'camera_pitch': float(p.get('camera_pitch', -12)), 'camera_distance': float(p.get('camera_distance', 2600)),
                'camera_field_of_view': float(p.get('camera_fov', 30)),
                'focus_offset': unreal.Vector(0.0, 0.0, float(p.get('focus_height', 160))),
            }, {})


def _set_game_mode(path):
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    ws = world.get_world_settings()
    cls = unreal.load_class(None, path)
    if cls is None:
        error(f'GameMode introuvable : {path}')
        return
    ws.set_editor_property('default_game_mode', cls)


def build_level(map_name, manifest):
    _subsystems()
    ensure_dir(MAPS_PKG)
    path = f'{MAPS_PKG}/{map_name}'
    if EAL.does_asset_exist(path):
        if not force_rebuild():
            log(f'{map_name} existe déjà : conservé (VS_FORCE=1 pour le régénérer, retouches perdues)')
            return False
        unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
        if not EAL.delete_asset(path):
            error(f'Impossible de supprimer {path}')
            return False
    if not LES.new_level(path):
        error(f'Création du niveau {path} impossible')
        return False
    layout = load_layout(map_name)
    corrections = load_corrections()
    _place_meshes(layout, manifest, corrections)
    _lighting(layout['lighting'])
    _actors(layout)
    _set_game_mode(layout['game_mode'])
    if not LES.save_current_level():
        error(f'Sauvegarde de {map_name} échouée')
        return False
    log(f'Niveau créé et sauvegardé : {path} ({len(layout["meshes"])} maillages, {len(layout["actors"])} acteurs de jeu)')
    return True


def run(manifest):
    built = [build_level('L_Battle', manifest), build_level('L_Exploration', manifest)]
    # Termine sur le niveau d'exploration (niveau de démarrage du projet).
    _subsystems()
    LES.load_level(f'{MAPS_PKG}/L_Exploration')
    return built


__all__ = ['run', 'build_level', 'color']
