# Binairo 2026 — dernière recette

Ce qu'il reste à faire après les tests du 11 décembre\
Version du 11 décembre 2026 · Louis Pédelaborde, Romeo Mugnier de Almeida, Raphaël Pical

**💡 COMMENT UTILISER CE DOCUMENT**

Même règles que la recette finale (`temp/Recette_finale_29-11.md`) : une case ☐ = une action, compare avec **✅ TU DOIS VOIR**, si ce n'est pas pareil fais une capture d'écran et envoie-la à Romeo.

**État au 11.12 au soir :** les VIs sont sur GitHub, enregistrés pour LabVIEW 2025 (fiche L13 faite), et ils tournent sur la VM. Le contrôle automatique (partie H) ne trouve plus que les 4 points R1 à R4. Le premier test sur la VM a trouvé R0b, R0c et R0d (bloquants).

| Fiche | Qui | Quoi | Durée | ✓ |
|----|----|----|----|----|
| **R0b** | LabVIEW | **Obligatoire** : LireCase lit CellValue.txt avec le chemin complet | 5 min | ☐ |
| **R0c** | LabVIEW | **Obligatoire** : LancerMatlab construit une commande MATLAB correcte | 15 min | ☐ |
| **R0d** | LabVIEW | **Obligatoire** : une espace entre les valeurs de la matrice | 3 min | ☐ |
| **R1** | LabVIEW | 3 messages d'erreur à remplacer | 5 min | ☐ |
| **R2** | LabVIEW | Noms des seuils sans retour à la ligne | 3 min | ☐ |
| **R3** | LabVIEW | Toute la face avant visible sur l'écran de la VM | 15 min | ☐ |
| **R4** | LabVIEW | *Facultatif* : espaces en trop dans 4 étiquettes | 3 min | ☐ |
| **R5** | LabVIEW | Enregistrer pour LabVIEW 2025 et envoyer le zip à Romeo | 5 min | ☐ |
| **R6** | Romeo | Contrôle, GitHub, puis VM de zéro, tests T1 à T19 et remise | 1 h 30 | ☐ |

