"""Applique l'éclairage des fichiers RawAssets/Layouts/*.json aux niveaux EXISTANTS, sans les régénérer.

Seules les valeurs du soleil (couleur, intensité), de la lumière du ciel (intensité) et de la brume
(couleur, densité, début) sont modifiées : la position des lumières, le décor et les retouches faites à la
main sont conservés. L_VillageTest (local, pack Fab) reprend l'éclairage de L_Exploration s'il existe.

  Scripts\\Windows\\RunPython.bat Scripts\\Unreal\\vs_apply_lighting.py
"""
from __future__ import annotations

import unreal

from vs_common import MAPS_PKG, error, lcolor, load_layout, log, srgb_to_linear

EAL = unreal.EditorAssetLibrary
LES = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

TARGETS = [
    (f'{MAPS_PKG}/L_Exploration', 'L_Exploration'),
    (f'{MAPS_PKG}/L_Battle', 'L_Battle'),
    ('/Game/ThirdPartyLocal/Tests/L_VillageTest', 'L_Exploration'),
]


def apply(L) -> list[str]:
    done = []
    for a in EAS.get_all_level_actors():
        if isinstance(a, unreal.DirectionalLight):
            c = a.get_component_by_class(unreal.DirectionalLightComponent)
            c.set_intensity(float(L['sun']['intensity']))
            c.set_light_color(lcolor(srgb_to_linear(L['sun']['color'])), True)
            done.append('soleil')
        elif isinstance(a, unreal.SkyLight):
            a.get_component_by_class(unreal.SkyLightComponent).set_intensity(float(L['sky_intensity']))
            done.append('ciel')
        elif isinstance(a, unreal.ExponentialHeightFog):
            f = L['fog']
            c = a.get_component_by_class(unreal.ExponentialHeightFogComponent)
            c.set_editor_property('fog_density', float(f['density']))
            c.set_editor_property('start_distance', float(f.get('start', 0)))
            c.set_editor_property('fog_inscattering_luminance', lcolor([v * 0.6 for v in srgb_to_linear(f['color'])]))
            done.append('brume')
    return done


def main():
    for path, layout_name in TARGETS:
        if not EAL.does_asset_exist(path):
            log(f'{path} absent : ignoré')
            continue
        if not LES.load_level(path):
            error(f'ouverture de {path} impossible')
            continue
        done = apply(load_layout(layout_name)['lighting'])
        if sorted(set(done)) != ['brume', 'ciel', 'soleil'] or len(done) != 3:
            error(f'{path} : éclairage attendu (un soleil, un ciel, une brume), trouvé {done}')
            continue
        if not LES.save_current_level():
            error(f'sauvegarde de {path} échouée')
            continue
        log(f'{path} : éclairage de {layout_name} appliqué ({", ".join(done)})')


main()
