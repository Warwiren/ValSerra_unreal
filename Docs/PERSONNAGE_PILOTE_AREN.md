# Personnage pilote : Aren, refonte HD-2D

Statut : **proposition de design, à valider par le créateur**. Rien n'est produit ni intégré.
Décision du créateur (3 décembre 2026) : le pilote est une **refonte d'Aren**, pas un nouveau personnage.
Fiche de zones et palette : [images/aren_hd2d_fiche.svg](images/aren_hd2d_fiche.svg). C'est un schéma, pas un concept art.

## 1. Références d'intention

- **Personnage** : illustration d'un jeune épéiste en armure légère, fournie par le créateur.
  Elle sert de référence d'intention uniquement. Rien n'en est copié : ni le visage, ni la tenue exacte, ni les accessoires.
- **Qualité visée** : Final Fantasy Resonance (illustrations anime de haute qualité).
- **Dialogues** : à la manière d'Epic Seven, **le personnage en entier** (ou en buste large) avec plusieurs poses et expressions,
  plutôt qu'un simple portrait.

## 2. Codes visuels extraits

### De l'illustration de personnage

| Code | Description | Application à Aren |
|---|---|---|
| Proportions | jeune adulte élancé, environ 7 têtes, pose dynamique en déhanché | 19 ans, 1,75 m, 7 têtes |
| Superposition des matières | tissu souple sous des plaques d'armure légères ; contraste mou/dur | gambison matelassé sous un plastron et une épaulière |
| Asymétrie | armure inégale d'un côté à l'autre, accessoires d'un seul côté | épaulière et traîne d'écharpe à droite, plastron à gauche |
| Silhouette | pantalon ample rentré dans les jambières : base triangulaire, dynamisme | pantalon bouffant aux genoux, bottes hautes, genouillères |
| Palette | neutres chauds (cuir, toile) + métal froid + **un seul** accent saturé | gris et anthracite (identité), cuir, acier, accent ocre unique, cyan réservé à l'Aether |
| Détails crédibles | ceinture à poches, sangles, gantelets articulés, boucles | harnais, ceinture à sacoches, gemme d'Aether en boucle |
| Arme | épée simple et lisible, garde marquée | « lame de Val'Serra », garde en branches d'étoile |
| Attitude | héros abordable, sourire confiant, posture ouverte | expressions de base : sourire confiant, détermination |
| Rendu | trait encré avec hachures, lavis désaturé, reflets nets sur le métal, lumière en haut à gauche | à reproduire dans les illustrations de dialogue |

### De la scène de dialogue (Final Fantasy Resonance, Epic Seven)

- Plusieurs personnages en pied ou à mi-corps, **superposés en profondeur** sur un décor flouté.
- Le personnage qui parle est mis en avant ; les autres sont **assombris**.
- Rendu anime net : aplats et dégradés doux, contour fin.
- Cartouche de nom et boîte de texte façon parchemin, texte brun.
- Chaque personnage a un **jeu de poses et d'expressions** qui change selon l'émotion de la réplique.

## 3. Aren v2 « animable » (remplace la v1, 3 décembre 2026)

Demande du créateur : la v1 serait difficile à bien animer. Il faut s'inspirer davantage de l'image de référence, quitte à remplacer Aren.
Fiche : [images/aren_v2_fiche.svg](images/aren_v2_fiche.svg), avec deux palettes.

