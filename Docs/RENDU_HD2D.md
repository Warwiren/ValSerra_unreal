# Rendu HD-2D : étalonnage et éclairage

## Ce que disent les sources

**Ce qui est sourcé :**
- Wikipédia, article « HD-2D » : le style associe un décor 3D et des sprites, avec des effets de post-traitement : tilt-shift, profondeur de champ, défilement parallaxe. L'article ne cite pas de source de développeur pour ce point.
- Entretiens Unreal Engine sur Octopath Traveler : des lumières ponctuelles sont ajoutées aux effets de combat.
- Entretiens Unreal Engine sur Octopath Traveler II : éclairage jour/nuit dynamique.

**Ce qui n'est pas sourcé :** aucune source trouvée sur leurs réglages précis (halo, vignette, couleurs). Les valeurs ci-dessous sont donc choisies sur captures réelles, et ne copient pas celles d'un autre jeu.

Sources :
- <https://en.wikipedia.org/wiki/HD-2D>
- <https://www.unrealengine.com/spotlights/octopath-traveler-s-hd-2d-art-style-and-story-make-for-a-jrpg-dream-come-true>
- <https://www.unrealengine.com/developer-interviews/octopath-traveler-ii-builds-a-bigger-bolder-world-in-its-stunning-hd-2d-style>

## Organisation

| Élément | Où | Pourquoi |
|---|---|---|
| Étalonnage : exposition, balance des blancs, saturation, contraste, ombres et hautes lumières, halo, vignette | Code : `FVSLook` (`VSLook.h`), appliqué par la caméra d'exploration et celle du combat | Versionné, et identique sur toutes les cartes, y compris un décor de pack |
| Éclairage : soleil, ciel, brume | Dans les niveaux. Valeurs de référence dans `RawAssets/Layouts/*.json` | Il dépend du lieu. `vs_apply_lighting.py` les reporte dans les niveaux existants sans les régénérer |
| Flou de profondeur « tilt-shift » | Caméras (inchangé) | |

Le `PostProcess_HD2D` des niveaux reste en place. Pour les réglages listés ci-dessus, c'est la caméra qui l'emporte.

## Diagnostic (3 décembre 2026)

Le village d'essai était jaune et surexposé. **Vérifié dans Unreal**, en comparant des captures à réglage unique :
- **Le bleu était presque absent de l'image.** Le rapport rouge/bleu valait de 5 à 11 selon l'exposition.
- **Les causes, toutes dans l'éclairage :**
  - soleil orangé (255, 206, 158) ;
  - brume volumétrique orangée et dense, alors que la caméra est à 50 m de la scène ;
  - ciel trop faible, d'où des ombres noires ;
  - exposition automatique qui surexposait l'image.
- **L'étalonnage aggravait le défaut :** les hautes lumières étaient teintées de jaune et la saturation poussée à 1,08.
- **Ce qui n'est pas en cause :** les lanternes et les fenêtres du pack sont des matériaux émissifs. Lumen les traite comme des sources de lumière, ce qui jaunit les poteaux voisins. C'est propre au décor du pack, pas à l'étalonnage.

## Réglage retenu

