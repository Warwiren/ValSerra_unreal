"""Captures d'écran reproductibles des niveaux depuis leurs cadrages de jeu.

Place une CameraActor temporaire au même endroit que la caméra du jeu (exploration :
AVSExplorationCamera sur son point de visée ; combat : caméra du directeur), puis
demande une capture haute résolution. Le niveau n'est PAS sauvegardé (la caméra
temporaire disparaît à la fermeture). Résultat : Saved/Screenshots/WindowsEditor/.

Limite connue : dans l'éditeur, les sprites s'orientent vers la vue de l'éditeur
active, pas vers la caméra temporaire ; et l'animation de combat n'est pas jouée.
Pour juger le rendu final, préférer une capture en jeu (Play.bat + F9/HighResShot).
"""
from __future__ import annotations

import math
import os
import sys

import unreal

_here = os.path.join(os.path.abspath(unreal.Paths.project_dir()), 'Scripts', 'Unreal')
if _here not in sys.path:
    sys.path.insert(0, _here)

from vs_common import MAPS_PKG, log, rot, warn  # noqa: E402


def _frame(focus, pitch, yaw, distance):
    p, y = math.radians(pitch), math.radians(yaw)
    d = (math.cos(p) * math.cos(y), math.cos(p) * math.sin(y), math.sin(p))
    return unreal.Vector(focus[0] - d[0] * distance, focus[1] - d[1] * distance, focus[2] - d[2] * distance)


def capture(map_name, res=(1920, 1080)):
    les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    les.load_level(f'{MAPS_PKG}/{map_name}')
    actors = eas.get_all_level_actors()
    cam_cls = unreal.load_class(None, '/Script/ValSerraHD2D.VSExplorationCamera')
    dir_cls = unreal.load_class(None, '/Script/ValSerraHD2D.VSBattleDirector')
    shot = None
    for a in actors:
        if cam_cls and a.get_class() == cam_cls:
            loc = a.get_actor_location()
            focus = (loc.x, loc.y, loc.z + a.get_editor_property('focus_height'))
            shot = (focus, a.get_editor_property('pitch'), a.get_editor_property('yaw'), a.get_editor_property('distance'),
                    a.get_editor_property('field_of_view'))
        elif dir_cls and a.get_class() == dir_cls:
            loc = a.get_actor_location()
            off = a.get_editor_property('focus_offset')
            focus = (loc.x + off.x, loc.y + off.y, loc.z + off.z)
            shot = (focus, a.get_editor_property('camera_pitch'), a.get_editor_property('camera_yaw'),
                    a.get_editor_property('camera_distance'), a.get_editor_property('camera_field_of_view'))
    if shot is None:
        warn(f'{map_name} : aucune caméra de jeu trouvée')
        return
    focus, pitch, yaw, dist, fov = shot
    cam = eas.spawn_actor_from_class(unreal.CameraActor, _frame(focus, pitch, yaw, dist), rot(yaw=yaw, pitch=pitch))
    cam.set_actor_label('Capture_Temporaire')
    cam.get_component_by_class(unreal.CameraComponent).set_editor_property('field_of_view', float(fov))
    name = f'ValSerra_{map_name}'
    unreal.AutomationLibrary.take_high_res_screenshot(res[0], res[1], name, cam)
    log(f'Capture demandée : {name} ({res[0]}x{res[1]})')


capture('L_Exploration')
