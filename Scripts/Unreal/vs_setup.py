"""Point d'entrée : construit tout le contenu Unreal du laboratoire puis le valide.

Lancement (voir Scripts/Windows/Setup.bat) :
    UnrealEditor.exe ValSerraHD2D.uproject -ExecutePythonScript="<projet>/Scripts/Unreal/vs_setup.py"
ou, éditeur ouvert : Outils > Exécuter un script Python, ou console « py Scripts/Unreal/vs_setup.py ».

Étapes : textures -> matériaux -> maillages -> niveaux -> validation.
Idempotent : ce qui existe déjà est conservé, sauf si la variable VS_FORCE=1.
Journal : Saved/ValSerra/setup_log.txt ; rapport : Saved/ValSerra/validation_report.json
"""
from __future__ import annotations

import os
import sys
import traceback

import unreal

_here = os.path.join(os.path.abspath(unreal.Paths.project_dir()), 'Scripts', 'Unreal')
if _here not in sys.path:
    sys.path.insert(0, _here)

import importlib  # noqa: E402

import vs_common  # noqa: E402
import vs_assets  # noqa: E402
import vs_materials  # noqa: E402
import vs_levels  # noqa: E402
import vs_validate  # noqa: E402

for _m in (vs_common, vs_assets, vs_materials, vs_levels, vs_validate):
    importlib.reload(_m)


def main():
    vs_common.log(f'Démarrage (moteur {unreal.SystemLibrary.get_engine_version()}, VS_FORCE={os.environ.get("VS_FORCE", "0")})')
    manifest = vs_common.load_manifest()
    steps = [
        ('Textures', lambda: vs_assets.import_textures(manifest)),
        ('Matériaux', lambda: vs_materials.run(manifest)),
        ('Maillages', lambda: vs_assets.import_meshes(manifest)),
        ('Niveaux', lambda: vs_levels.run(manifest)),
        ('Validation', vs_validate.run),
    ]
    with unreal.ScopedSlowTask(len(steps), 'Val\'Serra : construction du laboratoire HD-2D') as task:
        task.make_dialog(True)
        for name, fn in steps:
            if task.should_cancel():
                vs_common.warn('Annulé par l\'utilisateur')
                break
            task.enter_progress_frame(1, name)
            vs_common.log(f'--- {name} ---')
            try:
                fn()
            except Exception:
                vs_common.error(f'Étape {name} interrompue :\n{traceback.format_exc()}')
                break
    path = vs_common.write_log_file('setup_log.txt')
    vs_common.log(f'Terminé. Journal : {path}')


main()

# Exécution sans surveillance (Setup.bat quit / pilotage par Claude) : ferme l'éditeur.
if os.environ.get('VS_QUIT', '0') == '1':
    vs_common.log('VS_QUIT=1 : fermeture de l\'éditeur.')
    unreal.SystemLibrary.quit_editor()
