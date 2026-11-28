# Inventaire des assets et licences

## 1. Assets présents dans ce dépôt

Tous ont été générés par les scripts de `Tools/gen/`, des créations originales écrites pour ce laboratoire. Aucun pixel ni aucun polygone ne provient d'une œuvre tierce.
Licence : **CC0 1.0** (domaine public). Ils sont redistribuables sur ce dépôt public.

| Asset | Fichier source | Générateur | Ce qu'il permet de valider | Ce qu'il ne valide PAS |
|---|---|---|---|---|
| Héroïne provisoire « La Voyageuse » (48×48, 8×8 cellules) | `RawAssets/Sprites/T_Hero_Sheet.png` | `gen_hero.py` | pivot, échelle (4 cm/px), 3 vues + miroir, filtrage, éclairage et ombre d'un sprite, lisibilité à la distance caméra, enchaînement des animations | la qualité artistique visée : anatomie simplifiée, peu d'images, aucune retouche manuelle |
| Ronceux (64×64, 6×4) | `T_Ronceux_Sheet.png` | `gen_enemy_fx.py` | lecture d'un adversaire plus grand, réaction, dissolution au KO | le design d'un vrai bestiaire |
| Effets (64×64, 8×3) : éclat, entaille, griffes | `T_FX_Sheet.png` | `gen_enemy_fx.py` | matériau additif, teinte, rendu après la profondeur de champ, éclair lumineux | la richesse des effets Octopath (particules, distorsions) |
| 11 textures de décor (pavés, pierre, enduit, colombage, tuiles, planches, vitrail, métal, herbe, terre, toile) | `RawAssets/Textures/` | `gen_textures.py` | densité de 32 texels/m, cohabitation avec les sprites, matériaux non réalistes | la finition d'un artiste |
| Atlas de végétation (buissons, houppier, lierre, herbes, fleurs) | `T_FoliageAtlas.png` | `gen_textures.py` | cartes alpha masquées, balancement | des arbres de qualité production |
| 20 maillages `.glb` : 3 façades, puits, tonneau, caisse, lanterne, étal, banc, muret, marches, arbre, buissons, herbes, lierre, sols | `RawAssets/Meshes/` | `gen_meshes.py` + `meshkit.py` | proportions, silhouettes, embrasures réelles, encorbellement, toitures épaisses, collisions | la modélisation d'un artiste 3D |

Contrôle des maillages : les 20 fichiers passent le validateur officiel Khronos glTF (0 erreur, 0 avertissement).

## 2. Ressources Quaternius (non incluses)

Les deux archives fournies sont décrites par `ValSerra_Quaternius_NOTICE_POUR_CLAUDE.md` :

- Medieval Village MegaKit, 176 modèles, 53 Mio ;
- Fantasy Props MegaKit, 94 modèles, 38 Mio.

| Critère | Constat |
|---|---|
| Licence | **CC0 1.0** (« Models by @Quaternius ») d'après la notice ; version Standard gratuite. |
| Redistribution sur GitHub | **Autorisée** par CC0. Conserver `License_Standard.txt` et créditer par courtoisie. |
| Pourquoi absentes ici | Je n'ai pas pu les télécharger dans cet environnement : le connecteur Drive renvoie les fichiers en base64 dans le contexte, ce qui est impraticable pour 40 à 55 Mo. Elles n'étaient pas non plus indispensables pour juger la direction HD-2D. |
| Qualité / style | Low-poly lisse, couleurs unies, textures en atlas. Ce style s'oppose au grain pixel des décors HD-2D. Il faudrait au minimum des matériaux de remplacement (textures pixel, occlusion en couleur de sommet) et des retouches de silhouettes. |
| Intégration prévue | Import `.glb` par le même pipeline (`vs_assets.import_meshes`) en ajoutant les modèles choisis au `manifest`, ou glisser-déposer dans l'éditeur. Recommandé pour les **accessoires** (tonneaux, bancs, présentoirs, bannières), moins pour les façades. |

