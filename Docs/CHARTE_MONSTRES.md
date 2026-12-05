# Charte des monstres (proposition du 5 décembre 2026, à valider par le créateur)

Question du créateur : les jeux de référence étant FF Resonance et Octopath Traveler 2, les monstres doivent-ils être en
pixel art, et dans un style particulier ?

## 1. Ce que font les jeux de référence

**Octopath Traveler** (le premier épisode ; l'entretien porte sur lui, Octopath Traveler 2 garde la même approche HD-2D).
Ce que disent les développeurs (entretien Nintendo Everything, novembre 2018) :
- les ennemis sont en **pixel art** ;
- les boss ont reçu des exigences de qualité « extrêmement élevées » et servent de ligne directrice pour tout le reste de
  l'art ;
- le premier boss a été dessiné en illustration, puis converti en pixel art. C'est notre chaîne : concept ChatGPT, puis
  sprite pixel art ;
- les développeurs veulent des designs de boss démesurés, et citent les sprites de boss très détaillés de FF VI et de
  SaGa 3 ;
- les ennemis ordinaires ont été confiés à un studio partenaire (Acquire).

Un site de joueurs ajoute que les boss sont gigantesques et occupent presque tout l'écran.

Pour Octopath Traveler 2, les développeurs disent viser un art « haute définition » qui reste du pixel art (entretien
Unreal Engine). Aucune source trouvée ne donne la taille des pixels des ennemis par rapport aux personnages.

**FF Resonance** (octobre 2026, premier Final Fantasy en HD-2D, Square Enix et Lancarse), d'après les critiques :
- monstres et boss en sprites pixel art, salués comme « détaillés et menaçants » ;
- reproches :
  - beaucoup de sprites repris tels quels des anciens Final Fantasy, d'où des styles qui ne s'accordent pas ;
  - un flou qui varie d'une scène à l'autre ;
  - des mouvements faits surtout par déformation de l'image, « à la marionnette ».

## 2. Décision proposée

**Oui, les monstres sont en pixel art**, dans le **même style que les héros**. FF Resonance montre ce qui arrive sinon :
un mélange de styles se voit tout de suite.

| Règle | Valeur | Raison |
|---|---|---|
| Taille du pixel | 1,5 cm, comme les planches de combat des héros (`T_*_Battle_192`) | Un même grain à l'écran. Le Ronceux à 64 px (3 cm par pixel) montre l'écart. |
| Trait | contour sombre de 1 pixel, teinté (pas noir pur), comme Aren | Même famille de dessin. |
| Ombrage | aplats en cel shading, 2 à 3 tons par matière, lumière venant du même côté que sur les héros ; pas de dégradé lisse | Les dégradés peints deviennent du bruit une fois pixelisés. |
| Palette | 40 à 48 couleurs par monstre, commune à toutes ses animations | Même méthode que les héros (`build_battle_hd.py`). |
| Lumière propre | ce qui brille (cristaux, cœur d'Aether) est dessiné clair, et le moteur l'éclaire en plus avec un masque émissif | Un vrai éclat dans la scène, sans halo peint dans le sprite. |
| Vue | profil tourné vers la droite pour le combat (le jeu le retourne) ; face et dos seulement si le monstre se montre sur la carte | Le combat est vu de côté. |
| Taille | grands monstres de 2 à 3 m de haut et 5 à 8 m de long, environ un tiers à la moitié de la largeur de l'écran de combat ; les boss peuvent être plus grands | Effet « Monster Hunter » et designs démesurés des boss d'Octopath, sans cacher les héros. |
| Parties | chaque partie à cibler est lisible et séparée : tête, crête ou cornes, cœur, griffes, queue. Chaque partie destructible a une version **brisée** | Combat par parties (`CONCEPTION_COMBAT.md`). |
| Animation | de vraies images pour les gestes forts (attaques, coup reçu, mise à terre, mort). La déformation légère (respiration) est réservée à l'attente | Le reproche fait à FF Resonance (la marionnette) est évité là où il se voit. |
| Design | silhouette exagérée et reconnaissable en ombre chinoise ; matières lisibles (pierre, cristal, chair, os) ; une couleur dominante et une couleur d'accent (Aether cyan) | Lisibilité à l'écran. |

## 3. Le Vorgane au regard de la charte

Il va dans le bon sens : silhouette forte, parties séparées, Aether en accent. Il manque :
1. la version pixel art (brief V1 dans `BRIEFS_A_ENVOYER.md`) ;
2. une décision sur le cœur d'Aether. Il est visible sur l'épaule dans les deux profils, mais absent des vues de face et
   de dos : un cœur par épaule, ou un seul ?
3. ensuite, les animations et la crête brisée.

## 4. Méthode vérifiée : concept peint, puis pixelisation par l'outil des héros (5 décembre 2026)

Le premier sprite pixel art demandé à ChatGPT (V1) faisait « mignon » :
- contour noir épais ;
- pixels deux fois trop gros ;
- formes gonflées ;
- palette rose bonbon ;
- cristaux en plumes, pattes courtes.

Essai de Claude : `pixelise_sheet.py` sur l'illustration peinte du profil droit, avec ces réglages :
- cases de 448 px ;
- 160 px de haut (2,4 m à 1,5 cm par pixel) ;
- 48 couleurs ;
- contour sombre teinté `--outline 0.3` ;
- respiration `--breath 0,0,2,2`.

Le résultat garde la menace et le détail du concept, au grain des héros. Fichiers locaux :
`ArtSource/Monsters/Vorgane/v1/essai_pixel/` (`comparaison_heros_48.png`, `contour_avant_apres.png`,
`T_Vorgane_Essai_448.png`).

**Vérifié dans Unreal** (village, `-VSEnemySheet=/Game/ArtLocal/Vorgane/T_Vorgane_Essai_448`, combat PASS,
`Saved/ValSerra/SpriteTest/VorganeEssai/`) : le monstre tient sa place face aux héros, au même grain.

Observations :
- sous la lumière chaude du village, la pierre violet sombre ressort lilas : moins menaçante qu'en source. Il faudra
  une palette plus sombre, ou un réglage de luminosité propre aux monstres ;
- Aren frappe à l'intérieur du corps : la distance d'approche est réglée pour le Ronceux. Elle devra suivre la taille
  de l'ennemi ;
- à 2,4 m de haut, le monstre paraît environ 1,4 fois plus haut qu'Aren. Pour l'effet « Monster Hunter », 3 m
  (200 px) est à essayer.

**Décision proposée** : ChatGPT produit les animations dans le style peint du concept (brief V2,
`BRIEFS_A_ENVOYER.md`), et Claude les pixelise avec une palette commune. Autre piste pour plus tard : un modèle 3D animé
rendu en sprites puis pixelisé, comme l'a fait Dead Cells. Elle demande un modèle du monstre.

## Sources

- Entretien des développeurs d'Octopath Traveler, Nintendo Everything : https://nintendoeverything.com/octopath-traveler-devs-on-character-origins-visual-style-initial-hd-rumble-plans-much-more/2/
- Entretien Octopath Traveler II, Unreal Engine : https://www.unrealengine.com/en-US/developer-interviews/octopath-traveler-ii-builds-a-bigger-bolder-world-in-its-stunning-hd-2d-style
- Présentation par un joueur (taille des boss) : https://sullla.com/Octopath/overview.html
- FF Resonance, Wikipédia : https://en.wikipedia.org/wiki/Final_Fantasy_Resonance
- Critiques de FF Resonance : https://checkpointgaming.net/reviews/2026/10/final-fantasy-resonance-review-the-power-of-wills/, https://www.zaruthustra.com/final-fantasy-resonance-review/, https://www.windowscentral.com/gaming/final-fantasy-resonance-review