**⚠️ OÙ TRAVAILLER : SUR LA VM**\
Faites R1 à R5 **sur la VM** (vdi.epfl.ch marche depuis n'importe quel ordinateur). R3 dépend de la taille de l'écran de la VM : sur le Mac, on ne la voit pas.

## R0 Préparer la VM

1. Sur GitHub (`https://github.com/Midiansi/projet-binairo`) : bouton vert **Code** → **Download ZIP**.
2. Dans Téléchargements : clic droit sur le zip → **Extract All…** → **Extract**. **Ne pas** ouvrir les fichiers depuis l'intérieur du zip.
3. Ouvre LabVIEW → menu **View › Manage Trusted Files** → ajoute le dossier `projet-binairo-main` que tu viens d'extraire → OK.
4. Ouvre `labview\Binairo.lvproj`, puis **BinairoSolver.vi**.

**✅ TU DOIS VOIR**\
La flèche Run est entière.

**🛑 SI LA FLÈCHE EST CASSÉE AVEC « untrusted location »**\
Le dossier n'est pas encore de confiance : refais l'étape 3, puis **ferme complètement LabVIEW** (Don't Save) et rouvre.

## R0b LireCase lit CellValue.txt avec le chemin complet (OBLIGATOIRE)

**Fichier :** LireCase.vi · **Durée :** 5 min · **Trouvé le :** 11.12, premier test T1 sur la VM

**Pourquoi :** T1 s'arrête à la première case avec l'erreur **1430** (« The path is empty or relative ») dans `LireTexte.vi -> LireCase.vi`. Le chemin complet de `CellValue.txt` est bien construit (Build Path avec `Dossier`), mais il ne va qu'à **SupprimerResultat**. **Lire Texte** reçoit directement la constante `CellValue.txt`, sans dossier : LabVIEW refuse. Sans cette fiche, aucun Binairo n'est lu.

1. Ouvre **LireCase.vi**, diagramme (Ctrl+E). Fais défiler pour voir à la fois la constante `CellValue.txt` (à gauche) et l'icône **Lire Texte** (à droite).
2. **Vérifie d'abord :** triple-clic sur le fil bleu-vert qui entre dans **Lire Texte** par la gauche (il remonte du bas du diagramme). Tout le fil s'allume : il doit partir de la constante `CellValue.txt`.
3. Touche Suppr, puis Ctrl+B.
4. Approche la souris du **bord droit** du **Build Path** relié à `CellValue.txt` (sa sortie, d'où part le fil vers SupprimerResultat) jusqu'à voir la bobine → clic → va sur l'entrée de **Lire Texte** où arrivait le fil supprimé → clic.
5. Flèche Run entière ? Enregistre.

**✅ TU DOIS VOIR**\
Triple-clic sur le fil qui entre dans Lire Texte : il part de la **sortie du Build Path**, et non plus de la constante. Test T1 : plus d'erreur 1430.

**🛑 SI À L'ÉTAPE 2 LE FIL PART DU BUILD PATH**\
Ne supprime rien : fais une capture d'écran et envoie-la à Romeo.

## R0c LancerMatlab construit une commande MATLAB correcte (OBLIGATOIRE)

**Fichier :** LancerMatlab.vi · **Durée :** 15 min · **Trouvé le :** 11.12, test T1 sur la VM (après R0b)

**Pourquoi :** T1 lit bien les 36 cases, puis s'arrête sur l'erreur **5** de **System Exec.vi**. La commande envoyée était :

    "C:\...\Pedelaborde_MugnierDeAlmeida_Pical" -wait -sd "" -batch "run('solve.m')"

Windows essaie donc de lancer **le dossier** au lieu de MATLAB. Deux problèmes, apparus avec la fiche L6 (comparaison avec la version GitHub d'avant) :

- les deux entrées du **Format Into String** sont **inversées** : le dossier arrive dans le 1er `%s` (place de MATLAB) et le chemin de MATLAB dans le 2e (place du dossier) ;
- le cas « champ Executable MATLAB **vide** → lancer `matlab` » a été supprimé avec les deux contrôles enlevés.

1. Ouvre **LancerMatlab.vi**, diagramme. Ctrl+F → **Text** → `-wait -sd` → **Find** : c'est la constante du **Format Into String** `"%s" -wait -sd "%s" -batch "run('solve.m')"`.
2. Ctrl+H, puis survole les deux fils qui entrent dans ce Format Into String (sous la constante) : l'entrée **1** doit recevoir MATLAB, l'entrée **2** le dossier. Aujourd'hui c'est l'inverse.
3. Supprime ces deux fils (un clic sur chacun → Suppr), puis Ctrl+B.
4. Relie le fil du **dossier** à l'entrée **2**.
5. Pour l'entrée **1**, pose (loupe de la palette) un **Empty String/Path?** et un **Select**.
   - Relie le fil du chemin **Executable MATLAB** à l'entrée de **Empty String/Path?**, et sa sortie à l'entrée **s** (milieu) du Select.
   - Clic droit sur l'entrée **t** (haut) du Select → **Create › Constant** → tape `matlab`.
   - Relie la sortie du **Path To String** (le texte du chemin de MATLAB) à l'entrée **f** (bas) du Select.
   - Relie la sortie du Select à l'entrée **1** du Format Into String.
6. Ctrl+B. Flèche Run entière ? Enregistre.

**✅ TEST**\
Champ « Executable MATLAB » **vide**, T1 : MATLAB se lance, le PDF est créé, error out vide. Puis T9 (un `matlab.exe` qui n'existe pas) : une erreur dans error out, pas de PDF.

**🛑 SI CE N'EST PAS CLAIR**\
Fais une capture du diagramme de LancerMatlab (plusieurs captures en faisant défiler) et envoie-la à Romeo.

## R0d Une espace entre les valeurs de la matrice (OBLIGATOIRE)

**Fichier :** AnalyserResultatOCR.vi · **Durée :** 3 min · **Trouvé le :** 11.12, `solve.m` du test T1

**Pourquoi :** `solve.m` contient `NaN0NaNNaNNaNNaN;` : les valeurs sont collées. MATLAB lit ça comme un seul nom inconnu et s'arrête. BinairoSolver met les textes des cases bout à bout sans séparateur (déjà le cas avant la recette). Le plus simple : chaque valeur se termine par une espace.

1. Ouvre **AnalyserResultatOCR.vi**, diagramme. Les trois constantes roses `0`, `1` et `NaN` sont dans les cas d'une Case Structure (flèches du sélecteur en haut du cadre pour passer d'un cas à l'autre).
2. Pour chacune : double-clic dans la constante → touche Fin → tape **une espace** → clic à côté.
3. Enregistre.

**✅ TEST**\
T1 : « Matrice reconnue » affiche `NaN 0 NaN NaN NaN NaN ;` (valeurs séparées), et `solve.m` aussi.

## R1 Remplacer 3 messages d'erreur

**Fichiers :** LireImage.vi, ComputeRowsCols.vi, BinairoSolver.vi · **Durée :** 5 min

**Pourquoi :** les codes -8001, -8002, -8003 sont bons, mais leurs messages sont encore les anciens. C'est ce que le professeur lit dans error out.

Pour chaque ligne :

1. Ouvre le VI, diagramme (Ctrl+E). Ctrl+F → **Text** → tape le début de l'ancien message → **Find**.
2. Double-clique dans la constante **Message** trouvée → Ctrl+A → tape le nouveau message (copie-le exactement, **sans accents**).
3. Ne touche pas à la constante **Code**. Enregistre (Ctrl+S), coche la ligne.

| ✓ | VI | Ancien message (à chercher) | Code | Nouveau message (à copier) |
|----|----|----|----|----|
| ☐ | LireImage | `Dimensions PNG invalides` | -8001 | `Image PNG de taille invalide.` |
| ☐ | ComputeRowsCols | `La grille doit avoir au moins deux lignes` | -8002 | `Pas un Binairo : lignes et colonnes differentes ou impaires.` |
| ☐ | BinairoSolver | `Choisir un fichier PNG sans caractere de controle` | -8003 | `Choisir un fichier .png.` |

**✅ TEST**\
Lance BinairoSolver.vi avec le champ Image PNG **vide** : error out = **-8003** avec `Choisir un fichier .png.`

## R2 Noms des seuils sans retour à la ligne

**Fichier :** SeuilsOCR.ctl · **Durée :** 3 min

**Pourquoi :** les deux premiers champs s'appellent encore `vide⏎⏎vide⏎vide⏎` et `zero⏎` (avec des retours à la ligne cachés).

1. Dans la fenêtre du projet, double-clic sur **SeuilsOCR.ctl**.
2. Double-clique sur le nom du **premier** champ → Ctrl+A → tape `vide` → clique dans le vide à côté.
3. Même chose pour le **deuxième** champ : `zero`. Le troisième (`un`) est déjà bon.
4. Vérifie les valeurs : **88**, **90**, **90**.
5. Menu **File › Apply Changes**, puis enregistre.
6. Ouvre **CommandeOCR.vi**, diagramme : le nœud **Unbundle By Name** doit afficher `vide`, `zero`, `un`, et la flèche Run doit être entière.

**🛑 SI LE NŒUD EST NOIR OU LA FLÈCHE CASSÉE**\
Clique sur chaque ligne du nœud et choisis le bon nom : 1re ligne `vide`, 2e `zero`, 3e `un`.

## R3 Toute la face avant visible sur l'écran de la VM

**Fichier :** BinairoSolver.vi · **Durée :** 15 min · **Source :** fiche L11, étape 9

**Pourquoi :** sur la VM, **error out** est sous le bas de l'écran. Le 11.12, un test sans image s'est arrêté sur -8003 et personne n'a vu l'erreur. Le professeur doit voir les erreurs sans faire défiler.

1. Ouvre **BinairoSolver.vi**, face avant. Agrandis la fenêtre (double-clic sur la barre de titre).
2. Ferme la palette **Controls** si elle est ouverte (elle cache une partie de la face avant).
3. Fais défiler jusqu'à **error out**. Fais-le glisser dans la **zone vide à droite du cadre Options** (sous `Executable MATLAB`).
4. Si **Diagnostic** ou **Matrice reconnue** dépassent encore en bas : clique dessus et tire leur bord du bas vers le haut. **Matrice reconnue** doit garder la place pour **8 lignes** (matrice 8×8).
5. Ne réduis pas **Image Originale** : elle doit montrer `Binaro_5x6_Bad.png` sans barres de défilement (fiche L11).
6. Enregistre.

**✅ TU DOIS VOIR**\
Fenêtre agrandie, **sans faire défiler** : `Image PNG`, `Executable MATLAB`, `Seuils`, `Options`, `Image Originale`, `Matrice reconnue`, `Diagnostic` et `error out`.

## R4 Espaces en trop dans 4 étiquettes (facultatif)

**Durée :** 3 min · Seulement s'il reste du temps.

Double-clique sur l'étiquette → Ctrl+A → tape la nouvelle → clique à côté → enregistre.

| ✓ | VI | Étiquette actuelle | Nouvelle étiquette |
|----|----|----|----|
| ☐ | LireCase | `Dossier ` | `Dossier` |
| ☐ | LireImage | `Hauteur ` et `hauteur ` | `Hauteur` et `hauteur` |
| ☐ | EcrireCellule | `hauteur ` | `hauteur` |

**⚠️ NE TOUCHE À AUCUNE AUTRE ÉTIQUETTE**\
En particulier pas aux noms à l'intérieur des clusters.

## R5 Enregistrer pour LabVIEW 2025 et envoyer

**Durée :** 5 min · **Quand :** après R1 à R3 (et R4)

**Pourquoi :** sur la VM, Ctrl+S enregistre en LabVIEW **2026 Q1**. Le rendu doit rester en **2025** pour s'ouvrir partout.

1. Vérifie que la flèche Run de BinairoSolver.vi est entière.
2. Dans la fenêtre du **projet** : **File › Save for Previous Version…**
3. Choisis **la même version que le 11.12** : LabVIEW **2025** (s'il y a 2025 Q1 et 2025 Q3, prends **2025 Q1**) → **Save**.
4. Choisis un **nouveau dossier vide** : `Binairo_LV2025_v2`.
5. Clic droit sur ce dossier → **Send to › Compressed (zipped) folder**. Envoie le zip à Romeo.

**✅ TU DOIS VOIR**\
Dans `Binairo_LV2025_v2` : 17 `.vi`, 4 `.ctl` et `Binairo.lvproj`.

## R6 Romeo : contrôle, tests et remise

**Durée :** 1 h 30 · **Où :** VM, en partant de zéro (les fichiers de la VM du 11.12 sont perdus à la fermeture)

**Ce qui a été fait le 11.12 au soir :** T1 complet (OCR → MATLAB → PDF) sur la VM, avec R0b, R0d et une rustine provisoire pour R0c. Ces modifications étaient seulement sur la VM : elles sont à refaire proprement dans R0b, R0c, R0d. Rien à récupérer de cette soirée.

**Contrôle et GitHub**

1. ☐ Passer le zip `Binairo_LV2025_v2` à Claude : contrôle `verifier_vis.py --version 25`, puis mise sur GitHub.

**Préparer la VM (comme le 11.12)**

2. ☐ GitHub → **Code** → **Download ZIP** → **Extract All** (supprimer d'abord l'ancien dossier `projet-binairo-main` s'il existe).
3. ☐ Ouvrir `projet-binairo-main\projet-binairo-main\c\OCR.sln` → **Release**, **x64** → **Build › Build Solution**.
4. ☐ Dans `projet-binairo-main\projet-binairo-main\temp\outils` : barre d'adresse → `cmd` → `assembler_rendu.bat`. Attendu : `VIs : 17`, `.ctl : 4`, `.m : 2`, `dossier OCR : 7`.
5. ☐ LabVIEW : **View › Manage Trusted Files** → ajouter `projet-binairo-main`.

**Tests : toute la partie F de la recette finale (T1 à T19)** — dans `Pedelaborde_MugnierDeAlmeida_Pical`, fermer chaque VI avec **Don't Save**

6. ☐ Ouvrir `BinairoSolver.vi`, fenêtre agrandie : tout visible sans défiler, error out compris (R3).
7. ☐ Image PNG **vide** : error out = **-8003**, `Choisir un fichier .png.`
8. ☐ T1 à T19 (recette finale, partie F). Après T1, T2, T4 à T7 et T19 : copier `Cell.bin`, `CellValue.txt`, `solve.m` et le PDF (ceux qui existent) dans `Pedelaborde_MugnierDeAlmeida_Pical\Resultats\<nom de l'image>\`.
9. ☐ Noter le code d'erreur de T7 pour la documentation.

**Remise (fiche E2 de la recette finale)**

10. ☐ Remplir les 2 derniers `……` de `temp/docs/Documentation_projet.docx` : code d'erreur du test T7, noms des outils IA (Claude le fait et le met sur GitHub).
11. ☐ Exporter la documentation en PDF : `Documentation_projet.pdf`, dans `Pedelaborde_MugnierDeAlmeida_Pical`.
12. ☐ Exporter **toutes** les conversations IA en PDF dans `Transcripts_IA`, dans `Pedelaborde_MugnierDeAlmeida_Pical`.
13. ☐ `Resultats` contient un sous-dossier par image de Moodle (T1, T2, T4 à T7, T19).
14. ☐ Clic droit sur `Pedelaborde_MugnierDeAlmeida_Pical` → **Send to › Compressed (zipped) folder**.
15. ☐ Dézipper ce zip dans un autre dossier, l'ajouter dans **Manage Trusted Files**, refaire T1 depuis là.
16. ☐ Déposer le zip sur Moodle (seule la dernière soumission compte).

**⚠️ DANS `Pedelaborde_MugnierDeAlmeida_Pical` : TOUJOURS « DON'T SAVE »**\
En fermant un VI sur la VM, LabVIEW propose d'enregistrer. Enregistrer le passerait en LabVIEW 2026 Q1, et LabVIEW 2025 ne pourrait plus l'ouvrir.
