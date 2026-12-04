# Conception du combat et de la progression — proposition (4 décembre 2026)

**Statut : proposition à valider par le créateur.** Rien de ceci n'est encore codé. Le combat actuel est un prototype un contre un (Attaquer, Se défendre).

## 1. Cadre fixé par le créateur

- Qualité visée : FF Resonance et Octopath Traveler 2 (HD-2D).
- Combat : inspiré de Monster Hunter Stories pour les types d'attaque, les éléments, les faiblesses et les armes.
- Progression surtout par l'**équipement**, comme Monster Hunter.
- Plusieurs personnages jouables, chacun avec **sa façon de jouer**, comme Clair Obscur : Expedition 33.
- La réplique de victoire vient du personnage qui porte le **coup final**, sauf scène spéciale.

## 2. Ce qu'on reprend des références (sources au § 9 ; Octopath Traveler : mécanique bien connue, non revérifiée)

| Référence | Mécanisme | Ce qu'on en garde |
|---|---|---|
| Monster Hunter Stories 2 | Triangle **Puissance > Technique > Vitesse > Puissance**. Chaque monstre privilégie un type ; le type gagnant inflige double dégât. | Le triangle, lisible et tactique. |
| Monster Hunter Stories 2 | Faiblesses par **partie du corps** : tranchant, contondant, perçant. Faiblesses élémentaires par monstre (feu, eau, foudre, glace, dragon). | Types de dégâts et éléments. Parties limitées à 2 ou 3 par grand monstre (lisibilité en sprite). |
| Monster Hunter | Pas de niveaux : la force vient des armes et armures forgées avec les matériaux des monstres. | La boucle chasse → matériaux → forge. |
| Expedition 33 | Chaque personnage a sa **ressource propre** (taches élémentaires de Lune, postures de Maelle, marques de Sciel). | Une ressource et une règle par personnage. |
| Octopath Traveler 2 | Faiblesses cachées à découvrir, jauge de bouclier, « brisure » qui fait perdre un tour. | La brisure, récompense du jeu bien lu. |

## 3. Proposition de cœur de combat

**Tours** : ordre des tours visible (frise), calculé depuis la Vitesse. Il est plus lisible qu'un tour par manche quand chaque personnage a sa mécanique.

