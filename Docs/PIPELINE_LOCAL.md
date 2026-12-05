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
| 2. Générer le contenu manquant | `Scripts\Windows\Setup.bat quit` | `Saved\ValSerra\setup_log.txt`, `validation_report.json` (140 contrôles) | 1 min |
| 3. Exécuter un script d'éditeur quelconque | `Scripts\Windows\RunPython.bat Scripts\Unreal\<script>.py` | `Saved\ValSerra\run_python_log.txt` | 1 min |
| 4. Tests d'automatisation | `Scripts\Windows\RunTests.bat` | `Saved\Automation\ValSerra\index.json`, code 0 | 1 min |
| 5. Essai d'Aren (rendu réel) | `Scripts\Windows\AutoPlay.bat` | `Saved\ValSerra\AutoPilot\sprite_*.png` + `autopilot_report.txt`, code 0 = PASS | 30 s |
| 6. Démo complète avec combat | `Scripts\Windows\AutoPlay.bat demo` | `expl_*.png`, `battle_*.png` + rapport, code 0 = PASS | 1 min 15 |
| 6b. Combat dans le décor du village | `Scripts\Windows\AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest full` | village → `L_VillageTest_Battle` → village, captures + rapport | 1 min 20 |
| 7. Essais d'étalonnage | `set VS_EXTRA_ARGS=-VSLookSet="a;b;c"` puis `Scripts\Windows\AutoPlay.bat look` | `look_a_NN.png`, `look_b_NN.png` (une par réglage) + rapport | 40 s |

`Setup.bat` reste **idempotent** : il ne recrée que ce qui manque et ne touche pas aux niveaux existants.
`Setup.bat force` régénère tout et **écrase les retouches manuelles** : à n'utiliser qu'en connaissance de cause.

## Pilote automatique (`-VSAutoPilot`)

`AutoPlay.bat` lance le vrai jeu (`UnrealEditor.exe -game`, fenêtre 1600×900) avec le pilote de `Source/ValSerraHD2D/Private/VSAutoPilot.cpp`.

Sans argument, c'est l'**essai d'Aren** sur la carte de démarrage (le village d'essai sur ce PC) : marche et attente vers la droite, la gauche, le bas et le haut, avec l'animation et l'image de planche notées dans le rapport.

`AutoPlay.bat demo` joue la **démo complète** sur `L_Exploration` :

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
- `pixelise_sheet.py <attente.png> --frames 1 --cell 64 --height 57 --palette-from <marche>.json --breath 0,0,1,1 --out ... --name T_Aren_Idle_64` : même palette que la marche ; le buste descend d'1 px ;
- `compose_sheet.py --cell 64 --out .../T_Aren_Hero_64.png <marche profil> <attente profil> <marche face> <attente face> <marche dos> <attente dos>` : rangées 0-1 = profil, 2-3 = face, 4-5 = dos (marche puis attente). Avec deux rangées seulement, toutes les directions utilisent le profil ;