Choisi sur quatre séries de captures dans le village (mode d'essai ci-dessous).

**Étalonnage (`FVSLook`, valeurs par défaut) :**
- exposition fixe, compensation +1 IL ;
- contraste local des hautes lumières 0,6 ;
- balance des blancs 6000 K ;
- saturation 0,95 ; contraste 1,08 ;
- gain des ombres (0,9 ; 0,96 ; 1,12) ;
- halo 1,0 ; vignette 0,4 ;
- ni grain, ni aberration chromatique, ni flou de mouvement.

**Éclairage :**

| | Soleil | Ciel | Brume |
|---|---|---|---|
| Exploration (et village d'essai) | (255, 240, 220), intensité 11 | 2,5 | (190, 210, 235), densité 0,006 |
| Combat | (255, 236, 214), intensité 10 | 2,2 | (190, 210, 235), densité 0,008 |

**À savoir pour les réglages suivants :**
- en balance des blancs, une valeur **plus haute réchauffe** l'image : 7000 K la rend plus jaune ;
- augmenter la saturation renforce d'abord le jaune-vert de l'herbe du pack.

**Vérifié dans Unreal :**
- les valeurs enregistrées dans la carte donnent exactement le réglage essayé : luminance et saturation moyennes identiques ;
- l'essai d'Aren et la démo complète avec combat passent (PASS) ;
- 8/8 tests ; validation 140/140.

Comparaison : `Saved/ValSerra/SpriteTest/Rendu/avant_apres.png`.

**Validé par le créateur** (3 décembre 2026) comme base de travail. À revoir dans un décor du niveau visé.

## Netteté des sprites (4 décembre 2026)

**Remarque du créateur** : le rendu d'exploration peut être amélioré. Diagnostic sur captures réelles (Ilya, `L_Exploration`, fenêtre 1600 × 900), montage `Saved/ValSerra/SpriteTest/Rendu/comparaison_rendu.png` :

| Essai | Résultat |
|---|---|
| A : réglage d'origine (TSR, résolution « selon l'affichage ») | sprites et pavés flous : le moteur rendait **sous** 100 % de la fenêtre et TSR agrandissait |
| B : sans anticrénelage | pixels nets, mais de largeur inégale (environ 1,9 pixel d'écran par pixel de sprite) et herbe crénelée |
| C : TSR à 100 % | nettement plus net que A |
| D : TSR à 100 % + accentuation (`r.Tonemapper.Sharpen=1`) | le plus net, sans halo visible sur le décor |

**Retenu** : D, dans `Config/DefaultEngine.ini` (section `[SystemSettings]`). À revoir avec le budget du Steam Deck. **Vérifié dans Unreal** : valeurs lues depuis le fichier de configuration (journal), essai d'Ilya et démo complète PASS ; avant/après `Saved/ValSerra/SpriteTest/Rendu/avant_apres_nettete.png`.

**Visage pâle de face** : la peau de la planche (252,211,171) ressort vers (244,237,231). Un gain de luminosité des sprites (option d'essai `-VSSpriteGain=0.85` ou `0.75`) n'y change presque rien : la planche elle-même est très claire, et l'œil n'y fait qu'un pixel sombre. C'est l'affaire de la passe visage des sprites d'exploration (`face_pass.py`), pas de l'étalonnage. L'option reste disponible, par défaut à 1.

## Profondeur et ambiance (4 décembre 2026)

**Demande du créateur** : améliorer la profondeur et l'ambiance de l'exploration, en jugeant **uniquement sur la carte aux graphismes retenus** (village d'essai `L_VillageTest`, pack Fab, local). Essais en mode `look` (une capture par réglage), montages dans `Saved/ValSerra/SpriteTest/Ambiance1/planche_a.png` et `Ambiance2/` :

| Essai | Résultat |
|---|---|
| Profondeur de champ plus forte (`dof=0.8,sensor=200` ; `dof=0.6,sensor=300`) | effet « maquette » nettement plus marqué ; 0,6 / 300 floute aussi le bas de l'image |
| Brouillard volumétrique (`fogv=1,fogsd=0.7,vsi=3`) | à peine visible, coûteux : écarté |
| Rayons de soleil en post-traitement (`shaft=1`) | invisibles : le soleil n'est jamais à l'écran avec cette caméra plongeante. Écartés |
| Contraste 1,15, vignette 0,6 | image plus riche, coins plus sombres |
| Poussières et pollens dorés (`AVSAmbientMotes`) | donnent du mouvement et de l'air au décor |

**Retenu** (valeurs par défaut de `FVSLook`, donc aussi en combat pour le contraste et la vignette) :
- profondeur de champ : ouverture 0,7, capteur de 250 mm (`DofFstop`, `DofSensorWidth`, prioritaires sur ceux de la caméra) ; **allégée le 5 décembre** (section suivante) ;
- contraste 1,12, vignette 0,55 ;
- poussières : 200 points de 9 cm, force 8, couleur dorée, dans une boîte de 32 × 32 m autour du héros (`VSAmbientMotes.h`).

**Piège rencontré** : un matériau posé sur des instances de maillage doit avoir `used_with_instanced_static_meshes`, sinon le jeu affiche le matériau gris par défaut (carrés gris). Corrigé dans `vs_materials.build_mote_material`.

**Vérifié dans Unreal** : village avec Aren et avec Ilya PASS, démo complète PASS, 8/8 tests ; avant/après `Saved/ValSerra/SpriteTest/ambiance_avant_apres.png`. Poussières désactivables par `-VSMotes=0`.

## Mode d'essai

```bat
set VS_EXTRA_ARGS=-VSLookSet="exp=1;exp=1.5,sat=1.05;exp=1,sun=255:230:200"
Scripts\Windows\AutoPlay.bat look
```

- Chaque réglage est appliqué tour à tour au même endroit, puis capturé : `look_a_NN.png` au départ, `look_b_NN.png` après une courte marche.
- Chaque réglage repart de l'état de base de la carte.
- Les clés disponibles sont listées dans `VSLook.h`.
- Pour un seul réglage dans le jeu normal : `-VSLook="..."`.
- Clés ajoutées le 4 décembre 2026 : `dof`, `sensor` (profondeur de champ), `fogsd`, `vsi` (brouillard volumétrique), `shaft`, `shb`, `sht` (rayons).
- Poussières : `-VSMotes=0`, `-VSMotesCount=`, `-VSMotesSize=` (cm), `-VSMotesStrength=` (au lancement, pas par réglage).

Pour reporter l'éclairage des fichiers `RawAssets/Layouts/*.json` dans les niveaux existants :

```bat
Scripts\Windows\RunPython.bat Scripts\Unreal\vs_apply_lighting.py
```


## Moins de flou en exploration (5 décembre 2026)

**Demande du créateur** : « laisser sans trop de flou ». Le flou était voulu : c'est l'effet « maquette » (tilt-shift) du
HD-2D, qui donne l'impression d'un diorama vu de près et attire l'œil sur la bande du héros. Réglé fort le 4 décembre, il
floutait aussi les maisons du haut et le premier plan (lanterne).

Essais au village (mode `look`, `Saved/ValSerra/SpriteTest/FlouExploration/comparaison_flou.png` et `zoom_haut_bas.png`) :

| Ouverture / capteur | Résultat |
|---|---|
| 0,7 / 250 mm (ancien réglage) | haut et premier plan nettement flous |
| 1,2 / 140 mm (valeur de la caméra) | haut légèrement doux |
| **2 / 100 mm (retenu)** | décor net autour du héros et au premier plan, fond lointain à peine adouci |
| 4 / 60 mm | presque aucun flou, très proche de 2 / 100 |

**Vérifié dans Unreal** : `Saved/ValSerra/SpriteTest/VillageFlouLeger/sprite_00_idle.png`. Le combat garde ses propres
réglages (caméra du directeur), inchangés.

## Analyse de la carte du village (5 décembre 2026)

Demandée par le créateur, qui doute que la carte actuelle rende bien avec les personnages. Analyse faite sur les
captures réelles du village (exploration et combat, 5 décembre), comparée aux principes du HD-2D. Ce sont des
observations, pas des mesures de joueurs.

**Ce qui fonctionne** :
- éclairage chaud et lumières locales (torches, fenêtres, lanternes) : ambiance riche, ombres portées lisibles ;
- échelle des bâtiments cohérente avec les héros (porte ≈ un héros et demi) ;
- caméra plongeante et diorama dense : on lit tout de suite « village ».

**Ce qui dessert les personnages** :
1. **Deux styles qui ne se parlent pas.** Le pack Fab est en 3D stylisée à textures fines et lisses (herbe en brins,
   pierres bruitées, bois détaillé), alors que les personnages sont en pixel art. Le détail du décor est bien plus fin que
   la grille de pixels des sprites : ceux-ci ressemblent à des autocollants posés dessus. Nos décors générés suivaient
   une règle de 32 texels par mètre, proche des 3 cm par pixel des sprites ; le pack ne la suit pas.
2. **Trop de bruit autour du chemin.** Herbe haute, fleurs, cailloux et accessoires partout : à l'échelle des sprites
   (environ 95 px de haut en 1600 × 900), l'œil ne trouve pas les héros d'emblée. Les jeux HD-2D gardent des sols plus
   calmes là où l'on marche.
3. **Couleurs des héros mangées par la lumière.** Sous la lumière chaude, l'armure d'Aren tire sur l'orange et son
   visage se perd ; Ilya se fond dans les ombres.
4. **Carte de démonstration, pas de niveau.** Le village est un diorama du pack : pas de chemin conçu pour le jeu, des
   maisons qui cachent le héros (d'où le fantôme), pas de point d'intérêt ni de sortie.

**Recommandation** : garder le village comme banc d'essai du rendu, et construire la **première vraie carte** de la
tranche verticale (une zone de chasse du premier monstre) à partir d'un plan de niveau, avec un décor de densité de
pixels proche de celle des sprites (textures basse définition à filtrage net, sols calmes sur les chemins, végétation en
plans), une palette pensée pour que les héros ressortent, et une caméra placée pour ne jamais les cacher. Pistes, à
décider avec le créateur : un pack Fab au style plus proche du pixel art, ou un kit propre (maillages simples générés
et textures pixel art tuilables produites dans ChatGPT, comme les sprites).
