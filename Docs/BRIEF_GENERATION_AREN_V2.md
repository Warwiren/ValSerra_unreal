# Brief de génération : Aren v2 (à coller dans la conversation qui génère les images)

Ce brief sert à produire, dans une conversation disposant d'un outil de génération d'images, les sources d'Aren v2.
La pixelisation, l'intégration dans Unreal et le système de dialogue sont faits dans le laboratoire Unreal (`claude/hd2d-lab`).
Spécification de design : [PERSONNAGE_PILOTE_AREN.md](PERSONNAGE_PILOTE_AREN.md) § 3 et [images/aren_v2_fiche.svg](images/aren_v2_fiche.svg).

> Steam impose de déclarer sur la page du jeu tout contenu généré par IA livré au joueur (images, sprites).

---

## À coller

**Ton rôle** : tu génères des images avec ton outil de génération. Si tu n'as pas d'outil de génération d'images, dis-le immédiatement et ne fais rien d'autre.
Avance **un lot à la fois** et attends ma validation avant le lot suivant.
Joins à ce message, s'ils existent : l'image de référence d'intention, puis l'illustration maîtresse validée (à partir du lot 2).

**Projet** : Val'Serra, RPG HD-2D (personnages en pixel art dans des décors 3D éclairés).
**Référence de qualité prioritaire** : Final Fantasy Resonance, en illustration et en sprites de combat.
**Référence d'intention** (ne pas copier) : un jeune épéiste souriant, en armure légère sur une tunique à capuche, pantalon ample rentré dans des jambières, épée longue tenue basse.
Le personnage doit être **original**.

### Le personnage : Aren

- Héros, 19 ans, 1,75 m, élancé et athlétique, proportions d'environ 7 têtes.
- Abordable, confiant, sourire franc.
- **Cheveux** : bruns (`#8A5A36`, reflets `#C08850`, ombres `#5A3A24`), courts, en bataille, une mèche rebelle.
- **Yeux** : gris (`#7E8FA0`).
- **Capuche** repliée autour du cou et des épaules, et **tunique** à manches longues matelassée façon gambison : **anthracite** (`#3E434A`, ombres `#2B2E33`).
- **Armure légère en acier** (`#B9C2CC`, ombres `#7D8792`, reflets `#E8EEF2`), en plaques bien séparées :
  - plastron court ;
  - deux épaulières, la **droite plus grande, frappée d'une étoile à huit branches** ;
  - canons d'avant-bras, gantelets articulés ;
  - genouillères, jambières, solerets.
- **Ceinture** large en cuir (`#6B4128`, `#94603A`), **boucle en laiton** (`#C9A24A`) sertie d'une **gemme d'Aether cyan lumineuse** (`#48D8E8`), deux sacoches.
- **Pantalon** brun (`#6B4F38`), ample et bouffant au-dessus des genouillères.
- **Épée** : épée longue, lame claire, garde en branches d'étoile, **poignée gainée de cuir ocre** (`#C8742E`).
  L'ocre est le **seul accent chaud** du personnage ; le cyan est réservé à l'Aether.
- **Interdits** :
  - aucun bleu ni vert sur les tissus ;
  - pas de cape longue ni de traîne ;
  - pas de motifs dorés sur les tissus ;
  - pas d'arme à feu ;
  - pas de texte ni de filigrane.

### Règles de cohérence

1. Produire d'abord **l'illustration maîtresse** (lot 1). La joindre comme référence à **toutes** les générations suivantes.
2. Le même personnage, la même tenue, les mêmes couleurs partout. Vérifier à chaque image : épaulière à l'étoile du bon côté, gemme cyan, poignée ocre.
3. Fond **uni**, sans décor ni ombre portée au sol : blanc pour les illustrations, **vert `#00FF00`** pour les planches de sprites (détourage automatique).

### Livrables

| Lot | Contenu | Format |
|---|---|---|
| 1. Illustration maîtresse | Aren en pied, trois-quarts face, main sur la garde de l'épée tenue basse, style illustration de Final Fantasy Resonance | 1 image, au moins 2048 px de haut, fond blanc |
| 2. Fiche de rotation | face, profil droit, dos ; même échelle ; pose neutre, bras légèrement écartés | 1 planche, 3 vues alignées sur la même ligne de sol, fond blanc |
| 3. Dialogues | 2 poses : **repos** (main sur la garde) et **combat** (épée tirée, garde haute) ; pour chacune, 6 expressions : neutre, déterminé, surpris, sourire, douleur, colère | même cadrage (en pied) et même échelle pour les 12 images, fond blanc |
| 4. Sprites d'exploration | **attente** 8 images et **marche** 8 images, en 3 vues : profil droit, face, dos | style pixel art HD-2D ; une planche par animation et par vue ; une ligne de 8 images de même taille ; pieds sur la même ligne ; personnage d'environ 90 px de haut par image ; fond `#00FF00` |
| 5. Sprites de combat (profil droit) | attente 8, élan 4, attaque 6, coup reçu 3, garde 2, victoire 4, K.O. 4 | mêmes règles que le lot 4 |

### Livraison

Une archive par lot, par exemple `ValSerra_AREN_V2_lot1_illustration.zip`.
Noms de fichiers explicites, par exemple `dialogue_repos_determine.png` ou `walk_face_0..7.png`.
Dépôt sur le Drive (`Assets/`) ou dans `ArtSource/Characters/Aren/v2/`, sur le PC.

---

## Ce qui est fait ensuite dans le laboratoire Unreal

- **Pixelisation** reproductible des lots 4 et 5 : détourage du vert, réduction par couleur médiane sans agrandissement, palette commune de 24 à 32 couleurs, ancrage aux pieds.
  Sortie : planches au format de `UVSSpriteComponent`.
- **Dialogues façon Epic Seven** :
  - personnages en pied, superposés ;
  - l'interlocuteur muet est assombri ;
  - changement de pose et d'expression par réplique ;
  - boîte de texte façon parchemin.
- Captures réelles par le pilote automatique, pour validation par le créateur.