**Triangle** : chaque attaque a un type (Puissance, Technique, Vitesse). L'ennemi affiche la posture de sa prochaine attaque, et elle change quand il s'énerve.
- Frapper avec le type gagnant : dégâts ×1,5 à ×2, et la jauge de garde de l'ennemi baisse.
- Jauge de garde à zéro : **brisure** (l'ennemi perd son tour et subit plus de dégâts).
- Le duel « face à face » de Monster Hunter Stories, quand l'ennemi cible le héros, peut s'ajouter plus tard.

**Dégâts physiques** : tranchant, contondant, perçant. Chaque grand monstre a 2 ou 3 parties ciblables, avec leurs faiblesses. Une partie cassée donne un **matériau rare** : c'est le lien avec la forge.

**Éléments** : 5 éléments (par exemple feu, eau, foudre, glace et un cinquième propre à l'univers). Ils dépendent de l'arme équipée.

**Défense active** (option) : parade ou esquive au bon moment, comme Expedition 33. Elle rend le combat très vivant, mais coûte cher : chaque attaque ennemie doit avoir un signal lisible et un rythme réglé. À décider après le premier prototype.

## 4. Progression par l'équipement

**Boucle** : chasser → casser les parties → matériaux → forger et améliorer → affronter des monstres plus forts.

| Pièce | Apporte |
|---|---|
| Arme | Attaque, élément et sa valeur, critique (affinité), compétences actives de l'arme |
| Armure (3 pièces : tête, corps, jambes) | Défense, résistances élémentaires, **talents** passifs (style « talents d'armure » de Monster Hunter) |
| Charme ou accessoire | 1 ou 2 talents ; récompense de quête ou de boss |

**Arbre de forge** : chaque arme s'améliore et bifurque vers un élément (par exemple épée de fer → épée de flamme ou épée de givre). Les armures d'un même monstre forment un ensemble ; porter l'ensemble ajoute un bonus.

**Pas de niveaux classiques**, ou très peu : un **rang de chasseur**, lié à l'histoire, ouvre l'accès aux matériaux et aux forges suivants. Toute la puissance passe par l'équipement, et le joueur sait pourquoi il est plus fort.

**Statistiques**, peu nombreuses pour rester lisibles : PV, Attaque, Défense, Vitesse (ordre des tours), Affinité (critique), résistance aux 5 éléments.

**Contrainte des sprites** :
- une armure ne peut pas changer l'apparence d'un personnage : chaque variante demanderait toutes ses planches ;
- l'équipement change les chiffres et les effets, pas le sprite ;
- en revanche, la **couleur de l'arme** peut changer à peu de frais, par une variante de palette (notre pixelisation en a une par planche).

## 5. Personnages : une mécanique chacun

Recommandations :
- chaque personnage garde **une seule famille d'arme**. Le sprite montre l'arme : changer de famille demanderait de refaire ses animations ;
- l'arme forgée (élément, chiffres) change, la famille non.

Pistes de mécaniques, à adapter à l'histoire et aux personnages que le créateur imaginera :

| Archétype | Arme (dégâts) | Ressource propre | Jeu |
|---|---|---|---|
| Aren (héros) | Épée (tranchant) | **Élan** : chaque coup du type gagnant charge l'élan ; dépensé pour des techniques fortes | Simple et polyvalent, récompense la lecture du triangle |
| Tireur | Arc ou arbalète (perçant) | **Marques** posées sur les ennemis, puis détonation | Prépare, puis détruit les parties |
| Gardien | Marteau ou lance (contondant) | **Postures** : offensive, défensive, provocation | Protège l'équipe et brise les gardes |
| Mage ou alchimiste | Bâton ou catalyseur (élémentaire) | **Mélange** de deux éléments pour un effet combiné | Exploite les faiblesses élémentaires |

Une équipe de 3 au combat (4 personnages ou plus au total) donne déjà de vrais choix.

**Coût de production** :
- chaque compétence n'a pas besoin de sa propre animation ;
- comme Octopath Traveler, on réutilise 3 ou 4 gestes par personnage (frappe, tir, incantation, spécial) ;
- c'est l'**effet visuel** qui distingue les compétences.

C'est ce qui rend 4 à 6 personnages jouables réalistes.

## 6. Réplique et portrait de victoire

Le personnage qui porte le coup final dit sa réplique, avec son portrait. Chaque personnage jouable a donc :
- un portrait de victoire ;
- 3 à 5 répliques, tirées au hasard ou selon le contexte (boss, coup critique, faiblesse exploitée).

Une scène spéciale peut imposer son propre texte. Côté code : le directeur de combat retient le dernier attaquant ; les répliques sont des données, pas du code.

## 7. Décisions à prendre (créateur)

1. Ordre des tours visible (proposé) ou tours par manche ?
2. Défense active (parade ou esquive) : oui, non, plus tard ?
3. Niveaux : aucun (proposé) ou quelques-uns ?
4. Combien de personnages jouables, et combien au combat en même temps (3 proposé) ?
5. Les 5 éléments : noms et thème propres à Val'Serra.
6. Capture ou élevage de monstres (cœur de Monster Hunter Stories) : à écarter (proposé, pour garder le périmètre) ou à garder ?

## 8. Méthode de mise au point

- Les règles (dégâts, triangle, brisure, tours) sont écrites en C++ standard, dans `VSCoreLogic.h`, et testées hors moteur (`Tools/logic_tests`), comme aujourd'hui.
- Les chiffres (armes, armures, monstres) sont des **données** modifiables sans recompiler.
- Un tableau d'équilibrage simule des combats types, pour vérifier qu'aucune arme n'écrase les autres.

## 9. Sources consultées

- Triangle et faiblesses de Monster Hunter Stories 2 : [Pro Game Guides](https://progameguides.com/monster-hunter/all-attack-types-weaknesses-and-counters-in-monster-hunter-stories-2-wings-of-ruin/), [Nintendo Life](https://www.nintendolife.com/guides/monster-hunter-stories-2-battle-guide-how-to-win-battles), [RPG Site (armes)](https://www.rpgsite.net/feature/11454-monster-hunter-stories-2-weapons-choosing-the-best-weapon-of-each-type).
- Mécaniques propres aux personnages d'Expedition 33 : [Epic Games Store (guide)](https://store.epicgames.com/news/clair-obscur-expedition-33-guide), [Xbox Wire (combat)](https://news.xbox.com/en-us/2024/08/28/clair-obscur-expedition-33-combat-breakdown-preview/).
- FF Resonance (HD-2D, Square Enix et Lancarse, sorti le 22 octobre 2026) : [VGC](https://videogameschronicle.com/news/final-fantasy-resonance-is-the-first-final-fantasy-game-to-get-the-hd-2d-treatment/), [RPG Site](https://www.rpgsite.net/news/20619-final-fantasy-resonance-a-new-hd-2d-ff-game-launches-october-22).
