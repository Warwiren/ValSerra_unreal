# Brief de génération : Aren v2 pour ChatGPT (génération d'images)

Ce document sert à produire les sources d'Aren v2 avec **ChatGPT Pro** (génération d'images d'OpenAI).
La pixelisation, l'intégration dans Unreal et le système de dialogue sont faits dans le laboratoire Unreal (`claude/hd2d-lab`).
Spécification de design : [PERSONNAGE_PILOTE_AREN.md](PERSONNAGE_PILOTE_AREN.md) § 3 et [images/aren_v2_fiche.svg](images/aren_v2_fiche.svg).

## Mode d'emploi

1. **Une seule conversation ChatGPT pour tout Aren.** La cohérence se garde mieux quand le personnage reste dans le fil.
2. Coller d'abord le **message 0** (fiche du personnage), puis les prompts **un par un**, dans l'ordre.
3. **Une image par demande.** ChatGPT réussit mal une grande planche d'un coup ; mieux vaut plusieurs petites demandes.
4. Pour corriger une image, demander une **retouche ciblée** : « Garde exactement le même personnage, la même pose et le même cadrage ; change seulement… ».
   C'est aussi la méthode pour les expressions : on garde la pose et on ne change que le visage.
5. Joindre la référence d'intention au message 0, puis **l'illustration maîtresse validée** à chaque nouveau lot.
6. Télécharger chaque image en PNG et la ranger dans `ArtSource/Characters/Aren/v2/<lot>/`, avec un nom explicite.
7. Si ChatGPT refuse ou dévie (texte ajouté, couleurs changées, personnage différent), le dire tel quel et redemander : les prompts ci-dessous sont faits pour être répétés.

Limites à connaître :
- tailles disponibles : carré 1024×1024, portrait 1024×1536, paysage 1536×1024 ;
- le « pixel art » de ChatGPT n'est pas toujours aligné sur une grille de pixels : notre outil de pixelisation le remet au propre (taille, palette, contour) ;
- la cohérence d'une image d'animation à l'autre n'est jamais parfaite : on vise des poses clés propres, que la pixelisation harmonise ;
- Steam impose de **déclarer** sur la page du jeu les images générées par IA livrées au joueur.

Les prompts sont en anglais : le générateur y suit généralement plus fidèlement les détails. Les consignes autour sont en français.

---

## Message 0 : fiche du personnage (à coller en premier, avec l'image de référence)

```
I am making Val'Serra, an original HD-2D JRPG: pixel-art characters in detailed, lit 3D environments.
Quality target: high-end modern JRPG character art — clean confident anime lineart, painterly cel shading
with soft gradients, rich costume detail, crisp metal highlights, warm light from the upper left.

The attached image is only a reference of INTENT (a young smiling swordsman in light armor over a hooded tunic,
baggy trousers tucked into greaves, longsword held low). Do NOT copy that character: design an ORIGINAL one.

CHARACTER — "Aren" (keep identical in every image):
- Male hero, 19, 1.75 m, slim and athletic, about 7 heads tall. Approachable, confident, honest smile.
- Hair: short, messy, spiky brown (#8A5A36, highlights #C08850, shadows #5A3A24), one cowlick.
- Eyes: grey (#7E8FA0).
- Hood folded around the neck and shoulders + long-sleeved quilted gambison tunic: CHARCOAL (#3E434A, shadows #2B2E33),
  with a short OCHRE scarf (#C8742E) wrapped around the neck over the hood, and thin ochre trims on the tunic hem.
- Light steel armor (#B9C2CC, shadows #7D8792, highlights #E8EEF2), clearly separate plates: short breastplate,
  two pauldrons (the RIGHT one larger and engraved with an eight-pointed star), vambraces, articulated gauntlets,
  knee guards, greaves, sabatons.
- Wide leather belt (#6B4128 / #94603A) with a BRASS buckle (#C9A24A) set with a glowing CYAN Aether gem (#48D8E8),
  two side pouches.
- Brown trousers (#6B4F38), baggy and puffed above the knee guards.
- Sword: longsword, bright blade, crossguard shaped like star branches, grip wrapped in OCHRE leather (#C8742E).
  A cyan Aether gem is set in the pommel. Ochre (scarf, trims, grip) is his only warm accent; cyan is reserved for Aether.
FORBIDDEN: no blue or green on any fabric, no long cape or trailing cloth, no gold patterns on fabric,
no firearms, no text, no labels, no logo, no watermark.

Reply only "OK" for now; I will ask for images one at a time.
```

