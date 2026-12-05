# Feuille de route : du laboratoire au jeu Steam (révisée le 4 décembre 2026)

Objectif : un JRPG HD-2D de la qualité de FF Resonance et d'Octopath Traveler 2, sur Steam.
- Combat inspiré de Monster Hunter Stories.
- Progression par l'équipement et par un rang de chasseur lié à l'histoire.
- 4 personnages jouables, 3 au combat, chacun avec son **sérum** (lien à un monstre) et deux familles d'arme.
- Technologie d'Aether ; pas de magie.

Conception du combat : `Docs/CONCEPTION_COMBAT.md` (décisions du créateur et propositions).
Pour reprendre le travail dans une nouvelle conversation : `Docs/REPRISE.md`.

## 1. Principe directeur : ne jamais attendre un asset

Le travail avance sur **quatre pistes parallèles**. Une piste qui attend quelque chose passe à la tâche suivante.

| Piste | Qui | Ne dépend de rien grâce à… |
|---|---|---|
| **Systèmes** (combat, forge, menus, sauvegarde, dialogues) | Claude | des **remplaçants** : doubles d'Aren recolorés par palette, ennemis existants, portraits gris |
| **Contenu artistique** (personnages, monstres, illustrations) | Créateur (ChatGPT) puis Claude (pixelisation, intégration) | une **liste de commandes** ordonnée par besoin, toujours à jour (§ 5) |
| **Conception et écriture** (histoire, personnages, quêtes, textes) | Créateur, Claude en soutien | rien : peut toujours avancer |
| **Monde** (niveaux, lumière, ambiances) | Claude | les packs Fab déjà présents ; des formes simples sinon |

Règles qui permettent ce parallélisme :
- **Tout contenu est une donnée** : personnages, armes, armures, monstres, compétences, dialogues. Ajouter un monstre ou une arme ne demande pas de code ; un remplaçant se remplace sans toucher aux systèmes.
- **Chaque système naît avec ses remplaçants**, et est vérifié en jeu par le pilote automatique.
- **Un asset qui arrive** suit la chaîne rodée sur Aren : pixelisation, passe visage, import, captures. Ce n'est plus une étape bloquante.

## 2. Où on en est (vérifié dans Unreal)

**Fait :**
- rendu HD-2D ;
- exploration d'Aren en 3 vues, Ilya qui le suit ;
- combat prototype à deux contre un : ordre des tours (Vitesse) en frise, cible ennemie annoncée, frappe, tir à distance, coup reçu, parade, K.O. d'un héros, victoire du coup final avec portrait ;
- planches de combat en haute définition (192 px) d'Aren à la grande épée et d'Ilya au pistolet ; combat dans une copie de la carte d'exploration (`<carte>_Battle`, village d'essai) ;
- chaîne de production d'un personnage complète (Aren, lots 1 à 5) ;
- pilote automatique avec captures.

**N'existe pas encore :** ennemis en groupe, triangle, éléments, forge, équipement, menus, sauvegarde, dialogues, son, histoire, et une vraie carte de jeu (le village d'essai est un banc de rendu : `RENDU_HD2D.md`, analyse de la carte).

## 3. L'ordre logique d'un jeu de qualité

Ce qui coûte cher à changer tard se décide tôt. Ce qui se voit se peaufine tard. On prouve que c'est **amusant** avant de produire en masse.

### Phase 1 — Pré-production : prouver le cœur du jeu (maintenant)

1. **Vision en une page** (créateur) :
   - les 3 ou 4 piliers ;
   - l'ambition : durée de jeu, nombre de personnages jouables, nombre de régions ;
   - c'est l'outil pour dire non aux idées qui ne servent pas les piliers.
2. **Fondations techniques** (Claude), chères à changer plus tard :
   - données de jeu (personnages, équipements, monstres, compétences) ;
   - interface en UMG / CommonUI : manette, menus navigables, mise à l'échelle. Le HUD actuel est dessiné sur Canvas, provisoire ;
   - architecture de sauvegarde ;
   - textes traduisibles (déjà en FText) ;
   - budget de performance pour le Steam Deck.
3. **Prototype du combat** (Claude), avec remplaçants :
   - équipe de 3 contre un groupe, ordre des tours ;
   - triangle Puissance / Technique / Vitesse, types de dégâts, éléments, brisure ;
   - 2 mécaniques de personnage pour comparer.

   C'est le moment de vérité : le combat doit être amusant **avec des carrés gris**.
4. **Prototype de la boucle d'équipement** :
   - matériaux, forge, une arme qui change le combat ;
   - tableau d'équilibrage.

**Sortie de phase** : le créateur joue le prototype et tranche les décisions de `CONCEPTION_COMBAT.md` § 7.

### Phase 2 — Tranche verticale : 20 à 30 minutes à la qualité finale

