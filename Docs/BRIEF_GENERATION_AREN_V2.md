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

**Reçue le 5 décembre 2026** : `Aren_ge_parade.png`, deux images (garde, puis parade), sur une planche de 2000 × 667. La parade diffère du brief : l'épée est dressée à la **verticale** devant lui, les deux mains sur la poignée, et non tenue à plat. Elle se lit bien comme un blocage.

Il n'y a pas d'image « repoussé par l'impact » : Claude la fabrique en reculant la parade d'un pixel. Vérifiée dans Unreal (§ 30). Prochaine demande : 6F, la victoire.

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

## Lot 6 : refonte à la grande épée (décidé le 4 décembre 2026)

Aren porte deux armes : une **grande épée démesurée**, dans l'esprit de Monster Hunter, et plus tard une épée et un bouclier (lot 7).

- **Les sprites de combat actuels** (épée longue) deviennent des remplaçants ; ils restent en jeu jusqu'à l'arrivée des nouveaux.
- **Le dessin doit être original** : on reprend l'idée d'une arme colossale, pas une arme d'un autre jeu. Le sérum justifie, dans le lore, qu'Aren la manie.

**Où travailler** : dans la conversation ChatGPT d'Aren, celle des poses actuelles. Coller les messages ci-dessous **un par un**, dans l'ordre. Attendre la validation de 6A avant les planches de combat.

### Message de mise à jour (à coller en premier)

```
UPDATE for Aren — everything about him stays exactly the same (face, hair, outfit, armor, colors, proportions),
EXCEPT his main weapon, which is now an ORIGINAL oversized GREAT SWORD built with Aether technology:
- Broad single-edged blade, about as long as Aren is tall (1.6 m from pommel to tip), very thick spine reinforced
  with brass plates (#C9A24A), bright steel edge (#B9C2CC, highlights #E8EEF2).
- A narrow channel runs along the flat of the blade, where cyan Aether light glows faintly (#48D8E8).
- Compact crossguard echoing his eight-pointed star motif; long two-handed grip wrapped in OCHRE leather (#C8742E);
  a cyan Aether cell set in the pommel.
- When not in use, it is carried diagonally on his back in a leather harness, grip above his right shoulder.
- It is heavy: he holds it with both hands, his whole body moves with its weight.
It must NOT copy or closely resemble any weapon from an existing game; it is our own design for Val'Serra.
The old longsword is retired. Reply only "OK".
```

### 6A — illustration maîtresse à la grande épée (à valider avant la suite)

```
Image 6A — master illustration of Aren with the new GREAT SWORD. Portrait format 1024x1536. Full body, head to feet
fully visible, three-quarter front view, eye-level camera with no perspective distortion. The great sword rests
point-down on the ground in front of him, both hands on the pommel, confident stance, slight smile.
Plain white background, no ground shadow, no text.
```

Points à vérifier :
- même Aren : épaulière droite à l'étoile, écharpe ocre, tunique anthracite, aucun bleu ;
- lame aussi longue qu'Aren est grand, dos épais renforcé de laiton, canal cyan discret ;
- rien qui rappelle une arme connue.

**Reçue le 5 décembre 2026** : `lot6_grande_epee/Aren_ge_illustration.png`. Même Aren ; lame à un tranchant, dos renforcé de laiton, canal cyan, garde en étoile, poignée ocre. La lame mesure environ les trois quarts de sa taille : assez imposante, et plus facile à faire tenir dans les cases de combat.

Si la lame est trop petite, demander : « Keep everything identical, make the great sword bigger: as long as Aren is tall. »

### Planches de combat à la grande épée

**Joindre à chaque demande :**
- l'illustration 6A validée ;
- **la planche de combat pixel de la même animation à l'épée longue** (par exemple `lot5_combat/Aren_combat_garde.png` pour 6B). C'est l'ancrage le plus fort : ChatGPT garde le style pixel, la vue de profil et la grille ;
- la planche de marche de profil (`lot4_exploration/Aren_marche_profile.png`).

