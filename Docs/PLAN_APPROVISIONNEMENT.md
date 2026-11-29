# Plan d'approvisionnement : personnages et biomes (gratuit d'abord)

Objectif : un RPG HD-2D de qualité, inspiré d'Octopath Traveler 2, vendu sur Steam.
Contrainte : trouver ou **générer gratuitement** tout le nécessaire, avec des licences compatibles avec une vente.
État au 29 novembre 2026. Les licences citées sont celles annoncées par les éditeurs. Ce document n'est pas un avis juridique.

## 1. Principe : l'harmonie vient du pipeline, pas des packs

Mélanger des packs ne donne un résultat harmonieux que si tout passe par **le même traitement** :

- **Personnages** : tous produits par **un seul pipeline** (même rendu, même palette, même contour, même taille de pixel).
  La cohérence est alors automatique, quelle que soit la source 3D.
- **Décors** : une **couche d'harmonisation HD-2D** commune à tous les packs :
  - densité de texture normalisée, en texels par mètre, avec filtrage net ;
  - étalonnage (LUT) et préréglages de lumière par biome ;
  - même vent sur la végétation ;
  - même profondeur de champ en « tilt-shift », bloom et vignettage.
- **Variantes par matériau** : une même maison ou un même rocher sert dans plusieurs biomes grâce à une couche de neige, de sable, d'automne ou de mousse.
  Chaque pack rapporte ainsi plusieurs fois.

## 2. Personnages : la voie gratuite recommandée

### « Forge à sprites » dans Unreal

Un rendu 3D → pixel automatisé **dans Unreal même**. Blender n'est pas installé et n'est pas nécessaire : je peux le piloter entièrement.

