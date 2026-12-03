# Pipeline local Windows — boucle autonome de Claude

Méthode reproductible établie lors de la première session locale (28 novembre 2026), sur le PC Windows du créateur.
Claude exécute lui-même chaque étape depuis Claude Code ; le créateur n'intervient que pour l'art et la production.

## Poste vérifié

| Élément | Valeur |
|---|---|
| Unreal Engine | 5.6.1 (Launcher), `C:\Program Files\Epic Games\UE_5.6` |
| Compilateur | Visual Studio 2022 Community 17.10, **toolset MSVC 14.38.33130** (UE 5.6 refuse 14.40) |
| SDK | Windows 10.0.22621, **.NET Framework 4.8 SDK + 4.6.2 Targeting Pack** (exigés par UBT) |
| GPU | AMD Radeon RX 6750 XT (rendu D3D12, Lumen, ombres virtuelles) |
| Git | 2.39 + Git LFS 3.3 (crochets installés dans le dépôt) |

## Boucle d'itération

Chaque commande s'exécute sans fenêtre à fermer à la main et renvoie un code de sortie exploitable.

| Étape | Commande | Preuve produite | Durée typique |
|---|---|---|---|
| 1. Compiler | `Scripts\Windows\Build.bat` | `Result: Succeeded` | 10 s (incrémental) |
| 2. Générer le contenu manquant | `Scripts\Windows\Setup.bat quit` | `Saved\ValSerra\setup_log.txt`, `validation_report.json` (144 contrôles) | 1 min |
| 3. Exécuter un script d'éditeur quelconque | `Scripts\Windows\RunPython.bat Scripts\Unreal\<script>.py` | `Saved\ValSerra\run_python_log.txt` | 1 min |
| 4. Tests d'automatisation | `Scripts\Windows\RunTests.bat` | `Saved\Automation\ValSerra\index.json`, code 0 | 1 min |
| 5. Jouer la démo (rendu réel) | `Scripts\Windows\AutoPlay.bat` | `Saved\ValSerra\AutoPilot\*.png` + `autopilot_report.txt`, code 0 = PASS | 1 min 15 |

`Setup.bat` reste **idempotent** : il ne recrée que ce qui manque et ne touche pas aux niveaux existants.
`Setup.bat force` régénère tout et **écrase les retouches manuelles** : à n'utiliser qu'en connaissance de cause.

## Pilote automatique (`-VSAutoPilot`)

`AutoPlay.bat` lance le vrai jeu (`UnrealEditor.exe -game`, fenêtre 1600×900) avec le pilote de `Source/ValSerraHD2D/Private/VSAutoPilot.cpp` :

