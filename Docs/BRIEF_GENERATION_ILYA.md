# Brief de génération : Ilya pour ChatGPT (génération d'images)

Même méthode que pour Aren (`Docs/BRIEF_GENERATION_AREN_V2.md`, « Mode d'emploi » et leçons de chaque lot). Ce document n'en reprend que ce qui change.
Référence d'intention : la fiche concept d'Ilya fournie par le créateur (locale : `ArtSource/Characters/Ilya/v1/concept/Ilya_fiche_concept.webp`).

## Rappels

- **Une seule conversation ChatGPT pour Ilya**, une image par demande, retouches ciblées pour corriger.
- **Cheveux imposés** : courts, ondulés, blanc argenté, comme sur la fiche. Les autres couleurs peuvent changer.
- **Couleurs proposées** : bleu nuit, laiton et cuir brun. Elles se distinguent nettement d'Aren (anthracite, acier, ocre ; aucun bleu chez lui). Le **cyan** reste réservé à l'Aether chez tous les personnages.
- **Armes** : pistolet d'Aether d'abord ; les doubles dagues viendront plus tard (une planche de combat par arme).
- **Même échelle qu'Aren** : sprites de 64 px en exploration, 3 cm par pixel. Joindre les planches validées d'Aren aux lots 4 et 5 pour la taille et le style.
- **Rangement** : `ArtSource/Characters/Ilya/v1/<lot>/` (local, hors Git).

---

## Message 0 : fiche du personnage (à coller en premier, avec la fiche concept)

```
I am making Val'Serra, an original HD-2D JRPG: pixel-art characters in detailed, lit 3D environments.
Quality target: high-end modern JRPG character art — clean confident anime lineart, painterly cel shading
with soft gradients, rich costume detail, crisp metal highlights, warm light from the upper left.
The world has NO magic: its technology runs on "Aether", a glowing CYAN energy (#48D8E8).

The attached concept sheet shows the INTENT for this character. Keep her face, hair and silhouette;
redraw her cleanly as described below. Ignore all the text, frames and small portraits of the sheet.

CHARACTER — "Ilya" (keep identical in every image):
- Female scout and support fighter, adult (about 25), 1.68 m, lean and agile, about 7 heads tall.
  Calm, sharp, analytical look; a slight confident half-smile at rest.
- Hair (MANDATORY, never change): short wavy SILVER-WHITE hair (#E4E1E6, shadows #A9A3B3, highlights #FFFFFF),
  chin length, side-swept fringe over the forehead.
- Eyes: pale green-grey (#8FA89A).
- Hooded half-cape over the shoulders and back, NAVY BLUE (#24305A, shadows #161D38), with thin BRASS trims (#C9A24A).
  The cape stops at mid-thigh. The trims are plain lines: no symbols, no runes, no patterns on the fabric.
- Fitted sleeveless navy vest with brass buttons and a round brass emblem on the collar; dark grey shirt under it.
- Brown leather straps and harness across the torso (#6B4128 / #94603A), fingerless leather gloves,
  leather bracers with small glowing cyan Aether vials.
- Belt with pouches and a holster on the right hip; dark charcoal trousers (#2F3238); tall laced brown boots.
- Weapon: an AETHER PISTOL — long-barrelled, brass and dark steel, with a glowing cyan Aether cell in front of the trigger.
  Cyan is reserved for Aether.
FORBIDDEN: no text, no labels, no logo, no watermark, no magic effects, no ground shadow.

Reply only "OK" for now; I will ask for images one at a time.
```

---

## Lot 1 : illustration maîtresse (à valider avant tout le reste)

```
Image 1 — master illustration of Ilya. Portrait format 1024x1536. Full body, head to feet fully visible,
three-quarter front view, eye-level camera with no perspective distortion, standing relaxed but alert, the Aether pistol held low in her RIGHT hand pointing at the ground,
left hand on her belt. Plain white background, no ground shadow, no props, no text.
High-end JRPG key-art rendering as described.
```

Points à vérifier :
- cheveux blanc argenté, courts et ondulés ;
- cape bleu nuit qui s'arrête à mi-cuisse ;
- pistolet avec sa cellule cyan ;
- aucun texte.

**Première proposition (5 décembre 2026)** : `ArtSource/Characters/Ilya/v1/lot1_maitresse/Ilya_maitresse_v1.png`.
Très proche du but : cheveux, visage, couleurs, harnais, pistolet à cellule cyan, fond transparent. Deux retouches demandées :
- caméra en contre-plongée, qui allonge les jambes et rapetisse la tête. La référence sert ensuite à la rotation, aux sprites et aux dialogues : il faut des proportions justes ;
- motifs dorés sur la bordure de la cape, qui ressemblent à des runes (pas de magie dans le monde) et deviendraient du bruit à 64 px.

Retouche à demander, dans la même conversation :

```
Keep exactly the same character, outfit, colors, pose and framing. Change only two things:
1) eye-level camera, no low angle: natural proportions, head not smaller, legs not longer;
2) the trims of the cape are plain brass lines, with no symbols or patterns.
Plain white background, no text.
```

**Retouche reçue le 5 décembre 2026** : `Ilya_maitresse_v2.png`. Caméra à hauteur d'yeux, bordures de cape unies : c'est la référence pour la suite.

**Ne passer au lot 2 qu'une fois cette image validée.**

## Lot 2 : fiche de rotation

```
Image 2 — turnaround sheet of the SAME Ilya as the master illustration (attached). Landscape 1536x1024.
Three full-body views side by side at the exact same scale, feet on the same baseline: FRONT, RIGHT PROFILE, BACK.
Neutral standing pose, arms slightly away from the body, pistol holstered on the right hip.
Plain white background, no text, no labels.
```

**Reçue le 5 décembre 2026** : `lot2_rotation/Ilya_rotation.png`. Face, profil droit et dos à la même échelle (hauteurs à 0,5 % près), sur la même ligne de sol, fond transparent, étui sur la hanche droite. Le profil est un peu tourné vers nous, c'est acceptable pour une rotation. Validée pour la suite.

## Lot 3 : dialogues (personnage en pied, façon Epic Seven) et portrait de victoire

D'abord la **pose**, puis les **expressions**, par retouche ciblée de cette image.

```
Image 3a — dialogue pose "REST" of the SAME Ilya (attached). Portrait 1024x1536, full body, three-quarter front,
relaxed, arms crossed, pistol holstered. TRANSPARENT background, no text. Expression: NEUTRAL.
```

Puis, pour chaque expression, en retouche de l'image 3a :

```
Keep exactly the same character, pose, framing and size. Change ONLY the facial expression to: DETERMINED.
```

Expressions, dans l'ordre : `DETERMINED`, `SURPRISED`, `SMILING`, `WORRIED`, `ANGRY`, `SAD`.

**Reçues le 5 décembre 2026** (`lot3_dialogues/`, local), lecture de Claude :

| Fichier | Expression |
|---|---|
| `Ilya_repos_neutre.png` | neutre, demi-sourire assuré (image 3a) |
| `Ilya_repos_determinee.png` | DETERMINED |
| `Ilya_repos_sourire.png` | SMILING |
| `Ilya_repos_colere.png` | ANGRY |
| `Ilya_repos_inquiete.png` | WORRIED (confirmé par le créateur) |
| `Ilya_repos_triste.png` | SAD, tête baissée, une larme |
| `Ilya_repos_surprise.png` | SURPRISED, yeux grands ouverts |

Même Ilya que l'illustration maîtresse : cheveux, cape, harnais, bottes ; fond transparent.

Les 7 expressions sont là (triste et surprise reçues ensuite, le même jour). Prochaine demande : la pose de combat 3b.

**Écarts de corps d'une image à l'autre**, normaux pour ChatGPT :
- l'étui et le pistolet changent un peu de forme ;
- l'image inquiète est plus étroite, la tête un peu tournée, et le brassard sans fiole cyan.

En dialogue, le corps sauterait à chaque changement d'expression. Nous composerons donc les **têtes** sur un seul corps, celui de l'image neutre, au moment des dialogues (Claude). Inutile de faire régénérer pour cela.

```
Image 3b — dialogue pose "COMBAT" of the SAME Ilya (attached). Portrait 1024x1536, full body, three-quarter front,
aiming the Aether pistol forward with both hands, balanced stance. TRANSPARENT background, no text. Expression: NEUTRAL.
```

**Portrait de victoire** : nous le recadrons dans l'expression `SMILING` de la pose de repos, comme pour Aren. Rien de plus à générer.

## Lot 4 : sprites d'exploration

Joindre **la planche de marche de profil d'Aren validée** et son image d'attente, pour la taille et le style. Garder les leçons d'Aren :
- enchaînement image par image ;
- membres de l'arrière-plan plus sombres ;
- vrai fond transparent ;
- jambes cohérentes en vue de face et de dos.

```
Image 4 — HD-2D pixel-art sprite sheet of the SAME Ilya (attached master illustration), WALK cycle, RIGHT PROFILE view.
Same pixel-art style, outline and character scale as the attached sprite sheet of another character (Aren):
Ilya is slightly shorter than him. Landscape 1536x1024, 8 frames in a 4x2 grid, every frame the same size and scale,
feet on the same baseline. Frames: 1 contact (right foot forward), 2 down, 3 passing, 4 up, 5 contact (left foot
forward), 6 down, 7 passing, 8 up. No frame with both feet together. Limbs on the far side are drawn darker.
Pistol holstered on her hip, cape moving slightly. Real TRANSPARENT background, no checkerboard, no grid lines, no text.
```

**Marche de profil reçue le 5 décembre 2026** : `lot4_exploration/Ilya_marche_profil.png`. 8 images, fond transparent, cape et fioles cyan lisibles. Pixelisée en 64 px (`--height 55` : Ilya mesure 1,68 m contre 1,75 m pour Aren, qui fait 57 px), palette propre. **Vérifiée dans Unreal** (pilote automatique, mode `sprite`, `L_Exploration`, PASS) : les cheveux argentés ressortent nettement sur les pavés, mieux qu'Aren. Remarque : la tête est plus grosse que celle d'Aren (environ 5,5 têtes de haut contre 6), ce qui la fait paraître un peu plus jeune à côté de lui.

**Reçues ensuite, le même jour** :
- `Ilya_attente_profil.png` : 8 images d'attente au lieu d'une. La taille et la cape varient un peu d'une image à l'autre ; on garde la première, et la respiration est générée par l'outil, comme pour Aren ;
- `Ilya_face_dos.png` : vues de face et de dos, debout. Elles servent d'**attentes** de face et de dos.

Planche d'essai `T_Ilya_Hero_64`, même disposition que celle d'Aren :

| Rangée | Contenu |
|---|---|
| 0 | marche de profil |
| 1 | attente de profil |
| 2 et 3 | attente de face |
| 4 et 5 | attente de dos |

Les **marches de face et de dos manquent encore** : en attendant, l'attente les remplace (Ilya glisse sans marcher vers le haut ou le bas).

**Vérifiée dans Unreal** : pilote automatique, mode `sprite`, PASS ; captures dans les 4 directions, montage `Saved/ValSerra/SpriteTest/ilya_vues_jeu.png`. L'attente de profil a une tête un peu plus petite que la marche : à l'arrêt, la différence se voit à peine en jeu.

**Marches de face et de dos reçues** (5 décembre 2026) : `Ilya_marche_face.png`, `Ilya_marche_dos.png`. La planche `T_Ilya_Hero_64` est maintenant complète :

| Rangée | Contenu |
|---|---|
| 0 | marche de profil |
| 1 | attente de profil |
| 2 | marche de face |
| 3 | attente de face |
| 4 | marche de dos |
| 5 | attente de dos |

**Vérifiée dans Unreal** (mode `sprite`, PASS) : montage `Saved/ValSerra/SpriteTest/ilya_face_dos_jeu.png`.

**Limite :** la cape est fermée dans la marche de face et ouverte dans l'attente de face. La silhouette change donc un peu quand Ilya s'arrête face à nous.

**Taille de la tête (4 décembre 2026)** : remarque du créateur, la tête paraissait plus grosse de profil que de face. Mesure sur les planches pixel (surface cheveux et peau de la tête) : 138 px (marche de profil) et 129 (attente de profil), contre 114 de face. Correction sans régénérer : `Tools/pixelise/head_scale.py` rétrécit la tête des sources de profil, en haute définition et en cône (échelle 1 au cou, 0,78 au sommet), avant la pixelisation. Après correction : 114 et 105, au niveau de la vue de face. Sources corrigées dans `lot4_exploration/tete/`, anciennes planches gardées en `*_tetev1*`. **Vérifié dans Unreal** (mode `sprite`, PASS) : montage avant/après `Saved/ValSerra/SpriteTest/ilya_tete_avant_apres.png`.

Le lot 4 d'Ilya est terminé. Reste la pose de dialogue de combat 3b, puis le lot 5 (combat au pistolet).

Puis, comme pour Aren :
- l'attente de profil (une image) ;
- la vue de face (`Image 4F`) et la vue de dos (`Image 4B`), avec la phrase sur la jambe avant ;
- les attentes de face et de dos.

## Lot 5 : sprites de combat au pistolet d'Aether (profil droit)

**Version à envoyer** (5 décembre 2026) : `Docs/BRIEFS_A_ENVOYER.md`, § 1. Le texte commun y est corrigé des leçons du lot 6 d'Aren : planche pixel jointe en ancrage, image 1 = garde à partir de 5B, pistolet de même taille. Ilya combat déjà avec Aren, avec sa planche d'exploration en attendant.

Mêmes règles que le lot 5 d'Aren :
- grille 4 × 2 ;
- image 1 = référence de taille, Ilya debout au repos ;
- personnage à environ 60 % de la hauteur de case ;
- pied arrière planté ;
- **aucun effet dessiné** : ni éclair de tir, ni balle, ni fumée. Unreal les ajoute.

Texte commun :

```
HD-2D pixel-art sprite sheet of the SAME Ilya (attached), RIGHT PROFILE view (facing right), BATTLE animation.
Same pixel-art style, colors, outline and proportions as the attached exploration sprites.
Landscape 1536x1024, a 4x2 grid of 8 equal cells, read left to right then top to bottom. Every frame at the same
scale; the character is about 60% of the cell height. Feet on the same ground line in every cell, and her BACK foot
stays planted at exactly the same spot in every cell.
Frame 1 is a SIZE REFERENCE only: Ilya standing relaxed, pistol holstered, exactly as the attached idle image.
Pistol drawn in the other frames. No muzzle flash, no bullet, no smoke, no speed lines, no effects of any kind.
Limbs on the far side are drawn darker. Real TRANSPARENT background, no checkerboard, no grid lines, no text.
Unused cells stay empty.
```

Puis **une** ligne par demande :

```
Image 5A — BATTLE STANCE. Frame 2: ready stance, pistol drawn and held low in front with both hands, knees slightly bent.
Frames 3 to 8 empty.
```

```
Image 5B — PISTOL SHOT, frames 2 to 7. 2: ready stance. 3: raising the pistol. 4: aiming, arm fully extended.
5: firing, strong recoil lifting the barrel and the arm. 6: recovering from the recoil. 7: back toward the ready stance.
Frame 8 empty.
```

```
Image 5C — HIT REACTION, frames 2 to 8. 2: shock, mouth open. 3: recoil, eyes shut. 4: head thrown back.
5: staggering back. 6: teeth gritted, regaining balance. 7: looking up again. 8: back to the ready stance.
```

```
Image 5D — GUARD, frames 2 and 3. 2: braced, forearm raised in front of the face, pistol held close.
3: same pose pushed back slightly by an impact. Frames 4 to 8 empty.
```

```
Image 5E — VICTORY, frames 2 to 8. 2: ready stance. 3: spinning the pistol on her finger. 4: pistol spinning.
5: catching it. 6: holstering it. 7: hand on the hip, confident smile. 8: same pose, eyes closed, small smile.
```

```
Image 5F — KNOCKED OUT, frames 2 to 4. 2: knees buckle. 3: kneeling, one hand on the ground.
4: lying on her side on the same ground line. Frames 5 to 8 empty.
```

**À vérifier sur chaque planche :**
- pied arrière immobile ;
- pistolet entièrement dans la case ;
- aucun effet dessiné ;
- fond vraiment transparent.

Rangement : `ArtSource/Characters/Ilya/v1/lot5_combat/Ilya_combat_<garde|tir|coup|parade|victoire|ko>.png`.
