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

**Reste à juger par le créateur :** le rendu est plus propre et plus naturel, mais un peu plus sobre. À revoir dans un décor du niveau visé.

## Mode d'essai

```bat
set VS_EXTRA_ARGS=-VSLookSet="exp=1;exp=1.5,sat=1.05;exp=1,sun=255:230:200"
Scripts\Windows\AutoPlay.bat look
```

- Chaque réglage est appliqué tour à tour au même endroit, puis capturé : `look_a_NN.png` au départ, `look_b_NN.png` après une courte marche.
- Chaque réglage repart de l'état de base de la carte.
- Les clés disponibles sont listées dans `VSLook.h`.
- Pour un seul réglage dans le jeu normal : `-VSLook="..."`.

Pour reporter l'éclairage des fichiers `RawAssets/Layouts/*.json` dans les niveaux existants :

```bat
Scripts\Windows\RunPython.bat Scripts\Unreal\vs_apply_lighting.py
```