- Une petite histoire complète : village → route ou forêt → petit donjon → boss.
- 3 personnages jouables : Aren et 2 compagnons, avec planches complètes et dialogues.
- 4 ou 5 monstres et 1 boss à parties cassables.
- Systèmes complets à petite échelle : combat, forge et équipement, dialogues façon Epic Seven, **campement et relations** (un camp, une scène facultative par compagnon), menus, sauvegarde.
- Son et musique, même provisoires.

**Sortie de phase** : la démo qu'on montrerait (Steam Next Fest), et la **mesure du coût réel** d'une heure de jeu. C'est elle qui fixe la taille réaliste du jeu complet.

### Phase 3 — Production

- Régions, monstres, personnages et histoire, au rythme mesuré en phase 2.
- Page Steam « à venir » ouverte tôt, pour accumuler des listes de souhaits.

### Phase 4 — Finition et sortie

- Polices et interface définitives ; effets.
- Équilibrage ; tests par des joueurs extérieurs.
- Steam Deck et manette, succès, sauvegarde dans le nuage, traductions.
- Déclaration du contenu généré par IA, demandée par Steam pour ce que voient les joueurs : sprites et illustrations ChatGPT. Le code n'est pas concerné depuis janvier 2026.

## 4. Prochaines tâches, dans l'ordre

| # | Tâche | Qui | Bloque ? |
|---|---|---|---|
| 1 | Logique de combat à plusieurs dans `VSCoreLogic.h` : 3 contre un groupe, ordre des tours (**fait** : 1 à 3 héros contre un, frise, cible annoncée, K.O.), triangle, types de dégâts, parties, éléments (Aether compris), brisure, points d'Aether, jauge de sérum, changement d'arme et de personnage ; tests hors moteur | Claude | non |
| 2 | Combat à plusieurs en jeu, avec doubles d'Aren recolorés et ennemis existants ; frise des tours ; réplique du coup final (**fait** avec Aren et Ilya, 5 décembre 2026 ; reste les ennemis en groupe et le 3e héros) | Claude | non |
| 3 | Données : armes (2 familles par personnage), armures, monstres et parties, capacités d'arme et de sérum, rang de chasseur ; premier arbre de forge | Claude | non |
| 4 | Interface CommonUI : menu de combat, équipement, forge | Claude | non |
| 5 | Vision en une page, et réponses aux questions de `CONCEPTION_COMBAT.md` § 10 | Créateur | oriente 2 à 4, sans les bloquer |
| 6 | Ilya : concept (sérum, monstre lié, arme de départ), puis lots 1 à 5 comme Aren | Créateur, puis Claude | non (remplaçant en attendant) |
| 7 | Dialogues façon Epic Seven, avec Aren et Ilya, puis campement (scènes facultatives, relations à plusieurs axes) | Claude | attend le lot 3 d'Ilya ; remplaçant en attendant |
| 8 | Sauvegarde et chargement | Claude | non |

## 5. Commandes d'illustrations, par ordre de besoin

Aucune autre illustration n'existe encore. Chaque personnage suit le même chantier qu'Aren (`Docs/BRIEF_GENERATION_AREN_V2.md`) :
1. lot 1 : illustration maîtresse, à valider avant tout le reste ;
2. lot 2 : fiche de rotation ;
3. lot 3 : poses de dialogue et expressions, et portrait de victoire ;
4. lot 4 : sprites d'exploration (profil, puis face et dos) ;
5. lot 5 : poses de combat, une planche par famille d'arme.

Ordre :
1. **Ilya** (pistolet d'Aether d'abord) : illustration maîtresse, rotation, 7 expressions de dialogue et marche de profil reçues le 5 décembre ; sprites d'exploration (lot 4) complets ; lot 5 reçu et en jeu, victoire 5E comprise ; reste la pose de dialogue 3b ; brief dans `Docs/BRIEF_GENERATION_ILYA.md`.
2. **Un premier grand monstre** pour la tranche : le **Vorgane** (concept reçu le 5 décembre ; brief du sprite pixel art V1 dans `BRIEFS_A_ENVOYER.md` ; règles dans `CHARTE_MONSTRES.md`), avec ses parties visibles (crête de cristaux, cœur d'Aether, tête, griffes, queue), à la même définition que les héros en combat (cases de 192 px, 1,5 cm par pixel) : le Ronceux de 64 px paraît grossier à côté d'eux.
3. **Aren, grande épée** (décidée) : illustration 6A reçue le 5 décembre ; garde 6B et attaque 6C reçues et essayées en jeu ; garde, attaque, coup reçu et parade reçus et essayés en jeu ; le héros bondit en pose de garde (pas de marche de combat) ; planche HD `T_Aren_Battle_192` en jeu, complète (victoire 6F et K.O. 6G reçus le 5 décembre). Ensuite l'épée et le bouclier.
4. **3e personnage** (lance-canon d'abord).
5. **4e personnage** (lance à double lame d'abord).
6. **Aren** : coup reçu avec l'épée tenue comme en garde (optionnel, voir PERSONNAGE_PILOTE_AREN.md § 25).

## 6. Ce qui reste en attente, volontairement

Ces points reviennent en phase 4 :
- polices définitives ;
- réplique de victoire écrite.
