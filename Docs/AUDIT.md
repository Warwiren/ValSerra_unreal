# Audit du laboratoire HD-2D Unreal — bilan honnête

Date : novembre 2026. Auteur : Claude, développeur et auditeur de ce laboratoire.

## 0. Première exécution locale sur le PC Windows (28 novembre 2026) — résultats mesurés

Session Claude Code sur le PC du créateur (UE 5.6.1, VS 2022 / MSVC 14.38, RX 6750 XT). Les sections 1 à 9 ci-dessous sont l'audit d'origine, rédigé sans moteur ; cette section les remplace là où elles divergent.

### Ce qui a été réellement exécuté dans Unreal

| Étape | Résultat | Preuve |
|---|---|---|
| Compilation du module éditeur (UBT) | **OK** après 4 correctifs C++ | `Build.bat` → `Result: Succeeded` |
| Génération du contenu (Python dans l'éditeur) | **OK** après 2 correctifs Python : 15 textures, 5 matériaux, 14 instances, 20 maillages, 2 niveaux | `validation_report.json` : **144/144** |
| Orientation de l'import glTF (Interchange) | **conservée exactement** pour les 20 maillages (aucune correction nécessaire) | `mesh_import_corrections.json` |
| Tests d'automatisation `ValSerra.*` | **8/8** (logique, assets, contenu des niveaux, balayages de collision) | `RunTests.bat`, code 0 |
| Exploration jouée (`-game`, rendu D3D12, Lumen) | **OK** : sprites éclairés avec ombre portée, caméra 28°, HUD, réglages 1 à 5 actifs et capturés | `AutoPlay.bat`, captures `expl_*` |
| Collisions en jeu | façade du fond et décor de gauche **bloquent** le héros ; aucune chute sous le sol | `autopilot_report.txt` |
| Combat joué | intro → Attaquer → riposte → Se défendre (dégâts 18 → 9) → victoire (héros 55 PV) → retour en exploration | `autopilot_report.txt`, captures `battle_*` |
| Défaut manifeste corrigé | l'impact blanchissait tout l'écran (éclair 2 500 cd dans une scène à 6 lux) : ramené à 120 cd, émissif ×3 | captures avant/après |

### Statuts révisés

| Domaine | Statut |
|---|---|
| Création de projet, compilation | **Autonome et vérifié dans Unreal** |
| Import des assets, matériaux, niveaux | **Autonome et vérifié dans Unreal** (par script, sans manipulation de l'éditeur) |
| Gameplay d'exploration, collisions | **Autonome et vérifié dans Unreal** (pilote automatique) |
| Combat (mécanique et mise en scène) | **Vérifié dans Unreal** ; direction visuelle **non validée** |
| Tests automatisés | **Autonome et vérifié dans Unreal** |
| Qualité visuelle HD-2D | **À juger par le créateur** sur les captures réelles |
| Packaging Windows | **Non vérifié** (`Package.bat` non exécuté dans cette session) |
| Git LFS | **Autonome et vérifié** depuis le PC (`.uasset` / `.umap` poussés par LFS) |

Méthode reproductible et pièges d'API rencontrés : [PIPELINE_LOCAL.md](PIPELINE_LOCAL.md).

### Limites restantes

- Claude ne manipule pas l'éditeur graphique à la souris : tout passe par C++, Python d'éditeur et ligne de commande. C'est suffisant pour créer et modifier niveaux, matériaux, lumières et composants.
- Le ressenti (manette, rythme, lisibilité en mouvement) se juge en jouant : les captures sont des images fixes.
- L'éditeur plante parfois à la fermeture après `Setup.bat quit`, après sauvegarde complète (voir PIPELINE_LOCAL.md).

## 1. Diagnostic de l'environnement de développement

| Élément | Constat (mesuré) |
|---|---|
| Machine | Conteneur Linux (Ubuntu 24.04), 4 cœurs, 15 Go de RAM, environ 60 Go de disque libre, **aucun GPU** (`/dev/dri` absent, pas de `nvidia-smi`) |
| Unreal Engine | **Absent, et non installable** :<br>• le dépôt source `EpicGames/UnrealEngine` renvoie 403, car il faut un compte GitHub lié à Epic ;<br>• les binaires Linux d'Epic nécessitent une connexion à un compte Epic ;<br>• `unrealengine.com` et `cdn*.epicgames.com` sont bloqués par le proxy ;<br>• il faudrait plus de 40 Go de disque et plusieurs heures de compilation, puis aucun GPU pour le rendu. |
| Réseau | Proxy restrictif : GitHub (git) OK, registres npm/PyPI OK, **Git LFS refusé** (`lfs.github.com`), Drive, YouTube, itch.io et OpenGameArt inaccessibles en direct |
| Disponible | clang 18 / gcc, Python 3.13 + numpy, Node 22, Chromium + Playwright, git |
| Ordinateur du créateur | Aucun ordinateur relié par Remote Control pendant la session |

Conséquence directe : **aucune étape n'a pu être exécutée dans Unreal.** Tout ce qui touche au moteur est au mieux « réalisé, mais non vérifié ».

## 2. Ce que Claude peut faire seul, avec aide, ou pas du tout

| Catégorie | Tâches |
|---|---|
| **Seul, vérifié sur place** | C++ de logique pure compilé et testé avec clang et gcc. Générateurs d'assets exécutés, images inspectées visuellement. Validation glTF (Khronos). Aperçu 3D hors moteur de la composition. Contrôle statique des scripts Python contre l'API UE 5.6. Git et push GitHub (sans LFS). |
| **Seul, mais non vérifiable ici** | Écrire le C++ Unreal, les scripts Python d'éditeur (import, matériaux, niveaux, validation), la configuration, les scripts Windows, les tests d'automatisation. |
| **Avec Remote Control sur le PC du créateur** | Compiler (UBT), lancer l'éditeur avec un script Python (`-ExecutePythonScript`), exécuter les tests (`Automation RunTests`), lire les journaux et corriger en boucle, empaqueter (UAT), produire des captures (`HighResShot`) que Claude peut regarder. **C'est le mode qui donnerait une autonomie réelle.** |
| **Nécessite le créateur** | Installer Unreal et Visual Studio, se connecter à Epic, autoriser Remote Control, jouer et juger le ressenti (manette, rythme), valider l'esthétique, acheter des assets. |
| **Impossible dans l'environnement actuel** | Exécuter Unreal, compiler contre les en-têtes du moteur, compiler des shaders, rendre Lumen, tester PIE, pousser des objets LFS. |

### Mécanismes d'automatisation d'Unreal étudiés

| Mécanisme | Usage ici |
|---|---|
| **Python Editor Scripting** et **Editor Scripting Utilities** | Plugins activés. Tout le contenu (textures, matériaux, maillages, niveaux) est construit par `Scripts/Unreal/*.py`. |
| Commandlet `-run=pythonscript` | Variante sans interface. Non retenue par défaut : les opérations de niveau via `LevelEditorSubsystem` sont plus sûres dans l'éditeur complet. |
| **Automation** (`Automation RunTests`, `-TestExit`) | 8 tests C++ `ValSerra.*`. |
| **UAT** (`RunUAT BuildCookRun`) et **UBT** (`Build.bat`) | Utilisés par `Package.bat` et `Build.bat`. |
| Pilotage externe | `bRemoteExecution=True` (exécution Python distante depuis un outil externe) et Remote Control API (plugin HTTP, non activé). Inutile tant qu'aucun Unreal n'est joignable depuis la session. |
| **Paper2D** | Activé mais non utilisé à l'exécution. Le composant sprite maison évite des centaines de flipbooks `.uasset` et reste compatible avec un passage à **PaperZD**. |
| **C++ et Blueprints** | Tout est en C++ et en données. **Aucun Blueprint** : un Blueprint est un fichier binaire que Claude ne peut ni lire ni éditer sans l'éditeur. |

## 3. Statuts d'autonomie par domaine

| Domaine | Statut | Justification et éléments de preuve |
|---|---|---|
| Création de projet | **Réalisé, mais non vérifié** | `ValSerraHD2D.uproject`, `Config/*.ini`, `Source/*.Target.cs`, module C++ complet. Jamais ouvert ni compilé. |
| Création de niveaux | **Réalisé, mais non vérifié** | `vs_levels.py` construit `L_Exploration` (environ 60 acteurs) et `L_Battle` depuis `RawAssets/Layouts`. API contrôlée contre le stub 5.6 : 0 problème. Composition vérifiée hors moteur uniquement (aperçu three.js). |
| Import des assets | **Réalisé, mais non vérifié** | `vs_assets.py` :<br>• textures Nearest, non compressées, sans mips pour les sprites ;<br>• `.glb` via Interchange ;<br>• collisions ;<br>• **détection et correction automatiques de l'orientation importée**, car la conversion d'axes glTF→UE n'a pas pu être confirmée. Les `.glb` sont valides (Khronos : 0 erreur). |
| Matériaux et lumière | **Réalisé, mais non vérifié** | 5 matériaux maîtres créés par `MaterialEditingLibrary` (nœuds Custom HLSL) et 14 instances. Soleil, ciel, atmosphère, brume volumétrique, lumières locales et post-process. Aucune valeur d'exposition ou d'intensité n'a été vue à l'écran : **réglages à reprendre sur PC**. |
| Gameplay | **Partiellement vérifié** | Logique d'orientation et d'animation testée hors moteur (clang, gcc). Déplacement par `CharacterMovement`, collisions complexes, caméra à zone morte et limites, transitions de niveau : **non vérifiés**. Test `ValSerra.Gameplay.CollisionSweeps` prêt. |
| Sprites et animations | **Partiellement vérifié** | Planches générées et inspectées image par image : 3 vues + miroir, attente, marche, attaque, coup, garde, victoire. Rendu dans Unreal (filtrage, fuites, éclairage, ombres) **non vérifié**. |
| Combat | **Partiellement vérifié** | L'automate (phases, dégâts, défense, victoire, défaite, un seul impact par frappe) est testé hors moteur : toutes les assertions passent. Mise en scène (élan, arrêt sur image, tremblement, effets, HUD) **non vérifiée**. **Direction visuelle du combat non validée.** |
| Tests automatisés | **Partiellement vérifié** | `Tools/logic_tests` exécuté : OK avec clang et gcc. 8 tests Unreal écrits, **jamais exécutés**. `check_unreal_api.py` : 0 problème sur 7 scripts. Validateur glTF : 0 erreur. |
| Packaging Windows | **Assistance du créateur requise** | `Package.bat` (BuildCookRun Win64) écrit ; nécessite Windows, Visual Studio et Unreal. |
| Git et ressources binaires | **Autonome et vérifié (hors LFS)** | Branche poussée, commits par étape, `.gitignore` Unreal, `.gitattributes` LFS. **Push LFS bloqué** par le proxy (`lfs.github.com` refusé). Les petites ressources générées sont versionnées hors LFS ; les `.uasset`/`.umap` seront poussés par LFS depuis le PC. |

Aucun domaine n'atteint le statut « Autonome et vérifié dans Unreal ». C'est le résultat principal de cette expérience.

## 4. Tests réellement effectués (dans le conteneur)

| Test | Commande | Résultat |
|---|---|---|
| Logique de sprites, orientation, combat (36 assertions) | `Tools/logic_tests/run.sh` (clang++ -Werror) puis `CXX=g++` | **OK** aux deux |
| Validité des 20 maillages | gltf-validator 2.0.0-dev.3.10 | **0 erreur**, après correction d'un cylindre dégénéré que le validateur a trouvé |
| Déterminisme des générateurs | deux exécutions de `build_all.py` | seul le fichier modifié volontairement diffère |
| Scripts Python d'éditeur | `check_unreal_api.py` + stub `unreal-stub 0.3` (UE 5.6.0) | **0 problème** (classes, membres, propriétés éditeur, propriétés C++ du projet) |
| Qualité Python | `pyflakes` | OK |
| Géométrie, UV, composition | `Tools/preview/render.js` (three.js dans Chromium logiciel) | rendu obtenu ; a révélé 2 sols tournés vers le bas, un cadrage trop serré, une place trop vide et des houppiers hors cadre, **tous corrigés** |
| Inspection visuelle des planches | aperçus agrandis ×2 et ×3 | lisibles ; défaut d'ombrage de la vue de dos corrigé |

Non effectué : compilation C++ du module Unreal, ouverture de l'éditeur, exécution des scripts Python dans l'éditeur, tests d'automatisation Unreal, jeu, packaging.

## 5. Qualité visuelle : ce qu'on peut et ne peut pas en dire

- **On ne peut pas juger le rendu HD-2D d'Unreal à partir de ce dépôt.** Les aperçus de `Docs/images` sont des rendus three.js sans Lumen, sans profondeur de champ, sans brume volumétrique, sans bloom. Ils servent uniquement à vérifier proportions et composition.
- La scène est **une base de travail de qualité placeholder**, pas une démonstration aboutie :
  - personnages et décors sont générés par code, sans retouche d'artiste ;
  - les façades ont des embrasures réelles, un encorbellement, des colombages en saillie, des volets, des toitures épaisses avec débords et des cheminées : les silhouettes sont bonnes ;
  - le niveau de détail des textures reste celui d'un prototype.
- Erreurs du projet Godot volontairement évitées :
  - place compacte (19 × 28 m) cadrée par la tour, le rang du fond et un premier plan bas ;
  - éléments placés à la main (pas de répétition procédurale à l'exécution) ;
  - toitures toujours présentes (aucun masquage dynamique) ;
  - matériaux « pixel » plutôt que réalistes ;
  - caméra nouvelle : 28°, FOV 26°, 50 m, ce qui écrase la perspective.
- À juger sur PC, dans l'ordre :
  1. pixels des sprites selon l'anticrénelage (touche 1 ; TSR risque d'adoucir les sprites) ;
  2. dosage de la profondeur de champ (touche 2) ;
  3. ombre des sprites (touche 4) ;
  4. exposition et étalonnage.

## 6. Problèmes rencontrés

1. Unreal est indisponible : cause racine de tous les statuts « non vérifié ».
2. Le push Git LFS est refusé par le proxy ; contourné pour les petites ressources générées, à faire depuis le PC pour le contenu `.uasset`.
3. Les archives Quaternius (Drive, 40 à 55 Mo) ne sont pas récupérables par le connecteur : elles restent hors du laboratoire, ce qui n'est pas bloquant.
4. Incertitudes d'API compensées par des garde-fous :
   - conversion d'axes glTF : détection automatique ;
   - noms Python des propriétés : propriétés renommées et vérifiées ;
   - nœud DitherTemporalAA absent de Python : tramage en HLSL.
5. Le premier cadrage était trop serré et la place vide, constaté sur l'aperçu puis corrigé avant livraison.
6. Une erreur de manipulation Git de ma part (`--amend`) a été rattrapée avant tout push : l'historique publié est propre.

## 7. Disponibilité et coût des assets

- **Décor** : les packs CC0 (Quaternius) ou un pipeline de modélisation simple suffisent pour les volumes. Le caractère HD-2D vient surtout des **matériaux et de la lumière**, que ce laboratoire paramètre. Effort modéré.
- **Personnages** : c'est le vrai coût, quel que soit le moteur. Aucun pack ne couvre le besoin avec une licence compatible. Recommandation : animation 3D rendue en pixel art puis retouchée à la main (Docs/PIPELINE_PERSONNAGES.md). Budget à mesurer sur un personnage test.

## 8. Comparaison argumentée avec le pipeline Godot

| Critère | Unreal (ce laboratoire) | Godot (projet actuel) |
|---|---|---|
| Plafond visuel HD-2D | **Plus haut** : Lumen GI, ombres virtuelles, brume volumétrique, profondeur de champ cinématique, post-process complet, sans développement de shaders | Bon, mais demande plus de travail sur les shaders et le post-process pour approcher le même rendu |
| Autonomie de Claude | **Faible dans le cloud** : aucun moteur exécutable, donc aucune boucle « modifier → exécuter → vérifier » | **Élevée** : Godot 4.7.2 s'installe dans l'environnement cloud (script de configuration existant) et s'exécute sans interface |
| Lisibilité des fichiers pour une IA | Contenu binaire (`.uasset`, `.umap`, Blueprints) : Claude doit passer par Python ou C++ dans l'éditeur | Scènes et ressources en texte (`.tscn`, `.tres`) : lisibles et modifiables directement |
| Poids et outillage | Moteur de plus de 40 Go, Visual Studio, compilation C++ et shaders longues, LFS obligatoire | Léger, itérations rapides |
| Sprites 2D en 3D | Paper2D vieillissant ; composant maison ou PaperZD nécessaires | Sprite3D natif et simple |
| Coût de production des personnages | Identique (problème d'art, pas de moteur) | Identique |

## 9. Recommandation

1. **Ne pas basculer Val'Serra sur Unreal à ce stade.** Le gain visuel est réel en théorie, mais il n'est **pas démontré**. Surtout, la productivité avec Claude chuterait : sans moteur exécutable, chaque itération repose sur vous.
2. **Faire le test de vérité, peu coûteux** : suivre `Docs/PROTOCOLE_WINDOWS.md`. Idéalement, **activer Remote Control** pour que Claude compile, exécute, mesure et corrige lui-même sur votre PC. C'est la seule configuration où l'autonomie sur Unreal peut se comparer honnêtement à Godot.
3. **Décider ensuite** à partir de deux mesures :
   - les captures d'écran d'Unreal, comparées à la meilleure scène Godot ;
   - le nombre d'interventions manuelles nécessaires pour faire tourner ce laboratoire.

   Si Unreal apporte un saut visuel net **et** que Remote Control rend Claude autonome, Unreal devient défendable. Sinon, il vaut mieux investir dans le rendu Godot (shaders d'éclairage, profondeur de champ, brume) et dans le **pipeline personnages**, qui est le vrai goulot d'étranglement dans les deux cas.
