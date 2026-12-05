# Prochains rendus ChatGPT : messages prêts à coller (mis à jour le 5 décembre 2026)

Liste ordonnée des demandes en attente, avec les pièces jointes. Les briefs complets restent la référence :
`BRIEF_GENERATION_ILYA.md` (lots 3b et 5) et `BRIEF_GENERATION_AREN_V2.md` (lot 6) ; le Vorgane n'a pas encore de brief complet. Ce document reprend leurs textes,
corrigés des leçons du lot 6 d'Aren :
- sans planche **pixel** jointe, ChatGPT rend une illustration au lieu d'une planche de sprites ;
- l'image 1 doit être la **garde**, pas le personnage debout : l'arme garde ainsi la même taille d'une planche à l'autre (6D v2) ;
- une planche par demande, une retouche ciblée pour corriger.

Une fois reçue, chaque image va dans le dossier indiqué. Claude la pixelise, la compose, applique la passe visage et l'essaie en jeu.

---

## 1. Vorgane : planches d'animation **peintes**, pixelisées par Claude (brief V2) — prioritaire

**Pourquoi un V2.** Le sprite pixel art de ChatGPT (V1, 5 décembre) fait « mignon », pour cinq raisons :
- un contour noir épais et uniforme ;
- de très gros pixels, environ deux fois moins de détail que les héros ;
- des formes gonflées et arrondies ;
- une palette rose bonbon sans ombres profondes ;
- des cristaux rangés comme des plumes, des pattes courtes et une petite tête.

Quand on lui demande du pixel art, ChatGPT tire vers le « chibi ».

À l'inverse, Claude a pixelisé lui-même l'illustration peinte du concept, avec l'outil des héros (1,5 cm par pixel,
48 couleurs, contour sombre teinté). La menace et le détail sont restés, au même grain que les héros. Vérifié dans
Unreal, au village : `Saved/ValSerra/SpriteTest/VorganeEssai/battle_01_intro.png`.

**Méthode retenue** : ChatGPT dessine les animations **dans le style peint du concept**, qu'il tient bien, et Claude les
pixelise. Quatre images par demande suffisent : même réduites dans une grille 2 × 2, elles gardent deux fois plus de
détail qu'il n'en faut.

**Où** : la conversation ChatGPT du concept (pour garder le même monstre).
**Joindre à chaque demande** : `ArtSource/Monsters/Vorgane/v1/concept/Vorgane_profil_droite.webp`, et à partir de la
deuxième demande, la planche de morsure reçue (pour la pose de garde de l'image 1).

Texte commun, à coller au début de **chaque** demande :

```
Same style as the attached Vorgane illustration: painted, detailed, menacing, dark violet stone body, glowing cyan
Aether core on the shoulder, violet and cyan crystal crest. NOT pixel art, NOT cute, NOT chibi: heavy, massive,
dangerous creature, low head, powerful shoulders, long sharp claws, many sharp teeth.
ANIMATION SHEET of the SAME Vorgane, strict RIGHT PROFILE view (head on the right), same camera in every frame.
Landscape 1536x1024, a 2x2 grid of 4 equal cells, read left to right then top to bottom.
The monster is drawn at the SAME SCALE in every cell, entirely inside its cell (crest, tail and claws included),
all feet on the same horizontal ground line near the bottom of each cell.
The crystals and the core may be bright, but NO glow, halo, particles, smoke, speed lines, dust or effects outside
the body. No ground shadow. Real TRANSPARENT background, no checkerboard, no grid lines, no text.
```

Puis **une** de ces lignes par demande, dans l'ordre :

```
Sheet 1 — BITE. Frame 1: battle stance, exactly as the attached illustration. 2: rearing the head back, jaws wide
open, front legs braced. 3: lunging forward, jaws snapping shut at full reach. 4: pulling back toward the stance.
```

```
Sheet 2 — TAIL SWEEP. Frame 1 is EXACTLY the battle stance of sheet 1. 2: body coiling, tail drawn back and raised.
3: tail sweeping forward low along the ground, body twisted. 4: returning to the stance.
```

```
Sheet 3 — AETHER CRYSTAL BURST. Frame 1 is EXACTLY the battle stance. 2: crouching low, crest raised and bristling,
crystals brighter. 3: roaring, head raised, crest fully raised, crystals and core at their brightest. 4: back to the
stance.
```

```
Sheet 4 — HIT AND DOWN. Frame 1 is EXACTLY the battle stance. 2: flinching, head pulled back, eyes narrowed.
3: staggering sideways, legs buckling. 4: collapsed on its side, legs folded, still breathing (knocked down).
```

```
Sheet 5 — BROKEN CREST. Frame 1 is EXACTLY the battle stance. 2: the same stance with the crystal crest BROKEN:
the tallest crystals snapped off, jagged stumps, cracks glowing faintly. 3: same broken stance, head lowered,
angry. 4: knocked out for good: lying on its side, eyes closed, the core dimmed.
```

**Rangement** : `ArtSource/Monsters/Vorgane/v1/combat/Vorgane_<morsure|queue|cristaux|coup|crete_brisee>.png`.

**À vérifier avant d'envoyer** : même monstre et même taille dans les 4 cases, monstre entier dans chaque case, pieds sur
la même ligne, aucun effet hors du corps, fond transparent.

**À décider (créateur)** : le cœur d'Aether est visible sur l'épaule dans les deux profils, mais absent des vues de face
et de dos. Faut-il un cœur par épaule, ou un seul ? Ça ne bloque pas les planches, qui sont de profil.

---

## 2. Ilya, pose de dialogue « combat » (lot 3b) — quand tu veux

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
- **PNG d'origine du lot 5 d'Ilya** : reçus le 5 décembre, la planche `T_Ilya_Battle_192` en est refaite.
- **Victoire et K.O. d'Aren (6F, 6G), victoire d'Ilya (5E)** : reçus le 5 décembre et en jeu (`PERSONNAGE_PILOTE_AREN.md` § 35).
- **Portrait de victoire d'Aren** : recadré dans l'illustration à la grande épée 6A (`T_Aren_Portrait_Sourire`, local) ; l'ancien, à l'épée longue, est gardé en `T_Aren_Portrait_Sourire_epeelongue.png`.
