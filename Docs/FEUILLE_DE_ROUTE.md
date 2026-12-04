# Feuille de route : du laboratoire au jeu Steam (4 décembre 2026)

Objectif : un JRPG HD-2D de qualité sur Steam (inspirations : FF Resonance, puis Octopath Traveler 2).
Ce document classe le travail restant par priorité. Il sera revu à chaque étape franchie.

## 1. Où on en est

Vérifié dans Unreal (captures du pilote automatique) :
- **rendu HD-2D** : sprites éclairés dans un décor 3D, Lumen, étalonnage fixe, caméra « maquette », fantôme du héros derrière le décor ;
- **exploration** : Aren en 3 vues (marche et attente), collisions, village d'essai (pack Fab, local) ;
- **combat** : un contre un, menu Attaquer / Se défendre, frappe, impacts, coup reçu, parade, victoire avec gros plan et portrait, K.O. ;
- **chaîne de production d'un personnage** : illustration (ChatGPT) → pixelisation → passe visage → planche → import → captures. Elle a été rodée sur Aren (lots 1 à 5).

Ce qui n'existe pas encore : dialogues, équipe de plusieurs personnages, plusieurs ennemis, compétences et magie, objets, progression, menus, sauvegarde, son et musique, scénario.

## 2. Le vrai goulot : la conception et les personnages

Les systèmes de jeu, Claude peut les écrire et les vérifier seul. Deux choses ne dépendent que du créateur :
1. **la conception** : histoire, personnages, monde, règles du combat ;
2. **les illustrations** de chaque personnage.

Un personnage complet comme Aren demande environ 6 planches générées (rotation, dialogues, exploration ×3 vues, combat). Les ennemis et les PNJ en demandent moins.
Il faut donc décider **tôt** combien de personnages le jeu comptera, et lesquels méritent le traitement complet.

## 3. Dialogues : quelles images faut-il ?

Oui : chaque personnage qui parle avec une illustration doit avoir ses images de dialogue. On peut graduer.

| Rôle | Images de dialogue | Exemple |
|---|---|---|
| Héros et compagnons | 2 poses (repos, combat) × 5 à 7 expressions | Aren : lot 3, déjà fait (repos : 7 expressions ; combat : neutre) |
| Personnages importants (antagoniste, mentor) | 1 pose × 3 à 5 expressions | à créer |
| PNJ secondaires | 1 pose, 1 ou 2 expressions | à créer |
| Figurants | aucune : nom dans la boîte, le sprite joue la scène | — |

Pour construire et valider le système de dialogue, **Aren suffit avec un deuxième personnage**. Le principe façon Epic Seven, deux personnages face à face dont l'interlocuteur muet est assombri, ne se juge qu'à deux.

## 4. Ordre de priorité

### Étape A — Conception de la tranche verticale (créateur, avec l'aide de Claude) — **bloquante**

Une « tranche verticale » est un morceau de 20 à 30 minutes du jeu final, à la qualité finale. Elle sert de preuve et de démo Steam.

Décisions à prendre :
- l'histoire de cette tranche, en une page ;
- l'équipe : 2 à 3 personnages jouables (Aren et 1 ou 2 compagnons) ;
- les lieux : par exemple, village, route ou forêt, petit donjon ;
- les ennemis : 3 ou 4 types et 1 boss ;
- le combat visé : équipe contre groupe d'ennemis, tour par tour. À trancher : ordre des tours visible, faiblesses et « brisure » à la Octopath, points de compétence.

### Étape B — Systèmes de la tranche (Claude, vérifiés en jeu)

Par ordre d'importance :
1. **Combat à plusieurs** : équipe, groupe d'ennemis, ordre des tours, ciblage, compétences, objets, fuite ;
2. **Dialogues** façon Epic Seven, avec Aren et un deuxième personnage, et déclenchement depuis l'exploration ;
3. **Progression** : expérience, niveaux, équipement ;
4. **Menus** : équipe, objets, équipement, options ;
5. **Sauvegarde et chargement** ;
6. **Monde** : rencontres, coffres, PNJ, transitions entre cartes, boutique ;
7. **Son** : bruitages et musique provisoires, branchés aux événements.

### Étape C — Contenu de la tranche (créateur et Claude)

- Compagnons : lots 1 à 5, comme Aren ;
- ennemis : planches de combat ;
- niveaux construits avec les packs ;
- textes des dialogues.

Ces travaux se font en parallèle de l'étape B.

### Étape D — Finition de la tranche

Ce qui avait été mis de côté revient ici :
- polices et cadres d'interface définitifs ;
- répliques (victoire, combats) ;
- effets de magie ;
- passe visage des sprites d'exploration ;
- réglage de la difficulté ;
- tests sur Steam Deck et manette ;
- paquet Win64 testé hors éditeur.

### Étape E — Steam

Démarches :
- compte Steamworks ;
- page « à venir » ;
- démo, par exemple pour un Steam Next Fest ;
- succès, sauvegarde Steam Cloud, traductions.

**Illustrations générées** : Steam demande de déclarer le contenu généré par IA que voient les joueurs (sprites et illustrations ChatGPT). Le code écrit avec Claude relève des outils de développement : depuis janvier 2026, ils n'ont plus à être déclarés. Il faut relire le formulaire officiel de Steamworks au moment de créer la page.

### Étape F — Production du jeu complet

Chapitres suivants, avec la même chaîne de production, une fois la tranche validée.

## 5. Prochaines actions proposées

1. **Créateur** : décrire la tranche verticale (histoire, compagnons, lieux, combat visé). Une page suffit ; Claude peut proposer un modèle à remplir.
2. **Claude** : combat à plusieurs (étape B.1), dans le combat actuel. Il ne dépend pas des illustrations : les ennemis existants et des doubles d'Aren servent de remplaçants.
3. **Claude**, dès qu'un deuxième personnage a ses images de dialogue : système de dialogue (étape B.2).
