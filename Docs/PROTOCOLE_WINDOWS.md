# Protocole de test sur le PC Windows

> **Mise à jour (28 novembre 2026)** : ce protocole a été exécuté intégralement par Claude lui-même sur le PC, sans intervention manuelle
> (hors deux fenêtres UAC pour installer le toolset MSVC 14.38 et le SDK .NET Framework 4.8).
> La boucle automatisée qui le remplace est décrite dans [PIPELINE_LOCAL.md](PIPELINE_LOCAL.md). Ce document reste valable pour un test manuel.

But : transformer les statuts « réalisé, mais non vérifié » en résultats mesurés. Comptez environ 1 h la première fois, dont une compilation des shaders assez longue.
Chaque étape indique **quoi renvoyer**.
Si une étape échoue, arrêtez-vous là et renvoyez le journal : les corrections suivantes en dépendent.

## 0. Préparation

- Installer Unreal Engine **5.6** (Epic Games Launcher) et Visual Studio 2022 avec « Développement de jeux en C++ ».
- Installer Git LFS : `git lfs install`.
- Cloner le dépôt, puis `git checkout claude/hd2d-lab`.
- Si le moteur n'est pas dans `C:\Program Files\Epic Games\UE_5.6` : `set UE_ROOT=D:\...\UE_5.6`.

## 1. Compilation — `Scripts\Windows\Build.bat`

- **Renvoyer** : la fin de la sortie (succès ou erreurs `error C...` / `LNK...`).
- Le C++ n'a jamais été compilé. Quelques erreurs de compilation sont possibles. Elles se corrigent vite à partir du message exact.

## 2. Génération du contenu — `Scripts\Windows\Setup.bat`

L'éditeur s'ouvre, puis une barre « Val'Serra : construction du laboratoire HD-2D » apparaît. Attendre la fin de la compilation des shaders.

**Renvoyer** :

- `Saved\ValSerra\setup_log.txt` ;
- `Saved\ValSerra\validation_report.json` ;
- `Saved\ValSerra\mesh_import_corrections.json` : il indique si l'import glTF a conservé l'orientation.

Vérifier aussi qu'il existe `Content\ValSerra\Maps\L_Exploration.umap` et `L_Battle.umap`.

## 3. Tests automatisés — `Scripts\Windows\RunTests.bat`

- **Renvoyer** : `Saved\Automation\ValSerra\index.json`, ou la sortie console. 8 tests `ValSerra.*` sont attendus.

## 4. Jeu — bouton Play dans l'éditeur, ou `Scripts\Windows\Play.bat`

Exploration :

- se déplacer contre chaque façade, le puits, l'étal et le muret : les collisions doivent bloquer ;
- tester les touches 1 à 5 ;
- noter les impressions sur les pixels (scintillement, flou, bavure entre cellules) ;
- noter le rendu de l'ombre ;
- noter l'effet de la profondeur de champ.

Combat :

- toucher le Ronceux, ou appuyer sur B ;
- Attaquer, puis Se défendre, jusqu'à la victoire ;
- Entrée pour revenir.

**Renvoyer** :

- des captures d'écran (F9 dans l'éditeur ou commande `HighResShot 1920x1080`) ;
- les observations ;
- `Saved\Logs\ValSerraHD2D.log` si quelque chose ne va pas.

## 5. Optionnel

- `Scripts\Windows\Capture.bat` : capture du cadrage d'exploration.
- `Scripts\Windows\Package.bat` : paquet Windows. **Renvoyer** : succès ou échec, et la taille de `Packaged\`.

## 6. Versionner le contenu généré

```bat
git lfs install
git add Content
git commit -m "Contenu Unreal généré par Setup.bat"
git push
```

Les `.uasset` et `.umap` passent automatiquement par LFS (`.gitattributes`). Vérifier avec `git lfs ls-files`.

## Pour donner plus d'autonomie à Claude

Le plus efficace est de laisser Claude piloter **votre** PC :

1. Installer l'application **Claude desktop** sur le PC Windows.
2. Activer **Remote Control** : Paramètres > Claude Code > Remote Control, puis partager le dossier du dépôt.
3. Ouvrir ensuite une session Claude Code reliée à ce PC.

Claude pourra alors lancer lui-même `Build.bat`, `Setup.bat` et `RunTests.bat`, lire les journaux, corriger et relancer. Il ne pourra toujours pas **voir** l'écran du jeu sans captures. `Capture.bat` et `HighResShot` lui fournissent ces images, qu'il peut examiner.
