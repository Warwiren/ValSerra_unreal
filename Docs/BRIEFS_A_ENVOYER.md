# Prochains rendus ChatGPT : messages prêts à coller (mis à jour le 5 décembre 2026)

Liste ordonnée des demandes en attente, avec les pièces jointes. Les briefs complets restent la référence :
`BRIEF_GENERATION_ILYA.md` (lots 3b et 5) et `BRIEF_GENERATION_AREN_V2.md` (lot 6). Ce document reprend leurs textes,
corrigés des leçons du lot 6 d'Aren :
- sans planche **pixel** jointe, ChatGPT rend une illustration au lieu d'une planche de sprites ;
- l'image 1 doit être la **garde**, pas le personnage debout : l'arme garde ainsi la même taille d'une planche à l'autre (6D v2) ;
- une planche par demande, une retouche ciblée pour corriger.

Une fois reçue, chaque image va dans le dossier indiqué. Claude la pixelise, la compose, applique la passe visage et l'essaie en jeu.

---

## 1. Ilya, victoire au pistolet (lot 5E) — prioritaire

Lot 5 reçu le 5 décembre et en jeu (`T_Ilya_Battle_192`, `PERSONNAGE_PILOTE_AREN.md` § 34) : garde, tir, coup reçu,
parade, K.O. Il manque la **victoire 5E** : en attendant, Ilya passe de sa garde à la pose debout, pistolet rangé.

**Où** : la conversation ChatGPT d'Ilya.
**Joindre** :
- la planche du coup reçu 5C (`lot5_combat/Ilya_combat_coup`) : son image 1 est la garde de référence (celle de 5B à 5F ; 5A la dessine plus serrée) ;
- `lot4_exploration/Ilya_attente_profil.png` et l'illustration maîtresse `lot1_maitresse/Ilya_maitresse_v2.png`.

**Rangement** : `ArtSource/Characters/Ilya/v1/lot5_combat/Ilya_combat_victoire.png`.

**Si possible** : télécharger les planches 5B à 5F en **PNG** d'origine (celles reçues sont des `.webp` compressés, ce
qui ajoute un léger bruit de couleurs) et, en retouche facultative, garder le pistolet dans la **même main** à la garde
(il change de main entre certaines images).

Texte commun, à coller au début de la demande :

```
This must be a PIXEL-ART SPRITE SHEET exactly like the attached sprite sheets (same pixel style, same 4x2 grid
layout, same RIGHT PROFILE view), NOT an illustration. The attached battle sheet of Ilya (hit reaction) shows the
layout, the scale and her battle stance: its frame 1 is "the attached stance".
HD-2D pixel-art sprite sheet of the SAME Ilya, RIGHT PROFILE view (facing right), BATTLE animation with her
AETHER PISTOL. Same pixel-art style, colors, outline and proportions as her attached exploration sprites.
Landscape 1536x1024, a 4x2 grid of 8 equal cells, read left to right then top to bottom. Every frame at the same
scale; the character is about 55% of the cell height. Feet on the same ground line in every cell, and her BACK foot
stays planted at exactly the same spot in every cell.
The pistol is always in her RIGHT hand, same size in every frame, with its glowing cyan Aether cell visible.
No muzzle flash, no bullet, no smoke, no speed lines, no effects of any kind.
Limbs on the far side are drawn darker. Real TRANSPARENT background, no checkerboard, no grid lines, no text.
Unused cells stay empty.
```

Puis :

```
Image 5E — VICTORY, frames 1 to 8. Frame 1 is EXACTLY the attached stance. 2: straightening up. 3: spinning the
pistol on her finger. 4: pistol spinning. 5: catching it. 6: holstering it. 7: hand on the hip, confident smile,
eyes closed. 8: same pose, eyes OPEN, calm confident half-smile, looking ahead.
```

**À vérifier avant d'envoyer** : pied arrière immobile, pistolet entièrement dans la case et de même taille, aucun effet dessiné, fond vraiment transparent.

---

## 2. Aren, grande épée : victoire et K.O. (lot 6F, 6G)

Le combat utilise désormais la planche haute définition à la grande épée `T_Aren_Battle_192` (cases de 192 px,
`PERSONNAGE_PILOTE_AREN.md` § 34). Seules la victoire et le K.O. y sont des remplaçants : la victoire passe de la
garde à la pose debout, épée dans le dos ; le K.O. reprend le coup reçu. 6F et 6G les remplaceront. À 192 px, les yeux
du dessin restent lisibles : plus besoin de passe visage.

**Où** : la conversation ChatGPT d'Aren, celle des poses à la grande épée.
**Joindre** :
- la garde 6B retouchée (`lot6_grande_epee/Aren_ge_garde.png`) ;
- l'illustration 6A (`Aren_ge_illustration.png`) ;
- l'ancienne planche pixel de la même animation (`lot5_combat/Aren_combat_victoire_v2.png` pour 6F, `Aren_combat_ko.png` pour 6G).

Coller d'abord le **texte commun** des planches à la grande épée (`BRIEF_GENERATION_AREN_V2.md`, lot 6, « Planches de combat à la grande épée »), puis :

```
Image 6F — VICTORY, frames 1 to 8. Frame 1 is EXACTLY the attached stance: same crouched pose, BOTH hands on the
grip, same great sword at the same size. The great sword keeps the same size in every frame.
2: straightening up. 3: swinging the great sword upward. 4: blade raised high above his head, shouting with eyes
shut. 5: same pose, fist tight on the grip. 6: bringing the blade down onto his shoulder. 7: great sword resting on
his shoulder, winking. 8: same pose, eyes OPEN, calm proud smile, looking ahead.
```

```
Image 6G — KNOCKED OUT, frames 1 to 4. Frame 1 is EXACTLY the attached stance. 2: knees buckle, the weight of the
blade pulling him down. 3: kneeling, great sword planted in the ground, leaning on it. 4: lying face down on the
same ground line, the sword fallen beside him, same size. Frames 5 to 8 empty.
```

**Rangement** : `ArtSource/Characters/Aren/v2/lot6_grande_epee/Aren_ge_<victoire|ko>.png`.

---

## 3. Ilya, pose de dialogue « combat » (lot 3b) — quand tu veux

Pour les dialogues en combat (façon Epic Seven). Rien ne la bloque.

**Où** : la conversation ChatGPT d'Ilya. **Joindre** : `lot3_dialogues/Ilya_repos_neutre.png` et l'illustration maîtresse v2.

```
Image 3b — dialogue pose "COMBAT" of the SAME Ilya (attached). Portrait 1024x1536, full body, three-quarter front,
aiming the Aether pistol forward with both hands, balanced stance. Same character, outfit, colors and proportions
as the attached rest pose. TRANSPARENT background, no text. Expression: NEUTRAL.
```

**Rangement** : `ArtSource/Characters/Ilya/v1/lot3_dialogues/Ilya_combat_neutre.png`.

---

## Déjà fait sans rendu supplémentaire

- **Portrait de victoire d'Ilya** : recadré dans son expression « sourire » du lot 3 (`T_Ilya_Portrait_Sourire`, local), affiché quand Ilya porte le coup final.
- **Visage de la victoire d'Aren** : retouché par la passe visage, sans nouvelle image.
- **Portrait de victoire d'Aren** : recadré dans l'illustration à la grande épée 6A (`T_Aren_Portrait_Sourire`, local) ; l'ancien, à l'épée longue, est gardé en `T_Aren_Portrait_Sourire_epeelongue.png`.
