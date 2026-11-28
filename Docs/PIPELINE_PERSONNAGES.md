# Produire des dizaines d'animations cohérentes : options et recommandation

## Le vrai problème

Prenons une base raisonnable pour un RPG HD-2D : 8 personnages jouables et 20 ennemis.

- **Par personnage** : attente, marche et course dans 3 vues (miroir pour la 4e), plus une dizaine d'animations de combat (prêt, attaque arme ×2, magie, objet, coup reçu, garde, KO, victoire, entrée, saut). On arrive à environ **15 à 20 animations de 4 à 8 images**, soit 80 à 150 images.
- **Pour les ennemis** : moins d'animations, mais des formats plus grands.

Au total, on atteint **2 000 à 3 000 images** dans un style rigoureusement homogène (palette, contour, lumière, proportions).

## Les trois voies

| Voie | Cohérence | Coût par animation | Itérations de design | Risques | Verdict |
|---|---|---|---|---|---|
| **A. Pixel art entièrement à la main** (Aseprite) | Excellente si un seul artiste ou un guide strict | Élevé : de 1 à 4 h par animation de combat pour un artiste confirmé | Coûteuses : chaque changement de costume se redessine | Dépendance à un artiste ; délais | Qualité Octopath atteignable ; budget le plus élevé |
| **B. Animation 3D rendue en sprites puis retouchée** (Blender, module « 3D → pixel », puis Aseprite) | Très bonne : mêmes proportions, même lumière de rendu, palette imposée | Faible après la mise en place : une animation de mannequin se réutilise pour tous les personnages, la retouche prend 15 à 45 min | Bonnes : costume ou arme modifiés, on relance le rendu | Mise en place coûteuse (rig, shader de rendu pixel, palette) ; sans retouche manuelle, aspect « 3D pixellisée » | **Recommandée** pour ce volume |
| **C. Packs existants harmonisés** | Faible à moyenne (styles hétérogènes) | Faible au départ, élevé pour harmoniser | Limitées à ce que le pack prévoit | Licences (partage à l'identique, pas de redistribution, interdictions liées à l'IA) ; personnages déjà vus ailleurs | Seulement pour des prototypes ou du placeholder |

## Recommandation : voie B avec finition A

1. **Bibliothèque de mouvements partagée** : un squelette humanoïde unique dans Blender. Les animations (attente, marche, attaques…) se créent une fois et se réutilisent pour tous les personnages.
2. **Rendu pixel contrôlé** :
   - caméra orthographique aux 3 angles ;
   - rendu à la taille finale (environ 48 px) sans anticrénelage ;
   - réduction à une palette de 16 à 24 couleurs par personnage ;
   - contour en post-traitement.

   Les modules du marché (Pixel Kit, 2DFactory, Blender to Pixels, Sprite Builder) servent à évaluer ; un script maison reste simple à écrire.
3. **Retouche manuelle obligatoire** dans Aseprite : visages, mains, armes, images clés d'impact, traînées. Seule cette étape donne le caractère « dessiné ».
4. **Export normalisé** :
   - une planche par personnage ;
   - même grille ;
   - mêmes noms d'animations (`idle_down`, `walk_side`, `attack_side`…) ;
   - le pivot aux pieds.

   C'est exactement le contrat qu'utilise `UVSSpriteComponent`. Aucun asset Unreal par animation n'est nécessaire, seulement une table.
5. **Dans Unreal** : soit garder notre composant (une table d'animations par personnage, à terme un DataAsset), soit adopter **PaperZD** pour ses machines à états et ses notifies (frappe, son, effet).
   - Paper2D/PaperZD exigent des flipbooks binaires par animation, ce qui alourdit le volume de `.uasset`.
   - Notre approche découpe la planche par matériau.
   - Les deux restent compatibles avec la voie B.

## Ce que le prototype B valide déjà, et ce qu'il ne valide pas

- **Validé hors moteur** :
  - la planche de 64 cellules générée par code respecte une grille, un pivot et des noms stables ;
  - la logique de choix de vue et d'animation est testée.
- **À vérifier sur PC** :
  - filtrage Nearest sans fuite entre cellules ;
  - lisibilité à 50 m de caméra ;
  - ombre portée ;
  - effet des modes d'anticrénelage sur les pixels (touche 1).
- **Non validé** : la qualité d'un vrai personnage. L'héroïne provisoire est volontairement simple et ne doit pas servir de référence artistique.

## Prochaine étape proposée

Mener un test de la voie B sur **un** personnage :

1. animations d'attente, de marche et d'attaque rendues depuis Blender ;
2. retouche ;
3. intégration dans ce laboratoire ;
4. mesure du temps passé à chaque étape.

Ce chiffre décidera du budget de production bien mieux qu'une estimation.
