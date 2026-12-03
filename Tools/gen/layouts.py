"""Disposition initiale des niveaux (RawAssets/Layouts/*.json).

Ces positions servent UNE fois à créer les niveaux Unreal (Scripts/Unreal/vs_levels.py).
Ensuite, la référence est le niveau .umap édité à la main dans Unreal.
Repère Unreal, cm : la caméra regarde vers +X, la droite de l'écran est +Y.
"""
from __future__ import annotations

import json
import os

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
OUT = os.path.join(ROOT, 'RawAssets', 'Layouts')

# Cadrage d'exploration retenu (voir Docs/AUDIT.md, section caméra)
EXPLORATION_CAMERA = {'pitch': -28.0, 'distance': 5000.0, 'field_of_view': 26.0, 'focus_height': 330.0, 'dof_fstop': 1.2}
BATTLE_CAMERA = {'pitch': -12.0, 'distance': 2600.0, 'field_of_view': 30.0, 'focus_height': 160.0}
WARM = [255, 176, 96]


def M(mesh, x, y, z=0, yaw=0, label=None, folder='Decor', scale=1.0):
    d = {'mesh': mesh, 'loc': [x, y, z], 'yaw': yaw, 'folder': folder}
    if scale != 1.0:
        d['scale'] = scale
    if label:
        d['label'] = label
    return d