1. **Sources 3D gratuites, sous licence commerciale** :

   | Source | Contenu | Licence |
   |---|---|---|
   | [Quaternius – Universal Base Characters](https://quaternius.com/packs/universalbasecharacters.html) | 6 corps riggés (adulte, ado, héroïque, H/F) | CC0 |
   | [Quaternius – Modular Character Outfits Fantasy](https://quaternius.itch.io/modular-character-outfits-fantasy) | 12 tenues fantasy en 62 pièces modulaires | CC0 |
   | [Quaternius – Universal Animation Library 1 et 2](https://quaternius.com/packs/universalanimationlibrary2.html) | plus de 250 animations sur le même squelette | CC0 |
   | [Mixamo](https://community.adobe.com/t5/mixamo-discussions/mixamo-faq-licensing-royalties-ownership-eula-and-tos/td-p/13234775) | personnages et animations complémentaires | gratuit, commercial autorisé intégré au jeu, sans redistribuer les fichiers |
   | Bibliothèque Fab déjà acquise | Quadruped Fantasy Creatures, Skeleton Necromancer, Wizard for Battle, Paragon | Standard Personnelle / Marketplace Epic : base pour les **monstres** |

2. **Rendu contrôlé** :
   - capture orthographique en 3 vues, plus le miroir ;
   - éclairage fixe (lumière principale et contre-jour) ;
   - rendu à 4×, puis réduction sans lissage ;
   - réduction à une palette de 16 à 24 couleurs par personnage ;
   - contour d'un pixel.
3. **Export** directement au format de `UVSSpriteComponent` (grille, pivot aux pieds, noms d'animations).
   Le reste du laboratoire n'a pas à changer.
4. **Retouche** des héros : visages, mains, images clés d'impact.
   Outils gratuits : Krita (déjà installé), Pixelorama, LibreSprite.
   Les PNJ et monstres peuvent rester bruts ou presque.

Ce qui reste hors de portée du gratuit :
- les **portraits illustrés** des dialogues ;
- la finition « dessinée main » des héros.

Ce sont les deux postes où un artiste payé fera la différence, plus tard et en quantité limitée.

### Alternatives écartées ou cantonnées

| Option | Pour | Contre | Usage |
|---|---|---|---|
| [Générateur LPC](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator) | des milliers de PNJ, 4 directions, gratuit | style différent de nos héros ; CC-BY-SA ou GPL, crédits obligatoires | prototypes de PNJ seulement |
| Packs de sprites itch.io (Ninja Adventure CC0, LuizMelo…) | prêts à l'emploi | 16 px ou styles hétérogènes | placeholders |
| IA générative pour les sprites | rapide | animations incohérentes ; [déclaration obligatoire sur Steam](https://www.videogameschronicle.com/news/valve-has-significantly-rewritten-steams-rules-for-how-developers-much-disclose-ai-use) pour tout contenu livré | au plus pour des recherches, jamais livré |

## 3. Biomes : couverture et plan de comblement

| Biome | Déjà disponible | Comblement gratuit | État |
|---|---|---|---|
| Village, ville | Advanced Village Pack, Stylized Fantasy Provencal, Farm House Kitbash, Market Sample, Pottery, Blacksmith | — | couvert |
| Campagne, champs, moulins | Stylized Fantasy Provencal | — | couvert |
| Château (extérieur et intérieur) | Provencal (château), Stylized Medieval Castle Room | variantes par matériau | correct |
| Intérieurs (auberge, boutique, maison) | Castle Room, Medieval Room Kit, Blacksmith, Market | — | correct |
| Forêt | FREE Stylized Forest Sample, Cozy Nature | [Quaternius Stylized Nature MegaKit](https://quaternius.com/packs/stylizednaturemegakit.html) (CC0, 116 modèles) | couvert |
| Forêt d'automne | idem | **variante par matériau** (palette automnale) | à générer |
| Montagnes, falaises | Stylized Rocks FREE Pack (Markus-3D) | rochers Quaternius ; **falaises procédurales** (outils de modélisation d'Unreal et matériau triplanaire stylisé) | à générer |
| Neige | — | **variante par matériau** : couche de neige sur rochers, arbres et maisons existants | à générer |
| Désert | Stylized Egypt | variante « sable » des rochers | correct |
| Eau : rivière, lac, cascade, côte | — | **plugin Water d'Unreal** (gratuit) et matériau d'eau stylisé maison | à générer |
| Port, côte | barques du Village pack | veille Fab ; quais à partir des planches existantes | manque |
| Grottes, mines | Stylized Dungeon Materials (textures) | rochers + matériaux de donjon ; [KayKit Dungeon Remastered](https://kaylousberg.itch.io/kaykit-dungeon-remastered) (CC0) | partiel |
| Donjons, ruines, temples | Ancient Temple Ruins, Necropolis, Dungeon Materials | KayKit Dungeon (CC0) ; FANTASTIC – Dungeon Pack (payant, 29,61 € en soldes jusqu'au 2 décembre 2026) | partiel |
| Cimetière, lieu hanté | Necropolis – Graveyard Kit | — | couvert |
| Nuit, pluie, brume | — | **préréglages de lumière et de météo** (Lumen, brume volumétrique, Niagara) | à générer |

Ressources gratuites transversales :
- [Quaternius Medieval Village MegaKit](https://quaternius.com/packs/medievalvillagemegakit.html) (CC0) : maquettage des niveaux, et pièces passées par la couche d'harmonisation ;
- [KayKit](https://kaylousberg.itch.io/kaykit-medieval-hexagon) (CC0) : accessoires ;
- contenu gratuit de Fab, renouvelé [toutes les deux semaines](https://forums.unrealengine.com/t/fab-limited-time-free-content/2738884) : à surveiller et à récupérer pendant la période d'offre.

## 4. Autres besoins d'un jeu Steam

- **Effets de combat et de magie** : produits par la même forge à sprites (planches d'effets), donc dans le style pixel des personnages, plus Niagara pour particules et lumière.
- **Interface** : cadres et menus faits maison ; polices libres pour un usage commercial (Google Fonts sous licence OFL).
- **Audio** : bruitages des archives libres de droits (lots GDC de Sonniss, CC0 sur Freesound et OpenGameArt) ; musique à décider (compositeur ou CC-BY).
- **Registre des licences** : tenir dans `Docs/` la liste des packs utilisés, leur licence et les crédits dus (CC-BY, LPC…), pour l'écran de crédits et la page Steam.

## 5. Ordre d'exécution

| Phase | Contenu | Qui | Preuve attendue |
|---|---|---|---|
| 1 | Forge à sprites : 1 héros Quaternius (attente, marche, attaque, 3 vues), comparé à l'héroïne actuelle | Claude | planches + captures en jeu ; temps mesuré |
| 2 | Couche d'harmonisation HD-2D et scène mêlant Village, Provencal, forêt StyleHex, rochers, Egypt | Claude | captures avant/après |
| 3 | Variantes par matériau : neige, automne, sable | Claude | même scène en 3 saisons |
| 4 | Eau stylisée et falaises procédurales | Claude | rivière et falaise dans la scène |
| 5 | Monstres depuis les créatures Fab, effets de combat | Claude | combat avec nouveaux ennemis |
| 6 | Validation artistique et choix des packs définitifs | Créateur | décision |

Téléchargements nécessaires pour la phase 1 : Universal Base Characters, Modular Character Outfits Fantasy et Universal Animation Library 1 et 2.
Ce sont des téléchargements gratuits (Standard) sur itch.io, à faire par le créateur ou par Claude avec son accord.
Ils iront dans un dossier ignoré par Git (`ThirdPartyLocal/`). Le CC0 permettrait de les publier, mais rien ne l'impose.
