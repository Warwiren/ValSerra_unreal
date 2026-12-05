# Reprise rapide — où en est Val'Serra (mis à jour le 5 décembre 2026)

Document à donner à Claude au début d'une nouvelle conversation (« lis Docs/REPRISE.md »). Il est mis à jour à chaque étape importante.
Les règles permanentes du dépôt sont dans `CLAUDE.md`, chargé automatiquement.

## 1. Le projet en bref

- **Jeu** : JRPG HD-2D pour Steam, sous Unreal Engine 5.6 (C++ et Python).
- **Qualité visée** : FF Resonance et Octopath Traveler 2.
- **Combat** : tour par tour, inspiré de Monster Hunter Stories :
  - triangle Puissance / Technique / Vitesse ;
  - dégâts tranchants, contondants ou perçants, par partie de monstre ;
  - éléments feu, eau, foudre, glace, et Aether (rare et neutre).
- **Progression** : par l'équipement forgé avec les matériaux des monstres. Pas de niveaux, mais un **rang de chasseur** lié à l'histoire ; éveils du sérum aux rangs 3 et 5.
- **Lore** :
  - pas de magie ; technologie d'**Aether**, dans l'esprit des armes Hextech de League of Legends ;
  - chaque personnage porte un **sérum** lié à un monstre : force pour les armes démesurées, élément et capacités.
- **Équipe** :
  - 4 personnages jouables, 3 au combat ;
  - 2 familles d'arme chacun ;
  - Aren (héros) : épée à deux mains, épée et bouclier ;
  - Ilya : pistolet d'Aether, doubles dagues ;
  - 3e personnage : lance-canon, marteau ;
  - 4e personnage : lance à double lame, arc.