**Leçon du 5 décembre 2026** : sans planche pixel jointe, ChatGPT a rendu la garde 6B en **illustration** (vue de trois quarts, haute définition, une seule image). Elle ne sert pas aux sprites de combat, mais elle est gardée (`lot6_grande_epee/Aren_ge_garde_illustration.png`) : elle peut devenir la pose de dialogue « combat » d'Aren (lot 3b). D'où la première phrase du texte commun.

**Une planche par demande.** Texte commun, à coller au début de chaque demande :

```
This must be a PIXEL-ART SPRITE SHEET exactly like the attached previous battle sheet (same pixel style, same layout,
same RIGHT PROFILE view), NOT an illustration. Only the weapon changes: the longsword is replaced by the GREAT SWORD
of the attached illustration.
HD-2D pixel-art sprite sheet of the SAME Aren, RIGHT PROFILE view (facing right), BATTLE animation with his
GREAT SWORD. Same pixel-art style, colors, outline and proportions as the attached exploration
sprites. No blue. Landscape 1536x1024, a 4x2 grid of 8 equal cells, read left to right then top to bottom.
Every frame at the same scale; the character is about 50% of the cell height, so the whole great sword always fits
inside the cell, even raised above his head. Feet on the same ground line in every cell, and his BACK foot stays
planted at exactly the same spot in every cell.
Frame 1 is a SIZE REFERENCE only: Aren standing relaxed, great sword on his back, as in the attached idle image.
The great sword is SINGLE-EDGED, exactly as in the attached illustration: the thick spine with brass plates is on
the BACK of the blade, the bright steel cutting edge faces the enemy. Held low or forward, the edge faces DOWN and
forward and the brass spine is on TOP. Keep the thin cyan Aether line along the flat of the blade.
No slash trails, no sparks, no speed lines, no dust, no effects of any kind. Limbs on the far side are drawn darker.
Real TRANSPARENT background, no checkerboard, no grid lines, no text. Unused cells stay empty.
```

Puis **une** des lignes suivantes, une demande à la fois :

```
Image 6B — GREAT SWORD STANCE. Frame 2: ready stance, great sword held with both hands low and slightly forward,
blade tip near the ground in front of him, knees bent, determined look. Frames 3 to 8 empty.
```
(La respiration est générée par notre outil.)

**Reçue le 5 décembre 2026, en pixel art** (planche pixel jointe en ancrage) : `lot6_grande_epee/Aren_ge_garde.png`. Garde basse, genoux fléchis, grande épée tenue à deux mains, pointe vers le sol devant lui. Pixelisée en 4 images de respiration (`pixel/T_Aren_GE_Stance_96`) ; Aren y garde la même taille que dans l'ancienne garde et tient dans la case de 96 px. **Vérifiée dans Unreal** en combat, dans une planche d'essai (`PERSONNAGE_PILOTE_AREN.md` § 26). Prochaine demande : 6C, l'attaque.

**Épée à l'envers** (remarque du créateur) : le dos de laiton est en dessous et le tranchant regarde vers le haut, alors que sur l'illustration 6A le tranchant est devant et le dos en arrière. Le canal cyan a aussi disparu. D'où la phrase sur le tranchant ajoutée au texte commun. Retouche à demander, dans la même conversation, en joignant la planche 6B reçue et l'illustration 6A :

```
Keep exactly the same sprite sheet: same pixel style, same pose, same frames, same size and position.
Change ONLY the great sword in frame 2: it is upside down. Flip the blade over so that the thick spine with
brass plates is on TOP and the bright steel cutting edge faces DOWN toward the ground, as on the attached
illustration. Keep the thin cyan Aether line along the flat of the blade. The grip, the crossguard and his
hands do not move. Real transparent background, no text.
```

Si ChatGPT redessine tout le personnage, garder la planche actuelle et redemander 6B en entier avec le texte commun corrigé.