Poses de combat (lot 5 : brief dans `Docs/BRIEF_GENERATION_AREN_V2.md`), cases de 96 px à la même échelle (3 cm par pixel) :
- `pixelise_sheet.py <planche.png> --frames N --cell 96 --height 57 --ref-frame 1 --drop-ref --grid 4x2 --palette-from <marche profil>.json --out ... --name ...` ;
- `--ref-frame 1` : l'image 1 (Aren debout, comme en exploration) fixe l'échelle ; elle est retirée par `--drop-ref` ;
- `--grid 4x2` : ancrage par case de la grille source au lieu de la tête. Le pied planté reste immobile pendant une fente, et un personnage couché garde le niveau du sol. **Vérifié hors moteur** sur la marche de profil : tête à 1 px près, pieds sur la même ligne ;
- garde de combat : `--frames 2 --ref-frame 1 --drop-ref --breath 0,0,1,1` (respiration générée) ;
- planches d'une seule rangée sans grille (coup reçu, parade, victoire, K.O.) : `--anchor feet --feet-x 45.5`. ChatGPT n'y place pas les personnages au même endroit de leur case : l'ancrage par la tête les décalait, jusqu'à couper la parade. Les pieds restent immobiles, au même endroit que dans la garde (milieu des pieds à la colonne 45,5) ;
- planche de combat :
  - `compose_sheet.py --cell 96 --out .../T_Aren_Battle_96_base.png <garde> <attaque> <marche profil en 96> <coup reçu> <parade> <victoire rythmée> <fin de victoire + K.O.> <attaque v2>` (8 rangées, 768 × 768) ;
  - coup reçu (8 images, `Aren_combat_coup_v2.png`) : mêmes options que la victoire ; rangée 3 rythmée 1, 2, 3, 3, 4, 5, 6, 7 (`T_Aren_HurtTimed_96`, 10 images/s, 0,8 s) ;
  - victoire (8 images, `Aren_combat_victoire_v2.png`) pixelisée avec `--keep-warm` : sans cette option, la peau claire de la source tombait sur un gris de la palette ;
  - la victoire rythmée répète des images : 0, 1, 2, 3, 4, 5, 4, 5, 6, 6, 7 (11 images à 10 images/s). Les 8 premières remplissent la rangée 5 (`T_Aren_VictoryTimed_96`) ; les 3 dernières débordent sur la rangée 6, suivies du K.O. en colonnes 3 à 5 (`T_Aren_VictoryEnd_KO_96`). Une animation peut déborder sur la rangée suivante : l'image affichée est `rangée × 8 + première + n` ;
  - puis la passe visage : `face_pass.py T_Aren_Battle_96_base.png T_Aren_Battle_96_visage.json --out T_Aren_Battle_96.png`. Le JSON (local) donne, case par case, `open`, `closed`, `skip`, et le suffixe `+mouth`. La marche est refaite avec `--cell 96`, pour l'élan. Import : `set VS_LOCAL_SPRITES=<png>=/Game/ArtLocal/Aren` puis `RunPython.bat Scripts\Unreal\vs_import_local_sprites.py` ;
- la démo (`AutoPlay.bat demo`) capture la première frappe toutes les 0,05 s, au ralenti : `battle_03_strike_NNNms.png`, et note l'image de planche affichée. Elle capture aussi l'après-coup ennemi (`battle_04_enemy_after_turnN[_guard]_NNNms` : coup reçu de 0,1 à 0,65 s au premier tour, parade de 0,1 à 0,3 s au second, au ralenti, avec l'image de planche dans le journal) et la victoire en série (`battle_05_victory_NNNNms`) ;
- portrait de victoire (lot 3) : `ArtSource/.../lot3_dialogues/ui/T_Aren_Portrait_Sourire.png`, en 1024 × 2048. Il est recadré depuis `Aren_repos_sourire_simple.png` et agrandi de 1,33 pour avoir des mips. Les couleurs sont étendues sous la transparence, pour éviter un liseré sombre au filtrage. Import avec `VS_LOCAL_SPRITES` : un nom contenant `_Portrait_` donne un filtrage lissé et des mips, au lieu du filtrage « pixel » ;
- essais de combat : `set VS_EXTRA_ARGS=-VSHeroAttack=v2` (variante d'attaque), `-VSBattleHeroHP=1` (défaite forcée : série `battle_05_ko_NNNNms`, puis fin du pilote, PASS). `-VSHeroBattleSheet=/Game/ArtLocal/Aren/<planche>` essaie une autre planche de combat du héros sans toucher à la planche validée. `-VSSpriteGain=0.8` multiplie la luminosité de tous les sprites (essai d'étalonnage). `-VSMotes=0` retire les poussières d'ambiance. `-VSParty=1` : Aren seul (sans Ilya qui le suit ni Ilya en combat). `-VSBattleEnemyHP=20` : Ilya achève le Ronceux au premier tir (essai de la victoire d'Ilya, avec son portrait).
- combat à deux (Aren et Ilya) : le pilote fait tirer Ilya à son premier tour, puis la fait se défendre ; Aren attaque, sauf quand l'ennemi le vise après son coup reçu capturé (série `battle_04_enemy_after_turn<N>_guard_*`). Captures propres au groupe : `battle_02_command_companion`, `battle_03_companion_shot`, `battle_04_enemy_on_companion_turn<N>`.
- en jeu : `-VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Hero_64 -VSHeroCell=64 -VSHeroPixelCm=3`. Les colonnes et rangées sont lues sur la texture : l'attente animée est jouée si la rangée 1 existe, les vues de face et de dos si la planche a six rangées ;
- essai : `set VS_EXTRA_ARGS=...` puis `AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest sprite` : captures en marche et à l'arrêt dans les quatre directions, avec l'animation et l'image de planche notées dans le rapport.