---

## Lot 1 : illustration maîtresse (à valider avant tout le reste)

```
Image 1 — master illustration of Aren. Portrait format 1024x1536. Full body, head to feet fully visible,
three-quarter front view, standing in a light heroic contrapposto, his RIGHT hand resting on the pommel of the
sword held low, left hand on his belt. Plain white background, no ground shadow, no props, no text.
High-end JRPG key-art rendering as described.
```

Points à vérifier :
- épaulière **droite** plus grande, avec l'étoile ;
- gemme **cyan** sur la boucle en laiton ;
- poignée **ocre** ;
- tunique **anthracite** et aucun bleu ;
- pas de cape.

Si un détail manque, demander une retouche ciblée. **Ne passer au lot 2 qu'une fois cette image validée.**

## Lot 2 : fiche de rotation

```
Image 2 — turnaround sheet of the SAME Aren as the master illustration (attached). Landscape 1536x1024.
Three full-body views side by side at the exact same scale, feet on the same baseline: FRONT, RIGHT PROFILE, BACK.
Neutral standing pose, arms slightly away from the body, sword sheathed at the left hip.
Plain white background, no text, no labels.
```

## Lot 3 : dialogues (personnage en pied, façon Epic Seven)

Faire d'abord la **pose**, puis les **expressions** par retouche ciblée de cette image.

```
Image 3a — dialogue pose "REST" of the SAME Aren (attached). Portrait 1024x1536, full body, three-quarter front,
relaxed, right hand on the sword pommel, sword held low. TRANSPARENT background, no text.
Expression: NEUTRAL.
```

Puis, pour chaque expression, en retouche de l'image 3a :

```
Keep exactly the same character, pose, framing and size. Change ONLY the facial expression to: DETERMINED.
```

Expressions, dans l'ordre : `DETERMINED`, `SURPRISED`, `SMILING`, `IN PAIN`, `ANGRY`.

```
Image 3b — dialogue pose "COMBAT" of the SAME Aren (attached). Portrait 1024x1536, full body, three-quarter front,
sword drawn and raised in a high guard with both hands, balanced fighting stance. TRANSPARENT background, no text.
Expression: NEUTRAL.
```

Même chose pour ses 5 expressions.

## Lot 4 : sprites d'exploration

Une image par animation et par vue. Faire **profil droit** d'abord ; si le résultat convient, faire face et dos.

```
Image 4 — HD-2D pixel-art sprite sheet of the SAME Aren (attached), WALK cycle, RIGHT PROFILE view.
Landscape 1536x1024, 8 frames in a 4x2 grid, every frame the same size and scale, character about 90% of the frame
height, feet on the same baseline in every frame. Crisp pixel art with a limited palette and no anti-aliasing,
consistent outline, same colors as the master illustration. TRANSPARENT background, no grid lines, no text.
```

Profil droit : **fait et validé** (marche en 8 images ; attente en une image, la respiration est générée par notre outil).

Leçons du profil, à répéter dans chaque demande :
- donner l'enchaînement image par image (contact, appui, passage, élan), sans image « pieds joints » ;
- membres de l'arrière-plan plus sombres que ceux du premier plan ;
- vrai fond transparent, sans damier peint ;
- joindre la planche de profil validée pour garder la même taille et le même style.

### Vues de face et de dos

Face et dos : **faits et validés** (3 décembre 2026 ; marche en 8 images et attente en une image pour chaque vue).

Leçon des vues de face et de dos : ChatGPT inverse facilement les jambes d'une image à l'autre. Ajouter à la demande de dos (et à toute nouvelle vue de face) la phrase qui a réglé le problème :

```
In frames 1 to 4 the bright leading leg is on the RIGHT side of the image,
in frames 5 to 8 it is on the LEFT side of the image; the back leg is drawn darker.
```

Joindre la planche de marche de profil validée et l'image d'attente de profil.

```
Image 4F — HD-2D pixel-art sprite sheet of the SAME Aren, WALK cycle, FRONT view (walking toward the viewer).
Same style, colors, outline and character size as the attached right-profile sheet. Landscape 1536x1024,
8 frames in a 4x2 grid, feet on the same baseline in every frame, character centered in each frame.
Frames: 1 contact (right foot forward), 2 down, 3 passing, 4 up, 5 contact (left foot forward), 6 down,
7 passing, 8 up. No frame with both feet together. Arms swing opposite to the legs. Head and torso stay centered.
Sword sheathed at his left hip as in the profile sheet. Real TRANSPARENT background, no checkerboard,
no grid lines, no text. No blue.
```

