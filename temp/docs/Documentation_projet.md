---
title: Documentation projet
---

> **À supprimer avant la remise.** Version du 9 décembre 2026, rédigée d'après le code actuel et le modèle Moodle `ExempleDocumentationProjet.2026.pdf` (cinq pages au plus, Ed #35). Elle décrit le projet **une fois la partie D de la recette terminée** (fiches L1 à L15). Il ne reste à remplir que les cases **À COMPLÉTER** : versions relevées à la fiche A2, code d'erreur observé au test T7, observations de la VM. Les trois « vérifié » du début ne sont vrais qu'après la fiche L8 et la partie F : `temp/outils/verifier_vis.py` le contrôle. Puis exporter en PDF sous le nom `Documentation_projet.pdf`.

**Titre projet :** Binairo 2026

**Auteurs :** Louis Pédelaborde, Romeo Mugnier de Almeida, Raphaël Pical

Les noms des auteurs sont renseignés dans tous les fichiers sources : vérifié (en-têtes C et MATLAB ; *VI Properties › Documentation* des 20 VIs)\
L'archive soumise contient tous les fichiers demandés (éventuellement plus) : vérifié\
L'archive soumise contient un jeu de fichiers pdf résultats : vérifié (dossier `Resultats`)

**Le projet doit être évalué sur :** VM

| | |
|---|---|
| OS + version | Windows 11, **À COMPLÉTER** (`winver`) |
| Plateforme de test (VM ou machine perso) | VM STI_Windows11 |
| Compilateur C + version | Visual Studio **À COMPLÉTER** (*Help › About*), Release x64, `/W4`, `/TC`, `/MT` |
| Matlab + version | **À COMPLÉTER** (`version`) |
| LabVIEW + version | **À COMPLÉTER** (*Help › About LabVIEW*) |

## Liste fichiers C (sous-dossier `OCR`)

- `main.c` – programme principal : arguments, seuils, écriture de `CellValue.txt`
- `reconnaissance.c` / `reconnaissance.h` – lecture de `Cell.bin`, comparaison aux modèles, choix du symbole ; constantes et codes d'erreur
- `FontRasterized_0_1.h` – modèles 32 × 32 des chiffres 0 et 1 (fourni, non modifié)
- `OCR.sln`, `OCR.vcxproj`, `OCR.vcxproj.filters` – projet Visual Studio

## Liste fichiers LabVIEW