- **Campement** entre les zones (comme Expedition 33) : scènes facultatives, choix, relations à plusieurs axes.
- **Capacités de sérum** : appelées « Résonance » ; les choix du joueur face au sérum en font varier quelques-unes.
- **Héros : Aren (nom provisoire), apparence fixe** ; le joueur choisit son sérum dans un panel (3 proposés au lancement) et ses réponses.
- **Aren, épée à deux mains** : grande épée démesurée dans l'esprit de Monster Hunter, d'un dessin original. L'épée longue actuelle des sprites est un remplaçant. Brief : `BRIEF_GENERATION_AREN_V2.md`, lot 6. Reçus : illustration 6A, garde 6B retouchée et attaque 6C, essayées en jeu dans la planche `T_Aren_BattleGE_96` (`PERSONNAGE_PILOTE_AREN.md` § 26-27) ; attaque verticale 6C v2 et coup reçu 6D reçus et essayés en jeu (§ 28-29), coup reçu 6D v2 et parade 6E reçus et essayés en jeu (§ 30) ; Aren **bondit** vers l'ennemi en pose de garde (§ 31), donc pas de marche de combat. Planche de combat haute définition `T_Aren_Battle_192` en jeu depuis le 5 décembre (§ 34), complète : victoire 6F et K.O. 6G reçus et en jeu (§ 35).
- **Armes** : paires du tableau ci-dessus, décidées (lance-bastion = lance-canon). Une identité par famille d'arme, et toute équipe de 3 couvre les trois types de dégâts (`CONCEPTION_COMBAT.md` § 3).
- **Ilya** : vient des terres du sud (Désolation), recueillie par une faction de la cité-forge. Illustration maîtresse v2 et rotation (lot 2) reçues le 5 décembre, locales ; lot 3 : les 7 expressions de la pose de repos sont reçues, reste la pose de combat 3b ; lot 4 terminé et essayé en jeu (`T_Ilya_Hero_64`, 3 vues, marche et attente ; tête de profil réduite pour égaler la vue de face) ; lot 5 (combat au pistolet) reçu et en jeu (`T_Ilya_Battle_192`, refaite depuis les PNG d'origine), victoire 5E comprise (pistolet levé, tenu) ; designs validés par Claude avec remarques mineures (pistolet qui change de main à la garde, garde 5A plus serrée, `.webp` compressés).
- Détails et questions ouvertes : `Docs/CONCEPTION_COMBAT.md`. Ordre de production : `Docs/FEUILLE_DE_ROUTE.md`.
- **Histoire** : bible narrative du créateur (Google Docs, privée, spoilers). Résumé de travail **local et hors Git** : `Docs/Prive/NARRATION_RESUME.md`. Ce résumé liste aussi les écarts entre la bible et les décisions de production. Ne rien publier de l'histoire dans le dépôt public.

## 2. Façon de travailler

- **Le créateur** :
  - valide l'art, la conception et la production ;
  - génère les illustrations dans ChatGPT et les envoie dans la conversation ;
  - écrit en français.
- **Claude** travaille seul sur le PC Windows : il compile, teste, prend de vraies captures en jeu, commit et pousse sur `claude/hd2d-lab`. Ne jamais modifier `main`.
- **Exigences du créateur** :
  - vérifier ses sources, viser la qualité et garder l'objectif en vue ;
  - ne jamais prétendre avoir vu un rendu sans capture d'Unreal ;
  - ne pas supprimer les travaux validés ;
  - ne pas lancer `Setup.bat force` (il écrase les niveaux retouchés) ;
  - signaler précisément toute autorisation, connexion ou élévation nécessaire.
- **Ne jamais se bloquer** : si un asset manque, avancer avec un remplaçant (`FEUILLE_DE_ROUTE.md` § 1).
- **Dépôt public** : les illustrations générées restent locales, hors Git. Sont concernés `Content/ArtLocal`, `ArtSource/Characters/*/v*/`, les packs Fab et `Config/User*.ini`.

## 3. État actuel (vérifié dans Unreal)

**Rendu HD-2D :**
- sprites éclairés par Lumen ;
- caméra « maquette » (plongée de 28°, FOV de 26°) ;
- étalonnage fixe (`FVSLook`) ;
- fantôme du héros quand il passe derrière le décor ;
- rendu à 100 % de la fenêtre et accentuation (`[SystemSettings]` de `DefaultEngine.ini`) : sprites nets (`RENDU_HD2D.md`) ;
- profondeur de champ « maquette » plus forte, contraste et vignette, poussières dorées en suspension (`AVSAmbientMotes`) ;
- passe visage des sprites d'exploration d'Aren et d'Ilya (yeux de face et de profil).

**Carte de référence** : le rendu se juge **uniquement** dans le village d'essai `L_VillageTest` (pack Fab, local), décision du créateur du 4 décembre 2026. Analyse du 5 décembre (`RENDU_HD2D.md`) : banc d'essai utile, mais style du pack (3D lisse et très détaillée) éloigné du pixel art des héros et sol trop chargé ; la tranche verticale aura sa vraie carte.

**Profondeur de champ** allégée le 5 décembre (ouverture 2, capteur 100 mm) : décor net, fond lointain à peine adouci. `AutoPlay.bat` sans carte l'utilise ; `L_Exploration` ne sert plus qu'au dépôt public et aux tests de collision.

**Exploration :** Aren en 3 vues (`T_Aren_Hero_64`), dans le village d'essai (pack Fab, local) ou dans `L_Exploration`. **Ilya le suit** (`AVSPartyFollower`) : elle marche dans ses pas à 95 cm, sur la piste qu'il a parcourue (`VSLogic::FFollowTrail`, testée hors moteur), et fait un pas de côté à l'arrêt quand elle serait cachée derrière lui. `-VSParty=1` : Aren seul.

**Combat prototype, groupe contre un :**
- Aren et Ilya contre le Ronceux (`VSLogic::FBattleLogic`, 1 à 3 héros, testé hors moteur) ;
- **ordre des tours** calculé depuis la Vitesse (Ilya 12, Aren 10, Ronceux 9), affiché en frise ; l'ennemi **annonce sa cible** du round (rotation entre les héros debout) ;
- Ilya tire de loin (éclair cyan, recul), avec ses animations de combat du lot 5 ; un héros à 0 PV est K.O. et passe ses tours ; défaite quand tous le sont ;
- le **coup final** donne le gros plan, le portrait et la réplique du héros qui l'a porté (`T_Ilya_Portrait_Sourire`, recadré du lot 3) ;
- menu Attaquer / Se défendre ;
- **planches de combat haute définition** (5 décembre 2026) : cases de 192 px à 1,5 cm par pixel, yeux et expressions du dessin lisibles sans passe visage (`Tools/pixelise/build_battle_hd.py`, `PERSONNAGE_PILOTE_AREN.md` § 34) :

| Rangée | Aren, `T_Aren_Battle_192` (grande épée) | Ilya, `T_Ilya_Battle_192` (pistolet) |
|---|---|---|
| 0 | garde (respiration) | garde (respiration) |
| 1 | attaque verticale | tir |
| 2 | coup reçu | coup reçu |
| 3 | parade | parade |
| 4 | victoire 6F (épée sur l'épaule, regard ouvert) | victoire 5E (pistolet levé) |
| 5 | K.O. 6G (nettoyé par `clean_aren_ko.py`) | K.O. |

  Sans ces planches, Aren retombe sur `T_Aren_Battle_96` (épée longue) et Ilya sur sa planche d'exploration.
- Victoire : gros plan, portrait `T_Aren_Portrait_Sourire` recadré de l'illustration à la grande épée 6A, réplique provisoire.
- **Carte de combat dans le décor de l'exploration** : `L_VillageTest_Battle`, copie du village aménagée par `Scripts/Unreal/vs_village_battle.py` (arène dégagée, herbe et props gênants retirés). Une rencontre dans une carte `X` ouvre `X_Battle` s'il existe (sinon `L_Battle`) et la victoire ramène à `X`. Préchauffage au lancement du combat contre des carrés noirs au premier tir (shaders en préparation).
- Fantôme d'occultation : jamais d'un membre du groupe à travers l'autre (profondeur personnalisée des sprites).

**Chaîne de production d'un personnage**, rodée sur Aren :

| Étape | Outil |
|---|---|
| Brief | `Docs/BRIEF_GENERATION_AREN_V2.md`, lots 1 à 5 |
| Illustration | ChatGPT |
| Pixelisation | `Tools/pixelise/pixelise_sheet.py` |
| Composition | `compose_sheet.py` |
| Passe visage | `face_pass.py` |
| Import | `vs_import_local_sprites.py` |
| Captures | `AutoPlay.bat` |

Détails : `Docs/PIPELINE_LOCAL.md` et `Docs/PERSONNAGE_PILOTE_AREN.md` (journal du personnage pilote, § 1 à 35). Planches de combat : `build_battle_hd.py` (cases de 192 px), sans passe visage.

**Tests** : 8/8 tests d'automatisation, tests de logique OK ; démo complète PASS (`L_Exploration` → `L_Battle` → retour) ; village → `L_VillageTest_Battle` → village PASS (dernier passage : 5 décembre 2026).

## 4. Prochaines étapes

1. **Claude** : suite de la logique du combat dans `VSCoreLogic.h` (le groupe, l'ordre des tours et la cible annoncée sont faits) :
   - triangle, parties, éléments, brisure ;
   - points d'Aether et jauge de sérum ;
   - changement d'arme et de personnage ; ennemis en groupe.

   Ensuite : les données d'équipement, puis l'interface CommonUI.

   Aussi : le Ronceux (64 px) paraît grossier à côté des héros en 192 px ; le Vorgane sera à la même définition qu'eux (1,5 cm par pixel, cases plus grandes : environ 400 × 160 px pour 6 m de long et 2,4 m de haut).
2. **Créateur** — messages prêts à coller, dans l'ordre : `Docs/BRIEFS_A_ENVOYER.md` :
   - **Vorgane** (premier grand monstre) : planches d'animation **peintes** (brief V2), que Claude pixelise ; le pixel art de ChatGPT faisait « mignon », la pixelisation du concept par nos outils est vérifiée en jeu (`CHARTE_MONSTRES.md` § 4) ;
   - Ilya : pose de dialogue 3b ;
   - valider la charte des monstres (`CHARTE_MONSTRES.md` : pixel art au même grain que les héros) ;
   - décider de la vraie première carte : analyse dans `RENDU_HD2D.md`, pistes gratuites CC0 dans `ASSETS_ET_LICENCES.md` § 4 (recommandation : kit propre avec textures pixel art CC0) ;
   - questions restantes de `CONCEPTION_COMBAT.md` § 10 (aucune ne bloque) ;
   - noms des zones intermédiaires de la carte. Les trois cités sont nommées (`Docs/Prive/NARRATION_RESUME.md` § 5, local) ; le jeu commence dans la capitale de l'ouest.

   3. **En attente volontaire** (phase de finition) : polices, réplique de victoire écrite.

## 5. Mémo technique

- **Python** : `.venv\Scripts\python` (Python n'est pas dans le PATH).
- **Compilation** :
  - éditeur et jeu fermés : `Scripts\Windows\Build.bat` ;
  - tests : `RunTests.bat` ;
  - démo : `AutoPlay.bat demo` (captures dans `Saved\ValSerra\AutoPilot`).
- **Import d'une planche** : `set VS_LOCAL_SPRITES=<png>=/Game/ArtLocal/Aren`, puis `RunPython.bat Scripts\Unreal\vs_import_local_sprites.py`. Un code de sortie -1073741819 à la fermeture de l'éditeur est sans gravité : vérifier l'import dans le journal.
- **Options d'essai** (`VS_EXTRA_ARGS`) :
  - `-VSParty=1` (Aren seul, en exploration et en combat) ; `-VSBattleEnemyHP=20` (Ilya achève d'un tir : victoire d'Ilya) ;
  - `-VSHeroAttack=v2` ;
  - `-VSBattleHeroHP=1` (défaite forcée) ;
  - `-VSHeroBattleSheet=/Game/ArtLocal/Aren/<planche>` (essai d'une autre planche de combat, par exemple `T_Aren_BattleGE_96`) ;
  - `-VSHeroSheet=/Game/ArtLocal/Ilya/T_Ilya_Hero_64 -VSHeroCell=64 -VSHeroFrames=8 -VSHeroPixelCm=3` (Ilya en exploration, mode `sprite`) ;
  - `-VSSpriteGain=0.8` (luminosité des sprites) ; `-ExecCmds="r.X 1,r.Y 2"` (variables de rendu) ;
  - combat seul : `AutoPlay.bat /Game/ValSerra/Maps/L_Battle full`.

  Remettre `VS_EXTRA_ARGS` à vide ensuite.
- **Planches de combat** : `.venv\Scripts\python Tools\pixelise\build_battle_hd.py [aren] [ilya]`, puis import (`VS_LOCAL_SPRITES`). Les anciennes options de 96 px sont dans `PIPELINE_LOCAL.md`.
- **Carte de combat** : `RunPython.bat Scripts\Unreal\vs_village_battle.py` (`VS_SOURCE_MAP`, `VS_BATTLE_SPOT`, `VS_FORCE=1` pour refaire la copie en perdant les retouches) ; combat seul au village : `AutoPlay.bat /Game/ThirdPartyLocal/Tests/L_VillageTest_Battle full`.
- **Captures** : copier `Saved\ValSerra\AutoPilot` dans `Saved\ValSerra\SpriteTest\<nom>` avant le passage suivant (`AutoPlay.bat` le vide).
- **Fichiers** : le C++ est en UTF-8 avec BOM. Les sources d'art sont locales, dans `ArtSource/Characters/Aren/v2/lot*/`.

## 6. Historique récent (derniers commits)

| Commit | Contenu |
|---|---|
| (5 déc.) | Vorgane : concept pixelisé et essayé en combat (`-VSEnemySheet`), brief V2 ; packs CC0 téléchargés et bibliothèque Epic inventoriée |
| (5 déc.) | planche d'Ilya depuis les PNG d'origine ; charte des monstres ; pistes gratuites pour la carte |
| (5 déc.) | victoire et K.O. à la grande épée, victoire d'Ilya ; profondeur de champ allégée ; analyse de la carte ; brief du Vorgane |
| (5 déc.) | fantôme sans silhouette à travers le groupe ; planches de combat HD d'Aren et d'Ilya ; combat dans une copie de la carte d'exploration (`L_VillageTest_Battle`), préchauffage |
| (5 déc.) | groupe : Ilya suit Aren en exploration et combat avec lui (ordre des tours, cible annoncée, coup final) ; visage de la victoire d'Aren ; briefs à envoyer |
| (4 déc.) | campement, Résonance, grande épée d'Aren, briefs d'Ilya et de la grande épée |
| daa4b66 | sérum, deux armes, rang de chasseur, Aether ; ce document |
| 081fec6 | conception du combat et feuille de route |
| 51e55c4 | coup reçu en 8 images |
| cb2f02a | victoire en 8 images |
| 8f27514 | passe visage |
| 31fac94 | gros plan et portrait de victoire |