**Principes d'animation :**
- **aucun tissu long libre** : une traîne ou une cape simulées tremblent à l'échelle du pixel ;
- **armure en pièces rigides** (plastron court, épaulières, canons d'avant-bras, gantelets, genouillères, jambières), fixées aux os dans Unreal : elles ne se déforment jamais ;
- **asymétrie légère**, seulement l'épaulière droite à l'étoile, plus grande : les vues en miroir restent crédibles ;
- **cheveux courts en bataille**, avec peu de mèches mobiles ;
- **seule masse souple : le pantalon ample**, déformé par le squelette.

| Élément | v2 |
|---|---|
| Tête | cheveux bruns courts en bataille, yeux gris, expression franche et souriante |
| Capuche | capuche repliée autour du cou et des épaules, courte |
| Tunique | tunique à manches longues sous l'armure, fente au centre |
| Armure (rigide) | plastron court ; épaulières (droite plus grande, frappée de l'étoile) ; canons d'avant-bras ; gantelets ; genouillères ; jambières ; solerets |
| Ceinture | large, en cuir ; **boucle en laiton sertie d'une gemme d'Aether cyan** ; deux sacoches |
| Pantalon | ample, bouffant au-dessus des genouillères |
| Épée | épée longue tenue basse, poignée ocre |
| Palette A « Fidèle » | capuche et tunique **anthracite** (identité d'Aren), pantalon brun |
| Palette B « Azur » | capuche et tunique **bleu vif** (comme la référence), pantalon brun ; écartée |

**Décisions du créateur, 3 décembre 2026 :**
- **palette A « Fidèle »** (anthracite) retenue pour Aren ;
- **Ilya ne sera pas bleue.**
- **Le projet de référence est désormais Unreal.** Les règles du projet Godot (dont le « bleu nuit » d'Ilya) sont obsolètes et ne servent plus que d'historique.

**Répartition des outils :**
- **VRoid Studio** (installé dans `K:\SteamLibrary\steamapps\common\VRoid Studio`) : corps, visage et expressions, cheveux, tunique, capuche, pantalon, bottes. Les textures sont peintes d'après la palette.
- **Unreal** : l'armure et l'épée, en maillages rigides attachés aux os (épaule, avant-bras, main, poitrine, genou, tibia).

### v1 (remplacée)

**Identité conservée** (projet Godot) :
- cheveux bruns en épis, yeux gris ;
- tenue gris et noir, écharpe-cape anthracite ;
- épaulière d'acier frappée de l'étoile ;
- sangles de cuir brun ;
- gemme d'Aether bleue ;
- épée.

**Règle** : Ilya ne doit jamais lui ressembler. Pour Aren, donc :
- pas de bleu nuit ;
- pas de vert forêt ;
- pas de motifs dorés sur la cape ;
- pas d'arme à feu.

| Élément | Description |
|---|---|
| Tête | épis bruns désordonnés avec mèches claires ; yeux gris ; visage franc, mâchoire nette |
| Écharpe-capuche | anthracite ; capuche repliée en col ; longue traîne effilochée sur l'épaule droite ; doublure ocre visible au vent |
| Torse | gambison gris matelassé ; col de chemise en lin blanc ; plastron d'acier asymétrique côté cœur |
| Épaules et bras | épaulière d'acier à l'étoile de Val'Serra sur le bras d'épée, avec brassard ; bras gauche en cuir (brassard lacé) |
| Ceinture | harnais en diagonale ; ceinture à deux sacoches ; **boucle sertie d'une gemme d'Aether cyan** (élément de lumière) |
| Jambes | pantalon ardoise ample, bouffant aux genoux ; genouillères d'acier ; bottes hautes de cuir |
| Arme | « lame de Val'Serra » : épée à une main et demie, garde en branches d'étoile, poignée gainée de cuir ocre ; gorge de la lame parcourue d'Aether quand il utilise une compétence |
| Palette | 24 teintes au plus en sprite (fiche) |

## 4. Livrables du pilote (identiques pour les deux méthodes)

1. **Sprites** à environ **64 px de haut**, comme la référence V09B.5 du projet Godot. Une même apparence en exploration et en combat.
   - attente : 8 images, de face, de profil et de dos ;
   - marche : 8 images, mêmes 3 vues ;
   - attaque : 6 images de profil ;
   - coup reçu : 3 images.
2. **Dialogue façon Epic Seven** : personnage en pied.
   - 2 poses : repos main sur la garde, et épée tirée ;
   - 3 expressions : neutre, déterminé, surpris.
3. **Intégration** dans le laboratoire Unreal :
   - exploration et combat ;
   - une scène de dialogue minimale avec 2 personnages, l'un assombri ;
   - captures par le pilote automatique.

## 5. Les deux méthodes à comparer

| | Méthode A : 2D | Méthode B : 3D animée |
|---|---|---|
| Sprites | illustration de référence, puis pixel art dessiné à partir d'elle | modèle 3D animé, rendu orthographique, réduction de palette, contour, puis retouche |
| Dialogue | illustrations peintes, une par pose et par expression | rendus « toon » haute résolution **du même modèle** (poses, expressions faciales), éventuellement repeints |
| Outils gratuits | Krita (installé), LibreSprite, Pixelorama | **VRoid Studio** (personnage anime avec expressions, usage commercial autorisé), plugin **VRM4U** pour Unreal (MIT), animations Mixamo ou Quaternius (CC0) |
| Qui | le créateur ou un artiste ; Claude prépare la grille, la palette et l'intégration | Claude pour le rendu, les sprites et l'intégration ; modèle VRoid construit d'après la fiche par le créateur, ou par Claude via Computer Use (plus lent) |
| Atout | caractère « dessiné », qualité FF ou Granblue possible | cohérence automatique ; variantes peu coûteuses ; dialogues et sprites issus d'une seule source |
| Risque | coût de chaque image ; cohérence entre vues | aspect « 3D pixellisée » sans retouche ; visage VRoid reconnaissable si on ne le personnalise pas |

Critères de comparaison, mesurés sur le même lot :
- temps humain par étape ;
- fidélité à la fiche ;
- cohérence entre vues et animations ;
- lisibilité en jeu (captures réelles) ;
- qualité des dialogues face aux références ;
- coût d'une variante (couleur, tenue) ;
- licences.

Si de l'IA générative est utilisée pour des images livrées, Steam impose une **déclaration publique** sur la page du jeu.

## 6. Ce qu'il faut pour lancer le pilote

1. **Validation de cette fiche** par le créateur (design et palette).
2. Méthode B :
   - installer **VRoid Studio**, gratuit sur Steam ;
   - télécharger **VRM4U**, à placer dans le dossier `Plugins/`, non versionné ;
   - un compte Adobe si l'on prend les animations Mixamo (les animations Quaternius, en CC0, n'en demandent pas).
3. Méthode A : choisir qui dessine l'illustration de référence et les sprites.

## 7. Bilan de la voie VRoid (3 décembre 2026) : arrêtée pour Aren

**Ce qui a été fait :**
- base d'Aren v2 montée dans VRoid Studio 2.17 : visage, yeux gris, cheveux bruns, tunique à capuche retexturée en gambison anthracite, pantalon brun ample, bottes ;
- export en VRM 1.0, conservé hors du dépôt public dans `ArtSource/Characters/Aren/`.

**Constat :**
- **la ressemblance avec la référence est insuffisante.** Les vêtements fournis avec VRoid sont modernes : sans armure, le personnage se lit comme un garçon en sweat, pas comme un chevalier ;
- **aucune armure masculine légère, gratuite et utilisable commercialement** n'a été trouvée pour VRoid :
  - « Trinity » (Fox Corp, téléchargée) est une armure-léotard féminine, avec jupe et talons ;
  - « Testament » (même créateur, 930 JPY) est une armure dorée très ornée, loin de l'armure légère visée, et sa version gratuite porte un filigrane ;
- les vêtements VRoid épousent le corps : sans pièces 3D, pas de silhouette de plaques (épaulières saillantes), qui est pourtant ce qui reste lisible à 64 px ;
- les rendus VRoid ne peuvent pas égaler les illustrations de dialogue visées (Final Fantasy Resonance, Epic Seven).

**Décision :** on n'investit pas davantage dans VRoid pour Aren. La base reste disponible (proportions, PNJ éventuels).

## 8. Nouvelle voie (3 décembre 2026) : génération 2D, puis pixelisation

- **Référence prioritaire** pour le design, le combat et les décors : **Final Fantasy Resonance** (créateur, 3 décembre 2026).
- Les sources d'Aren v2 sont générées dans une conversation disposant d'un outil d'images, à partir du brief [BRIEF_GENERATION_AREN_V2.md](BRIEF_GENERATION_AREN_V2.md) :
  illustration maîtresse, fiche de rotation, dialogues, planches de sprites.
- Le laboratoire Unreal prend en charge la pixelisation, l'intégration et le système de dialogue.

## 9. Lot 1 validé : illustration maîtresse (3 décembre 2026)

- **Retenue : l'illustration générée par ChatGPT.** Celle de Gemini est écartée : une seule épaulière, étoile du mauvais côté, plastron sommaire, rendu plus simple.
- **Écarts acceptés par le créateur**, qui deviennent la référence :
  - **écharpe ocre** courte autour du cou, sur la capuche, avec de fins liserés ocre à l'ourlet de la tunique : c'est la signature chaude d'Aren, lisible même en pixel art ;
  - tunique matelassée un peu plus sombre et plus chaude que l'anthracite prévu ;
  - seconde gemme d'Aether cyan sur le pommeau de l'épée.
- **Règle** : tous les lots suivants se font dans **la même conversation ChatGPT**, avec cette illustration jointe. On ne mélange pas les générateurs, car leurs styles diffèrent.
- Fichier local, non publié : `ArtSource/Characters/Aren/v2/lot1_illustration/`. La copie actuelle est le WebP compressé du chat ; y déposer le **PNG original** téléchargé depuis ChatGPT.
- Brief mis à jour : écharpe, liserés et gemme du pommeau ajoutés au message 0.

## 10. Lot 2 validé : fiche de rotation (3 décembre 2026)

- Face, profil droit et dos, à la même échelle et sur la même ligne de sol.
- Validée **après une retouche ciblée** : l'écharpe ocre et la gemme du pommeau, absentes de la première version, ont été ajoutées.
- Contrôles réussis dans les trois vues :
  - épaulière à l'étoile sur l'épaule droite ;
  - épée au fourreau sur la hanche gauche ;
  - gemme cyan sur la boucle et le pommeau ;
  - écharpe et liserés ocre ;
  - aucun bleu.
- Fichier local, non publié : `ArtSource/Characters/Aren/v2/lot2_rotation/`. Copie WebP du chat ; y déposer le PNG original.
- Leçon : ChatGPT peut perdre un détail validé (ici l'écharpe) d'un lot à l'autre. Toujours vérifier la liste de contrôle avant de valider.

## 11. Lot 3 : planche d'expressions (référence, pas un livrable)

- ChatGPT a produit **une planche de 6 bustes**, avec titre, cadre et étiquettes de texte, au lieu d'images séparées en pied sur fond transparent.
- **Retenue comme référence de visages** : identité constante (cheveux, yeux gris, écharpe ocre, épaulière à l'étoile du bon côté, gemme cyan) et expressions lisibles :
  neutre, sourire, déterminé, surpris, colère, triste/inquiet. « Douleur » manque.
- **Inutilisable telle quelle pour les dialogues** :
  - texte incrusté ;
  - cadrage en buste ;
  - environ 480 px par visage, trop petit pour un affichage en 1080p sans flou ;
  - fond blanc ;
  - signes de bande dessinée autour de « surpris ».
- Suite : une image par expression, en pied, fond transparent, en joignant cette planche comme référence de visage.
- Fichier local, non publié : `ArtSource/Characters/Aren/v2/lot3_dialogues/`.

## 12. Lot 3 validé : pose « repos », sept expressions (3 décembre 2026)

- Une image par expression, en pied, avec pose, cadrage et échelle identiques. Le changement d'expression dans un dialogue ne fait donc pas sauter le personnage.
- Expressions : neutre, sourire, déterminé, surpris, colère, triste, douleur.
- « Triste » et « colère » ont été **refaits par retouche ciblée** : yeux bruns ou ambre et cheveux trop roux dans la première version. Les cheveux restent légèrement plus cuivrés que sur « neutre » : écart jugé acceptable, à revoir à l'affichage dans Unreal.
- La goutte de sueur de « douleur » est conservée : discrète.
- PNG originaux de ChatGPT en 1024×1536 RGBA, **fond réellement transparent** (vérifié hors moteur : coins alpha 0, environ 68 % de pixels transparents). Aucun détourage n'est nécessaire.
- Fichiers locaux, non publiés : `ArtSource/Characters/Aren/v2/lot3_dialogues/Aren_repos_<expression>.png`. Au moment de la validation, `triste` n'était pas encore dans le dossier.
- Leçon : une retouche « change seulement l'expression » peut aussi décaler les couleurs. Comparer chaque image à « neutre » avant de valider.
- Suite : pose « combat » (image 3b) avec les mêmes expressions, puis intégration au système de dialogue dans Unreal.
## 13. Lot 4 : marche de profil, premier essai dans Unreal (3 décembre 2026)

- Planche ChatGPT validée après deux retouches : enchaînement en 8 images, jambe et bras de l'arrière-plan plus sombres, fond transparent. Fichier local : `lot4_exploration/Aren_marche_profile.png`.
- Pixelisation par `Tools/pixelise/pixelise_sheet.py` en deux tailles (sorties locales dans `lot4_exploration/pixel/`, avec aperçus PNG et GIF) :
  - **48 px**, personnage de 44 px, pixels de 4 cm (grain actuel des sprites) ;
  - **64 px**, personnage de 58 px, pixels de 3 cm (proche du grain du décor, 3,1 cm par texel).
- Import hors dépôt public dans `/Game/ArtLocal/Aren`, puis jeu réel avec `-VSHeroSheet` et le mode `sprite` du pilote automatique dans `L_Exploration`. **Vérifié dans Unreal** (captures réelles, PASS) : animation jouée, pieds ancrés, miroir vers la gauche correct, 8/8 tests toujours verts.
- Constats sur les captures :
  - **64 px se lit un peu mieux** : étoile de l'épaulière et visage discernables, grain proche de celui du décor ;
  - **lisibilité insuffisante dans les deux tailles** : sous la lumière chaude du village, le brun, l'ocre et les cheveux roux se fondent dans les pavés. L'ancien héros d'essai, avec sa cape turquoise, ressort nettement mieux ;
  - le contour sombre extérieur se perd en partie à la réduction ;
  - léger flou de traînée sur les pieds pendant la marche (anti-crénelage temporel), aussi visible sur l'ancien héros.
- Limites de l'essai : seule la marche de profil existe ; marcher vers le haut ou le bas montre aussi le profil, et l'attente est une image fixe.
## 14. Lot 4 : essai dans un décor dense (village du pack Fab, 3 décembre 2026)

- Le décor de `L_Exploration` n'est pas représentatif de la qualité visée (FF Resonance, Octopath Traveler 2). Essai refait dans `L_VillageTest` (Advanced Village Pack, local), avec trois passages comparés : ancien héros d'essai, Aren 64 px, Aren 64 px avec contour. **Vérifié dans Unreal** (captures réelles, PASS).
- Nouvelle option `--outline 0.3` de `pixelise_sheet.py` : contour extérieur de 1 px, couleur des pixels voisins assombrie (contour sélectif, pas noir uniforme).
- Constats :
  - Aren se lit mieux sur l'herbe et les dalles grises que sur les pavés bruns de `L_Exploration` ;
  - **le contour améliore nettement la silhouette**, surtout sur l'herbe et à côté des toits : retenu par défaut (`T_Aren_Walk_64_Contour`) ;
  - les deux problèmes restants viennent de la scène, pas d'Aren :
    - **occultation** : maisons et charrettes cachent le héros, entièrement sur une partie de la marche vers la droite. Dans un décor dense, il faut estomper les objets qui le masquent, ou afficher sa silhouette à travers ;
    - **dominante jaune et surexposition** de l'éclairage de cette copie de niveau : l'étalonnage reste à régler.
- Choix proposé : sprites en **64 px, pixels de 3 cm, avec contour**. Validation finale quand un décor au niveau visé existera.
## 15. Contour allégé et héros caché par le décor (3 décembre 2026)

- Contour ramené de 0,3 à **0,55** (`--outline 0.55`, planche `T_Aren_Walk_64_ContourLeger`) : la silhouette reste détachée, avec un bord moins noir.
- **Fantôme d'occultation** (`OcclusionGhost` du héros, matériau `M_VSSpriteXRay`) : double translucide du sprite, teinte froide et atténuée, dessiné sans test de profondeur, mais seulement là où le décor est plus proche de la caméra que le héros. Il ne touche à aucun matériau du décor, et fonctionne donc avec n'importe quel pack. Désactivable avec `-VSNoOcclusionGhost`.
- **Vérifié dans Unreal** (village du pack Fab, avec et sans fantôme) :
  - à découvert, rien ne change ;
  - derrière un toit ou une charrette, Aren reste visible en bleu-gris translucide.

  Non-régression : 8/8 tests, validation 144/144, démo complète avec combat PASS.
- Ce n'est qu'un filet de sécurité. Les cartes du jeu seront conçues pour limiter les occultations dès la conception : axes de circulation dégagés face à la caméra, bâtiments hauts au fond, pas de toit entre la caméra et un passage. `L_VillageTest` n'est qu'un banc d'essai.
## 16. Validé par le créateur : format des sprites et attente de profil (3 décembre 2026)

**Validé comme base de travail :**
- sprites de personnages en **64 px**, pixels de **3 cm** (personnage de 57 px) ;
- **contour sélectif 0,55** ;
- **fantôme d'occultation** comme filet de sécurité, avec des cartes conçues pour limiter les occultations ;
- marche de profil en 8 images.

**Attente de profil**, ajoutée le même jour :
- une seule image ChatGPT (`lot4_exploration/Aren_attente_profile.png`), pixelisée avec la **palette de la marche** (`--palette-from`) et à la même hauteur ;
- respiration de 4 images générée par l'outil (`--breath 0,0,1,1`) : le buste descend d'1 pixel au-dessus de la mi-hauteur, les pieds restent immobiles ;
- planche composée `T_Aren_Hero_64` (`compose_sheet.py`) : rangée 0 = marche, rangée 1 = attente.

**Vérifié dans Unreal**, dans le village du pack Fab :
- l'attente défile (images 8 à 11 de la planche) ;
- même échelle que la marche ;
- le fantôme fonctionne aussi à l'arrêt.

Non-régression : 8/8 tests, démo complète PASS.

**Reste ouvert :**
- ~~vues de face et de dos (marche et attente)~~ : faites, voir § 17 ;
- confirmation dans un décor au niveau visé.

## 17. Vues de face et de dos (3 décembre 2026)

**Sources ChatGPT, validées par le créateur** (dans `lot4_exploration/`) :
- `Aren_marche_face.png` : troisième essai. Les deux premiers inversaient les jambes d'une image à l'autre ; corrigé en précisant de quel côté de l'image est la jambe claire (images 1-4 à droite, 5-8 à gauche) ;
- `Aren_marche_dos.png` : bon du premier coup avec cette consigne ;
- `Aren_attente_face.png` et `Aren_attente_dos.png` : une image chacune, respiration générée par l'outil.

Contrôles **vérifiés hors moteur** avant intégration :
- fond vraiment transparent (77 à 80 %) ;
- tête dans l'axe à 1 px près ;
- alternance des jambes mesurée par la luminosité de part et d'autre de l'axe ;
- étoile sur l'épaulière à gauche de l'image de face, à droite de dos ; épée en miroir ;
- à 64 px, mêmes proportions que le profil (57 px de haut, même largeur à 1 px près).

**Planche** `T_Aren_Hero_64` (8 × 6 cellules de 64 px, même palette que la marche de profil, contour 0,55) :

| Rangée | Contenu | Images de planche |
|---|---|---|
| 0 | marche de profil | 0-7 |
| 1 | attente de profil | 8-11 |
| 2 | marche de face | 16-23 |
| 3 | attente de face | 24-27 |
| 4 | marche de dos | 32-39 |
| 5 | attente de dos | 40-43 |

`ApplyHeroSheetOverride` associe `walk_down`, `idle_down`, `walk_up` et `idle_up` aux rangées 2 à 5 quand la planche en a six ; la gauche reste le miroir du profil.

**Vérifié dans Unreal** (village du pack Fab, pilote automatique en mode sprite, PASS) :
- le rapport note l'animation jouée et l'image de planche : marche de face 19, attente de face 26, marche de dos 35, attente de dos 42 ;
- sur les captures, Aren est vu de face en descendant et de dos en montant, à la même échelle que le profil ;
- le fantôme d'occultation fonctionne aussi de face (derrière un poteau).

Non-régression : 8/8 tests, démo complète avec combat PASS.

**Reste ouvert :**
- confirmation dans un décor au niveau visé ;
- teinte jaune et surexposition du village d'essai (réglage de la scène, pas d'Aren) ;
- lot 5 : sprites de combat.

## 18. Aren devient le héros par défaut (3 décembre 2026)

À la demande du créateur, l'ancienne héroïne provisoire est **supprimée** (générateur `gen_hero.py`, planche `T_Hero_Sheet`). Aren la remplace partout, sans option de ligne de commande :
- en exploration : profil, face et dos, marche et attente ;
- dans le combat de démonstration, gardé comme base du lot 5 : Aren y joue son attente de profil (et sa marche pour les déplacements) en attendant ses poses de combat. Il fait face au Ronceux et son nom s'affiche.

Le combat sort des essais de routine : `AutoPlay.bat` joue l'essai d'Aren dans le village, `AutoPlay.bat demo` la démo complète.

**Vérifié dans Unreal** : essai d'Aren dans le village PASS (attente de face, image 26 ; marche de dos, image 35) ; démo complète avec combat PASS, captures du combat regardées ; 8/8 tests ; validation 140/140.

## 19. Essai d'un bord plus fin (3 décembre 2026)

Remarque du créateur : la bordure noire est trop épaisse. **Vérifié hors moteur** : le bord de la planche faisait 2 px presque noirs (luminance moyenne 7 puis 17 sur 255), parce que le contour ajouté (`--outline 0.55`) assombrit les pixels voisins, qui sont déjà le trait noir de l'illustration. Le « contour sélectif » ne pouvait donc pas être coloré.

Variantes (dossier local `pixel/essais_contour/`, toutes les rangées, même palette) :

| Variante | Réglage | Bord |
|---|---|---|
| A, actuelle | `--outline 0.55` | 2 px noirs |
| B | aucun contour ajouté | 1 px, trait noir de l'illustration |
| C | `--line-tint 0.45` (nouvelle option) | 1 px, trait du bord teinté par la couleur voisine |
| D | C + `--dark-share 0.5` | traits intérieurs amincis aussi : yeux et visage perdus, écartée |

La variante A régénérée est identique octet pour octet à la planche en jeu : le procédé est reproductible.

**Vérifié dans Unreal** (village, pilote automatique en mode sprite, PASS pour A, B et C ; comparaison `Saved/ValSerra/SpriteTest/Contour/comparaison_en_jeu.png`) :
- B divise l'épaisseur du noir par deux et garde un dessin net ;
- C est plus doux mais se fond davantage dans l'herbe ;
- sous la lanterne jaune du village, B et C perdent en lisibilité : la surexposition de la scène pèse plus que le contour. Choix à confirmer par le créateur, et à revoir une fois la scène étalonnée.

**Validé par le créateur : variante B.** La planche par défaut `T_Aren_Hero_64` est refaite sans contour ajouté (toutes les rangées, même palette ; la marche de profil devient `T_Aren_Walk_64_Trait`). La variante A reste dans `pixel/essais_contour/Actuel`. **Vérifié dans Unreal** : essai d'Aren dans le village PASS, bord de 1 px sur la capture. La lisibilité sous les lumières fortes sera revue après l'étalonnage de la scène.

## 20. Lot 5 : garde de combat et attaque à l'épée (3 décembre 2026)

**Sources ChatGPT** (`lot5_combat/`), générées avec le brief du lot 5 :
- `Aren_combat_garde.png` (5A) ;
- `Aren_combat_attaque.png` (5B).

Ce sont pour l'instant des copies des images du fil de discussion (WebP converti en PNG) : à remplacer par les PNG téléchargés depuis ChatGPT, puis relancer la pixelisation.

**Contrôles vérifiés hors moteur :**
- fond vraiment transparent (85 et 96 %) ;
- pied arrière planté au même endroit dans les six images de l'attaque, à 1 px près dans la source ;
- même échelle que l'exploration, grâce à l'image de référence.

**Outil corrigé grâce à ces planches :**
- ligne de sol propre à chaque rangée : ChatGPT avait placé la seconde rangée 8 px plus haut ;
- chaque image ne lit plus que son propre personnage : en cases de 96 px, elle attrapait ses voisines.

Les planches d'exploration se régénèrent à l'identique.

**Planche de combat** `T_Aren_Battle_96` (8 × 3 cases de 96 px, 3 cm par pixel, palette de l'exploration), locale :

| Rangée | Contenu | Images de planche |
|---|---|---|
| 0 | garde de combat, respiration générée | 0-3 |
| 1 | attaque à l'épée, 10 images/s, sans boucle | 8-13 |
| 2 | marche de profil, refaite en cases de 96 px, pour l'élan | 16-23 |

`ApplyHeroBattleSheet` la charge pour le héros du combat si elle a été importée. Sinon, le combat reprend la planche d'exploration. Coup reçu, parade, victoire et K.O. utilisent la garde en attendant la suite du lot 5.

**Vérifié dans Unreal** (démo complète PASS) :
- la frappe a été capturée toutes les 0,1 s, au ralenti pour la capture seulement : images de planche 8, 9, 10, 11, 12, 13 ;
- **la frappe (image 11) s'affiche exactement à l'impact (0,30 s)** ;
- l'épée touche le Ronceux ;
- les arcs de l'effet d'entaille (provisoires) couvrent en partie le saut entre l'armé et la frappe ;
- 8/8 tests ; essai d'Aren en exploration PASS.

**Point faible connu :** la frappe se lit comme une estocade vers l'avant et le bas. Aucune image intermédiaire entre l'épée armée au-dessus de la tête et la frappe.

**Validé par le créateur** (3 décembre 2026) : garde et attaque gardées telles quelles, sans image intermédiaire. Reste du lot 5 : coup reçu (5C), parade (5D), victoire (5E), K.O. (5F).

## 21. Lot 5, suite : coup reçu, parade, victoire, K.O. et attaque v2 (3 décembre 2026)

**Sources** (`lot5_combat/`, copies des images du fil, comme au § 20) :
- `Aren_combat_attaque_v2.png` : grille 4 × 2 avec référence ;
- `Aren_combat_attaque_v3.png` : écartée, sans image entre l'armé et la frappe ;
- `Aren_combat_coup.png`, `_parade.png`, `_victoire.png`, `_ko.png` : une seule rangée, sans grille 4 × 2 ni image de référence debout.

**Échelle sans image de référence** (vérifié hors moteur) :
- la pose poings serrés mesure 0,916 fois la hauteur debout (mesuré sur l'attaque v2), soit 52,2 px ;
- le recul du K.O. est calé sur celui du coup reçu ;
- largeur de tête égale à 1 px près sur toutes les planches.

**Outil :** ancrage par les pieds (`--anchor feet --feet-x 45.5`). L'ancrage par la tête coupait la seconde image de la parade.

**Écarts au brief** (ChatGPT n'a pas suivi le texte) :
- coup reçu, victoire et K.O. sont dessinés **épée au fourreau, poings serrés** ;
- au combat, Aren a l'épée en main : **l'épée disparaît pendant le coup reçu**, puis revient ;
- c'est acceptable pour la victoire et le K.O., à juger par le créateur.

**Planche de combat** `T_Aren_Battle_96` (8 × 8 cases de 96 px) :

| Rangée | Contenu | Images de planche | Animation |
|---|---|---|---|
| 0 | garde de combat | 0-3 | `idle_side` |
| 1 | attaque v1 (validée) | 8-13 | `attack_side`, 10 images/s |
| 2 | marche de profil | 16-23 | `walk_side`, `dash_side` |
| 3 | coup reçu (pose, recul, reprise) | 24-26 | `hurt_side` : 25-26, 6 images/s, tenu |
| 4 | parade (mise en garde, blocage) | 32-33 | `guard_side` : 6 images/s, tenu ; à l'impact, le blocage est gardé |
| 5 | victoire | 40-43 | `victory` : 3,5 images/s, tenu |
| 6 | K.O. | 48-50 | `ko` : 4 images/s, tenu |
| 7 | attaque v2 (essai) | 56-61 | `attack_side` avec `-VSHeroAttack=v2`, 14 images/s |

**Vérifié dans Unreal** (deux démos complètes PASS, 8/8 tests) :
- attaque v1 : images 8 à 13, la frappe (11) à 0,30 s ;
- attaque v2 : images 56 à 61, la lame horizontale (60) à 0,30 s ;
- victoire : images 40, 41, 42, 43 ;
- K.O. (défaite forcée) : images 48, 49, 50 ;
- parade : blocage tenu après l'impact ;
- coup reçu : reprise visible après l'impact, épée absente.

Captures : `Saved/ValSerra/SpriteTest/Lot5/jeu_montage.png`, avec les dossiers `jeu_v1` et `jeu_v2_ko`.

**Décidé par le créateur** (3 décembre 2026) : **l'attaque v1 est gardée.** La v2 reste dans la planche, pour essai seulement (`-VSHeroAttack=v2`).

**Reste à décider :** coup reçu à refaire épée en main, ou à garder.

**Visage peu lisible en combat** (remarque du créateur, 3 décembre 2026) :
- **Vérifié hors moteur :**
  - le visage ne fait que 4 × 3 pixels de peau ;
  - l'iris mesure environ 5 pixels dans l'illustration, contre 8 pixels source par pixel de sprite. La réduction le change en un pixel gris, et aucun réglage de l'outil ne peut le garder ;
  - une passe automatique ne trouve pas l'œil dans la source.
- **Vérifié dans Unreal :** sans anticrénelage ni profondeur de champ, l'image n'est que très légèrement plus nette. Le rendu n'est donc pas en cause.
- **Pistes :**
  - mise en scène de la victoire : rapprochement de la caméra et portrait du lot 3 ;
  - retouche à la main des yeux, image par image.

Captures : `Saved/ValSerra/SpriteTest/Visage/`.

## 22. Victoire : gros plan et portrait (3 décembre 2026)

Choix du créateur : gros plan et portrait, plutôt que la retouche des yeux.

**Déroulé :**
- **0 à 0,9 s :** la caméra se rapproche d'Aren (champ de vision × 0,55) et le place aux 70 % de la largeur de l'écran ;
- **même temps :** Aren joue sa victoire à 2,5 images/s ; le cri (poing levé) tombe entre 0,8 et 1,2 s, gros plan en place ;
- **dès 1,3 s :** le portrait « sourire » du lot 3 glisse depuis la gauche, coupé au ras d'une boîte de dialogue ;
- **ensuite :** le nom, puis la réplique lettre à lettre ; les panneaux du combat sont masqués.

**Réglages :** `AVSBattleDirector`, catégorie « Battle|Victory ». La réplique « Et voilà ! On peut reprendre la route. » est **provisoire**. La défaite est inchangée. Sans la texture locale, il ne reste que le gros plan.

**Vérifié dans Unreal :**
- démo complète PASS et combat seul PASS ; 8/8 tests ;
- captures à 0,1 ; 0,5 ; 1,0 ; 1,45 et 2,9 s : images de planche 40, 41, 42, 43, puis 43 tenue ;
- portrait chargé, coupé net, réplique entière ;
- texte lisible en 1600 × 900. Les polices sont celles du moteur, provisoires.

Captures : `Saved/ValSerra/SpriteTest/Visage/victoire_portrait/`.

**Limites :**
- le portrait est une illustration éclairée en studio, posée sur une scène ensoleillée ;
- le sprite garde son visage de 4 × 3 pixels : c'est le portrait qui porte l'expression.

**Validé par le créateur** (3 décembre 2026) : le système du portrait. Il demande en plus un visage lisible en combat, et une victoire plus rapide (§ 23).

## 23. Visage lisible et victoire plus vive (3 décembre 2026)

**Passe visage** (`Tools/pixelise/face_pass.py`, après la composition de la planche de combat). Elle fait ce que ferait un pixel artiste :
- la peau claire du visage est repérée dans le haut du personnage ;
- les pixels gris ou blancs de l'œil réduit redeviennent de la peau ;
- l'œil est redessiné 2 pixels derrière le bord avant du visage :
  - ouvert : trait sombre vertical de 1 × 2 px ;
  - fermé : trait horizontal de 2 × 1 px ;
  - bouche ouverte au cri : 1 px.

**Cases traitées** (`lot5_combat/pixel/T_Aren_Battle_96_visage.json`, local) :
- yeux ouverts : garde, attaque, marche, parade, début de victoire ;
- yeux fermés : coup reçu, cri et fin de victoire, début du K.O. ;
- non traités : K.O. au sol, attaque v2 (inutilisée).

**Victoire :**
- rythmée par répétition d'images, à 8 images/s : pose, poing levé, cri tenu 0,5 s, pose calme ;
- petit saut de 14 cm pendant le cri ;
- gros plan en 0,6 s (au lieu de 0,9) ; portrait à 1,0 s (au lieu de 1,3).

**Vérifié dans Unreal :**
- démo complète PASS, 8/8 tests ;
- victoire : à 0,15 s, poing levé (image 41) ; à 0,4 s, cri (43) ; à 0,8 s, pose calme (46) ;
- œil visible en garde de combat ; yeux fermés et bouche au cri.

Comparaison : `Saved/ValSerra/SpriteTest/Visage/jeu_avant_apres.png`.

**Pas encore fait :** les sprites d'exploration (`T_Aren_Hero_64`) n'ont pas reçu la passe visage.

## 24. Victoire : 8 images intermédiaires (3 décembre 2026)

Nouvelle planche de victoire en 8 images (`lot5_combat/Aren_combat_victoire_v2.png`, local) : de la garde au poing levé, cri, puis clin d'œil et retour au calme.

**Pixelisation :**
- même réglage que la première victoire (`--ref-frame 1 --height 52.2 --anchor feet --feet-x 45.5`, palette de la marche) ;
- nouvelle option `--keep-warm` : un pixel clair et chaud (peau) ne peut prendre qu'une couleur chaude de la palette. Sans elle, la peau de cette source (≈ fcdac2) tombait sur un gris (dfd9d9) et le visage devenait terne.

**Rythme :** séquence 0, 1, 2, 3, 4, 5, 4, 5, 6, 6, 7 à 10 images/s (1,1 s). Le poing tenu oscille une fois ; la pose calme est tenue. La séquence déborde sur la rangée 6 ; le K.O. y occupe les colonnes 3 à 5.

**Mise en scène :** saut à 0,38 s pendant 0,3 s (cri), portrait à 1,1 s.

**Passe visage :**
- yeux ouverts au début ;
- yeux ouverts et bouche au poing levé ;
- yeux fermés et bouche au cri ;
- clin d'œil et pose calme les yeux fermés.

**Vérifié dans Unreal :**
- 8/8 tests ; démo complète PASS ;
- images affichées : 41 à 0,15 s, 44 à 0,45 s, 48 à 0,85 s, 50 à 1,25 s et à 2,7 s ;
- défaite forcée (`-VSBattleHeroHP=1`) : K.O. 51, 52, 53 puis tenu, PASS ;
- peau chaude et visage lisible sur les captures.

Captures : `Saved/ValSerra/SpriteTest/Visage/victoire_v2_jeu.png` et `victoire_v2/`.

**À noter :** la source est une copie compressée (webp) de l'image envoyée dans la conversation. L'original PNG de ChatGPT donnerait des couleurs un peu plus franches.

## 25. Coup reçu en 8 images, épée en main (4 décembre 2026)

Nouvelle planche (`lot5_combat/Aren_combat_coup_v2.png`, local), 4 × 2 images :
- pose de départ ;
- choc, bouche ouverte ;
- yeux fermés ;
- tête rejetée ;
- reprise, les dents serrées ;
- regard relevé.

Elle remplace l'ancien coup reçu (5C), où l'épée était au fourreau.

**Pixelisation :** comme la victoire (`--ref-frame 1 --height 52.2 --anchor feet --feet-x 45.5 --keep-warm`, palette de la marche).

**Rythme :** 1, 2, 3, 3, 4, 5, 6, 7 à 10 images/s, soit 0,8 s, le temps que l'ennemi frappe puis revienne. La pose de départ n'est pas jouée ; la tête rejetée est tenue deux images.

**Passe visage :**
- bouche ouverte au choc ;
- yeux fermés et bouche pendant le recul ;
- yeux fermés pendant la reprise ;
- yeux ouverts au regard relevé.

**Vérifié dans Unreal :**
- 8/8 tests ; démo complète PASS ;
- images affichées : 25 à 0,1 s après l'impact, 26 à 0,2 s, 27 à 0,3 s, 28 à 0,45 s, 30 à 0,65 s ;
- parade inchangée : image 33 tenue.

Captures : `Saved/ValSerra/SpriteTest/CoupRecu/coup_v2_jeu.png`.

**À juger :** dans la garde, l'épée est levée à deux mains. Dans ce coup reçu, elle est basse, dans une seule main. Au début, l'éclair de l'impact masque le changement ; à la fin, le retour à la garde fait sauter l'épée d'une position à l'autre. Il est aussi un peu plus étroit que la garde (pose plus de profil).

## 26. Garde à la grande épée (5 décembre 2026)

Planche pixel 6B (`lot6_grande_epee/Aren_ge_garde.png`, local), demandée avec l'ancienne planche de garde jointe : cette fois, ChatGPT a bien rendu une planche de sprites et non une illustration.

**Pixelisation :** `--grid 4x2 --height 57 --drop-ref --breath 0,0,1,1 --keep-warm`, palette de la marche. Résultat : `pixel/T_Aren_GE_Stance_96`, 4 images de respiration. Aren y a la même taille que dans l'ancienne garde ; l'ensemble tient dans la case (x de 18 à 75, y de 43 à 92).

**Planche d'essai :** `T_Aren_BattleGE_96`, la planche de combat actuelle dont seule la rangée 0 (garde) est remplacée, passe visage comprise (œil en x = 45, y = 55). Importée dans `/Game/ArtLocal/Aren` à côté de la planche validée, qui reste celle du jeu.

**Option d'essai :** `-VSHeroBattleSheet=/Game/ArtLocal/...` remplace la planche de combat du héros le temps d'une partie (`VSSpriteLibrary.cpp`) ; un chemin introuvable est signalé dans le journal et la planche normale est gardée.

**Vérifié dans Unreal :** combat seul (`AutoPlay.bat /Game/ValSerra/Maps/L_Battle full`) PASS ; le journal confirme la planche d'essai. Sur la capture `battle_02_command_turn1.png`, la garde se lit bien : silhouette accroupie, lame large et claire devant lui, nette sur le chemin.

**À corriger :** l'épée est à l'envers (remarque du créateur) : le dos de laiton est en dessous et le tranchant regarde vers le haut, contrairement à l'illustration 6A ; le canal cyan a disparu. Retouche demandée (`BRIEF_GENERATION_AREN_V2.md`, 6B) ; le texte commun des planches suivantes précise désormais l'orientation du tranchant.

**Limite :** les autres animations (attaque, coup reçu, parade, victoire, K.O.) tiennent encore l'épée longue. Passer de la garde à l'attaque fait donc changer d'arme. La planche d'essai ne devient celle du jeu qu'une fois les lots 6C à 6G reçus.

## 27. Garde retouchée et attaque à la grande épée (5 décembre 2026)

Deux planches pixel reçues (locales, `lot6_grande_epee/`) :
- **garde 6B retouchée** : l'épée était à l'envers (dos de laiton en dessous). Maintenant, dos en haut, tranchant vers le sol, canal cyan visible ;
- **attaque 6C** : garde, lame levée, armé au-dessus de la tête, lame horizontale, bras tendus, lame relevée, retour.

**Ancrage par le pied arrière.** En garde basse, la pointe de la grande épée touche le sol. L'ancrage par le milieu des pieds la prenait pour un pied et décalait le personnage. Nouvelle option `--anchor back` de `pixelise_sheet.py` : talon du pied arrière (pixel le plus à gauche de la bande des pieds), placé par `--feet-x` à une colonne fixe. Ici `--feet-x 28` : le talon reste en colonne 28 dans toutes les images, et la lame tendue tient dans la case (au plus colonne 92).

```
pixelise_sheet.py Aren_ge_attaque.png --frames 8 --cell 96 --height 57 --ref-frame 1 --drop-ref --anchor back --feet-x 28 --keep-warm --palette-from ../lot4_exploration/pixel/T_Aren_Walk_64_Trait.json --out pixel --name T_Aren_GE_Attack_96
```

Même commande pour la garde, avec `--frames 2 --breath 0,0,1,1`.

**Planche d'essai `T_Aren_BattleGE_96`** :

| Rangée | Contenu |
|---|---|
| 0 | garde retouchée, 4 images de respiration |
| 1 | attaque : les 6 images après la garde |
| 2 à 7 | inchangées (épée longue) |

- L'animation `attack_side` (6 images à 10 images/s) n'a pas changé : la frappe tombe sur les bras tendus, à 0,30 s, comme l'attaque v1.
- Passe visage : `pixel/T_Aren_BattleGE_96_visage.json`. L'image armée au-dessus de la tête est ignorée (`skip`), parce que la poignée y passait pour le visage.

**Vérifié dans Unreal** (`AutoPlay.bat /Game/ValSerra/Maps/L_Battle full` avec `-VSHeroBattleSheet=/Game/ArtLocal/Aren/T_Aren_BattleGE_96`) :
- PASS ;
- images 8 à 13 aux instants prévus, l'image 11 (bras tendus) à 0,30 s ;
- captures `battle_03_strike_*`, montage `Saved/ValSerra/SpriteTest/ge_attaque_jeu.png`.

Lecture : l'armé est net et la lame reste dans la case. La frappe ressemble plus à un estoc horizontal qu'à un coup de haut en bas ; une retouche est proposée dans le brief, au choix du créateur.

## 28. Attaque verticale à la grande épée (5 décembre 2026)

**Décidé par le créateur :** l'attaque à la grande épée doit être un coup vertical, qui montre le poids de l'arme. La première attaque, plutôt un estoc, est gardée sous le nom `Aren_ge_attaque_v1.png`.

**Planche 6C v2 reçue** (`lot6_grande_epee/Aren_ge_attaque.png`, local). Images :
- 2 : garde ;
- 3 : lame levée devant lui ;
- 4 : armé, mains au-dessus de la tête ;
- 5 : lame à la verticale, bras tendus vers le haut ;
- 6 : lame à 45° ;
- 7 : impact, pointe au sol ;
- 8 : retour.

**Pixelisation :**
- Dans la planche source, la lame de l'image 6 déborde au-dessus de la tête de l'image 7. Leurs colonnes se chevauchent, et le repérage par bandes de colonnes fusionnait les deux personnages. `pixelise_sheet.py` se rabat maintenant sur les taches connexes de chaque rangée quand le compte n'y est pas.
- L'image de référence de cette planche est plus courte que celle de la garde (pommeau plus bas). Pour que le corps d'Aren ait la même taille dans la garde et dans l'attaque, on règle `--height 58.4` (au lieu de 57) : la garde mesure alors 50 px de haut dans les deux planches.
- Le talon arrière est en colonne 26 dans les deux planches (`--feet-x 26`). La lame verticale monte jusqu'à la ligne 11 ; aucune image ne touche le bord de la case.

**Rythme :** l'animation `attack_side` n'a pas changé : 6 cases à 10 images/s, frappe à 0,30 s. La rangée 1 enchaîne les images 3, 5, 6, 7, 7, 8 :

| Instant | Image |
|---|---|
| 0 s | lame levée |
| 0,1 s | lame verticale |
| 0,2 s | lame à 45° |
| 0,3 s | impact, pointe au sol, **tenu 0,2 s** (case doublée) |
| 0,5 s | retour |

L'armé intermédiaire (image 4) est laissé de côté : il ressemble à l'image 3. Le temps d'arrêt sur l'impact est, pour l'instant, cette case doublée ; un vrai gel de l'image à l'impact (« hitstop ») viendra avec le combat à plusieurs.

**Passe visage :** les images où la poignée passe au-dessus de la tête (lame verticale, lame à 45°) sont ignorées : la poignée y passait pour le visage.

**Vérifié dans Unreal** (combat seul avec `-VSHeroBattleSheet=/Game/ArtLocal/Aren/T_Aren_BattleGE_96`) :
- PASS ;
- images 8 à 13 aux instants prévus, l'impact (image 11) à 0,30 s ;
- montage `Saved/ValSerra/SpriteTest/ge_attaque_v2_jeu.png`.

Le coup se lit nettement de haut en bas, la lame verticale reste dans le cadre, et l'éclair d'impact tombe sur la pointe au sol.

## 29. Coup reçu à la grande épée (5 décembre 2026)

**Planche 6D reçue** (`lot6_grande_epee/Aren_ge_coup.png`, local), 8 images :
- 1 : garde ;
- 2 : choc ;
- 3 : recul, dents serrées ;
- 4 : tête rejetée ;
- 5 : vacille ;
- 6 : reprise ;
- 7 : regard relevé ;
- 8 : garde.

L'épée reste à deux mains et basse, comme en garde : le saut d'épée signalé au § 25 disparaît.

**Ancrage revu.** Dans l'image 5, la pointe de l'épée descend plus bas que les pieds. L'ancrage par le talon prenait la pointe pour le pied, et la ligne de sol commune de la rangée faisait flotter les autres images. `--anchor back` mesure maintenant :
- le **sol de chaque image** : bas des pieds, pris sur les 40 % gauches du personnage ;
- le **talon** : pixel le plus à gauche de la bande des pieds, au-dessus de ce sol.

La pointe peut ainsi dépasser de 1 à 3 px sous la ligne de sol, comme sur le dessin. La garde et l'attaque ont été repixelisées de la même façon (talon en colonne 26, pieds sur la ligne 92).

**Échelle :** l'image 1 (garde) sert de référence, à 50,4 px de haut, la taille de la garde 6B.

**Rythme :** inchangé, images 2, 3, 4, 4, 5, 6, 7, 8 à 10 images/s (comme le § 25). La passe visage garde le même réglage par case.

**Vérifié dans Unreal** (combat seul, `-VSHeroBattleSheet=/Game/ArtLocal/Aren/T_Aren_BattleGE_96`) :
- PASS ;
- images 25, 26, 27, 28 et 30 à +0,1 / 0,2 / 0,3 / 0,45 / 0,65 s après l'impact ;
- montage `Saved/ValSerra/SpriteTest/ge_coup_jeu.png`.

**Défaut visible en jeu :** l'épée de cette planche est environ un quart plus courte que celle de la garde. Une retouche est proposée dans le brief (6D).

## 30. Coup reçu v2 et parade à la grande épée (5 décembre 2026)

**Coup reçu 6D v2** (`Aren_ge_coup.png`) :
- la première retouche avait changé la pose (épée à une main) et a été écartée ;
- la demande refaite en entier, avec la garde jointe comme modèle, garde les deux mains sur la poignée et une épée presque aussi longue qu'en garde ;
- même pixelisation et même rythme qu'au § 29.

**Parade 6E** (`Aren_ge_parade.png`) :
- épée dressée à la verticale devant lui ;
- pixelisée à la même échelle (image 1 = garde, 50,4 px) ;
- rangée 4 : la parade, puis la même reculée d'un pixel (l'impact) ;
- passe visage ignorée sur ces deux cases, où la poignée passe devant la tête.

**Planche d'essai `T_Aren_BattleGE_96`** :

| Rangée | Contenu |
|---|---|
| 0 | garde, grande épée |
| 1 | attaque verticale, grande épée |
| 3 | coup reçu v2, grande épée |
| 4 | parade, grande épée |
| 2, 5, 6 | encore à l'épée longue : marche, victoire, K.O. |

**Vérifié dans Unreal** (combat seul avec `-VSHeroBattleSheet`) :
- PASS ;
- coup reçu : images 25 à 30 aux instants prévus ;
- parade : image 33 tenue ;
- montage `Saved/ValSerra/SpriteTest/ge_coup_parade_jeu.png`.

L'épée garde à peu près la même longueur de la garde au coup reçu, et la parade se lit nettement (dégâts réduits affichés).

**Note :** le pilote automatique vide `Saved/ValSerra/AutoPilot` à chaque passage. Copier les captures à garder avant d'en lancer un autre.

## 31. Bond vers l'ennemi en pose de garde (4 décembre 2026)

La planche de combat n'a pas de marche à la grande épée (rangée 2 : marche d'exploration, arme au fourreau ; l'arme disparaissait pendant l'approche). **Décision du créateur** : Aren **bondit** vers l'ennemi, puis revient, dans sa pose de garde, arme en main. Aucune planche 6H n'est donc nécessaire.

- `VSSpriteLibrary.cpp` : l'animation `dash_side` (avance et retour) affiche la garde (rangée 0, image 0).
- Le pilote automatique capture le bond (`battle_03_advance_turn1`) et le retour (`battle_03_return_turn1`).

**Vérifié dans Unreal** (combat seul, PASS) : journal « bond vers l'ennemi : anim=dash_side, image de planche 0 » ; captures `Saved/ValSerra/SpriteTest/Bond/`.

## 32. Passe visage des sprites d'exploration (4 décembre 2026)

Demandée par le créateur avec l'amélioration du rendu d'exploration. Avant, Aren n'avait **aucun œil** de face et un œil noyé de profil ; le visage d'Ilya de face était une tache claire.

`face_pass.py` gagne un mode `front` : deux yeux de 1 × 2 px, symétriques, sur la première rangée de peau d'au moins 4 pixels sous la frange (écart de 2 px pour un visage de 5 à 6 px). Les vues de profil gardent le mode `open`.

| Personnage | Réglage (`pixel/T_*_Hero_64_visage.json`) |
|---|---|
| Aren | rangées 0-1 `open`, 2-3 `front` ; peau `f5c8a1` |
| Ilya | rangées 0-1 `open`, 2-3 `front@0,-1` (yeux juste sous la frange) ; peau `fcd3ab` ; `"clean": false` : le nettoyage prenait ses cheveux blancs pour de l'œil réduit |

Les planches sans visage sont gardées en `T_*_Hero_64_sansvisage.png` ; `T_*_Hero_64.png` porte désormais les yeux. Vues de dos non touchées.

**Vérifié dans Unreal** (village d'essai, PASS) : yeux lisibles de face et de profil pour Aren, plus discrets pour Ilya ; montages `Saved/ValSerra/SpriteTest/visages_village_avant_apres.png` et `visages_final_zoom.png`.


## 33. Visage de la victoire (5 décembre 2026)

Demandé par le créateur. Les yeux fermés de la victoire étaient un trait plat de 2 px : à la pose finale, tenue plus de 2 s en gros plan, Aren semblait endormi. La bouche du cri, un seul pixel au bord du visage, se lisait comme une moustache.

`face_pass.py` gagne :
- l'œil fermé **joyeux** `happy` : petit arc « ^ » de 3 px ;
- la bouche `+shout` : cri sur deux pixels de haut ;
- la bouche `+smile` : un pixel de peau ombrée sous l'œil.

| Cases (rangées 5-6) | Avant | Après |
|---|---|---|
| cri, poing levé (5,4 à 5,7) | `closed+mouth` | `happy+shout` |
| clin d'œil (6,0 et 6,1) | `closed` | `happy+smile` |
| pose finale tenue (6,2) | `closed` | `open+smile` : regard ouvert et sourire, comme le portrait |

Appliqué aux deux planches de combat (`T_Aren_Battle_96`, `T_Aren_BattleGE_96`, réglages `*_visage.json`) ; anciennes planches et réglages gardés en `*_victoirev1*`. Choix entre trois variantes comparées en gros plan (`Saved/ValSerra/SpriteTest/victoire_visages_ilya.png`, A = avant, B = après).

**Vérifié dans Unreal** (combat à deux, PASS) : images 44 (cri), 48 (clin d'œil) et 50 (pose finale) avec le nouveau visage. La différence reste fine à cette taille : c'est le portrait qui porte l'expression. La victoire à la grande épée (6F) recevra la même passe.


## 34. Planches de combat haute définition, carte de combat du village (5 décembre 2026)

Demandé par le créateur : « les rendus des personnages en combat bien meilleurs », la grande épée en combat, la carte
de combat de la même qualité que l'exploration, le portrait de victoire sans l'épée longue, le visage écrasé d'Ilya,
et plus de fantôme d'un membre du groupe à travers l'autre.

**Cause des visages écrasés.** Les planches ChatGPT ont une grille de pixel d'environ 3 px source. Les cases de 96 px
(3 cm par pixel) n'en gardaient qu'un pixel sur deux : yeux réduits à un point, d'où la passe visage. À 192 px
(1,5 cm par pixel), la réduction suit à peu près la grille du dessin : les yeux, la bouche et les expressions dessinés
survivent tels quels, sans retouche.

**Planches** (`Tools/pixelise/build_battle_hd.py`, sources locales) : 8 × 8 cases de 192 px (1536 × 1536), pivot
(96, 189), palette commune de 40 couleurs par personnage (palette propre à chaque planche, k-moyennes sur l'ensemble,
second passage avec `--palette-from`). Le rythme est dans la planche (images répétées), lecture à cadence fixe.

| Rangée | Aren, `T_Aren_Battle_192` (lot 6) | Ilya, `T_Ilya_Battle_192` (lot 5) |
|---|---|---|
| 0 garde (respiration, 4) | 6B, `--drop-ref --breath 0,0,2,2` | 5C image 1 (la garde de 5B à 5F ; 5A la dessine plus serrée) |
| 1 attaque (impact à la 4e case, 0,30 s à 10 images/s) | 6C v2 : 1, 3, 4, 5, 5, 6 | tir 5B : 1, 2, 2, 3, 3, 4, 5, 6 |
| 2 coup reçu (8) | 6D v2 : 1, 2, 3, 3, 4, 5, 6, 7 | 5C : idem |
| 3 parade (2) | 6E image 1, puis la même reculée de 2 px | 5D : 1, 2 |
| 4 victoire | **remplaçant** : garde, puis debout épée dans le dos (6B image 1) | **remplaçant** : garde, puis debout pistolet rangé (5A image 1) |
| 5 K.O. | **remplaçant** : coup reçu 1, 3, 4 | 5F : 1, 2, 3 |

Échelles : celles des planches de 96 px multipliées par 2 (Aren 114 px debout, 116,8 pour l'attaque dont la garde de
référence est plus courte, 100,8 pour le coup reçu et la parade ; Ilya 104). Aren : `--anchor back --feet-x 52` ;
Ilya : `--anchor feet --feet-x 80` ; les deux `--keep-warm`.

Dans le jeu : `VSSpriteLibrary::ConfigureBattleSheetHD` (table commune), `ApplyHeroBattleSheet` préfère
`T_Aren_Battle_192` puis retombe sur `T_Aren_Battle_96` ; `ApplyCompanionBattleSheet` donne à Ilya la sienne (sinon
sa planche d'exploration). La silhouette d'ombre suit la taille des cases.

**Portrait de victoire** : `T_Aren_Portrait_Sourire` est désormais recadré dans l'illustration à la grande épée 6A
(agrandie de 2048/1536, recadrage x0 = 164, 1024 × 2048, couleurs étendues sous la transparence). L'ancien est gardé
en `T_Aren_Portrait_Sourire_epeelongue.png`.

**Fantôme d'occultation** : les sprites de personnages écrivent la profondeur personnalisée ; `M_VSSpriteXRay` masque
le fantôme là où le premier plan est un personnage (`|CustomZ - SceneZ| < 4`). Avant/après :
`Saved/ValSerra/SpriteTest/FantomeGroupe/avant_apres_haut.png`.

**Carte de combat du village** (`Scripts/Unreal/vs_village_battle.py`) : `L_VillageTest_Battle`, copie de la carte
d'exploration (enregistrer sous ; `duplicate_asset` puis ouverture faisait planter l'éditeur). Le script retire les
acteurs d'exploration, les petits props de l'arène (le puits est gardé), les props qui cachent les combattants à la
caméra (test de boîte englobante depuis la caméra : les props Fab n'ont pas de collision), l'herbe peinte dans
l'arène (119 touffes, qui cachaient les pieds), et place le directeur, le Ronceux et le héros. `TravelToBattle` ouvre
`<carte>_Battle` s'il existe, sinon `L_Battle`, avec `VSReturn=<carte>` ; la victoire y ramène.

**Carrés noirs au premier tir d'Ilya** (village seulement) : le quad d'un sprite qui clignote et recule pour la première
fois s'affichait noir pendant « Preparing Shaders ». Sans effet : profondeur de champ coupée, délai des PSO, effets
avant la profondeur de champ, profondeur personnalisée coupée, FXAA. Corrigé par un préchauffage au lancement du combat
(clignotement de 0,02 s et recul imperceptible de chaque combattant, impact invisible sous le sol).

**Vérifié dans Unreal** (5 décembre 2026) :
- `L_Battle` et `L_VillageTest_Battle` en mode `full`, PASS : visages lisibles, Aren à la grande épée de la garde à la
  victoire, vraies animations d'Ilya, nouveau portrait ; tir d'Ilya sans carré noir (`SpriteTest/CombatVillageFinal`) ;
- aller-retour village → `L_VillageTest_Battle` → village, PASS (`SpriteTest/DemoVillage`) ; démo `L_Exploration` →
  `L_Battle` → retour, PASS ; 8/8 tests d'automatisation, tests de logique OK.

**Reste** : victoire et K.O. d'Aren (6F, 6G) et victoire d'Ilya (5E) sont des remplaçants ; le Ronceux (64 px)
paraît grossier à côté des héros en 192 px : l'ennemi devra passer à la même définition.


## 35. Victoire et K.O. à la grande épée, victoire d'Ilya (5 décembre 2026)

Reçus du créateur : victoire 6F et K.O. 6G d'Aren, victoire 5E d'Ilya (3 images ; « on pourra la laisser sur la pose avec
le pistolet levé »). Avis donné : 6F et 5E sont bons tels quels (même garde en image 1, arme de même taille, visages
expressifs). 6G est bon aussi, avec deux défauts corrigés par `Tools/pixelise/clean_aren_ko.py` :
- image 2 : traits de mouvement et poussière dessinés malgré la consigne, retirés ;
- image 4 (couché) : l'épée tombée devant la tête dépassait la case de 192 px (196 px depuis le talon). Elle est reposée
  au sol devant le corps, au premier plan, la pointe vers l'ennemi ; un peu plus haut que les pieds, sinon le talon
  aurait été pris sur le pommeau.

Planches (`build_battle_hd.py`) :

| Rangée | Aren | Ilya |
|---|---|---|
| 4 victoire | 6F à 8 images/s : 1, 2, 3, 4, 5, 6, 6, 7 (clin d'œil tenu, puis épée sur l'épaule et regard ouvert, tenu) | 5E à 4 images/s : main sur la hanche, puis pistolet levé, tenu |
| 5 K.O. | 6G à 4 images/s : 1, 2, 2, 3 (genoux qui cèdent, à genoux sur l'épée tenu, couché) | 5F, inchangé |

Les images « debout » (6B et 5A image 1) qui servaient de remplaçants ne sont plus utilisées. Code : la cadence de la
victoire est propre à chaque personnage (`ConfigureBattleSheetHD`, Aren 8 images à 8 images/s, Ilya 2 à 4).

**Vérifié dans Unreal** (village, `L_VillageTest_Battle`) : victoire PASS (`SpriteTest/Victoire6F` : lame levée et cri à
0,45 s, épée sur l'épaule et sourire à la pose finale, Ilya pistolet levé) ; défaite forcée PASS (`SpriteTest/KO6G` :
Aren couché, épée devant lui, Ilya au sol). Les deux sources de K.O. sont gardées (`Aren_ge_ko.webp` d'origine,
`Aren_ge_ko_nettoye.png`).