- `BinairoSolver.vi` – programme principal (face avant : image, seuils, options, matrice reconnue, Diagnostic, error out)
- Image : `LireImage.vi` (lecture du PNG, conversion noir/blanc) ; `ComputeRowsCols.vi` (nombre de lignes et de colonnes, position des traits) ; `EtendueNoire.vi` (premier et dernier pixel noir) ; `IntervallesNoirs.vi` (début et fin de chaque trait) ; `ComputeCellRect.vi` (rectangle d'une case)
- OCR : `LireCase.vi` (traite une case de bout en bout) ; `EcrireCellule.vi` (écrit `Cell.bin`) ; `CommandeOCR.vi` (ligne de commande d'OCR.exe) ; `AnalyserResultatOCR.vi` (lit `CellValue.txt` → 0, 1 ou NaN)
- MATLAB : `GenererScript.vi` (écrit `solve.m`) ; `LancerMatlab.vi` (lance MATLAB et attend la fin) ; `VerifierPDF.vi` (contrôle le PDF créé)
- Fichiers et erreurs : `SupprimerResultat.vi`, `LireTexte.vi`, `EcrireTexte.vi`, `TexteCheminValide.vi`, `ErreurSi.vi` (crée une erreur si une condition est vraie)
- Tests (non appelés par le programme) : `TestComputeRowsCols.vi`, `TestGeometrie.vi`
- Types : `SeuilsOCR.ctl`, `OptionsBinairo.ctl`, `LignesGrille.ctl`, `RectangleCellule.ctl` ; projet `Binairo.lvproj`

## Liste fichiers Matlab

- `solve.m` – script principal créé par LabVIEW
- `SolveBinairo.m` – résolution (fonctions locales `DirectValues`, `CheckValidMove`, `CheckVectorOk`, `CheckVectorUniqueOk`)
- `GrilleBinairoValide.m` – format et règles du Binairo sur toute la grille
- `DisplayBinairo.m` – dessin de la grille et enregistrement en PDF
- `CheminPdfBinairo.m` – nom du PDF à partir du nom du PNG

## Liste autres fichiers significatifs

- `OCR.exe` – exécutable Windows x64
- `Resultats/<image>/` – `Cell.bin` (dernière case traitée), `CellValue.txt`, `solve.m` et `Binairo_XXX.pdf` produits sur la VM pour chaque image fournie
- Tous les fichiers sont dans le dossier de `BinairoSolver.vi` ; aucun chemin absolu n'est enregistré

## Flux de données entre les applications

`Binairo_XXX.png` → **LabVIEW** (lecture, détection de la grille, découpe d'une case) → `Cell.bin` → **OCR.exe** `"<dossier>\Cell.bin" 88 90 90` → `CellValue.txt` → **LabVIEW** (0, 1 ou NaN par case, matrice B) → `solve.m` → **MATLAB** `matlab -wait -sd "<dossier>" -batch "run('solve.m')"` → `Binairo_XXX.pdf`.

- `Cell.bin` : hauteur puis largeur (entiers 32 bits non signés, little-endian), puis hauteur × largeur octets valant 0 (blanc) ou 1 (noir), ligne par ligne.
- `CellValue.txt` : une ligne `d:'<symbole>', <pourcentage>%` ; symbole `0`, `1` ou `-1` (case vide). OCR.exe est lancé avec le dossier du VI comme dossier courant.
- `solve.m` : matrice `B` (0, 1, NaN), nom du PNG, appel de `SolveBinairo` puis `DisplayBinairo`, ouverture du PDF si l'option *Open pdf* est cochée.

## Algo C succinct

1. Vérifier les arguments ; retirer d'éventuelles apostrophes autour du chemin ; chaque seuil doit être écrit en chiffres et valoir de 1 à 99 (`atoi`).
2. Lire hauteur et largeur (`fread`), vérifier qu'elles sont dans [50..1000], allouer la case (`malloc`), lire tous les pixels en une fois, vérifier qu'ils valent 0 ou 1.
3. Pour 0 puis 1 : déplacer le modèle 32 × 32 sur toutes les positions de la case, compter les pixels identiques, garder le maximum en % de 1024.
4. Retenir les chiffres dont le pourcentage atteint leur seuil ; si les deux l'atteignent, garder le plus grand écart au seuil (avertissement).
5. Sinon, la case est vide si son pourcentage de pixels blancs dépasse le seuil vide (ordre 0, 1, puis vide : addendum du 30.10).
6. Écrire `CellValue.txt`.

## Gestion des erreurs en C

Code de retour 0 = succès. En cas d'erreur : message `OCR : …` sur `stderr` (cause système donnée par `perror` si un fichier ne s'ouvre pas), `CellValue.txt` vidé pour qu'un ancien résultat ne soit jamais relu. Les avertissements écrivent `OCR avertissement : …` sur `stderr` et rendent 0.

| Situation | Comportement |
|---|---|
| Nombre d'arguments différent de 4 | code 2 et stop |
| Seuil qui n'est pas un entier de 1 à 99 (`0`, `100`, `88.5`, `-5`, `abc`) | code 2 et stop |
| `Cell.bin` impossible à ouvrir (absent, droits) ; mémoire insuffisante | code 4 et stop |
| En-tête incomplet, largeur ou hauteur hors de [50..1000] | code 3 et stop |
| Pas assez de pixels ; pixel différent de 0 et 1 | code 3 et stop |
| Trop de pixels | avertissement, pixels en trop ignorés, code 0 |
| Ni 0, ni 1, ni case vide | code 5 et stop |
| 0 et 1 au-dessus de leur seuil | avertissement, plus grand écart au seuil retenu, code 0 ; écarts égaux : code 7 et stop |
| `CellValue.txt` impossible à écrire | code 6 et stop |

Fichiers Moodle, seuils 88/90/90 : `Cell0.bin` → `d:'0', 97.167969%` ; `Cell1.bin` → `d:'1', 97.753906%` ; `CellEmpty.bin` → `d:'-1', 88.166545%` (Moodle : 88.166542 %) ; `Cell_01_rect.bin` → `d:'1', 97.753906%` avec avertissement ; `BadCell_1.bin` → code 3.

## Algo LabVIEW succinct

1. Le chemin choisi doit être non vide et finir par `.png` ; le dossier de travail est celui de `BinairoSolver.vi`.
2. `LireImage` : *Read PNG File*, contrôle des dimensions, conversion 1 bit (noir ≈ luminance < 128).
3. `ComputeRowsCols` : le bord est le premier pixel noir ; une ligne et une colonne d'analyse sont placées 10 pixels plus loin ; chaque suite de pixels noirs est un trait ; nombre de cases = traits − 1 ; refus si lignes ≠ colonnes, nombre impair ou case hors de 50 à 1000 pixels.
4. Suppression de l'ancien `solve.m` et de l'ancien PDF ; contrôle de la présence d'`OCR.exe`.
5. Deux boucles `For` (lignes, colonnes) : `ComputeCellRect` découpe la case juste à l'intérieur des traits, `EcrireCellule` écrit `Cell.bin`, OCR.exe est lancé par *System Exec* (attente de la fin), `AnalyserResultatOCR` traduit `CellValue.txt` en 0, 1 ou NaN. La matrice et l'erreur passent par des *shift registers*.
6. Si *Solve with Matlab* est coché : `GenererScript` écrit `solve.m`, `LancerMatlab` lance MATLAB en mode batch, `VerifierPDF` contrôle le PDF. Décoché : MATLAB n'est pas appelé (Ed #70) et seule la matrice reconnue est affichée.
7. *Open pdf* : le script ouvre le PDF avec le lecteur par défaut (`uiopen`).

## Gestion des erreurs en LabVIEW

Chaque sous-VI a un `error in` et un `error out` ; si une erreur arrive en entrée, il ne fait rien et la transmet (cas *Error*). Nos erreurs sont créées par `ErreurSi.vi` avec un code négatif (convention du cours, LV2) et injectées dans le fil d'erreur : les cases suivantes ne sont plus traitées, MATLAB n'est pas lancé, et l'erreur s'affiche dans `error out`. Les messages d'OCR.exe et de MATLAB sont recopiés dans l'indicateur *Diagnostic*.

| Situation | Comportement |
|---|---|
| Fichier choisi vide ou pas `.png` | err -7010 |
| PNG illisible (`BadBinairo.png`) | erreur de *Read PNG File* **À COMPLÉTER** (code observé au test T7) |
| Image hors de 32 à 4096 pixels | err -6101 (LireImage), -6102 (ComputeRowsCols) |
| Lignes d'analyse hors de l'image ; aucun pixel noir | err -6103 ; err -6104 |
| Pas un Binairo : lignes ≠ colonnes ou nombre impair (`Binaro_5x6_Bad_cropped.png`) | err -6105 |
| Case de moins de 50 ou plus de 1000 pixels | err -6106, -6107 ; indice de case hors grille -6108 |
| `OCR.exe` absent ou renommé | err -7011, avant la première case |
| Ancien résultat remplacé par un dossier | err -7002 |
| `Cell.bin` non écrit (case hors 50..1000) | err -7003 |
| Seuil qui n'est pas un entier de 1 à 99 | err -7004, OCR non lancé |
| OCR.exe rend un code non nul (ex. `Binairo_6x6_smiley.png` : ni 0, ni 1, ni case vide) | err -7006 avec ligne, colonne et message d'OCR |
| `CellValue.txt` mal formé | err -7005 (symbole), -7012 (trop court), -7013 (fin de ligne), -7014 (format) |
| Avertissement d'OCR (code 0) | pas d'erreur, texte dans *Diagnostic* |
| MATLAB rend un code non nul (erreur dans le script, fichier `.m` manquant) | err -7008, sortie de MATLAB dans *Diagnostic* |
| `matlab.exe` choisi invalide ; dossier de travail invalide | err -7009 ; err -7015 |
| PDF absent ou vide après MATLAB | err -7007 |

## Algo Matlab succinct

`SolveBinairo` vérifie la grille de départ (`GrilleBinairoValide`), puis `DirectValues` parcourt les cases vides (une boucle) et remplit celles qui n'acceptent qu'une valeur, tant que la grille change. S'il reste des cases vides, 0 puis 1 sont essayés dans la première, avec un appel récursif ; un échec ramène à la grille d'avant l'essai. Les règles d'une ligne ou d'une colonne sont testées sans boucle (`sum`, comparaisons décalées, `any`), l'unicité avec `isequal`. `DisplayBinairo` dessine la grille (chiffres de départ en noir gras, chiffres trouvés en bleu gras, nom du fichier en haut à gauche, date et heure en haut à droite, `== Error ==` en rouge si la grille n'a pas de solution) et l'enregistre en PDF avec `print`.

## Gestion des erreurs en Matlab

Une grille mal formée (pas carrée, taille impaire, valeur autre que 0, 1 ou NaN) ou sans solution n'arrête pas MATLAB : `SolveBinairo` rend `ok = 0` et le PDF montre la grille de départ avec `== Error ==` (`Binairo_4x4_Bad_cropped.png`). Une vraie erreur du script fait sortir MATLAB avec un code non nul, transformé en err -7008 par LabVIEW.

## Autres informations utiles, problèmes rencontrés ou commentaires

- Résultats attendus (simulation de la chaîne et tests sur la VM) : `Binairo_6x6.png`, `Binairo_6x6_rect.v2.png`, `Binairo_8x8.png`, `Binairo_8x8b.png` résolus ; `Binairo_4x4_Bad_cropped.png` → PDF `== Error ==` ; `Binaro_5x6_Bad_cropped.png` → -6105 ; `Binairo_6x6_smiley.png` → -7006 (ligne 1, colonne 2) ; `BadBinairo.png` → erreur de *Read PNG File*.
- Les VIs ont été construits avec LabVIEW 2026 sur Mac puis enregistrés pour la version de la VM (*Save for Previous Version*). Aucun texte accentué dans les VIs : les accents tapés sur Mac s'affichent mal sous Windows.
- Aide IA : des assistants IA ont été utilisés pour le code C et MATLAB, la recette de construction LabVIEW et un audit du projet. **À COMPLÉTER** : outils utilisés et où trouver les conversations.
- **À COMPLÉTER** : messages MATLAB ignorés, durée d'une exécution, comportement si le PDF est encore ouvert (test T14).
