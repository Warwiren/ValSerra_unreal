# Prochains rendus ChatGPT : messages prêts à coller (5 décembre 2026)

Liste ordonnée des demandes en attente, avec les pièces jointes. Les briefs complets restent la référence :
`BRIEF_GENERATION_ILYA.md` (lots 3b et 5) et `BRIEF_GENERATION_AREN_V2.md` (lot 6). Ce document reprend leurs textes,
corrigés des leçons du lot 6 d'Aren :
- sans planche **pixel** jointe, ChatGPT rend une illustration au lieu d'une planche de sprites ;
- l'image 1 doit être la **garde**, pas le personnage debout : l'arme garde ainsi la même taille d'une planche à l'autre (6D v2) ;
- une planche par demande, une retouche ciblée pour corriger.

Une fois reçue, chaque image va dans le dossier indiqué. Claude la pixelise, la compose, applique la passe visage et l'essaie en jeu.

---

## 1. Ilya, combat au pistolet (lot 5) — prioritaire

Ilya est déjà dans le combat, mais avec sa planche d'exploration (attente pour toutes les poses). Ces planches lui donnent ses vraies animations.

**Où** : la conversation ChatGPT d'Ilya.
**Joindre à chaque demande** :
- `lot4_exploration/Ilya_marche_profil.png` et `Ilya_attente_profil.png` (style pixel et taille) ;
- la planche pixel de combat d'Aren de la même animation, pour la grille et la vue (`Aren/v2/lot5_combat/Aren_combat_<garde|attaque|coup|parade|victoire_v2|ko>.png`) ;
- l'illustration maîtresse `lot1_maitresse/Ilya_maitresse_v2.png` ;
- à partir de 5B : la garde 5A reçue.

**Rangement** : `ArtSource/Characters/Ilya/v1/lot5_combat/Ilya_combat_<garde|tir|coup|parade|victoire|ko>.png`.

Texte commun, à coller au début de **chaque** demande :

```
This must be a PIXEL-ART SPRITE SHEET exactly like the attached sprite sheets (same pixel style, same 4x2 grid
layout, same RIGHT PROFILE view), NOT an illustration. The attached battle sheet of another character (Aren) shows
the layout and the scale only; draw ILYA, as in her attached exploration sprites and master illustration.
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

Puis **une** de ces lignes par demande, dans l'ordre :

```
Image 5A — BATTLE STANCE. Frame 1: Ilya standing relaxed, pistol holstered, exactly as the attached idle image
(size reference). Frame 2: ready stance, pistol drawn and held low in front with both hands, knees slightly bent,
calm focused look. Frames 3 to 8 empty.
```

```
Image 5B — PISTOL SHOT, frames 1 to 7. Frame 1 is EXACTLY the attached stance (5A, frame 2): same pose, same
pistol size. 2: raising the pistol. 3: aiming, right arm fully extended toward the right, left hand steadying it.
4: firing, strong recoil lifting the barrel and the arm. 5: recovering from the recoil. 6: lowering the pistol.
7: back to the stance of frame 1. Frame 8 empty.
```

```
Image 5C — HIT REACTION, frames 1 to 8. Frame 1 is EXACTLY the attached stance. The pistol stays in her right
hand, same size; only her body and face react. 2: shock, mouth open. 3: recoil, eyes shut. 4: head thrown back.
5: staggering back. 6: teeth gritted, regaining balance. 7: looking up again. 8: back to the stance of frame 1.
```

```
Image 5D — GUARD, frames 1 to 3. Frame 1 is EXACTLY the attached stance. 2: braced, left forearm raised in front
of the face, pistol held close to her chest. 3: same pose pushed back slightly by an impact. Frames 4 to 8 empty.
```

```
Image 5E — VICTORY, frames 1 to 8. Frame 1 is EXACTLY the attached stance. 2: straightening up. 3: spinning the
pistol on her finger. 4: pistol spinning. 5: catching it. 6: holstering it. 7: hand on the hip, confident smile,
eyes closed. 8: same pose, eyes OPEN, calm confident half-smile, looking ahead.
```

```
Image 5F — KNOCKED OUT, frames 1 to 4. Frame 1 is EXACTLY the attached stance. 2: knees buckle. 3: kneeling,
one hand on the ground, pistol still in the other hand. 4: lying on her side on the same ground line, pistol
beside her. Frames 5 to 8 empty.
```

**À vérifier avant d'envoyer** : pied arrière immobile, pistolet entièrement dans la case et de même taille, aucun effet dessiné, fond vraiment transparent.

---

## 2. Aren, grande épée : victoire et K.O. (lot 6F, 6G)

Avec 6F et 6G, toutes les animations de combat d'Aren seront à la grande épée : la planche d'essai `T_Aren_BattleGE_96` deviendra celle du jeu. Aujourd'hui, la victoire et le K.O. tiennent encore l'épée longue. Le visage de la victoire actuelle a été retouché (œil fermé en arc au cri, regard ouvert et sourire à la pose finale) ; la même passe sera faite sur 6F.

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