def exploration():
    meshes = [
        M('SM_Ground_Grass', 0, 0, 0, label='Sol_Herbe', folder='Sol'),
        M('SM_Ground_Plaza', -150, 0, 0, label='Sol_Place', folder='Sol'),
        M('SM_DirtPath', -350, 2150, 0, yaw=90, label='Chemin_Est', folder='Sol'),
        # Rang du fond, face caméra (deux façades mitoyennes + ruelle étroite)
        M('SM_House_Stone', 420, -330, 0, label='Maison_B_Pierre', folder='Batiments'),
        M('SM_House_Timber', 420, 420, 0, label='Maison_A_Colombages', folder='Batiments'),
        M('SM_Steps', 412, -540, 0, label='Marches_Maison_B', folder='Batiments'),
        # Côté ouest : la tour, vue de trois quarts
        M('SM_House_Tower', -300, -1080, 0, yaw=-90, label='Maison_C_Tour', folder='Batiments'),
        # Arrière-plan et bords de cadre (arbres, pas de façades répétées)
        M('SM_Tree', 1050, 120, 0, label='Fond_Arbre_Ruelle', folder='ArrierePlan', scale=1.3),
        M('SM_Tree', 650, -1450, 0, label='Fond_Arbre_Ouest', folder='ArrierePlan', scale=1.35),
        M('SM_Tree', 1350, -800, 0, label='Fond_Arbre_B', folder='ArrierePlan', scale=1.5),
        M('SM_Tree', 1450, 650, 0, label='Fond_Arbre_A', folder='ArrierePlan', scale=1.6),
        M('SM_Tree', 1700, -150, 0, label='Fond_Arbre_C', folder='ArrierePlan', scale=1.7),
        M('SM_Tree', 750, 1250, 0, label='Arbre_Est', folder='Vegetation', scale=1.2),
        M('SM_Tree', -350, 1750, 0, label='Arbre_Est_2', folder='Vegetation', scale=1.1),
        M('SM_Tree', -700, -1900, 0, label='Arbre_Ouest', folder='Vegetation', scale=1.2),
        M('SM_LowWall', 500, 1000, 0, yaw=90, label='Muret_Jardin', folder='Decor', scale=0.9),
        # Place
        M('SM_Well', -150, -250, 0, yaw=15, label='Puits', folder='Accessoires'),
        M('SM_LampPost', 300, 80, 0, label='Lanterne_1', folder='Accessoires'),
        M('SM_LampPost', -700, 760, 0, yaw=180, label='Lanterne_2', folder='Accessoires'),
        M('SM_MarketStall', 60, 1020, 0, yaw=90, label='Etal', folder='Accessoires'),
        M('SM_Bench', -380, 1000, 0, yaw=180, label='Banc', folder='Accessoires'),
        M('SM_Barrel', 330, -760, 0, label='Tonneau_1', folder='Accessoires'),
        M('SM_Barrel', 350, -690, 0, yaw=40, label='Tonneau_2', folder='Accessoires'),
        M('SM_Crate', 330, -860, 0, yaw=12, label='Caisse_1', folder='Accessoires'),
        M('SM_Crate', 332, -855, 60, yaw=-20, label='Caisse_2', folder='Accessoires', scale=0.8),
        M('SM_Barrel', 470, 100, 0, yaw=10, label='Tonneau_Ruelle', folder='Accessoires'),
        M('SM_Crate', -330, -800, 0, yaw=30, label='Caisse_Tour', folder='Accessoires'),
        # Premier plan (sera flou) : murets et buissons, laissés bas pour ne pas masquer l'héroïne
        M('SM_LowWall', -1020, -820, 0, label='Muret_Avant_1', folder='PremierPlan'),
        M('SM_LowWall', -1040, 520, 0, yaw=4, label='Muret_Avant_2', folder='PremierPlan', scale=0.7),
        M('SM_Bush', -1110, -1230, 0, label='Buisson_Avant_1', folder='PremierPlan', scale=1.3),
        M('SM_BushFlower', -1090, -430, 0, label='Buisson_Avant_2', folder='PremierPlan'),
        M('SM_Bush', -1120, 880, 0, label='Buisson_Avant_3', folder='PremierPlan', scale=1.4),
        M('SM_GrassTuft', -1000, -80, 0, label='Herbe_Avant_1', folder='PremierPlan', scale=1.3),
        M('SM_FlowerPatch', -1010, 150, 0, label='Fleurs_Avant', folder='PremierPlan', scale=1.2),
        M('SM_Tree', -1450, 1350, 0, label='Arbre_Avant', folder='PremierPlan', scale=1.1),
        # Plan intermédiaire : arbre de place et petits groupes d'objets (évite la place vide)
        M('SM_Tree', -330, 560, 0, label='Arbre_Place', folder='Vegetation', scale=0.95),
        M('SM_FlowerPatch', -300, 450, 0, yaw=60, label='Fleurs_Arbre', folder='Vegetation'),
        M('SM_GrassTuft', -380, 640, 0, label='Herbe_Arbre', folder='Vegetation'),
        M('SM_Barrel', -760, -620, 0, yaw=25, label='Tonneau_Place', folder='Accessoires'),
        M('SM_Crate', -700, -700, 0, yaw=-15, label='Caisse_Place', folder='Accessoires'),
        M('SM_GrassTuft', -40, -560, 0, label='Herbe_Puits', folder='Vegetation'),
        M('SM_FlowerPatch', -60, -120, 0, yaw=-30, label='Fleurs_Puits', folder='Vegetation', scale=0.8),
        # Végétation
        M('SM_Ivy', 410, 675, 30, label='Lierre_A', folder='Vegetation'),
        M('SM_Ivy', 410, -680, 60, label='Lierre_B', folder='Vegetation', scale=0.8),
        M('SM_BushFlower', 380, 860, 0, label='Buisson_Est', folder='Vegetation'),
        M('SM_Bush', -450, 1250, 0, label='Buisson_Ronceux', folder='Vegetation', scale=1.2),
        M('SM_FlowerPatch', 380, -150, 0, label='Fleurs_1', folder='Vegetation'),
        M('SM_FlowerPatch', -450, -950, 0, yaw=20, label='Fleurs_2', folder='Vegetation'),
        M('SM_GrassTuft', 150, 400, 0, label='Herbe_1', folder='Vegetation'),
        M('SM_GrassTuft', -620, -380, 0, label='Herbe_2', folder='Vegetation'),
        M('SM_GrassTuft', -850, 300, 0, label='Herbe_3', folder='Vegetation'),
        M('SM_GrassTuft', -100, 650, 0, label='Herbe_4', folder='Vegetation'),
        M('SM_GrassTuft', 400, 30, 0, label='Herbe_5', folder='Vegetation'),
    ]
    return {
        'map': 'L_Exploration',
        'game_mode': '/Script/ValSerraHD2D.VSExplorationGameMode',
        'meshes': meshes,
        'actors': [
            {'class': 'PlayerStart', 'loc': [-600, -100, 100], 'yaw': 0, 'label': 'Depart_Joueur'},
            {'class': '/Script/ValSerraHD2D.VSExplorationCamera', 'loc': [-450, 0, 0], 'yaw': 0, 'label': 'Camera_Exploration',
             'props': EXPLORATION_CAMERA, 'bounds_extent': [300, 420, 50]},
            {'class': '/Script/ValSerraHD2D.VSEncounterActor', 'loc': [-500, 1020, 0], 'yaw': 0, 'label': 'Rencontre_Ronceux'},
        ],
            # Éclairage de jour neutre (Docs/RENDU_HD2D.md, 3 décembre 2026).
        'lighting': {
            'sun': {'yaw': -40, 'pitch': -27, 'intensity': 11.0, 'color': [255, 240, 220]},
            'sky_intensity': 2.5,
            'fog': {'density': 0.006, 'height_falloff': 0.25, 'volumetric': True, 'color': [190, 210, 235], 'start': 1500},
            'points': [
                {'loc': [344, 80, 228], 'intensity': 40, 'radius': 700, 'color': WARM, 'label': 'Lumiere_Lanterne_1'},
                {'loc': [-744, 760, 228], 'intensity': 40, 'radius': 700, 'color': WARM, 'label': 'Lumiere_Lanterne_2'},
                {'loc': [330, 570, 450], 'intensity': 15, 'radius': 400, 'color': WARM, 'label': 'Lumiere_Fenetre_A'},
                {'loc': [330, -215, 160], 'intensity': 12, 'radius': 380, 'color': WARM, 'label': 'Lumiere_Vitrine_B'},
            ],
            'post': {'bloom': 0.8, 'vignette': 0.55, 'saturation': 1.08, 'contrast': 1.06, 'exposure_bias': 0.3,
                     'shadow_tint': [0.92, 0.95, 1.08], 'highlight_tint': [1.06, 1.0, 0.92], 'grain': 0.12},
        },
    }