## Planches de combat HD et carte de combat (5 décembre 2026)

- Planches : `.venv\Scripts\python Tools\pixelise\build_battle_hd.py [aren] [ilya]` → `T_Aren_Battle_192.png` (`ArtSource/.../lot6_grande_epee/pixel_hd/`) et `T_Ilya_Battle_192.png` (`.../lot5_combat/pixel_hd/`), puis import avec `VS_LOCAL_SPRITES`. Recettes et disposition : `PERSONNAGE_PILOTE_AREN.md` § 34.
- Carte de combat d'une carte d'exploration : `set VS_SOURCE_MAP=/Game/...` (défaut : le village d'essai), puis `RunPython.bat Scripts\Unreal\vs_village_battle.py`. Crée `<carte>_Battle` s'il n'existe pas (`VS_FORCE=1` : la recopie, en écrasant les retouches) ; `VS_BATTLE_SPOT=x,y[,z]` change l'emplacement de l'arène (défaut : le PlayerStart). Le journal liste les gros objets laissés dans l'axe de la caméra.
- Combat seul dans le village : `AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest_Battle full`.
- Variables de rendu pour un essai : `set VS_EXTRA_ARGS=-DPCVars=r.X=1,r.Y=2`.
- Ennemi d'essai à la place du Ronceux : `set VS_EXTRA_ARGS=-VSEnemySheet=/Game/ArtLocal/Vorgane/T_Vorgane_Essai_448` (options `-VSEnemyCell=448`, `-VSEnemyFrames=4`, `-VSEnemyPixelCm=1.5`). Depuis Git Bash, exporter d'abord `MSYS2_ENV_CONV_EXCL=VS_EXTRA_ARGS`, sinon `/Game/...` est réécrit en chemin Windows.
- Copier `Saved\ValSerra\AutoPilot` ailleurs (par exemple `Saved\ValSerra\SpriteTest\<nom>`) avant le passage suivant : `AutoPlay.bat` le vide.

## Héros par défaut et carte de démarrage locale (3 décembre 2026)

- **Aren est le héros par défaut**, en exploration comme en combat (`VSSpriteLibrary::ConfigureHero`, planche `/Game/ArtLocal/Aren/T_Aren_Hero_64`). L'ancienne héroïne provisoire (`gen_hero.py`, `T_Hero_Sheet`) a été retirée.
- La planche d'Aren est **locale** (hors du dépôt public). Sur un autre PC, il faut d'abord la produire (`Tools/pixelise`) puis l'importer : `Scripts\Windows\RunPython.bat Scripts\Unreal\vs_import_local_sprites.py`. Sans elle, le héros n'a pas de sprite et le journal le signale.
- **`Config/UserEngine.ini`** (ignoré par Git) fixe la carte de démarrage de ce PC : le village d'essai `L_VillageTest`, pour l'éditeur comme pour `Play.bat`. Le supprimer pour revenir à `L_Exploration`.
- Les outils (`RunTests`, `RunPython`, `Setup`, `Capture`) ouvrent toujours `L_Exploration` (variable `TOOLS_MAP` de `_Env.bat`), quelle que soit la carte de démarrage locale : les tests restent reproductibles.

## Tester soi-même

1. Fermer tout éditeur ou jeu ouvert si l'on vient de modifier le code, puis `Scripts\Windows\Build.bat` (inutile si rien n'a changé).
2. **Dans l'éditeur** : ouvrir `ValSerraHD2D.uproject` (ou le projet ValSerraHD2D du lanceur Epic, c'est le même dossier). Le village s'ouvre ; cliquer sur **Play** (ou Alt+P).
3. **En fenêtre autonome**, sans éditeur : `Scripts\Windows\Play.bat`. Autre carte : `Scripts\Windows\Play.bat /Game/ValSerra/Maps/L_Exploration`.
4. Touches : ZQSD / WASD / flèches / stick pour marcher ; B pour le combat de démonstration ; 1 à 5 pour les comparaisons de rendu. Dans l'éditeur, Échap arrête la partie ; le jeu autonome se ferme avec Alt+F4 ou la croix de la fenêtre.
