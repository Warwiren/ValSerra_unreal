# CLAUDE.md — laboratoire HD-2D Val'Serra (Unreal Engine 5.6)

Dépôt **indépendant** du projet Godot de Val'Serra. Ne jamais importer, ni modifier, le projet Godot depuis ici.
Dépôt **public** : n'y verser que des ressources dont la redistribution est autorisée. Voir Docs/ASSETS_ET_LICENCES.md.

**Reprise** : état du projet, décisions et prochaines étapes dans `Docs/REPRISE.md` (à lire en début de conversation, à tenir à jour). Conception du jeu : `Docs/CONCEPTION_COMBAT.md` ; ordre de production : `Docs/FEUILLE_DE_ROUTE.md`.

## Règle d'honnêteté

Ne jamais confondre « fichier écrit » et « fonctionne dans Unreal ». Chaque affirmation de l'audit porte un statut :

- **vérifié dans Unreal** ;
- **vérifié hors moteur** ;
- **non vérifié**.

Les environnements cloud de Claude n'ont **ni Unreal ni GPU**. Le moteur ne s'y installe pas : le téléchargement est soumis à un compte Epic et pèse plus de 40 Go, et l'environnement n'a pas de GPU.

## Décisions techniques

| Sujet | Décision | Raison |
|---|---|---|
| Version | UE 5.6 (`EngineAssociation` 5.6), C++ + Python | Le stub Python 5.6 sert à contrôler les scripts. |
| Sprites | `UVSSpriteComponent` = quad `UProceduralMeshComponent` + matériau `M_VSSprite` découpant une planche par paramètre `Frame` | Éclairé (Lumen, ombres reçues), filtrage Nearest, aucune dépendance aux assets Paper2D (flipbooks binaires). Paper2D reste activé pour comparaison ; PaperZD est à évaluer (Docs/PIPELINE_PERSONNAGES.md). |
| Tables d'animation | `VSSpriteLibrary.cpp` ↔ planche d'Aren (`Tools/pixelise`, `compose_sheet.py`) / `Tools/gen/gen_enemy_fx.py` | Doivent rester alignées. Le test `ValSerra.Assets.SheetLayout` vérifie les tailles. |
| Héros | Aren par défaut (exploration et combat) : `/Game/ArtLocal/Aren/T_Aren_Hero_64`, 8 × 6 cellules de 64 px (profil, face, dos ; marche et attente) ; en combat `T_Aren_Battle_192` (grande épée, 8 × 8 cases de 192 px : garde, attaque, coup reçu, parade, victoire, K.O. ; `Tools/pixelise/build_battle_hd.py`, K.O. nettoyé par `clean_aren_ko.py`), sinon `T_Aren_Battle_96` ; portrait de victoire `T_Aren_Portrait_Sourire` (recadré de l'illustration 6A) ; **locales**, hors Git | Illustrations générées non publiables ; sans la planche, le héros n'a pas de sprite. L'ancienne héroïne provisoire est retirée. |
| Groupe | Ilya (`/Game/ArtLocal/Ilya/T_Ilya_Hero_64`, même disposition qu'Aren) suit Aren en exploration (`AVSPartyFollower`, piste `VSLogic::FFollowTrail`) et combat avec lui (`AVSCompanionCombatant`, ajoutée par le directeur, planche `T_Ilya_Battle_192`) si sa planche locale existe ; `-VSParty=1` : Aren seul | Absente dans un clone public : le jeu retombe sur Aren seul. |
| Carte de démarrage | `Config/UserEngine.ini` local (ignoré) : village d'essai sur le PC du créateur ; les outils ouvrent toujours `L_Exploration` (`TOOLS_MAP`) | Le village (pack Fab) n'existe pas dans un clone public. **Le rendu se juge uniquement dans le village** (`AutoPlay.bat` sans carte). |
| Orientation des sprites | Verticaux, tournés vers la caméra (lacet), quad étiré de 1/cos(plongée) | Pixels carrés à l'écran. Touche 3 pour comparer. |
| Ombres des sprites | Ombre portée par le sprite + ombre de contact (décalque) ; silhouette tournée vers le soleil en option (touche 4) | La silhouette peut ombrer le sprite lui-même : à juger sur PC. |
| Logique | `VSCoreLogic.h` en C++ standard (animation, orientation, automate de combat) | Testable hors moteur (`Tools/logic_tests`). |
| Entrées | Enhanced Input créé en C++ à l'exécution | Aucun asset binaire IA_/IMC_. |
| Niveaux | Générés **une fois** par `Scripts/Unreal/vs_levels.py` depuis `RawAssets/Layouts/*.json`, puis édités à la main | La scène reste éditable ; pas de reconstruction au lancement. |
| Décor | Maillages générés (`Tools/gen/gen_meshes.py`, `.glb`), textures à 32 texels/m, couleur de sommet = occlusion | Grain de pixel proche de celui des sprites (4 cm/pixel). |
| Caméra d'exploration | `AVSExplorationCamera` placée dans le niveau : plongée 28°, FOV 26°, distance 50 m, zone morte, boîte de limites | Perspective écrasée « maquette » ; ne reprend pas les 11° du projet Godot. |
| Éclairage | Lumen + ombres virtuelles, aucun éclairage précalculé ; soleil, ciel et brume dans les niveaux (valeurs dans `RawAssets/Layouts`, reportées par `vs_apply_lighting.py`) | Pas de « Build Lighting » à faire. |
| Étalonnage | `FVSLook` (`VSLook.h`) porté par les caméras d'exploration et de combat : exposition fixe, couleurs, halo, vignette, profondeur de champ légère (ouverture 2, capteur 100 mm, demande du créateur) ; poussières d'ambiance `AVSAmbientMotes` | Identique sur toutes les cartes, versionné. Réglages choisis sur captures : Docs/RENDU_HD2D.md. |
| Carte de combat | `<carte>_Battle`, copie de la carte d'exploration aménagée par `vs_village_battle.py` (une fois, puis retouchable) ; `TravelToBattle` l'ouvre avec `VSReturn=<carte>`, sinon `L_Battle` | Combat dans le même décor que l'exploration (`L_VillageTest_Battle` au village). |
| Occultation du héros | Fantôme translucide M_VSSpriteXRay (composant OcclusionGhost), visible seulement derrière le décor, jamais à travers un autre personnage (profondeur personnalisée des sprites) ; cartes conçues pour limiter les occultations | Fonctionne avec tout pack sans toucher à ses matériaux ; le world building reste la vraie solution. |
| Sprites de personnages | 64 px, pixels de 3 cm, trait de 1 px de l'illustration sans contour ajouté (Tools/pixelise)  ; en combat, cases de 192 px à 1,5 cm par pixel, qui gardent les yeux du dessin (la passe « visage » `face_pass.py` ne sert plus qu'à l'exploration et aux anciennes planches de 96 px) | Choix issu des essais d'Aren (Docs/PERSONNAGE_PILOTE_AREN.md § 13-15, 19), à confirmer dans un décor du niveau visé. |
| Git | LFS pour `.uasset`, `.umap` et les sources lourdes ; petites ressources générées (`RawAssets`, `Docs/images`) hors LFS | Le proxy de l'environnement cloud refuse `lfs.github.com`, et cela ménage le quota LFS du dépôt public. |

## Commandes utiles

**Hors moteur** (Linux/macOS/Windows avec Python 3.10+ et numpy) :

```bash
python Tools/gen/build_all.py                # régénère RawAssets (déterministe)
Tools/logic_tests/run.sh                     # tests de logique C++ (clang/gcc) ; Windows : Tools\logic_tests\run.bat
python Tools/check_unreal_api.py <stub unreal.py>   # contrôle des scripts (pip download --no-deps unreal-stub==0.3)
cd Tools/preview && npm install && node render.js   # aperçu three.js (Playwright requis)
```

**Windows, avec Unreal 5.6** :

```bat
Scripts\Windows\Build.bat       compile le module éditeur
Scripts\Windows\Setup.bat       compile + génère le contenu + valide (Setup.bat force = tout régénérer)
Scripts\Windows\RunTests.bat    tests d'automatisation ValSerra.* (rapport Saved\Automation\ValSerra)
Scripts\Windows\Play.bat        jeu en fenêtre autonome
Scripts\Windows\Capture.bat     capture du cadrage d'exploration
Scripts\Windows\Package.bat     paquet Win64 Development
```

Boucle autonome sur le PC Windows (sans intervention, codes de sortie fiables) — voir Docs/PIPELINE_LOCAL.md :

```bat
Scripts\Windows\Build.bat                      compilation incrémentale (éditeur fermé)
Scripts\Windows\Setup.bat quit                 génère ce qui manque puis ferme l'éditeur
Scripts\Windows\RunPython.bat <script.py>      script d'éditeur quelconque puis fermeture
Scripts\Windows\RunTests.bat                   8 tests ValSerra.*
Scripts\Windows\AutoPlay.bat                   jeu réel + pilote automatique, essai d'Aren (4 directions) : Saved\ValSerra\AutoPilot\*.png + rapport PASS/FAIL
Scripts\Windows\AutoPlay.bat demo              démo complète : exploration, réglages, collisions, combat, retour
Scripts\Windows\AutoPlay.bat look              essais d'étalonnage (VS_EXTRA_ARGS=-VSLookSet="a;b;c") : une capture par réglage
```

Ne jamais affirmer qu'un rendu est vérifié sans avoir regardé une capture d'`AutoPlay.bat` (ou équivalent).
Ne pas compiler pendant qu'un éditeur ou le jeu est ouvert (DLL verrouillée).

Éditeur ouvert, depuis la console de sortie en mode Python :

```
py "Scripts/Unreal/vs_validate.py"
```

## Conventions

- Repère : la caméra regarde vers +X, la droite de l'écran est +Y, l'unité est le cm. Les façades sont tournées vers -X, pivot au sol au milieu de la façade.
- Assets : `/Game/ValSerra/{Textures,Sprites,Materials,Meshes/<Nom>,Maps}`. Préfixes `T_`, `M_`, `MI_`, `SM_`, `L_`.
- Tags d'acteurs : `VSBuilding` pour les façades (tests de collision), `VSGround` pour les sols.
- Le C++ est en UTF-8 **avec BOM** : chaînes accentuées sous MSVC.
- Commits séparés par étape. Branche de travail `claude/hd2d-lab`.
