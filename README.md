# Val'Serra — laboratoire HD-2D sous Unreal Engine 5

Mini-projet indépendant (`ValSerraHD2D`) destiné à évaluer :

1. la capacité d'Unreal Engine 5 à produire une direction artistique HD-2D (sprites pixel art dans un décor 3D éclairé) ;
2. l'autonomie réelle de Claude sur Unreal, comparée au pipeline Godot actuel.

> **État : non vérifié dans Unreal.** Ce dépôt a été produit dans un conteneur Linux sans GPU, sans Unreal Engine et sans accès aux serveurs d'Epic.
> Rien n'y a été compilé ni ouvert dans l'éditeur. Les éléments réellement vérifiés et ceux qui restent à vérifier sont listés dans [Docs/AUDIT.md](Docs/AUDIT.md).
> Le premier lancement sur votre PC sert de test de vérité. Suivez [Docs/PROTOCOLE_WINDOWS.md](Docs/PROTOCOLE_WINDOWS.md) et renvoyez les journaux.

## Contenu

| Prototype | Niveau | État |
|---|---|---|
| A — exploration | `L_Exploration` : placette, 3 façades, puits, étal, végétation, lumière de fin d'après-midi, caméra à suivi contrôlé | fichiers produits, non vérifiés dans Unreal |
| B — personnage | héroïne provisoire « La Voyageuse » : attente et marche dans 3 vues + miroir, attaque, coup reçu, garde, victoire | sprites générés et contrôlés visuellement, non vérifiés dans Unreal |
| C — combat | `L_Battle` : héroïne contre « Ronceux », commande d'attaque ou de défense, élan, impact, arrêt sur image, tremblement, dégâts flottants | base technique ; **direction visuelle du combat non validée** |

Toutes les ressources visuelles sont des **créations originales générées par code (CC0)**. Aucun asset tiers n'est inclus. Voir [Docs/ASSETS_ET_LICENCES.md](Docs/ASSETS_ET_LICENCES.md).

Aperçus **hors moteur** (three.js, PAS Unreal) servant uniquement à contrôler la géométrie et la composition :

| Exploration | Combat |
|---|---|
| ![aperçu exploration](Docs/images/apercu_hors_moteur_exploration.png) | ![aperçu combat](Docs/images/apercu_hors_moteur_combat.png) |

## Prérequis (PC Windows)

- **Unreal Engine 5.6**, installé via l'Epic Games Launcher. D'autres versions 5.x peuvent fonctionner : clic droit sur le `.uproject`, puis « Switch Unreal Engine version ».
- **Visual Studio 2022** avec la charge de travail « Développement de jeux en C++ » et le SDK Windows 10/11. C'est obligatoire, car le projet contient du C++.
- **Git** et **Git LFS** (`git lfs install`), indispensables avant de versionner des `.uasset` ou `.umap`.

## Ouvrir et tester

```bat
git clone https://github.com/Warwiren/ValSerra_unreal.git
cd ValSerra_unreal
git checkout claude/hd2d-lab
Scripts\Windows\Setup.bat
```

`Setup.bat` effectue les opérations suivantes :

1. Il compile le module C++ (`Build.bat`).
2. Il ouvre l'éditeur et exécute `Scripts/Unreal/vs_setup.py`, qui :
   - importe les textures (filtrage Nearest) et les maillages `.glb` ;
   - crée les matériaux et les instances ;
   - crée et sauvegarde `L_Exploration` et `L_Battle` ;
   - valide le tout.
3. Il écrit les résultats dans `Saved/ValSerra/setup_log.txt` et `Saved/ValSerra/validation_report.json`.

Les niveaux ne sont générés **qu'une seule fois**. Ensuite, ce sont des niveaux Unreal ordinaires, à retoucher à la main. `Setup.bat force` régénère tout et **écrase** les retouches.

Pour jouer :

- dans l'éditeur, bouton Play, depuis `L_Exploration` ;
- ou en fenêtre autonome avec `Scripts\Windows\Play.bat`.

| Touche | Action |
|---|---|
| ZQSD / WASD / flèches / stick gauche | se déplacer |
| B (ou toucher le Ronceux) | lancer le combat |
| Haut/Bas puis Espace ou Entrée | choisir et valider une commande de combat |
| 1 | anticrénelage : aucun / FXAA / TAA / TSR (effet sur les pixels) |
| 2 | profondeur de champ « tilt-shift » activée ou désactivée |
| 3 | compensation de la plongée sur les sprites |
| 4 | ombre portée par une silhouette tournée vers le soleil, ou par le sprite lui-même |
| 5 | Lumen GI activé ou désactivé |

Autres scripts :

| Script | Rôle |
|---|---|
| `Scripts\Windows\RunTests.bat` | tests d'automatisation `ValSerra.*` |
| `Scripts\Windows\Capture.bat` | capture du cadrage d'exploration |
| `Scripts\Windows\Package.bat` | paquet Windows dans `Packaged\` |

## Structure

```
ValSerraHD2D.uproject      Config/            Source/ValSerraHD2D/   (C++ : sprites, héros, caméra, combat, HUD, tests)
Scripts/Unreal/            (Python Editor Scripting : import, matériaux, niveaux, validation, capture)
Scripts/Windows/           (Build, Setup, RunTests, Play, Capture, Package)
RawAssets/                 (PNG, GLB, dispositions JSON, manifest.json, générés par Tools/gen)
Tools/gen/                 (générateurs procéduraux)   Tools/preview/ (aperçu three.js)
Tools/logic_tests/         (tests C++ hors moteur)     Tools/check_unreal_api.py (contrôle des scripts)
Content/                   (créé par Setup.bat : .uasset / .umap, versionnés avec Git LFS)
Docs/                      (audit, licences, pipeline personnages, protocole de test)
```

Régénérer les ressources brutes, qui sont déterministes : `python Tools/gen/build_all.py`, avec numpy.

## Documents

- [Docs/AUDIT.md](Docs/AUDIT.md) : bilan, statuts d'autonomie, tests effectués, comparaison avec Godot, recommandation.
- [Docs/PROTOCOLE_WINDOWS.md](Docs/PROTOCOLE_WINDOWS.md) : ce qu'il faut lancer et renvoyer.
- [Docs/PIPELINE_PERSONNAGES.md](Docs/PIPELINE_PERSONNAGES.md) : production de dizaines d'animations.
- [Docs/ASSETS_ET_LICENCES.md](Docs/ASSETS_ET_LICENCES.md) : inventaire et licences.
- [CLAUDE.md](CLAUDE.md) : décisions techniques et commandes.