Puis la même chose pour le dos : `Image 4B`, `BACK view (walking away from the viewer)`. Ajouter : on voit l'arrière de la capuche et l'écharpe, l'étoile reste sur l'épaulière droite, donc à droite de l'image vue de dos.

Attente, une image par vue :

```
Image 4G — ONE single image of the SAME Aren standing still, FRONT view, relaxed idle pose, arms along the body,
feet slightly apart. Same pixel-art style, colors, outline and character size as the attached profile images.
Real TRANSPARENT background, no text.
```

Même chose pour le dos (`BACK view`).

## Lot 5 : sprites de combat (profil droit)

**À joindre à chaque demande :**
- la planche de marche de profil validée ;
- l'image d'attente de profil ;
- l'illustration maîtresse.

**Une animation par demande**, dans l'ordre ci-dessous. Toutes les demandes suivent le même format :

- **Grille 4 × 2 de cases égales.** L'**image 1** est toujours Aren debout, au repos, exactement comme l'attente d'exploration jointe. Elle sert de **référence de taille** : l'outil s'en sert pour garder Aren à la même échelle qu'en exploration, puis la retire.
- **Aren plus petit dans sa case** (environ 60 % de la hauteur), pour laisser de la place à l'épée et aux bras levés.
- **Pied arrière planté :** le pied arrière ne bouge pas d'une image à l'autre, sur la même ligne de sol. L'outil aligne les images sur la grille : si le pied reste en place, Aren ne glisse pas pendant la frappe.
- **Aucun effet dessiné** (traînée d'épée, étincelles, poussière, traits de vitesse) : Unreal les ajoute, avec la lumière de l'impact.
- Aren regarde **vers la droite**. En combat, le jeu le retourne pour qu'il fasse face à l'ennemi.

Texte commun, à coller au début de chaque demande :

```
HD-2D pixel-art sprite sheet of the SAME Aren (attached), RIGHT PROFILE view (facing right), BATTLE animation.
Same pixel-art style, colors, outline and proportions as the attached exploration sprites. No blue.
Landscape 1536x1024, a 4x2 grid of 8 equal cells, read left to right then top to bottom. Every frame at the same
scale; the character is about 60% of the cell height, leaving room for the sword. Feet on the same ground line in
every cell, and his BACK foot stays planted at exactly the same spot in every cell.
Frame 1 is a SIZE REFERENCE only: Aren standing relaxed, sword sheathed, exactly as the attached idle image.
Sword drawn in the other frames. No slash trails, no sparks, no speed lines, no dust, no effects of any kind.
Limbs on the far side are drawn darker. Real TRANSPARENT background, no checkerboard, no grid lines, no text.
Unused cells stay empty.
```

Puis ajouter **une** des lignes suivantes, une demande à la fois :

```
Image 5A — BATTLE STANCE. Frame 2: ready stance, sword drawn and held in front, knees slightly bent,
weight on both feet, determined look. Frames 3 to 8 empty.
```
(La respiration est générée par l'outil, comme pour l'attente d'exploration.)

```
Image 5B — SWORD ATTACK, frames 2 to 7. 2: ready stance. 3: wind-up, sword pulled back over the rear shoulder.
4: front foot steps forward, body leaning in. 5: horizontal slash at full reach, arm extended, sword pointing forward.
6: follow-through, sword low in front. 7: recovering toward the ready stance. Frame 8 empty.
```

```
Image 5C — HIT REACTION, frames 2 to 4. 2: recoil, head and torso thrown back, eyes shut. 3: stagger, front foot
slides back. 4: recovering toward the ready stance. Frames 5 to 8 empty.
```

```
Image 5D — GUARD, frames 2 and 3. 2: braced block, sword held across in front of the body, knees bent.
3: same pose pushed back slightly by an impact. Frames 4 to 8 empty.
```

```
Image 5E — VICTORY, frames 2 to 5. 2: sword swung upward. 3: sword raised high, confident smile.
4: sheathing the sword. 5: relaxed proud pose, sword sheathed. Frames 6 to 8 empty.
```

```
Image 5F — KNOCKED OUT, frames 2 to 4. 2: knees buckle. 3: kneeling, sword planted in the ground.
4: lying face down on the same ground line. Frames 5 to 8 empty.
```

**Élan vers l'ennemi :** la marche de profil accélérée suffit pour l'instant, rien à générer.

Rangement : `ArtSource/Characters/Aren/v2/lot5_combat/Aren_combat_<garde|attaque|coup|parade|victoire|ko>.png`.

**À vérifier sur chaque planche avant de l'envoyer :**
- pied arrière immobile ;
- épée entièrement dans la case ;
- pas d'effet dessiné ;
- fond vraiment transparent.

---

## Lot 6 : grande épée (épée à deux mains, décidé le 4 décembre 2026)

Aren porte deux armes :
- une **grande épée démesurée**, dans l'esprit de Monster Hunter ;
- une épée et un bouclier.

L'épée longue actuelle des sprites devient un remplaçant. **Le dessin doit être original** : on reprend l'idée d'une arme colossale, pas une arme existante d'un autre jeu. Le sérum justifie dans le lore qu'Aren puisse la manier.

**Ordre :**
1. illustration maîtresse avec la grande épée ;
2. planches de combat (garde, attaque, coup reçu, parade, victoire, K.O.) ;
3. plus tard, les sprites d'exploration avec l'épée portée dans le dos.

Ajout au message 0, à coller dans la conversation d'Aren :

```
UPDATE for Aren: his main weapon is now an ORIGINAL oversized GREAT SWORD built with Aether technology.
- Broad single-edged blade, about as long as Aren is tall (1.6 m), thick spine reinforced with brass plates (#C9A24A),
  bright steel edge (#B9C2CC / #E8EEF2).
- A narrow channel runs along the flat of the blade, where cyan Aether light glows faintly (#48D8E8).
- Compact crossguard echoing his eight-pointed star motif; long two-handed grip wrapped in OCHRE leather (#C8742E);
  a cyan Aether cell set in the pommel.
- Carried on his back in a leather harness when not in use.
It must NOT copy or closely resemble any weapon from an existing game (no famous great sword silhouettes);
it is our own design for Val'Serra.
```

```
Image 6A — master illustration of Aren with the new GREAT SWORD. Portrait format 1024x1536. Full body, head to feet
fully visible, three-quarter front view, the great sword resting point-down on the ground in front of him, both hands
on the pommel, confident stance. Plain white background, no ground shadow, no text.
```

**Une fois 6A validée**, refaire le lot 5 avec le même texte commun (en remplaçant `sword` par `great sword`). Points à ajouter :
- les cases sont plus encombrées : Aren à **environ 50 %** de la hauteur de case, pour que la lame tienne entière ;
- côté jeu, la lame levée dépassera sans doute la case de 96 px : prévoir des cases de 128 px pour cette planche (à vérifier à la pixelisation) ;
- la grande épée est **lourde** : élan marqué avant la frappe, poids qui entraîne le corps après, garde avec la lame plantée en bouclier.

```
Image 6B — GREAT SWORD STANCE. Frame 2: ready stance, great sword held low and to the side with both hands, blade tip
near the ground, knees bent. Frames 3 to 8 empty.
```

```
Image 6C — GREAT SWORD ATTACK, frames 2 to 8. 2: ready stance. 3: lifting the blade over the rear shoulder.
4: full wind-up, body twisted. 5: heavy overhead strike, blade coming down in front. 6: impact, blade low at full reach,
knees deeply bent. 7: dragging the blade back. 8: back toward the ready stance.
```

Le coup reçu, la parade (lame tenue à plat devant le corps), la victoire et le K.O. suivent les lignes 5C à 5F, avec la grande épée.

Rangement : `ArtSource/Characters/Aren/v2/lot6_grande_epee/`.

---

## Ce qui est fait ensuite dans le laboratoire Unreal

- **Pixelisation** reproductible des lots 4 et 5 :
  - détourage ;
  - réduction par couleur médiane, sans agrandissement ;
  - palette commune de 24 à 32 couleurs ;
  - ancrage aux pieds.

  Sortie : planches au format de `UVSSpriteComponent`.
- **Dialogues façon Epic Seven** : personnages en pied superposés, interlocuteur muet assombri, changement de pose et d'expression par réplique, boîte façon parchemin.
- Captures réelles par le pilote automatique, pour validation par le créateur.