def battle():
    return {
        'map': 'L_Battle',
        'game_mode': '/Script/ValSerraHD2D.VSBattleGameMode',
        'meshes': [
            M('SM_Ground_Grass', 0, 0, 0, label='Sol_Herbe', folder='Sol'),
            M('SM_DirtPath', 0, 0, 0, yaw=90, label='Chemin', folder='Sol', scale=1.6),
            M('SM_House_Timber', 950, -620, 0, yaw=6, label='Maison_A', folder='Decor'),
            M('SM_House_Tower', 900, 330, 0, yaw=-4, label='Tour', folder='Decor'),
            M('SM_Tree', 650, -1350, 0, label='Arbre_1', folder='Decor', scale=1.3),
            M('SM_Tree', 750, 1150, 0, label='Arbre_2', folder='Decor', scale=1.2),
            M('SM_Tree', 1400, -100, 0, label='Arbre_Fond', folder='Decor', scale=1.4),
            M('SM_LowWall', 420, -250, 0, yaw=90, label='Muret_Fond', folder='Decor', scale=0.9),
            M('SM_Barrel', 470, 130, 0, label='Tonneau', folder='Decor'),
            M('SM_Crate', 500, 220, 0, yaw=20, label='Caisse', folder='Decor'),
            M('SM_LampPost', 380, 600, 0, label='Lanterne', folder='Decor'),
            M('SM_Bush', -650, -700, 0, label='Buisson_Avant_G', folder='PremierPlan', scale=1.5),
            M('SM_BushFlower', -700, 760, 0, label='Buisson_Avant_D', folder='PremierPlan', scale=1.5),
            M('SM_GrassTuft', -250, -520, 0, label='Herbe_1', folder='Decor'),
            M('SM_GrassTuft', -150, 520, 0, label='Herbe_2', folder='Decor'),
            M('SM_FlowerPatch', 300, -600, 0, label='Fleurs', folder='Decor'),
            M('SM_Bush', 350, -900, 0, label='Buisson_Fond', folder='Decor'),
            # Lisière de forêt : ferme l'horizon derrière le décor
            *[M('SM_Tree', 1700 + (i % 2) * 350, -1800 + i * 420, 0, yaw=i * 37 % 360, label=f'Lisiere_{i + 1}',
                folder='ArrierePlan', scale=1.3 + (i % 3) * 0.25) for i in range(10)],
            *[M('SM_Bush', 1350, -1500 + i * 600, 0, label=f'Lisiere_Buisson_{i + 1}', folder='ArrierePlan', scale=1.8)
              for i in range(6)],
        ],
        'actors': [
            {'class': '/Script/ValSerraHD2D.VSBattleDirector', 'loc': [0, 0, 0], 'yaw': 0, 'label': 'Directeur_Combat',
             'props': {'camera_pitch': BATTLE_CAMERA['pitch'], 'camera_distance': BATTLE_CAMERA['distance'], 'camera_fov': BATTLE_CAMERA['field_of_view'],
                       'focus_height': BATTLE_CAMERA['focus_height']}},
            {'class': '/Script/ValSerraHD2D.VSRonceuxCombatant', 'loc': [40, -290, 0], 'yaw': 0, 'label': 'Ennemi_Ronceux'},
            {'class': '/Script/ValSerraHD2D.VSHeroCombatant', 'loc': [-30, 300, 0], 'yaw': 0, 'label': 'Heros'},
        ],
        'lighting': {
            'sun': {'yaw': -60, 'pitch': -22, 'intensity': 10.0, 'color': [255, 236, 214]},
            'sky_intensity': 2.2,
            'fog': {'density': 0.008, 'height_falloff': 0.3, 'volumetric': True, 'color': [190, 210, 235], 'start': 1200},
            'points': [
                {'loc': [424, 600, 228], 'intensity': 40, 'radius': 700, 'color': WARM, 'label': 'Lumiere_Lanterne'},
                {'loc': [-200, 0, 260], 'intensity': 18, 'radius': 900, 'color': [180, 200, 255], 'label': 'Lumiere_Debouchage'},
            ],
            'post': {'bloom': 1.0, 'vignette': 0.6, 'saturation': 1.1, 'contrast': 1.08, 'exposure_bias': 0.2,
                     'shadow_tint': [0.9, 0.94, 1.1], 'highlight_tint': [1.08, 1.0, 0.9], 'grain': 0.12},
        },
    }


def main():
    os.makedirs(OUT, exist_ok=True)
    for d in (exploration(), battle()):
        with open(os.path.join(OUT, d['map'] + '.json'), 'w', encoding='utf-8') as f:
            json.dump(d, f, indent=2, ensure_ascii=False)


if __name__ == '__main__':
    main()
