"""Exécute le script désigné par VS_RUN_SCRIPT puis ferme l'éditeur (Scripts/Windows/RunPython.bat).

Sert à l'automatisation sans surveillance : toute exception est journalisée
(Saved/ValSerra/run_python_log.txt) et l'éditeur se ferme quand même.
"""
from __future__ import annotations

import os
import runpy
import sys
import time
import traceback

import unreal

_here = os.path.join(os.path.abspath(unreal.Paths.project_dir()), 'Scripts', 'Unreal')
if _here not in sys.path:
    sys.path.insert(0, _here)

script = os.environ.get('VS_RUN_SCRIPT', '')
log_dir = os.path.join(os.path.abspath(unreal.Paths.project_saved_dir()), 'ValSerra')
os.makedirs(log_dir, exist_ok=True)
status = 'OK'
detail = ''
try:
    if not script or not os.path.exists(script):
        raise FileNotFoundError(f'VS_RUN_SCRIPT introuvable : {script!r}')
    runpy.run_path(script, run_name='__main__')
except Exception:  # noqa: BLE001 - on veut tout journaliser
    status = 'ERREUR'
    detail = traceback.format_exc()
    unreal.log_error(f'[ValSerra] {script} : {detail}')
with open(os.path.join(log_dir, 'run_python_log.txt'), 'w', encoding='utf-8') as f:
    f.write(f'{time.strftime("%Y-%m-%d %H:%M:%S")} {status} {script}\n{detail}')
unreal.SystemLibrary.quit_editor()
