# Prochains rendus ChatGPT : messages prêts à coller (mis à jour le 5 décembre 2026)

Liste ordonnée des demandes en attente, avec les pièces jointes. Les briefs complets restent la référence :
`BRIEF_GENERATION_ILYA.md` (lots 3b et 5) et `BRIEF_GENERATION_AREN_V2.md` (lot 6) ; le Vorgane n'a pas encore de brief complet. Ce document reprend leurs textes,
corrigés des leçons du lot 6 d'Aren :
- sans planche **pixel** jointe, ChatGPT rend une illustration au lieu d'une planche de sprites ;
- l'image 1 doit être la **garde**, pas le personnage debout : l'arme garde ainsi la même taille d'une planche à l'autre (6D v2) ;
- une planche par demande, une retouche ciblée pour corriger.

Une fois reçue, chaque image va dans le dossier indiqué. Claude la pixelise, la compose, applique la passe visage et l'essaie en jeu.

---

## 1. Vorgane, premier grand monstre : sprite pixel art de combat (V1) — prioritaire

Concept reçu le 5 décembre (profils droit et gauche, face, dos ; local : `ArtSource/Monsters/Vorgane/v1/concept/`). Le
dessin convient au combat façon Monster Hunter : silhouette lisible et parties bien séparées (crête de cristaux, cœur
d'Aether, tête et mâchoire, griffes avant, queue). Mais ce sont des **illustrations peintes** (dégradés doux) : pixelisées
telles quelles, elles jureraient avec les héros. Il faut d'abord une version **pixel art**, dans le style des planches
d'Aren, que Claude essaiera en jeu à côté des héros avant de commander les animations.

**Où** : une nouvelle conversation ChatGPT « Vorgane » (ou celle du concept).
**Joindre** :
- `ArtSource/Monsters/Vorgane/v1/concept/Vorgane_profil_droite.webp` (le dessin) ;
- `ArtSource/Characters/Aren/v2/lot6_grande_epee/Aren_ge_garde.png` (style pixel et taille du pixel).

```
This must be a PIXEL-ART SPRITE, exactly in the pixel-art style of the attached sprite sheet of Aren (same pixel size,
same dark outline, same cel shading, same level of detail), NOT a painted illustration.
Draw the VORGANE, the monster of the attached illustration: same design, same crystal crest, same glowing cyan Aether
core on the shoulder, same claws and tail, same colors. RIGHT PROFILE view (head on the right, facing right), standing
on all fours, ready to fight.
Scale: Aren (attached) is about 1.7 m tall; the Vorgane is about 2.4 m tall at the top of its crystal crest and about
6 m long from snout to tail tip. Draw it at the SAME PIXEL SIZE as Aren's sprites.
Landscape 1536x1024, one single frame, all four feet on the same horizontal ground line near the bottom, the whole
monster inside the image. Real TRANSPARENT background, no checkerboard, no ground shadow, no text, no effects.
```

**Rangement** : `ArtSource/Monsters/Vorgane/v1/combat/Vorgane_pixel_profil.png`.

**À vérifier avant d'envoyer** : vrais pixels (pas de dégradés lisses), contour sombre comme Aren, monstre entier dans
l'image, fond transparent.

**Ensuite** (après l'essai en jeu, briefs à venir) : une image par demande, la V1 jointe comme référence. Il faudra une
attaque de morsure, un coup de queue, une attaque de cristaux d'Aether, un coup reçu, une mise à terre, la mort, et la
pose de garde avec la crête **brisée** (partie détruite). Les vues de face et de dos serviront plus tard, si le monstre
se promène sur la carte.

---

## 2. Ilya, PNG d'origine du lot 5 — facultatif

Les planches de combat d'Aren sont bien en PNG. Celles d'Ilya (`ArtSource/Characters/Ilya/v1/lot5_combat/`, tir, coup
reçu, parade et K.O.) sont arrivées en `.webp` compressés, ce qui ajoute un léger bruit de couleurs. Si ChatGPT les
propose en PNG, les ranger à côté, même nom en `.png` : Claude refera la planche. Rien ne bloque.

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
- **Victoire et K.O. d'Aren (6F, 6G), victoire d'Ilya (5E)** : reçus le 5 décembre et en jeu (`PERSONNAGE_PILOTE_AREN.md` § 35).
- **Portrait de victoire d'Aren** : recadré dans l'illustration à la grande épée 6A (`T_Aren_Portrait_Sourire`, local) ; l'ancien, à l'épée longue, est gardé en `T_Aren_Portrait_Sourire_epeelongue.png`.
