# Val'Serra — laboratoire HD-2D sous Unreal Engine 5

Mini-projet indépendant (`ValSerraHD2D`) destiné à évaluer :

1. la capacité d'Unreal Engine 5 à produire une direction artistique HD-2D (sprites pixel art dans un décor 3D éclairé) ;
2. l'autonomie réelle de Claude sur Unreal, comparée au pipeline Godot actuel.

> **État : compilé, généré, testé et joué dans Unreal 5.6.1 sur le PC Windows du créateur (28 novembre 2026).**
> Module C++ compilé, contenu généré par script (144/144 contrôles), 8/8 tests d'automatisation Unreal, démonstration jouée de bout en bout par le pilote automatique avec captures réelles.
> La **direction artistique n'est pas validée** : c'est une base technique. Détails dans [Docs/AUDIT.md](Docs/AUDIT.md) et méthode dans [Docs/PIPELINE_LOCAL.md](Docs/PIPELINE_LOCAL.md).

## Contenu

| Prototype | Niveau | État |
|---|---|---|
| A — exploration | `L_Exploration` : placette, 3 façades, puits, étal, végétation, lumière de fin d'après-midi, caméra à suivi contrôlé | **jouée dans Unreal** (rendu, collisions, réglages 1-5 capturés) |
| B — personnage | héroïne provisoire « La Voyageuse » : attente et marche dans 3 vues + miroir, attaque, coup reçu, garde, victoire | **rendue dans Unreal** (éclairée, ombre portée) |
| C — combat | `L_Battle` : héroïne contre « Ronceux », commande d'attaque ou de défense, élan, impact, arrêt sur image, tremblement, dégâts flottants | **jouée jusqu'à la victoire dans Unreal** ; direction visuelle du combat non validée |

Toutes les ressources visuelles sont des **créations originales générées par code (CC0)**. Aucun asset tiers n'est inclus. Voir [Docs/ASSETS_ET_LICENCES.md](Docs/ASSETS_ET_LICENCES.md).

Captures **réelles d'Unreal** (pilote automatique, 1600×900, TSR, Lumen) :

| Exploration | Combat |
|---|---|
| ![Unreal exploration](Docs/images/unreal_exploration.jpg) | ![Unreal combat](Docs/images/unreal_combat_commande.jpg) |

Réglages 1 à 5 comparés sur l'héroïne : [Docs/images/unreal_reglages_1a5.jpg](Docs/images/unreal_reglages_1a5.jpg).

Aperçus **hors moteur** d'origine (three.js, PAS Unreal), conservés pour mémoire :

| Exploration | Combat |
|---|---|
| ![aperçu exploration](Docs/images/apercu_hors_moteur_exploration.png) | ![aperçu combat](Docs/images/apercu_hors_moteur_combat.png) |

## Prérequis (PC Windows)

- **Unreal Engine 5.6**, installé via l'Epic Games Launcher. D'autres versions 5.x peuvent fonctionner : clic droit sur le `.uproject`, puis « Switch Unreal Engine version ».
- **Visual Studio 2022** avec la charge de travail « Développement de jeux en C++ », le SDK Windows 10/11, le **toolset MSVC v143 14.38 (17.8)** (UE 5.6 refuse 14.40) et le **SDK .NET Framework 4.8**. C'est obligatoire, car le projet contient du C++.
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

Le héros est Aren, dont la planche de sprites est une ressource **locale** non publiée ici : sans elle, le héros n'a pas de sprite. Voir `Docs/PIPELINE_LOCAL.md`, sections « Héros par défaut » et « Tester soi-même ».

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
| `Scripts\Windows\AutoPlay.bat` | essai d'Aren joué sans intervention (marche et attente dans les 4 directions), captures et rapport (`Saved\ValSerra\AutoPilot`) ; `AutoPlay.bat demo` : démonstration complète avec combat |
| `Scripts\Windows\RunPython.bat <script.py>` | exécute un script d'éditeur puis ferme l'éditeur |
| `Scripts\Windows\Setup.bat quit` | génération sans surveillance (l'éditeur se ferme à la fin) |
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