## 3. Ressources pixel art externes : évaluation (rien n'a été acheté)

| Source | Licence | Redistribution sur un dépôt public | Couverture d'animations | Adéquation HD-2D | Effort d'adaptation |
|---|---|---|---|---|---|
| **LPC / Universal LPC Spritesheet Generator** | Variable selon la pièce : CC-BY-SA 3.0, GPL 3.0, OGA-BY 3.0, parfois CC0. Fichier CREDITS à livrer. | Oui, sous conditions (attribution ; **partage à l'identique** pour CC-BY-SA/GPL, contraignant pour un jeu commercial) | Large : marche, sort, estoc, taille, tir, blessure, puis course, saut, inactivité, assise, combat (extensions) ; 4 directions | Faible à moyenne : vue de dessus 3/4, 64 px, style hétérogène | Élevé : proportions et style à harmoniser, licences par pièce |
| **Mana Seed (Seliel the Shaper)** | Licence propriétaire de l'auteur | **Non** : redistribution interdite, même des fichiers gratuits ; usage avec des assets générés par IA interdit | Bonne pour un pack : marche, course, saut, combat épée/bouclier, arc, lance, 4 directions | Moyenne : style « farming RPG » cohérent mais petit format | Moyen ; impossible à stocker dans ce dépôt public |
| Packs commerciaux itch.io / CraftPix (divers) | Licences commerciales sans redistribution, en général | Non, en général | Variable | Variable | Moyen à élevé ; risque d'hétérogénéité entre packs |
| Kenney, OpenGameArt CC0 | CC0 | Oui | Faible pour des personnages de RPG | Faible | — |

Conclusion : aucun pack existant ne couvre à la fois le style HD-2D, des dizaines d'animations cohérentes pour plusieurs personnages et ennemis, et une licence compatible avec un dépôt public. Les packs servent au mieux de référence ou de squelette d'animation. Voir Docs/PIPELINE_PERSONNAGES.md.

## 4. Outils évalués (non installés, aucun achat)

| Outil | Rôle | Prix et licence (à confirmer sur la boutique) |
|---|---|---|
| **PaperZD** (Fab) | Machines à états d'animation 2D, notifies, directions, sur Paper2D | Gratuit d'après des sources tierces ; compatibilité 5.6 à vérifier sur la fiche Fab et les releases GitHub |
| **Aseprite** | Dessin et animation pixel art, export de planches + JSON | Payant (environ 20 USD) ; source disponible |
| Pixelorama | Alternative libre à Aseprite | Libre (MIT) |
| Blender + module « 3D → pixel » (Pixel Kit environ 9 USD, 2DFactory dès 10 USD, Blender to Pixels prix libre, Sprite Builder gratuit MIT) | Rendu de sprites depuis une animation 3D | Selon l'outil |
| PixlyBakery | Chaîne 3D → pixel autonome | Environ 13 USD |

Sources consultées : [PaperZD sur Fab](https://www.fab.com/listings/6664e3b5-e376-47aa-a0dd-f7bbbd5b93c0), [présentation de Paper2D/PaperZD](https://levelup.gitconnected.com/what-is-paper-2d-f362a10ad03a), [Universal LPC Spritesheet Generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator), [licences LPC (OpenGameArt)](https://opengameart.org/forumtopic/getting-together-the-licenses-of-the-character-base-assets), [Mana Seed Character Base](https://seliel-the-shaper.itch.io/character-base), [commentaires de l'auteur sur la licence](https://seliel-the-shaper.itch.io/character-base/comments), [Pixel Kit](https://superhivemarket.com/products/pixel-kit---one-click-pixel-art-renderer), [2DFactory](https://tamara-rifqi.itch.io/2dfactory), [Blender to Pixels](https://astropulse.itch.io/blender-to-pixels), [Sprite Builder](https://bukkbeek.itch.io/sprite-builder/devlog/905792/3d-to-2d-export-tool-released-free), [PixlyBakery](https://snappyworks.itch.io/pixlybakery).
