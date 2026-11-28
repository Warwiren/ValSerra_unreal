"""Import des ressources brutes (RawAssets/) dans /Game/ValSerra.

- Textures et planches : filtrage Nearest, non compressées (pas d'artefacts BC sur le pixel art),
  planches de sprites sans mipmaps.
- Maillages .glb (Interchange) : un dossier par maillage, matériaux remplacés par nos
  instances, collision « complexe utilisée comme simple » pour le décor, vérification de
  l'orientation importée par comparaison des boîtes englobantes avec le manifeste.
"""
from __future__ import annotations

import json
import os

import unreal

from vs_common import (EAL, MATERIALS_PKG, MESHES_PKG, RAW_DIR, REPORT_DIR, SPRITES_PKG, TEXTURES_PKG, ensure_dir, error,
                       force_rebuild, import_file, log, save, warn)

CORRECTIONS_FILE = os.path.join(REPORT_DIR, 'mesh_import_corrections.json')


def _configure_texture(tex, kind):
    tex.set_editor_property('filter', unreal.TextureFilter.TF_NEAREST)
    tex.set_editor_property('compression_settings', unreal.TextureCompressionSettings.TC_EDITOR_ICON)
    tex.set_editor_property('srgb', True)
    if kind == 'sprite':
        tex.set_editor_property('lod_group', unreal.TextureGroup.TEXTUREGROUP_PIXELS2D)
        tex.set_editor_property('mip_gen_settings', unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
        tex.set_editor_property('never_stream', True)
    else:
        tex.set_editor_property('lod_group', unreal.TextureGroup.TEXTUREGROUP_WORLD)
        tex.set_editor_property('mip_gen_settings', unreal.TextureMipGenSettings.TMGS_FROM_TEXTURE_GROUP)
    save(tex)


def import_textures(manifest):
    ensure_dir(TEXTURES_PKG)
    ensure_dir(SPRITES_PKG)
    for name, d in manifest['textures'].items():
        pkg = SPRITES_PKG if d['kind'] == 'sprite' else TEXTURES_PKG
        path = f'{pkg}/{name}'
        if EAL.does_asset_exist(path) and not force_rebuild():
            tex = EAL.load_asset(path)
        else:
            objs = import_file(os.path.join(RAW_DIR, d['file']), pkg, name)
            tex = next((o for o in objs if isinstance(o, unreal.Texture2D)), None)
            if tex is None:
                error(f'Import de texture échoué : {name}')
                continue
            log(f'Texture importée : {path}')
        _configure_texture(tex, d['kind'])


# ---------------------------------------------------------------------------
# Maillages
# ---------------------------------------------------------------------------

def _extent(lo, hi):
    return [hi[i] - lo[i] for i in range(3)]


def detect_correction(mesh, expected_min, expected_max):
    """Compare la boîte importée à la boîte attendue (repère Unreal, cm).

    Renvoie {'yaw': 0|90|180|270, 'mirror_y': bool, 'ok': bool, 'detail': str}.
    L'import Interchange glTF est censé restituer exactement le repère d'origine
    (yaw 0, pas de miroir). Si ce n'est pas le cas, la correction est appliquée aux
    acteurs placés et signalée dans le rapport.
    """
    box = mesh.get_bounding_box()
    lo = [box.min.x, box.min.y, box.min.z]
    hi = [box.max.x, box.max.y, box.max.z]
    e_imp, e_exp = _extent(lo, hi), _extent(expected_min, expected_max)
    tol = max(2.0, 0.02 * max(e_exp))
    detail = f'importé min={["%.0f" % v for v in lo]} max={["%.0f" % v for v in hi]} attendu min={expected_min} max={expected_max}'
    if abs(e_imp[2] - e_exp[2]) > tol:
        return {'yaw': 0, 'mirror_y': False, 'ok': False, 'detail': 'HAUTEUR INCOHÉRENTE (axe vertical ou échelle) : ' + detail}
    swapped = abs(e_imp[0] - e_exp[1]) < tol and abs(e_imp[1] - e_exp[0]) < tol and abs(e_exp[0] - e_exp[1]) > tol
    c_imp = [(lo[i] + hi[i]) / 2 for i in range(2)]
    c_exp = [(expected_min[i] + expected_max[i]) / 2 for i in range(2)]
    if not swapped:
        flip_x = abs(c_imp[0] + c_exp[0]) < tol and abs(c_exp[0]) > tol
        flip_y = abs(c_imp[1] + c_exp[1]) < tol and abs(c_exp[1]) > tol
        if not flip_x and not flip_y:
            return {'yaw': 0, 'mirror_y': False, 'ok': True, 'detail': detail}
        if flip_x and flip_y:
            return {'yaw': 180, 'mirror_y': False, 'ok': True, 'detail': 'rotation 180° corrigée : ' + detail}
        if flip_x:
            return {'yaw': 180, 'mirror_y': True, 'ok': True, 'detail': 'miroir X corrigé : ' + detail}
        return {'yaw': 0, 'mirror_y': True, 'ok': True, 'detail': 'miroir Y corrigé : ' + detail}
    # Axes X/Y permutés : on cherche le quart de tour qui replace le centre attendu.
    for yaw in (90, 270):
        import math
        a = math.radians(yaw)
        x = c_imp[0] * math.cos(a) - c_imp[1] * math.sin(a)
        y = c_imp[0] * math.sin(a) + c_imp[1] * math.cos(a)
        if abs(x - c_exp[0]) < tol * 2 and abs(y - c_exp[1]) < tol * 2:
            return {'yaw': yaw, 'mirror_y': False, 'ok': True, 'detail': f'quart de tour {yaw}° corrigé : ' + detail}
    return {'yaw': 90, 'mirror_y': True, 'ok': False, 'detail': 'AXES PERMUTÉS, correction incertaine : ' + detail}


def _assign_materials(mesh, manifest):
    mats = mesh.get_editor_property('static_materials')
    changed = False
    for i, sm in enumerate(mats):
        slot = str(sm.get_editor_property('material_slot_name'))
        key = next((k for k in manifest['materials'] if slot == k or slot.lower().startswith(k) or slot.lower().endswith(k)), None)
        if key is None:
            imported = sm.get_editor_property('material_interface')
            key = next((k for k in manifest['materials'] if imported and imported.get_name().lower().endswith(k)), None)
        if key is None:
            warn(f'{mesh.get_name()} : emplacement de matériau non reconnu « {slot} »')
            continue
        mi = EAL.load_asset(f"{MATERIALS_PKG}/{manifest['materials'][key]['mi']}")
        if mi is not None:
            mesh.set_material(i, mi)
            changed = True
    return changed


def _set_collision(mesh, enabled):
    body = mesh.get_editor_property('body_setup')
    if body is None:
        warn(f'{mesh.get_name()} : pas de BodySetup')
        return
    sub = unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem)
    if enabled:
        body.set_editor_property('collision_trace_flag', unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    else:
        sub.remove_collisions(mesh)
        body.set_editor_property('collision_trace_flag', unreal.CollisionTraceFlag.CTF_USE_SIMPLE_AS_COMPLEX)
        # Sans forme simple, « simple as complex » = aucune collision : les cartes de végétation ne bloquent pas.


def _cleanup_imported(pkg, keep_path):
    """Supprime les matériaux/textures glTF importés avec le maillage, devenus inutiles
    (remplacés par nos instances), à condition que plus rien ne les référence."""
    for p in EAL.list_assets(pkg, recursive=True, include_folder=False):
        p = p.split('.')[0]
        if p == keep_path:
            continue
        if EAL.find_package_referencers_for_asset(p, False):
            continue
        EAL.delete_asset(p)
    for sub in ('Materials', 'StaticMeshes', 'Textures'):
        for d in (f'{pkg}/{pkg.rsplit("/", 1)[-1]}/{sub}', f'{pkg}/{sub}'):
            if EAL.does_directory_exist(d) and not EAL.list_assets(d, recursive=True, include_folder=False):
                EAL.delete_directory(d)
    nested = f'{pkg}/{pkg.rsplit("/", 1)[-1]}'
    if EAL.does_directory_exist(nested) and not EAL.list_assets(nested, recursive=True, include_folder=False):
        EAL.delete_directory(nested)


def import_meshes(manifest):
    ensure_dir(MESHES_PKG)
    corrections = {}
    for name, d in manifest['meshes'].items():
        pkg = f'{MESHES_PKG}/{name}'
        path = f'{pkg}/{name}'
        mesh = None
        if EAL.does_asset_exist(path) and not force_rebuild():
            mesh = EAL.load_asset(path)
        else:
            ensure_dir(pkg)
            objs = import_file(os.path.join(RAW_DIR, d['file']), pkg, None)
            meshes = [o for o in objs if isinstance(o, unreal.StaticMesh)]
            if not meshes:
                # Interchange peut ne pas renseigner imported_object_paths : on liste le dossier.
                for p in EAL.list_assets(pkg, recursive=True, include_folder=False):
                    o = EAL.load_asset(p)
                    if isinstance(o, unreal.StaticMesh):
                        meshes.append(o)
            if not meshes:
                error(f'Aucun StaticMesh importé pour {name}')
                continue
            mesh = meshes[0]
            if len(meshes) > 1:
                warn(f'{name} : {len(meshes)} maillages importés, seul {mesh.get_name()} est utilisé')
            # Interchange (UE 5.6) range le maillage dans <pkg>/<nom>/StaticMeshes/<nom> : on le
            # ramène au chemin attendu par les niveaux et le C++ (<pkg>/<nom>).
            imported_path = mesh.get_path_name().split('.')[0]
            if imported_path != path:
                if EAL.rename_asset(imported_path, path):
                    mesh = EAL.load_asset(path)
                else:
                    error(f'{name} : déplacement {imported_path} -> {path} impossible')
            log(f'Maillage importé : {path}')
        if mesh is None:
            continue
        _assign_materials(mesh, manifest)
        _set_collision(mesh, d.get('collision', True))
        corr = detect_correction(mesh, d['bounds_min'], d['bounds_max'])
        corrections[name] = corr
        (log if corr['ok'] and corr['yaw'] == 0 and not corr['mirror_y'] else warn)(f'{name} : orientation {corr["detail"]}')
        save(mesh)
        try:
            _cleanup_imported(pkg, path)
        except Exception as exc:  # le nettoyage n'est pas bloquant
            warn(f'{name} : nettoyage des assets glTF importés incomplet ({exc})')
    os.makedirs(REPORT_DIR, exist_ok=True)
    with open(CORRECTIONS_FILE, 'w', encoding='utf-8') as f:
        json.dump(corrections, f, indent=2, ensure_ascii=False)
    return corrections


def load_corrections():
    if os.path.exists(CORRECTIONS_FILE):
        with open(CORRECTIONS_FILE, encoding='utf-8') as f:
            return json.load(f)
    return {}