1. exploration : capture par défaut, puis une capture par réglage (touches 1 à 5 : AA aucun / FXAA / TAA, profondeur de champ, compensation de plongée, silhouette d'ombre, Lumen) ;
2. collisions : 4 marches de 3 à 5 s, distance parcourue, vitesse finale, blocage, chute éventuelle ;
3. combat : touche B, Attaquer, Se défendre, Attaquer jusqu'à la victoire, captures du menu, des impacts et de la victoire ;
4. retour en exploration, capture, fermeture.

Le pilote ignore le clavier et la manette réels : les mesures sont reproductibles même si quelqu'un utilise le PC pendant l'exécution.
Le minuteur ne démarre qu'une fois les shaders compilés, et une seule étape s'exécute par image.

## Packs tiers (Fab / Marketplace) — test local uniquement

Leurs licences interdisent de les publier : `.gitignore` ne versionne que `Content/ValSerra`.

1. **Le Launcher doit voir le projet** : il ne cherche que dans `Documents\Unreal Projects`. Une jonction y pointe vers le dépôt :
   `mklink /J "%USERPROFILE%\Documents\Unreal Projects\ValSerraHD2D" C:\Users\Warwiren\source\repos\ValSerra_unreal`.
2. **« Aucun projet utilisateur compatible »** : le pack est déclaré pour une version antérieure. Cocher « Afficher tous les projets », choisir ValSerraHD2D, puis la version de contenu la plus récente proposée (5.4 pour Advanced Village Pack).
3. Les packs Fab récents se trouvent dans l'onglet **Fab > Ma bibliothèque** du Launcher (« + » = ajouter au projet, flèche = télécharger un format brut).
4. Les formats bruts (GLB/FBX, dans `VaultCache\FabLibrary`) et l'audit de chargement : `RunPython.bat Scripts\Unreal\vs_thirdparty.py` → `/Game/ThirdPartyLocal/<Pack>` et `Saved\ValSerra\thirdparty_report.json`.

Premier audit (28 novembre 2026) : 8 packs, 937 assets, **0 échec de chargement en 5.6** (Advanced Village Pack, Cozy Nature, FREE Stylized Forest Sample, Stylized Market Sample, Blacksmith Free Set, Stylized Medieval Castle Room, Stylized Forest Kit Sample, Medieval Room Kit). Seule anomalie : une ancienne cinématique Matinee dans la carte vitrine du Village.

### Niveau de test sur un pack : `L_VillageTest` (Advanced Village Pack)

`RunPython.bat Scripts\Unreal\vs_village_test.py` (deux passages : copie, puis aménagement), puis
`AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest explore`.

- La carte vitrine du pack est **copiée** (« enregistrer sous ») ; l'original n'est jamais sauvegardé (garde-fou dans le script).
  Ne pas utiliser `duplicate_asset` + `load_level` sur une carte : l'éditeur plante (monde dupliqué resté en mémoire).
  En cas de doute, l'original se restaure depuis `VaultCache\<Pack>\data\Content`.
- Aménagement de la copie : mode de jeu Val'Serra, départ près du puits, caméra HD-2D (28°, 50 m, FOV 26°, zone de 30 × 30 m),
  éclairage de `L_Exploration` à la place du cycle jour/nuit du pack, **arbres coupant la ligne de visée retirés** (32).
- Vérifié dans Unreal (pilote automatique) : rendu, héroïne éclairée avec ombre, collisions (puits, clôtures), réglages 1 à 5.
- Limite constatée : une maison du premier plan peut masquer l'héroïne. C'est un problème de composition HD-2D, à traiter par
  le placement des maisons ou par un fondu des obstacles entre la caméra et l'héroïne.
- Captures dans `Saved\ValSerra\AutoPilot` uniquement : elles montrent un contenu sous licence Fab et ne sont pas publiées.

## Points d'attention connus

- **Plantage à la fermeture de l'éditeur** après `Setup.bat quit` (code 0xC0000005, *après* « Log file closed ») : tout est sauvegardé avant ; sans effet sur le contenu. Les commandes `RunTests` et `AutoPlay` se terminent normalement.
- La première capture d'impact peut afficher « Preparing Shaders (1) » : l'effet additif se prépare à sa première apparition.
- Le message `LogAutomationTest: Error: Condition failed` au démarrage provient du moteur, avant le chargement du projet.
- Les journaux de l'éditeur et du jeu partagent `Saved\Logs\ValSerraHD2D.log` (le précédent est archivé dans le même dossier).

## Pièges de l'API UE 5.6 rencontrés (corrigés)

| Symptôme | Cause | Correctif |
|---|---|---|
| UHT : `'Role' ... shadowing is not allowed` | `AActor::Role` existe déjà | propriété renommée `CombatRole` |
| `FAutomationEditorCommonUtils::LoadMap` utilisé comme booléen | renvoie `void` en 5.6 | vérification du monde ouvert après l'appel |
| `unreal.CustomInput(input_name=...)` → `TypeError` | la structure n'accepte pas d'arguments nommés | `ci = unreal.CustomInput(); ci.set_editor_property('input_name', n)` |
| Maillages « introuvables » après import | Interchange range le maillage dans `<nom>/<nom>/StaticMeshes/<nom>` | déplacement vers `<nom>/<nom>` + suppression des matériaux glTF inutilisés |
| `Texture2D::GetSizeX()` = 0 en test | `-NullRHI` : pas de données de plateforme | taille de la source (`Tex->Source.GetSizeX()`) dans l'éditeur |
| Écran blanc à l'impact | éclair à 2 500 cd dans une scène à 6 lux | 120 cd, émissif de l'effet ×3 |

## Essai d'une planche de personnage générée (sources non publiées)

1. Environnement Python local (une fois) : `"<UE>\Engine\Binaries\ThirdParty\Python3\Win64\python.exe" -m venv .venv` puis `.venv\Scripts\python -m pip install numpy pillow` (`.venv/` est ignoré).
2. Pixelisation : `.venv\Scripts\python Tools\pixelise\pixelise_sheet.py <planche.png> --frames 8 --cell 64 --height 58 --out <dossier>\pixel --name T_Aren_Walk_64`. Sorties : planche, aperçus PNG et GIF, JSON de paramètres.
3. Import : `Scripts\Windows\RunPython.bat Scripts\Unreal\vs_import_local_sprites.py`, vers `/Game/ArtLocal/<Personnage>`. `Content/ArtLocal` n'est pas versionné.
4. Jeu réel : `set VS_EXTRA_ARGS=-VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Walk_64 -VSHeroCell=64 -VSHeroFrames=8 -VSHeroPixelCm=3` puis `Scripts\Windows\AutoPlay.bat /Game/ValSerra/Maps/L_Exploration sprite`. Captures `sprite_*.png` pendant la marche.
Attente animée et planche complète :
- `pixelise_sheet.py <attente.png> --frames 1 --cell 64 --height 57 --outline 0.55 --palette-from <marche>.json --breath 0,0,1,1 --out ... --name T_Aren_Idle_64` : même palette que la marche ; le buste descend d'1 px ;
- `compose_sheet.py --cell 64 --out .../T_Aren_Hero_64.png <marche profil> <attente profil> <marche face> <attente face> <marche dos> <attente dos>` : rangées 0-1 = profil, 2-3 = face, 4-5 = dos (marche puis attente). Avec deux rangées seulement, toutes les directions utilisent le profil ;
- en jeu : `-VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Hero_64 -VSHeroCell=64 -VSHeroPixelCm=3`. Les colonnes et rangées sont lues sur la texture : l'attente animée est jouée si la rangée 1 existe, les vues de face et de dos si la planche a six rangées ;
- essai : `set VS_EXTRA_ARGS=...` puis `AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest sprite` : captures en marche et à l'arrêt dans les quatre directions, avec l'animation et l'image de planche notées dans le rapport.