**Retouche reçue le 5 décembre 2026** : `Aren_ge_garde.png` (l'ancienne devient `Aren_ge_garde_v1.png`). Dos de laiton en haut, tranchant vers le sol, canal cyan visible. Vérifiée dans Unreal (`PERSONNAGE_PILOTE_AREN.md` § 27).

```
Image 6C — GREAT SWORD ATTACK, frames 2 to 8. 2: ready stance. 3: lifting the blade over the rear shoulder.
4: full wind-up, body twisted, blade behind him. 5: heavy overhead strike, blade coming down in front.
6: impact, blade low at full reach in front, knees deeply bent. 7: pulling the blade back up. 8: back toward the
ready stance.
```

**Reçue le 5 décembre 2026** : `Aren_ge_attaque.png`, 7 images : garde, lame levée devant lui, armé au-dessus de la tête, lame à l'horizontale, bras tendus (impact), lame relevée, retour. La frappe est plus un **estoc horizontal** qu'un coup de haut en bas : il manque une image où la lame descend en diagonale. À 10 images/s, elle se lit quand même bien en jeu. Vérifiée dans Unreal (§ 27). **Décidé par le créateur** (5 décembre 2026) : refaire l'attaque en **coup vertical**, qui montre le poids de l'arme. La planche reçue est gardée sous le nom `Aren_ge_attaque_v1.png`.

**6C v2** : coller le texte commun, puis la demande ci-dessous. Joindre :
- la planche 6C reçue, pour le style et la grille ;
- la garde 6B retouchée ;
- l'illustration 6A.

```
Image 6C v2 — GREAT SWORD VERTICAL SLASH, frames 2 to 8. This replaces the attached attack sheet: same style, same
grid, same scale, but the strike must be VERTICAL, from high above his head straight down to the ground in front of
him, to show the huge weight of the blade.
2: ready stance (as the attached stance sheet).
3: lifting the great sword up in front of him with both hands, blade pointing up.
4: full wind-up, great sword raised high above his head, blade pointing back behind him, chest open, back arched.
5: swinging down, blade VERTICAL above his head, edge forward, both arms extended upward.
6: blade halfway down at a 45° angle in front of him, body leaning forward.
7: IMPACT, the blade tip hits the ground in front of him, knees deeply bent, body bent forward, arms extended down.
8: lifting the blade back up toward the ready stance.
The brass spine always faces Aren, the steel edge always leads the strike. His back foot stays planted at exactly
the same spot in every cell, and the whole great sword stays inside the cell, even raised above his head.
```

**Côté jeu** :
- la frappe tombe à l'image 7 ;
- le rythme est ajusté pour que l'impact reste à environ 0,3 s ;
- Claude ajoute un temps d'arrêt sur l'impact.

**6C v2 reçue le 5 décembre 2026** : `Aren_ge_attaque.png`. Vrai coup vertical : lame levée, lame à la verticale au-dessus de la tête, lame à 45°, pointe au sol, retour. Dos de laiton côté Aren, lame entièrement dans les cases. Vérifiée dans Unreal (`PERSONNAGE_PILOTE_AREN.md` § 28). Prochaine demande : 6D, le coup reçu.

```
Image 6D — HIT REACTION, frames 2 to 8, great sword kept in both hands. 2: shock, mouth open. 3: recoil, eyes shut.
4: head thrown back, the weight of the blade pulling his arms down. 5: staggering back. 6: teeth gritted, regaining
balance. 7: looking up again. 8: back to the ready stance.
```

**Reçue le 5 décembre 2026** : `Aren_ge_coup.png`. Image 1 = garde, et non le personnage debout : elle sert de référence de taille. Mouvement bien lisible ; l'épée reste à deux mains, dans la position de la garde, ce qui corrige le saut d'épée de l'ancien coup reçu. Vérifiée dans Unreal (`PERSONNAGE_PILOTE_AREN.md` § 29).

**Défaut :** la grande épée y est environ un quart plus courte que dans la garde 6B et l'attaque 6C. En jeu, on la voit raccourcir au début du coup reçu et rallonger au retour en garde. Retouche à demander, en joignant cette planche et la garde 6B :

```
Keep exactly the same sprite sheet: same frames, same poses, same faces, same size of Aren. Change ONLY the
great sword in every frame: make it longer, exactly the same size as in the attached stance sheet (blade as long
as in that sheet, the tip reaching the ground well in front of his front foot). Real transparent background, no text.
```

**Retouche reçue le 5 décembre 2026, écartée** (`Aren_ge_coup_retouche_rejetee.png`, gardée pour mémoire). L'épée a la bonne longueur, mais ChatGPT a redessiné toute la pose :
- l'épée est tenue d'**une seule main**, à la hanche ;
- l'autre main est un poing levé ;
- Aren est presque droit, sans la garde fléchie.

Elle ne s'enchaîne donc plus avec la garde. **La planche 6D d'origine reste en place**, avec son épée trop courte.

Pour corriger, mieux vaut refaire 6D en entier (texte commun, puis la demande ci-dessous), en joignant la garde 6B comme modèle de pose :

```
Image 6D v2 — HIT REACTION, frames 1 to 8. Frame 1 is EXACTLY the attached stance: same crouched pose, BOTH hands
on the grip, same great sword at the same size and angle, tip on the ground far in front of him. In every frame he
keeps BOTH hands on the grip and the great sword stays as long as in frame 1; only his body and face react.
2: shock, mouth open. 3: recoil, eyes shut, teeth gritted. 4: head thrown back, the weight of the blade pulling his
arms down. 5: staggering back. 6: teeth gritted, regaining balance. 7: looking up again. 8: back to the stance of
frame 1.
```

**6D v2 reçue le 5 décembre 2026** : `Aren_ge_coup.png` (l'ancienne devient `Aren_ge_coup_v1.png`). Les deux mains restent sur la poignée, et l'épée est presque aussi longue qu'en garde (lame tendue jusqu'à la colonne 81, contre 89 en garde). Validée et vérifiée dans Unreal (`PERSONNAGE_PILOTE_AREN.md` § 30).

```
Image 6E — GUARD, frames 2 and 3. 2: braced block, the great sword held flat in front of his body like a shield,
one hand on the grip, the other pressing the flat of the blade, knees bent. 3: same pose pushed back slightly by an
impact. Frames 4 to 8 empty.
```

```
Image 6F — VICTORY, frames 2 to 8. 2: ready stance. 3: swinging the great sword upward. 4: blade raised high above
his head, shouting with eyes shut. 5: same pose, fist tight on the grip. 6: bringing the blade down onto his
shoulder. 7: great sword resting on his shoulder, winking. 8: same pose, calm proud smile.
```

```
Image 6G — KNOCKED OUT, frames 2 to 4. 2: knees buckle. 3: kneeling, great sword planted in the ground, leaning on it.
4: lying face down on the same ground line, the sword fallen beside him. Frames 5 to 8 empty.
```

```
Image 6H — BATTLE WALK, frames 1 to 8, walking forward (to the right) toward the enemy, great sword held low in front
with both hands exactly as in the attached stance, tip just above the ground. 1 contact (right foot forward), 2 down,
3 passing, 4 up, 5 contact (left foot forward), 6 down, 7 passing, 8 up. The great sword keeps the same size and
angle in every frame. Feet on the same ground line.
```
(Rangée 2 de la planche de combat. **Inutile depuis le 4 décembre 2026** : le créateur a choisi de faire **bondir** Aren vers l'ennemi dans sa pose de garde, arme en main (`PERSONNAGE_PILOTE_AREN.md` § 31). Prompt gardé au cas où.)

**À vérifier sur chaque planche avant de l'envoyer :**
- grande épée entièrement dans la case ;
- pied arrière immobile ;
- aucun effet dessiné ;
- fond vraiment transparent.

Rangement : `ArtSource/Characters/Aren/v2/lot6_grande_epee/Aren_ge_<illustration|garde|attaque|coup|parade|victoire|ko>.png`.

**Côté jeu** :
- la lame levée dépassera sans doute la case de 96 px : la planche passera probablement en cases de 128 px (à vérifier à la pixelisation) ;
- le visage reçoit ensuite la passe « visage », comme les poses actuelles.

**Plus tard** (pas maintenant) :
- sprites d'exploration avec la grande épée dans le dos (lot 4 : profil, face, dos, attentes) ;
- puis le lot 7 : épée et bouclier.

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
