# Binairo 2026

Ce qu'il reste à faire sur le code — recette pas à pas\
Version du 29 novembre 2026, mise à jour le 9 décembre 2026 · Louis Pédelaborde, Romeo Mugnier de Almeida, Raphaël Pical

**💡 COMMENT UTILISER CE DOCUMENT**

1.  La partie **0** est **déjà faite** (par la personne C / MATLAB) : lis-la pour savoir ce qui a changé. Puis fais les parties **dans l'ordre** (A, puis B, C, D, E, F).
2.  Une case ☐ = **une seule action**. Fais-la, puis coche-la au crayon.
3.  Après les étapes, regarde le cadre vert **« TU DOIS VOIR »**. Si ce que tu vois est pareil : continue.
4.  Si ce n'est **pas** pareil : **arrête-toi**. Fais une capture d'écran et envoie-la à la personne C / MATLAB (voir partie G, page des problèmes).
5.  Ne saute aucune étape, même si elle paraît évidente.

- **✅ TU DOIS VOIR** : le résultat attendu. Compare avec ton écran ; pareil → continue.
- **⚠️ ATTENTION** : piège fréquent. Lis-le avant de faire l'étape.
- **🛑 SI ÇA NE MARCHE PAS** : que faire. Suis exactement ce qui est écrit.
- **💡 ASTUCE** : aide facultative.
- `Texte en code` : à recopier exactement, lettre par lettre.

**⚠️ RÈGLE D'OR POUR LABVIEW**\
Dans LabVIEW, n'écris **jamais d'accents** (é, è, à, ç…) dans les messages, étiquettes et descriptions. Un « é » tapé sur Mac devient « Ã© » sur la VM Windows. Écris « examinee », pas « examinée ».

# Vue d'ensemble

Qui fait quoi, où, dans quel ordre

**0. Déjà fait par la personne C / MATLAB** — audit complet, code C et MATLAB, tests, cette recette ✔

**A. Préparer** — récupérer les fichiers, noter les versions de la VM (15 min)

**B. C** — personne C — compiler OCR.exe (projet fourni) + tests, sur la VM (20 min)

**C. MATLAB** — personne MATLAB — lancer les tests, sur la VM (15 min)

**D. LabVIEW** — personne LabVIEW — 15 corrections dans les VIs (3 à 4 h)

**E. Assembler** le dossier (script), puis **F. Tests finaux** sur la VM (1 h)

| Partie | Qui | Où | Fiches |
|----|----|----|----|
| **0. Déjà fait** | personne C / MATLAB | — | ✔ terminé |
| **A. Préparer** | tout le monde | VM + ordinateur perso | A1, A2, A3 |
| **B. C** | personne C | VM Windows | C8, C9 |
| **C. MATLAB** | personne MATLAB | VM Windows | M5, M6 |
| **D. LabVIEW** | personne LabVIEW | Mac (LabVIEW 2026), puis VM | L1 à L15 |
| **E. Assembler** | tout le monde | VM | E1, E2 |
| **F. Tests finaux** | tout le monde | VM | T1 à T20 |

**🆕 CE QUI A CHANGÉ LE 9 DÉCEMBRE**

- **C8** : le projet Visual Studio est fourni (`c\OCR.sln`) : on l'ouvre et on compile.
- **M6 + nouvelle fiche L15** : le professeur a tranché (Ed #70) : « Solve with Matlab » décoché = MATLAB **pas lancé**.
- **E1** : le dossier de rendu est créé par le script `temp\outils\assembler_rendu.bat`. **E2** : remise du zip.
- **Tests** : T5 et T6 avec les images recadrées du 1.12 ; T12 modifié ; nouveaux T19 (smiley, 3.12) et T20.
- **Documentation** rédigée (`temp/docs/Documentation_projet.md`) ; **partie H** faite par un script.

**⚠️ LES DEUX FICHES LES PLUS IMPORTANTES**

- **L5** est **obligatoire** : sans elle, le nouveau programme C fait s'arrêter LabVIEW au moindre avertissement.
- **L13** (conversion de version) se fait **tout à la fin** de la partie D, jamais avant.

# 0. Déjà fait par la personne C / MATLAB

C, MATLAB, tests et audit complet du projet · rien à refaire · reste pour elle : fiches C8, C9, M5, M6 et la vérification finale (partie H)

## 0.1 Audit de tout le projet

- Relecture complète de la donnée (rev. 4), de l'addendum (rev. 3), des exercices C, MATLAB et LabVIEW, des slides du cours et des **59 fils du forum Ed** ; comparaison point par point avec notre code.
- Contrôle des **20 VIs** : quelles corrections des recettes précédentes sont bien appliquées (en-tête de Cell.bin, case vide -1, découpe à l'intérieur des traits, lancement de MATLAB, ordre des seuils) et lesquelles manquent. Ce qui manque est devenu la partie D de cette recette.
- Simulation de toute la chaîne (image → cases → OCR → matrice) sur les **6 images du cours**, y compris la nouvelle `Binairo_8x8b.png` du 25.11 : toutes les cases sont reconnues.
- Repérage des risques pour la VM : version de LabVIEW (2026 contre 2025), chaîne jamais lancée sous Windows, dossier unique obligatoire.

## 0.2 Programme C (dossier `c`) — personne C

- Code réécrit simplement, avec ce qui a été vu au cours : `fread` de la hauteur et de la largeur, `malloc`, seuils vérifiés (chiffres seulement, de 1 à 99) puis convertis avec `atoi`, codes d'erreur `kErr_…`, `goto` uniquement pour la gestion des erreurs.
- Fonctions de l'exercice OCR : `GetDigitBitmapBit`, `GetCellBit`, et `PrintDigit` / `PrintCell` pour le débogage (activées avec `AFFICHER_DEBUG`).
- Les deux **warnings** de l'addendum ne bloquent plus le programme : pixels en trop ignorés ; si 0 et 1 dépassent tous deux leur seuil, le plus grand écart au seuil est retenu. Message `OCR avertissement : …` sur stderr, code de retour 0.
- Quand un fichier ne s'ouvre pas, `perror` donne la **cause exacte** (fichier absent, droits d'accès).
- `CellValue.txt` est écrit dans le dossier courant et vidé après **toute** erreur : un ancien résultat n'est jamais relu.
- 3 fichiers au lieu de 4 (`main.c`, `reconnaissance.c`, `reconnaissance.h`), en-têtes complets selon le cours.
- Compilé sans aucun warning ; testé sur les 9 fichiers Moodle et sur les cas d'erreur de l'addendum.

## 0.3 MATLAB (dossier `matlab`) — personne MATLAB

- Code réécrit simplement : **4 fichiers** au lieu de 7 (`SolveBinairo.m`, `GrilleBinairoValide.m`, `DisplayBinairo.m`, `CheminPdfBinairo.m`), avec la structure de l'en-tête du professeur.
- Seulement des fonctions du cours (`find`, `ind2sub`, `isnan`, `sum`, `any`, `isequal`, `meshgrid`, `text`, `print`…), règles testées sans boucle sur des vecteurs entiers, une seule boucle pour parcourir les cases vides.
- Grille d'entrée contrôlée (carrée, de taille paire, valeurs 0, 1 ou NaN). Solveur vérifié : mêmes solutions que les PDF du professeur (6×6, 8×8), grille `4x4_Bad` bien refusée.

## 0.4 Documents et outils

- Brouillon de documentation mis à jour, et rédaction de cette recette (codes d'erreur, descriptions de VIs, commentaires, icônes, tests finaux).
- **9.12** : projet Visual Studio prêt (`c/OCR.sln`) ; documentation rédigée ; scripts `temp/outils` (partie H, fiche E1) ; les 3 nouvelles images de Moodle simulées (voir T5, T6, T19) ; Ed #70 → fiche **L15**.

# Mots et touches à connaître

Garde cette page sous les yeux pendant la partie D

| Mot | Ce que c'est |
|----|----|
| **Face avant** (Front Panel) | La fenêtre **grise** avec les boutons, les champs et l'image. C'est ce que voit le professeur. |
| **Diagramme** (Block Diagram) | La fenêtre **blanche** avec les icônes et les fils de couleur. C'est le code. |
| **Flèche Run** | La flèche blanche en haut à gauche de la fenêtre. Elle lance le VI. |
| **Flèche cassée** | La flèche Run devient grise et cassée en deux : le VI contient une erreur et ne peut pas tourner. |
| **Terminal** | Sur le diagramme, le petit rectangle qui représente un bouton ou un champ de la face avant. **TF** vert = un booléen (vrai/faux). |
| **Constante** | Une petite boîte sur le diagramme qui contient une valeur fixe : un nombre (bleu) ou un texte (rose). |
| **Case Structure** | Un grand cadre avec un petit sélecteur en haut (ex. « True ▼ » ou « No Error ▼ »). Il ne montre qu'un cas à la fois. |
| **Étiquette** (Label) | Le nom écrit au-dessus d'un objet. |
| **Caption** | Un deuxième nom, affiché à la place de l'étiquette sur la face avant. |
| **Fil** (wire) | Le trait de couleur entre deux icônes. Fil en pointillés noirs avec une croix rouge = fil cassé. |
| **ErreurSi.vi** | Notre sous-VI qui crée une erreur. Il a 3 entrées : **Condition**, **Code**, **Message**. |
| **error out** | Le cadre « status / code / source » qui affiche l'erreur à la fin. |

| Action                                           | Windows (VM) | Mac |
|--------------------------------------------------|--------------|-----|
| Passer de la face avant au diagramme (et retour) | Ctrl+E       | ⌘+E |
| Enregistrer                                      | Ctrl+S       | ⌘+S |
| Supprimer tous les fils cassés                   | Ctrl+B       | ⌘+B |
| Aide contextuelle (affiche le nom des entrées)   | Ctrl+H       | ⌘+H |
| Chercher un texte dans les VIs                   | Ctrl+F       | ⌘+F |
| Tout sélectionner dans un texte                  | Ctrl+A       | ⌘+A |

**💡 TROIS GESTES QUI REVIENNENT TOUT LE TEMPS**

- **Poser une fonction** : clic droit dans le blanc du diagramme → la palette **Functions** s'ouvre → clique sur la loupe **Search** → tape le nom (ex. `Build Path`) → double-clic sur le résultat → clique dans le diagramme pour le poser.
- **Tirer un fil** : approche la souris d'une sortie jusqu'à voir une petite bobine → clique → va sur l'entrée voulue → clique.
- **Créer une constante du bon type** : clic droit sur l'entrée d'une icône → **Create › Constant**. Puis tape la valeur dedans.

# A. Préparer

Tout le monde · 15 minutes

## A1 Récupérer la dernière version des fichiers

**Où :** n'importe quel ordinateur · **Durée :** 3 min

1.  Ouvre `https://github.com/Midiansi/projet-binairo` dans un navigateur.
2.  Clique sur le bouton vert **Code**, puis sur **Download ZIP**.
3.  Dézippe le fichier téléchargé.

**✅ TU DOIS VOIR**\
Quatre dossiers : `c`, `labview`, `matlab`, `temp`. Dans `temp`, le fichier `Recette_finale_29-11.pdf` (ce document).

**💡 SI TU UTILISES GIT**\
Tape simplement `git pull` sur la branche `main`.

**💡 POUR COPIER-COLLER LES TEXTES DE CE DOCUMENT**\
Copier depuis un PDF ajoute parfois des retours à la ligne. Pour les textes longs (fiches L6 à L9), ouvre plutôt la version web : sur GitHub, dossier `temp` → fichier `Recette_finale_29-11.md`, et copie depuis là.

## A2 Noter les versions de la VM

**Où :** VM Windows · **Durée :** 5 min · **Pour :** la documentation et la fiche A3

1.  Ouvre LabVIEW → menu **Help › About LabVIEW**. Version : \_\_\_\_\_\_\_\_
2.  Touches Win+R → tape `winver` → Entrée. Version Windows : \_\_\_\_\_\_\_\_
3.  Ouvre Visual Studio → **Help › About Microsoft Visual Studio**. Version : \_\_\_\_\_\_\_\_
4.  Ouvre MATLAB → dans la Command Window tape `version` → Entrée. Version : \_\_\_\_\_\_\_\_
5.  Ouvre l'invite de commandes (Win+R → `cmd` → Entrée) → tape `where matlab` → Entrée.

**✅ TU DOIS VOIR**\
À l'étape 5, un chemin qui finit par `matlab.exe`. Alors le champ « Executable MATLAB » du VI pourra rester **vide**.

**🛑 SI « where matlab » NE TROUVE RIEN**\
Note-le. Au moment des tests, il faudra choisir le fichier `matlab.exe` dans le champ « Executable MATLAB » de BinairoSolver.vi.

## A3 Choisir où modifier les VIs

**Qui :** personne LabVIEW · **Durée :** 1 min

Nos VIs sont enregistrés avec **LabVIEW 2026**. Une version plus ancienne de LabVIEW **refuse de les ouvrir**.

| Si la VM a (fiche A2, étape 1)… | …alors |
|----|----|
| **LabVIEW 2025** (le plus probable) | Fais toute la partie D **sur le Mac**, puis la fiche **L13** pour convertir. Ensuite, ne modifie plus que la copie convertie, sur la VM. |
| **LabVIEW 2026** | Fais toute la partie D **directement sur la VM**. Saute la fiche L13. |

# B. Le programme C

Personne C · sur la VM Windows · 20 minutes

## C8 Compiler OCR.exe avec Visual Studio

**Où :** VM Windows · **Durée :** 10 min · **Fichiers :** dossier `c`

**Pourquoi :** le professeur veut l'exécutable Windows **et** les fichiers du projet Visual Studio. Le projet est déjà prêt dans le dossier `c`, avec tous les réglages (Release x64, Warning Level 4, Compile as C, Console).

1.  Copie tout le dossier `c` du projet sur la VM (par exemple dans Documents).
2.  Double-clique sur `c\OCR.sln` : Visual Studio s'ouvre avec le projet **OCR**.
3.  En haut, les deux listes déroulantes affichent **Release** et **x64** (ce sont les seules).
4.  Menu **Build › Build Solution**.

**✅ TU DOIS VOIR**\
En bas, dans la fenêtre Output : `1 succeeded, 0 failed` et **aucun warning**. Le fichier `OCR.exe` est dans `c\x64\Release\`.

**🛑 SI VISUAL STUDIO PROPOSE « RETARGET PROJECTS » OU AFFICHE MSB8020**\
Clique **OK** (ou menu **Project › Retarget solution** → **OK**), puis refais **Build › Build Solution**.\
**Un warning ou une erreur :** note la ligne exacte (fichier et numéro de ligne) et envoie-la à la personne C / MATLAB.

5.  Petit test : copie `OCR.exe` et le fichier Moodle `Cell0.bin` dans un même dossier.
6.  Dans l'Explorateur, clique dans la barre d'adresse de ce dossier, tape `cmd`, Entrée.
7.  Tape `OCR.exe Cell0.bin 88 90 90` puis Entrée, puis `type CellValue.txt` puis Entrée.

**✅ TU DOIS VOIR**\
`d:'0', 97.167969%`

**💡 POUR LE RENDU**\
Le script de la fiche E1 prend lui-même `OCR.exe`, les 3 fichiers du projet et les 4 fichiers C. Laisse `OCR.exe` dans `c\x64\Release\`.

## C9 Tester OCR.exe avec les fichiers Moodle

**Où :** VM Windows · **Durée :** 10 min · **Fichiers :** les fichiers `.bin` de Moodle

1.  Mets dans un même dossier `OCR.exe` et les 9 fichiers Moodle du tableau ci-dessous.
2.  Ouvre `cmd` dans ce dossier (barre d'adresse de l'Explorateur → `cmd` → Entrée).
3.  Pour chaque ligne (et note toute différence) : tape `OCR.exe NomDuFichier.bin 88 90 90`, puis `echo %errorlevel%` (code de retour), puis `type CellValue.txt`.

| ✓ | Fichier | Code | CellValue.txt | Message dans la console |
|----|----|----|----|----|
| ☐ | `Cell0.bin` | 0 | `d:'0', 97.167969%` | — |
| ☐ | `Cell1.bin` | 0 | `d:'1', 97.753906%` | — |
| ☐ | `CellEmpty.bin` | 0 | `d:'-1', 88.166545%` | (Moodle : 88.166542 %, écart admis) |
| ☐ | `Cell0_rect.bin` | 0 | `d:'0', 97.167969%` | — |
| ☐ | `Cell1_rect.bin` | 0 | `d:'1', 97.753906%` | — |
| ☐ | `CellEmpty_rect.bin` | 0 | `d:'-1', 100.000000%` | — |
| ☐ | `Cell_01_rect.bin` | 0 | `d:'1', 97.753906%` | `OCR avertissement : 0 (…) et 1 (…) …` |
| ☐ | `Bad_Cell0_morepx.bin` | 0 | `d:'0', 97.167969%` | `OCR avertissement : trop de pixels…` |
| ☐ | `BadCell_1.bin` | 3 | (vide) | `OCR : pas assez de pixels dans Cell.bin` |
| ☐ | `Absent.bin` (n'existe pas) | 4 | (vide) | `OCR : ouverture de Cell.bin: No such file…` |
| ☐ | `Cell0.bin 0 90 90` (seuil 0) | 2 | (vide) | `OCR : les seuils doivent etre…` |

# C. MATLAB

Personne MATLAB · sur la VM Windows · 15 minutes

## M5 Tester les fonctions MATLAB

**Où :** VM Windows · **Durée :** 10 min

1.  Crée un dossier `TestMatlab` et copie dedans les **4 fichiers** du dossier `matlab`.
2.  Ouvre MATLAB. Dans le panneau **Current Folder** (à gauche), va dans le dossier `TestMatlab`.
3.  Dans la Command Window, colle ces trois lignes puis Entrée :

B = \[NaN 0 NaN NaN NaN NaN; NaN NaN 0 NaN 0 NaN; NaN NaN NaN NaN 1 0; 1 1 NaN NaN NaN NaN; NaN 0 NaN 0 NaN NaN; NaN NaN NaN NaN 0 NaN\];\
\[S, ok\] = SolveBinairo(B)\
DisplayBinairo(B, S, 'Binairo_6x6.png', ok)

**✅ TU DOIS VOIR**\
`ok = 1`, la matrice `S` résolue (même solution que `Binairo_6x6.pdf` de Moodle) et un fichier `Binairo_6x6.pdf` dans le dossier : chiffres de départ en **noir gras**, chiffres trouvés en **bleu gras**, nom du fichier en haut à gauche, date et heure en haut à droite.

4.  Colle ces trois lignes puis Entrée :

B = \[NaN 0 0 NaN; NaN NaN NaN NaN; NaN 0 0 NaN; NaN NaN NaN NaN\];\
\[S, ok\] = SolveBinairo(B)\
DisplayBinairo(B, S, 'Binairo_4x4_Bad.png', ok)

**✅ TU DOIS VOIR**\
`ok = 0` et un fichier `Binairo_4x4_Bad.pdf` avec les quatre `0` et **== Error ==** en rouge au centre.

5.  Supprime les deux PDF de test.

## M6 « Solve with Matlab » décoché : décidé par le professeur

**Qui :** rien à faire ici · **Source :** forum Ed #70 (3.12)

Le professeur a répondu : selon le choix de l'utilisateur, MATLAB est appelé **ou non**. Décoché → MATLAB n'est **pas lancé** : ni `solve.m` ni PDF, seule la matrice reconnue s'affiche.

**💡 CE QUI CHANGE**\
Aujourd'hui MATLAB est lancé même quand l'option est décochée. La correction est la nouvelle fiche **L15** (personne LabVIEW). La documentation décrit déjà le nouveau comportement.

# D. LabVIEW

Personne LabVIEW · Mac (LabVIEW 2026) ou VM selon la fiche A3 · 3 à 4 heures

**⚠️ APRÈS CHAQUE FICHE**

1.  Regarde la **flèche Run** du VI modifié : elle doit être **entière** (pas cassée).
2.  Enregistre (Ctrl/⌘+S).
3.  Ouvre **BinairoSolver.vi** : sa flèche doit aussi être entière.

Si une flèche est cassée : voir la partie G (problèmes).

| Fiche | Quoi | Durée | ✓ |
|----|----|----|----|
| **L1** | Supprimer le bouton « Lanceur fourni » | 10 min | ☐ |
| **L2** | Corriger les noms des seuils et des options | 10 min | ☐ |
| **L3** | Enlever l'accent d'un message | 2 min | ☐ |
| **L4** | Vérifier qu'OCR.exe existe avant de commencer | 15 min | ☐ |
| **L5** | **Obligatoire** : LireCase ne s'arrête plus sur un avertissement | 5 min | ☐ |
| **L6** | Codes d'erreur négatifs et messages corrigés (22 erreurs) | 40 min | ☐ |
| **L7** | Fautes de frappe dans les étiquettes | 10 min | ☐ |
| **L8** | Description + auteurs dans les 20 VIs | 30 min | ☐ |
| **L9** | Commentaires sur les diagrammes | 30 min | ☐ |
| **L10** | Une icône différente pour chaque VI | 30 min | ☐ |
| **L11** | Agrandir l'image de la face avant | 5 min | ☐ |
| **L12** | Valeurs par défaut | 5 min | ☐ |
| **L15** | **Nouveau** : MATLAB pas lancé si « Solve with Matlab » est décoché (**avant** L13) | 20 min | ☐ |
| **L13** | **En dernier** : convertir pour LabVIEW 2025 (si fiche A3) | 10 min | ☐ |
| **L14** | Facultatif : un `solve.m` plus propre | 15 min | ☐ |

## L1 Supprimer le bouton « Lanceur fourni »

**Fichiers :** LancerMatlab.vi, puis BinairoSolver.vi · **Durée :** 10 min

**Pourquoi :** ce bouton est sur la face avant principale, mais il ne fait qu'afficher une erreur (7009). Le professeur va l'essayer.

**Partie 1 — dans LancerMatlab.vi**

1.  Ouvre **LancerMatlab.vi**. Passe au diagramme (Ctrl/⌘+E).
2.  Cherche le terminal vert **TF** étiqueté `LanceurFourni`. Suis son fil : il arrive sur le petit sélecteur **?** d'un grand cadre (une Case Structure).
3.  Clique sur les petites flèches du sélecteur de ce cadre jusqu'à lire **False**.
4.  Clic droit sur le **bord** de ce cadre → **Remove Case Structure**.

**✅ TU DOIS VOIR**\
Le cadre a disparu, mais son contenu « False » (le lancement de MATLAB avec System Exec) est toujours là.

5.  Clique une fois sur le terminal `LanceurFourni` → touche Suppr (Mac : ⌫).
6.  Ctrl/⌘+B pour enlever les fils cassés.
7.  Si les sorties `Diagnostic` ou `error out` ne sont plus reliées, relie-les depuis le code qui reste.
8.  Flèche Run entière ? Enregistre.

**Partie 2 — dans BinairoSolver.vi**

9.  Ouvre **BinairoSolver.vi**, diagramme. Le terminal `Lanceur Fourni` a maintenant un fil cassé.
10. Clique sur ce terminal → Suppr. Puis Ctrl/⌘+B.
11. Flèche Run entière ? Enregistre.

**✅ TU DOIS VOIR**\
Sur la face avant de BinairoSolver.vi, il n'y a plus de bouton « Lanceur Fourni ».

## L2 Corriger les noms des seuils et des options

**Fichiers :** SeuilsOCR.ctl, CommandeOCR.vi, BinairoSolver.vi · **Durée :** 10 min

**Pourquoi :** le seuil « vide » s'appelle aujourd'hui `vide⏎⏎vide⏎vide⏎` (avec des retours à la ligne) et « zero » s'appelle `zero⏎`. Sur la face avant, ça s'affiche sur plusieurs lignes.

**Partie 1 — les seuils**

1.  Ouvre **SeuilsOCR.ctl** (double-clic dans la fenêtre du projet).
2.  Double-clique sur le nom du **premier** champ → Ctrl/⌘+A → tape `vide` → clique dans le vide à côté.
3.  Même chose pour le **deuxième** champ : `zero`. Le troisième (`un`) est déjà bon.
4.  Vérifie les valeurs : **88**, **90**, **90**.
5.  Menu **File › Apply Changes**, puis enregistre.
6.  Ouvre **CommandeOCR.vi**, diagramme. Regarde le nœud **Unbundle By Name** (celui qui sort vide, zero, un).

**✅ TU DOIS VOIR**\
Le nœud affiche `vide`, `zero`, `un` sur une ligne chacun, et la flèche Run est entière.

**🛑 SI LE NŒUD EST NOIR OU LA FLÈCHE CASSÉE**\
Clique sur chaque ligne du nœud et choisis le bon nom : 1re ligne `vide`, 2e `zero`, 3e `un`.

**Partie 2 — les options, sur la face avant de BinairoSolver.vi**

7.  Ouvre **BinairoSolver.vi**, face avant. Trouve le cadre `Options` avec `resoudre` et `afficherPDF`.
8.  Clic droit sur le bouton `resoudre` → **Visible Items › Caption**. Tape `Solve with Matlab`.
9.  Clic droit sur le même bouton → **Visible Items › Label** (pour cacher l'ancien nom).
10. Même chose pour `afficherPDF` avec la caption `Open pdf`.
11. Enregistre.

**⚠️ NE PAS**\
renommer `resoudre` et `afficherPDF` dans `OptionsBinairo.ctl` : GenererScript.vi a besoin de ces noms.

## L3 Enlever l'accent d'un message

**Fichier :** EtendueNoire.vi · **Durée :** 2 min

1.  Ouvre **EtendueNoire.vi**, diagramme.
2.  Trouve la constante rose `Aucun pixel noir sur ce qui est examiné`.
3.  Double-clique dedans → Ctrl/⌘+A → tape `Aucun pixel noir sur la ligne examinee.` → clique à côté.
4.  Enregistre.

**💡**\
L'autre message accentué (dans LancerMatlab.vi) a déjà disparu avec la fiche L1.

## L4 Vérifier qu'OCR.exe existe avant de commencer

**Fichiers :** CommandeOCR.vi, BinairoSolver.vi · **Durée :** 15 min

**Pourquoi :** le professeur renomme l'exécutable pour voir notre message. Il faut un message clair dès le début.

**Partie 1 — le nom du fichier**

1.  Ouvre **CommandeOCR.vi**, diagramme. Trouve la constante `Ocr.exe`.
2.  Remplace-la par `OCR.exe` (en majuscules). Enregistre.

**Partie 2 — la vérification, dans BinairoSolver.vi**

3.  Ouvre **BinairoSolver.vi**, diagramme. Dans la Case Structure qui contient les deux boucles **For** (cas **No Error**), repère les deux icônes **SupprimerResultat**. La 1re supprime `solve.m`, la 2e supprime le PDF.
4.  Le fil d'erreur qui sort de la **2e** SupprimerResultat va vers la boucle For (côté gauche). Clique sur ce fil → Suppr.
5.  Pose un **Build Path** (loupe de la palette, tape `Build Path`).
6.  Relie le fil **Dossier** (celui qui sert déjà pour `solve.m`) à l'entrée **base path** du Build Path.
7.  Clic droit sur l'entrée **name or relative path** → **Create › Constant** → tape `OCR.exe`.
8.  Pose un **Check if File or Folder Exists** (loupe, tape son nom ; c'est le même nœud que dans SupprimerResultat.vi).
9.  Relie : sortie du Build Path → entrée **path** ; sortie **error out** de la 2e SupprimerResultat → entrée **error in**.
10. Pose un **Not** (loupe, tape `Not`). Relie la sortie **file or folder exists?** à l'entrée du Not.
11. Fais glisser **ErreurSi.vi** depuis la fenêtre du projet jusque dans le diagramme.
12. Relie la sortie du Not → entrée **Condition** d'ErreurSi.
13. Clic droit sur l'entrée **Code** d'ErreurSi → **Create › Constant** → tape `-7011`
14. Clic droit sur l'entrée **Message** → **Create › Constant** → tape `OCR.exe introuvable dans le dossier de BinairoSolver.vi.`
15. Relie **error out** du Check if File or Folder Exists → **error in** d'ErreurSi.
16. Relie **error out** d'ErreurSi → le bord gauche de la boucle For, là où arrivait le fil supprimé à l'étape 4.
17. Flèche Run entière ? Enregistre.

**✅ TEST**\
Renomme `OCR.exe` en `OCR_.exe`, lance BinairoSolver.vi avec `Binairo_6x6.png`.\
Tu dois voir dans error out : code **-7011** et le message ci-dessus. MATLAB ne se lance pas. **Remets ensuite le nom `OCR.exe`.**

## L5 LireCase ne s'arrête plus sur un avertissement (OBLIGATOIRE)

**Fichier :** LireCase.vi · **Durée :** 5 min

**Pourquoi :** aujourd'hui, LireCase déclare une erreur si OCR.exe écrit **n'importe quoi** sur stderr. Le nouveau C y écrit aussi des avertissements (avec le code 0, donc « tout va bien »). Sans cette fiche, un simple avertissement arrêterait tout.

1.  Ouvre **LireCase.vi**, diagramme.
2.  Trouve l'**ErreurSi** dont la constante Code vaut **7006**.
3.  Suis le fil de son entrée **Condition** vers la gauche : il vient d'un nœud **Or**.
4.  Ce Or reçoit deux choses : un **Not Equal?** (≠, relié à `return code` et à 0) et un **comparateur** relié à **String Length** (relié à `standard error`) et à 0.
5.  Supprime le **Or**, le **comparateur** et le **String Length** (clic sur chacun → Suppr).
6.  Relie la sortie du **Not Equal?** directement à l'entrée **Condition** de l'ErreurSi.
7.  Ctrl/⌘+B. Flèche Run entière ? Enregistre.

**⚠️ NE PAS SUPPRIMER**\
le fil `standard error` qui va dans le **Format Into String** : il garde le texte des avertissements pour l'indicateur Diagnostic.

**✅ TU DOIS VOIR**\
La Condition de l'ErreurSi 7006 ne dépend plus que de « return code ≠ 0 ».

## L6 Codes d'erreur négatifs et messages corrigés

**Fichiers :** 12 VIs (voir le tableau) · **Durée :** 40 min

**Pourquoi :** le cours dit « code \< 0 = erreur, code \> 0 = warning » (LV2, slide 29). Et aujourd'hui plusieurs erreurs différentes ont le même code.

**Pour chaque ligne du tableau :**

1.  Ouvre le VI de la ligne. Appuie sur Ctrl/⌘+F → choisis **Text** → tape un morceau de l'ancien message → **Find**. LabVIEW te montre la constante.
2.  Double-clique dans la constante **Message** → Ctrl/⌘+A → tape le nouveau message (colonne de droite).
3.  Double-clique dans la constante **Code** du même ErreurSi → tape le nouveau code (avec le signe **moins**).
4.  Coche la ligne dans le tableau.

| ✓ | VI | Ancien message | Ancien | Nouveau | Nouveau message (à copier) |
|----|----|----|----|----|----|
| ☐ | LireImage | Dimensions PNG invalides. | 6101 | **-6101** | `Dimensions du PNG invalides (32 a 4096 pixels).` |
| ☐ | ComputeRowsCols | Dimensions d'image hors de 32 a 4096 pixels. | 6101 | **-6102** | `Dimensions d'image hors de 32 a 4096 pixels.` |
| ☐ | ComputeRowsCols | Les lignes d'analyse a bord+10… | 6102 | **-6103** | `Lignes d'analyse (bord + 10 pixels) hors de l'image.` |
| ☐ | EtendueNoire | Aucun pixel noir sur la ligne examinee. (fiche L3) | 6102 | **-6104** | `Aucun pixel noir sur la ligne examinee.` |
| ☐ | ComputeRowsCols | La grille doit avoir au moins deux lignes… | 6103 | **-6105** | `Pas un Binairo : il faut autant de lignes que de colonnes, en nombre pair.` |
| ☐ | ComputeRowsCols | trait ou rectangle invalide ; dim de 50 a 1000 | 6104 | **-6106** | `Grille irreguliere : une case mesure moins de 50 ou plus de 1000 pixels.` |
| ☐ | ComputeCellRect | trait ou rectangle invalide ; dim de 50 a 1000 | 6104 | **-6107** | `Rectangle de case invalide : trait de moins de 1 pixel ou case hors de 50 a 1000 pixels.` |
| ☐ | ComputeCellRect | indice case ou taille de tableau invalide | 6104 | **-6108** | `Indice de case hors de la grille.` |
| ☐ | SupprimerResultat | Le chemin du resultat est un dossier. | 7002 | **-7002** | (message inchangé) |
| ☐ | EcrireCellule | cellule hors 50-1000 | 7003 | **-7003** | `Case hors de 50 a 1000 pixels : Cell.bin non ecrit.` |
| ☐ | CommandeOCR | trois seuils entierde 1 a 99 | 7004 | **-7004** | `Les trois seuils doivent etre des entiers de 1 a 99.` |
| ☐ | AnalyserResultatOCR | symbole OCR invalide | 7005 | **-7005** | `CellValue.txt : symbole autre que 0, 1 ou -1.` |
| ☐ | LireCase | (message fabriqué : « Cellule ligne … ») | 7006 | **-7006** | (ne change **que le code**) |
| ☐ | VerifierPDF | PDF absent, vide ou remplace par un dossier. | 7007 | **-7007** | (message inchangé) |
| ☐ | LancerMatlab | (message fabriqué : « MATLAB code … ») | 7008 | **-7008** | (ne change **que le code**) |
| ☐ | LancerMatlab | Choisir le fichier matlab.exe sans guillemet… | 7008 | **-7009** | `Executable MATLAB : choisir le fichier matlab.exe (sans guillemet ni caractere de controle).` |
| ☐ | BinairoSolver | Choisir un fichier PNG sans caractere de controle. | 7010 | **-7010** | `Choisir un fichier .png (chemin vide ou avec un caractere interdit).` |
| ☐ | BinairoSolver | (nouvelle erreur, fiche L4) | — | **-7011** | `OCR.exe introuvable dans le dossier de BinairoSolver.vi.` |
| ☐ | AnalyserResultatOCR | ligne OCR trop courte ( \< 2 ) | 7005 | **-7012** | `CellValue.txt : ligne trop courte.` |
| ☐ | AnalyserResultatOCR | manque \n | 7005 | **-7013** | `CellValue.txt : fin de ligne manquante.` |
| ☐ | AnalyserResultatOCR | string format ou le scor OCR pas bon | 7005 | **-7014** | `CellValue.txt : format ou pourcentage invalide.` |
| ☐ | LancerMatlab | dossier exec vide OU contenant un guillemet… | 7008 | **-7015** | `Dossier d'execution vide ou contenant un guillemet ou un caractere de controle.` |

**💡 POUR LA DOCUMENTATION**\
Ce tableau (codes et nouveaux messages) va tel quel dans la section « Gestion des erreurs en LabVIEW ».

## L7 Fautes de frappe dans les étiquettes

**Fichiers :** 7 VIs · **Durée :** 10 min

1.  Pour chaque ligne : ouvre le VI, double-clique sur l'étiquette, Ctrl/⌘+A, tape la nouvelle étiquette, clique à côté.
2.  Enregistre chaque VI.

**⚠️ NE TOUCHE À AUCUNE AUTRE ÉTIQUETTE**\
En particulier pas aux noms à l'intérieur des clusters (ex. ` Colonne`, ` bas`) : ça pourrait casser des fils.

| ✓ | VI | Étiquette actuelle | Nouvelle étiquette (à copier) |
|----|----|----|----|
| ☐ | CommandeOCR | `COmmande` (indicateur) | `Commande` |
| ☐ | CommandeOCR | `verif si dnas interval` (3 fois) | `verif. dans [1..99]` |
| ☐ | CommandeOCR | `verif si entier` (3 fois) | `verif. entier` |
| ☐ | CommandeOCR | `erreur si not= true` | `erreur si un seuil est invalide` |
| ☐ | LireCase | `seuils oCR` (commande) | `Seuils` |
| ☐ | LireCase | `Diagnostic ` et `Dossier ` (espace en trop à la fin) | `Diagnostic` et `Dossier` |
| ☐ | ComputeCellRect | `epeseur des traits` | `epaisseur des traits` |
| ☐ | ComputeCellRect | `trait doit mesurer au moins 1p` | `un trait doit mesurer au moins 1 pixel` |
| ☐ | ComputeCellRect | `Error in ` et `Error out` | `error in` et `error out` |
| ☐ | EtendueNoire | `erreurSI` | `erreur si aucun pixel noir` |
| ☐ | LireImage | `Hauteur ` et `hauteur ` (espace en trop) | `Hauteur` et `hauteur` |
| ☐ | EcrireCellule | `hauteur ` (espace en trop) | `hauteur` |
| ☐ | AnalyserResultatOCR | `longueur -⏎` | `longueur - 1` |

## L8 Description + auteurs dans chacun des 20 VIs

**Fichiers :** les 20 VIs · **Durée :** 30 min · **Source :** cours LV1 « Ajouter la documentation du VI »

**Pour chaque VI du tableau :**

1.  Ouvre le VI. Menu **File › VI Properties**.
2.  En haut, dans **Category**, choisis **Documentation**.
3.  Dans la grande zone **VI description**, colle le texte du tableau.
4.  À la fin, ajoute cette ligne : `Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical (ME-213, 2026).`
5.  **OK**, enregistre, coche la ligne.

**✅ TU DOIS VOIR**\
Appuie sur Ctrl/⌘+H et passe la souris sur l'icône du VI dans BinairoSolver : la description s'affiche dans la fenêtre d'aide.

| ✓ | VI | VI description (à copier, sans accents) |
|----|----|----|
| ☐ | **BinairoSolver** | `Programme principal du projet Binairo 2026. Lit le PNG choisi, detecte la grille, decoupe chaque case et l'envoie a OCR.exe (Cell.bin -> CellValue.txt), construit la matrice 0/1/NaN, ecrit solve.m, lance MATLAB et verifie le PDF Binairo_XXX.pdf. Tous les fichiers (VIs, OCR.exe, fonctions .m, fichiers generes) sont dans le dossier de ce VI : aucun chemin absolu. Options : Solve with Matlab, Open pdf. Seuils par defaut 88/90/90. Toute erreur s'affiche dans error out et dans Diagnostic.` |
| ☐ | **LireImage** | `Lit le fichier PNG (Read PNG File), verifie ses dimensions (32 a 4096 pixels) et le convertit en image noir et blanc 1 bit. Sorties : Bitmap (TRUE = noir), Image pour l'affichage, Largeur, Hauteur. Un fichier qui n'est pas un vrai PNG (ex. BadBinairo.png) renvoie l'erreur de Read PNG File. Erreur -6101 : dimensions invalides.` |
| ☐ | **ComputeRowsCols** | `Compte les traits noirs sur une ligne et une colonne d'analyse placees 10 pixels apres le bord noir, en deduit le nombre de lignes et de colonnes (traits - 1) et la position de chaque trait (DebutX, finX, DebutY, finY). Erreurs : -6102 image hors 32..4096, -6103 lignes d'analyse hors de l'image, -6105 lignes differentes des colonnes ou nombre impair, -6106 case hors 50..1000 pixels.` |
| ☐ | **EtendueNoire** | `Renvoie l'indice du premier et du dernier pixel noir d'un vecteur de pixels. Erreur -6104 si le vecteur ne contient aucun pixel noir.` |
| ☐ | **IntervallesNoirs** | `Renvoie le debut et la fin de chaque suite de pixels noirs (chaque trait) d'un vecteur de pixels, y compris un trait colle au bord de l'image.` |
| ☐ | **ComputeCellRect** | `Calcule le rectangle (gauche, haut, droite, bas) de la case ligne/colonne, juste a l'interieur des traits, a partir des positions des traits. Droite et bas sont exclus. Erreurs : -6107 trait de moins de 1 pixel ou case hors 50..1000 pixels, -6108 indice de case hors de la grille.` |
| ☐ | **LireCase** | `Traite une case : decoupe son rectangle, supprime l'ancien CellValue.txt, ecrit Cell.bin, lance OCR.exe avec les trois seuils, verifie son code de retour, lit CellValue.txt et renvoie 0, 1 ou NaN pour MATLAB. Erreur -7006 si OCR.exe renvoie un code non nul ; stdout et stderr d'OCR sont recopies dans Diagnostic.` |
| ☐ | **EcrireCellule** | `Ecrit Cell.bin au format attendu par OCR.exe : hauteur puis largeur (entiers 32 bits non signes, little-endian), puis un octet par pixel (0 blanc, 1 noir), ligne par ligne. Erreur -7003 si la case ne mesure pas entre 50 et 1000 pixels.` |
| ☐ | **CommandeOCR** | `Construit la ligne de commande "<dossier>\OCR.exe" "<dossier>\Cell.bin" vide zero un, ou dossier est le dossier du VI principal. Erreur -7004 si un seuil n'est pas un entier de 1 a 99.` |
| ☐ | **AnalyserResultatOCR** | `Verifie la ligne lue dans CellValue.txt (format d:'<symbole>', <pourcentage>%, fin de ligne LF ou CRLF, point decimal) et la traduit en 0, 1 ou NaN pour la matrice MATLAB. Erreurs -7005, -7012, -7013, -7014 si le texte ne respecte pas ce format.` |
| ☐ | **GenererScript** | `Ecrit solve.m dans le dossier du VI : matrice B (0, 1, NaN), nom du PNG, appel de SolveBinairo selon l'option Solve with Matlab, appel de DisplayBinairo pour le PDF, ouverture du PDF selon l'option Open pdf.` |
| ☐ | **LancerMatlab** | `Lance MATLAB en mode batch, matlab -wait -sd "<dossier>" -batch "run('solve.m')" (ou le matlab.exe choisi dans Executable MATLAB), et attend la fin. Erreurs : -7008 si MATLAB renvoie un code non nul (stdout et stderr dans Diagnostic), -7009 matlab.exe invalide, -7015 dossier invalide.` |
| ☐ | **VerifierPDF** | `Verifie qu'apres MATLAB le PDF attendu existe et n'est pas vide. Erreur -7007 sinon.` |
| ☐ | **SupprimerResultat** | `Supprime un ancien fichier genere (CellValue.txt, solve.m ou PDF) avant de le recreer. Un fichier absent n'est pas une erreur ; un dossier n'est jamais supprime (erreur -7002).` |
| ☐ | **ErreurSi** | `Cree une erreur (status TRUE, Code, Message) quand Condition est TRUE et qu'aucune erreur n'arrive en entree ; sinon transmet error in sans le modifier.` |
| ☐ | **LireTexte** | `Lit tout un fichier texte puis le ferme, meme si la lecture echoue. Les erreurs de fichier sont transmises.` |
| ☐ | **EcrireTexte** | `Cree ou remplace un fichier texte avec la chaine recue, puis le ferme. Les erreurs de fichier sont transmises.` |
| ☐ | **TexteCheminValide** | `Renvoie FALSE si le texte est vide ou contient un guillemet, un retour a la ligne ou un caractere nul (chemin inutilisable dans une ligne de commande).` |
| ☐ | **TestComputeRowsCols** | `VI de test, pas appele par le programme principal : lit un PNG, calcule la grille et traite une case pour verifier ComputeRowsCols et LireCase.` |
| ☐ | **TestGeometrie** | `VI de test, pas appele par le programme principal : verifie ComputeRowsCols sur des bitmaps construits sans fichier.` |

## L9 Commentaires sur les diagrammes

**Fichiers :** les 20 VIs · **Durée :** 30 min · **Source :** addendum « Mettez des commentaires dans le code … LabVIEW »

**Comment écrire un commentaire :**

1.  Double-clique dans une zone **vide** du diagramme : un curseur de texte apparaît.
2.  Tape le texte (sans accents), puis clique ailleurs.
3.  Fais glisser le commentaire juste à côté de l'étape qu'il décrit.

**BinairoSolver.vi** — aujourd'hui il n'a **aucun** commentaire. Pose ces 8 textes :

| ✓ | À placer près de… | Texte (à copier) |
|----|----|----|
| ☐ | en haut à gauche | `Projet Binairo 2026 - ME-213. Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical. Tous les chemins sont construits a partir du dossier de ce VI (aucun chemin absolu).` |
| ☐ | Current VI's Path | `Dossier d'execution = dossier de BinairoSolver.vi (OCR.exe, fonctions .m et fichiers generes y sont tous).` |
| ☐ | test de l'extension .png | `Refuse un chemin vide ou qui ne finit pas par .png.` |
| ☐ | LireImage et ComputeRowsCols | `Lecture du PNG, conversion noir/blanc, nombre de lignes et de colonnes (pair et egal, sinon erreur -6105).` |
| ☐ | les deux SupprimerResultat | `Supprime l'ancien solve.m et l'ancien PDF : une execution ratee ne laisse jamais un ancien resultat.` |
| ☐ | la vérification d'OCR.exe (L4) | `Verifie qu'OCR.exe est present avant de traiter les cases (erreur -7011).` |
| ☐ | les deux boucles For | `Pour chaque ligne puis chaque colonne : Cell.bin -> OCR.exe -> CellValue.txt. La matrice et l'erreur passent par des shift registers ; apres une erreur, les cases suivantes ne sont plus traitees.` |
| ☐ | GenererScript, LancerMatlab, VerifierPDF | `Ecrit solve.m, lance MATLAB (mode batch) puis verifie que le PDF a bien ete cree.` |

**Les 19 autres VIs** — dans chacun, au minimum :

| ✓ | À placer… | Texte |
|----|----|----|
| ☐ | en haut du diagramme | la **première phrase** de sa description (fiche L8) |
| ☐ | dans le cas **Error** de la grande Case Structure (sélecteur sur « Error ») | `Erreur en entree : elle est transmise sans rien executer (convention du cours, LV2).` |

**Quatre commentaires en plus :**

| ✓ | VI, près de… | Texte (à copier) |
|----|----|----|
| ☐ | EcrireCellule, près du Build Array | `En-tete : hauteur puis largeur, U32 little-endian (Ed #29, #30).` |
| ☐ | AnalyserResultatOCR, près du Scan From String | `%.; impose le point decimal, quel que soit le reglage de Windows.` |
| ☐ | ComputeCellRect, près du Bundle | `Case decoupee juste a l'interieur des traits : gauche = finX[c], droite = debutX[c+1], haut = finY[l], bas = debutY[l+1].` |
| ☐ | LireCase, près du Not Equal? | `Seul un code de retour non nul est une erreur ; stderr (avertissements d'OCR) va dans Diagnostic.` |

## L10 Une icône différente pour chaque VI

**Fichiers :** les 20 VIs · **Durée :** 30 min · **Source :** MySecondVI « dessiner un icône de votre cru »

**Pourquoi :** aujourd'hui, 8 sous-VIs ont exactement la même icône, et 4 autres en partagent une autre. Le diagramme principal est illisible.

1.  Ouvre le VI, face avant. Double-clique sur la **petite icône carrée en haut à droite** de la fenêtre. L'**Icon Editor** s'ouvre.
2.  Clique sur l'onglet **Icon Text**.
3.  Écris la **ligne 1** et la **ligne 2** du tableau.
4.  Facultatif : avec l'outil seau (remplissage), mets une couleur de fond selon la famille.
5.  **OK**, enregistre, coche la ligne.

| ✓   | VI                  | Ligne 1   | Ligne 2     | Famille (même couleur) |
|-----|---------------------|-----------|-------------|------------------------|
| ☐   | BinairoSolver       | `BINAIRO` | `MAIN`      | principal              |
| ☐   | LireImage           | `LIRE`    | `PNG`       | image                  |
| ☐   | ComputeRowsCols     | `LIGNES`  | `COLS`      | image                  |
| ☐   | EtendueNoire        | `ETENDUE` | `NOIRE`     | image                  |
| ☐   | IntervallesNoirs    | `TRAITS`  | (vide)      | image                  |
| ☐   | ComputeCellRect     | `RECT`    | `CASE`      | image                  |
| ☐   | LireCase            | `CASE`    | `OCR`       | OCR                    |
| ☐   | EcrireCellule       | `ECRIRE`  | `Cell.bin`  | OCR                    |
| ☐   | CommandeOCR         | `CMD`     | `OCR`       | OCR                    |
| ☐   | AnalyserResultatOCR | `LIRE`    | `CellValue` | OCR                    |
| ☐   | GenererScript       | `ECRIRE`  | `solve.m`   | MATLAB                 |
| ☐   | LancerMatlab        | `LANCER`  | `MATLAB`    | MATLAB                 |
| ☐   | VerifierPDF         | `VERIF`   | `PDF`       | MATLAB                 |
| ☐   | SupprimerResultat   | `SUPPR`   | `FICHIER`   | fichiers               |
| ☐   | LireTexte           | `LIRE`    | `TEXTE`     | fichiers               |
| ☐   | EcrireTexte         | `ECRIRE`  | `TEXTE`     | fichiers               |
| ☐   | TexteCheminValide   | `CHEMIN`  | `VALIDE ?`  | fichiers               |
| ☐   | ErreurSi            | `ERREUR`  | `SI`        | erreurs                |
| ☐   | TestComputeRowsCols | `TEST`    | `R/C`       | tests                  |
| ☐   | TestGeometrie       | `TEST`    | `GEOM`      | tests                  |

## L11 Agrandir l'image sur la face avant

**Fichier :** BinairoSolver.vi · **Durée :** 5 min

1.  Ouvre **BinairoSolver.vi**, face avant.
2.  Clique une fois sur la zone d'image `Image Originale`. Tire son coin en bas à droite pour l'agrandir.
3.  Lance le VI avec `Binaro_5x6_Bad.png` (la plus grande image : 862 × 676 pixels). Une erreur est normale ; regarde seulement l'image.
4.  Si des barres de défilement apparaissent, agrandis encore. Recommence jusqu'à ce qu'il n'y en ait plus.
5.  Range la face avant pour que tout tienne sur l'écran de la VM. Enregistre.

## L12 Valeurs par défaut

**Fichier :** BinairoSolver.vi · **Durée :** 5 min · **Source :** addendum, slides 11 et 14

1.  Face avant, Seuils : vide **88**, zero **90**, un **90**.
2.  Solve with Matlab : **coché**. Open pdf : **coché**.
3.  Image PNG : **vide** (efface le chemin). Executable MATLAB : **vide**.
4.  Si un indicateur (image, matrice, Diagnostic…) montre d'anciennes données : clic droit dessus → **Data Operations › Reinitialize to Default** (pour un tableau : **Data Operations › Empty Array**).
5.  Menu **Edit › Make Current Values Default**.
6.  Enregistre. Ferme le VI. Rouvre-le.

**✅ TU DOIS VOIR**\
En rouvrant : 88 / 90 / 90, les deux options cochées, les deux chemins vides.

**⚠️ JAMAIS DE CHEMIN PAR DÉFAUT**\
Un chemin enregistré par défaut est un chemin absolu : pénalité assurée (addendum, slide 7).

## L15 MATLAB pas lancé si « Solve with Matlab » est décoché

**Fichier :** BinairoSolver.vi · **Durée :** 20 min · **Source :** forum Ed #70 (3.12) · **Quand :** après L12, **avant** L13

**Pourquoi :** le professeur veut que MATLAB ne soit pas appelé quand l'option est décochée. Aujourd'hui il est toujours appelé.

1.  Ouvre **BinairoSolver.vi**, diagramme. Repère les trois icônes **GenererScript**, **LancerMatlab** et **VerifierPDF** : elles se suivent sur le fil d'erreur.
2.  Si elles sont serrées contre d'autres icônes, déplace-les un peu pour faire de la place autour (les fils suivent).
3.  Clic droit dans le blanc → loupe **Search** → tape `Case Structure` → double-clic sur le résultat.
4.  Clique-glisse un rectangle qui entoure **les trois icônes, et rien d'autre**. LabVIEW les met dans le cas **True** du nouveau cadre.

**✅ TU DOIS VOIR**\
Un cadre autour des trois icônes, avec « True ▼ » en haut. Là où les fils traversent le bord du cadre, il y a des petits carrés (tunnels).

5.  Pose un **Unbundle By Name** (loupe, tape `Unbundle By Name`) à gauche du cadre.
6.  Relie le fil **Options** (le fil du cluster d'options qui entre dans GenererScript) à l'entrée de l'Unbundle By Name.
7.  Clique sur le nom affiché par l'Unbundle By Name et choisis `resoudre`.
8.  Relie sa sortie au petit sélecteur **?** sur le bord gauche du cadre.
9.  Clique sur les flèches du sélecteur pour afficher le cas **False** (il est vide).
10. Dans False : relie le tunnel d'**erreur** de gauche au tunnel d'erreur de droite.
11. Chaque autre tunnel de droite resté **blanc** (creux) : clic droit dessus → **Use Default If Unwired**.
12. Ctrl/⌘+B. Flèche Run entière ? Enregistre.

**⚠️ NE PAS**\
mettre les deux **SupprimerResultat** dans le cadre : l'ancien `solve.m` et l'ancien PDF doivent toujours être supprimés.

**✅ TEST**\
Décoche « Solve with Matlab », lance avec `Binairo_6x6.png` : la matrice reconnue s'affiche, error out vide, MATLAB ne se lance pas, aucun `solve.m` ni PDF dans le dossier. **Recoche ensuite l'option** (fiche L12).

## L13 Convertir pour LabVIEW 2025 — TOUT À LA FIN

**Seulement si** la fiche A3 dit « LabVIEW 2025 » · **Où :** Mac · **Durée :** 10 min

1.  Vérifie que les fiches L1 à L12 et L15 sont toutes cochées.
2.  Ouvre `Binairo.lvproj`.
3.  Dans la fenêtre du **projet** : menu **File › Save for Previous Version…**.
4.  Choisis la version notée à la fiche A2 (par ex. **2025 Q3**) → **Save**.
5.  Choisis un **nouveau dossier vide**, par ex. `Binairo_LV2025`.
6.  Copie ce dossier sur la VM. Ouvre le projet, puis chaque VI.

**✅ TU DOIS VOIR**\
Sur la VM, aucune flèche cassée et aucune fenêtre « fichier introuvable ».

**⚠️ À PARTIR DE MAINTENANT**\
Modifie **seulement** cette copie, sur la VM. Plus jamais la version du Mac.

## L14 Facultatif : un solve.m sans « if true / if false »

**Fichier :** GenererScript.vi · **Durée :** 15 min

**Pourquoi :** aujourd'hui, le `solve.m` généré contient `if true … else … end`. C'est plus propre de n'écrire que les lignes utiles.

1.  Ouvre **GenererScript.vi**, diagramme. Trouve la grande constante rose reliée à **format string** du Format Into String.
2.  Remplace tout son contenu par le texte ci-dessous. Tape de vrais retours à la ligne et garde bien les **deux barres** `\\n`.

%% Projet Binairo - ME-213\
%% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical\
B = \[\
%s\];\
fichierSource = '%s';\
disp(B);\
%s\
DisplayBinairo(B, S, fichierSource, ok);\
%s\
if ok\
    fprintf('Binairo traite.\\n');\
else\
    fprintf('Grille contradictoire ou sans solution.\\n');\
end

3.  Trouve les deux **Select** qui sortent aujourd'hui `true` / `false`.
4.  Select de **resoudre** : les deux constantes (True et False) = `[S, ok] = SolveBinairo(B);` (depuis L15, `solve.m` n'est écrit que si l'option est cochée).
5.  Select de **afficherPDF** : True = `uiopen(CheminPdfBinairo(fichierSource), 1);` ; False = rien (texte vide).
6.  Enregistre. Lance BinairoSolver.vi avec `Binairo_6x6.png`, puis ouvre `solve.m` avec le Bloc-notes.

**✅ TU DOIS VOIR**\
Aucun `if true` ni `if false` dans `solve.m`, et le PDF est toujours créé.

# E. Assembler le dossier

Tout le monde · sur la VM · 10 minutes

## E1 Créer le dossier de rendu avec le script

**Pourquoi :** BinairoSolver.vi cherche OCR.exe et les fichiers `.m` **dans son propre dossier**. S'ils sont ailleurs, rien ne marche. Le script copie tout au bon endroit.

1.  Sur la VM, dans le projet dézippé, ouvre le dossier `temp\outils` dans l'Explorateur.
2.  Clique dans la barre d'adresse, tape `cmd`, Entrée.
3.  Tape `assembler_rendu.bat` puis Entrée. **Si fiche L13** : tape plutôt `assembler_rendu.bat "chemin du dossier converti"` (par ex. `"C:\Users\…\Binairo_LV2025"`).

**✅ TU DOIS VOIR**\
`Dossier cree`, puis `VIs : 20`, `.ctl : 4`, `.m : 4`, `dossier OCR : 7 fichiers`. À la racine du projet :

    Pedelaborde_MugnierDeAlmeida_Pical\
       BinairoSolver.vi   + 19 autres .vi   + 4 .ctl   + Binairo.lvproj
       OCR.exe
       SolveBinairo.m   GrilleBinairoValide.m   DisplayBinairo.m   CheminPdfBinairo.m
       OCR\         (OCR.sln, OCR.vcxproj, OCR.vcxproj.filters, 4 fichiers C)
       Resultats\   (vide : rempli pendant la partie F)

**🛑 SI LE SCRIPT ÉCRIT « ERREUR »**\
`OCR.exe introuvable` → fais la fiche C8. `BinairoSolver.vi introuvable` → vérifie le chemin du dossier converti. `le dossier existe deja` → renomme l'ancien dossier.\
Si le script ne se lance pas du tout : crée le dossier à la main, comme ci-dessus.

**⚠️ NE PAS METTRE**\
Les images PNG du cours, le dossier `temp`, les dossiers `.git`, `.vs`, `x64`.

## E2 Remettre le projet — après la partie F

1.  Exporte la documentation en PDF (`temp/docs/Documentation_projet.md`, cases « À COMPLÉTER » remplies) et mets `Documentation_projet.pdf` dans le dossier de rendu.
2.  Vérifie que `Resultats` contient un sous-dossier par image testée (T1 à T7, T19).
3.  Clic droit sur le dossier `Pedelaborde_MugnierDeAlmeida_Pical` → **Send to › Compressed (zipped) folder**.
4.  Dézippe ce zip dans un autre dossier et refais le test T1 depuis là (addendum : « testez que votre archive fonctionne »).
5.  Dépose le zip sur Moodle (seule la dernière soumission compte).

# F. Tests finaux

Tout le monde · sur la VM, dans le dossier de la partie E · 1 heure

**💡 COMMENT FAIRE UN TEST**

1.  Ouvre **BinairoSolver.vi**.
2.  Choisis l'image (bouton dossier du champ « Image PNG »).
3.  Clique **une seule fois** sur la flèche Run et ne touche à rien jusqu'à la fin.
4.  Compare avec la colonne « Tu dois voir ». Coche ☐.

| ✓ | \# | Entrée / manipulation | Tu dois voir |
|----|----|----|----|
| ☐ | T1 | `Binairo_6x6.png`, deux options cochées | « Matrice reconnue » = **matrice A** (page suivante). Le PDF `Binairo_6x6.pdf` s'ouvre, résolu, même solution que Moodle. error out vide. |
| ☐ | T2 | `Binairo_6x6_rect.v2.png` | Taille grille = **6**. Matrice A. PDF résolu. |
| ☐ | T3 | `Binairo_8x8.png` | **Matrice B**. PDF résolu, même solution que `Binairo_8x8.pdf` de Moodle. |
| ☐ | T4 | `Binairo_8x8b.png` (nouvelle image du 25.11) | Matrice B. PDF résolu. |
| ☐ | T5 | `Binairo_4x4_Bad_cropped.png` (image recadrée du 1.12) | PDF avec quatre `0` et **== Error ==**. error out **vide** (c'est un bon résultat). |
| ☐ | T6 | `Binaro_5x6_Bad_cropped.png` (image recadrée du 1.12) | error out = **-6105**. MATLAB ne se lance pas. Pas de PDF. |
| ☐ | T7 | `BadBinairo.png` (fichier Word renommé) | Une erreur de « Read PNG File » dans error out. MATLAB ne se lance pas. **Note le code** : il va dans la documentation. |
| ☐ | T8 | Renomme `OCR.exe` en `OCR_.exe`, lance T1 | error out = **-7011**. **Puis remets le nom `OCR.exe`.** |
| ☐ | T9 | Champ « Executable MATLAB » = un `matlab.exe` qui n'existe pas | error out = **-7008** ou **-7009**, message clair. **Puis vide le champ.** |
| ☐ | T10 | Renomme `DisplayBinairo.m` en `DisplayBinairo_.m`, lance T1 | error out = **-7008**, le message de MATLAB est dans Diagnostic. **Puis remets le nom.** |
| ☐ | T11 | Seuil vide = **0**, lance T1 | error out = **-7004**. OCR ne se lance pas. **Puis remets 88.** |
| ☐ | T12 | Options : ☑☐, puis ☐☑, puis ☐☐ | ☑☐ : PDF résolu, pas ouvert. ☐☑ et ☐☐ : MATLAB **ne se lance pas** (fiche L15), ni `solve.m` ni PDF, matrice A affichée, error out vide. |
| ☐ | T13 | Copie tout le dossier dans un chemin **avec un espace** (ex. `Test Binairo`), refais T1 | Pareil que T1. |
| ☐ | T14 | Refais T1 avec le PDF **encore ouvert** | Ça marche, **ou** une erreur claire (fichier verrouillé). Dans ce cas, écrire dans la documentation : « fermer le PDF avant de relancer ». |
| ☐ | T15 | Ferme LabVIEW, rouvre BinairoSolver.vi | Valeurs de la fiche L12, aucune flèche cassée. |
| ☐ | T16 | Seuils **1 / 1 / 1** (vide, zero, un), `Binairo_6x6.png` — **vérifie la fiche L5** | LabVIEW **ne s'arrête pas** : pas d'erreur -7006, des lignes `OCR avertissement` dans Diagnostic, MATLAB lancé, PDF avec **== Error ==** (toutes les cases sont lues comme des chiffres). **Puis remets 88 / 90 / 90.** |
| ☐ | T17 | Seuils **99 / 99 / 99**, `Binairo_6x6.png` | error out = **-7006** à la **ligne 0, colonne 1** ; Diagnostic contient `OCR : ni 0, ni 1, ni case vide`. MATLAB ne se lance pas. **Puis remets 88 / 90 / 90.** |
| ☐ | T18 | Crée un **dossier** nommé `solve.m` dans le dossier du VI, lance T1 | error out = **-7002** (le script ne peut pas être créé), MATLAB ne se lance pas. **Puis supprime ce dossier.** |
| ☐ | T19 | `Binairo_6x6_smiley.png` (3.12, un 0 remplacé par un smiley) | error out = **-7006** à la **ligne 1, colonne 2** ; Diagnostic contient `OCR : ni 0, ni 1, ni case vide`. MATLAB ne se lance pas. |
| ☐ | T20 | Facultatif : `Binairo_4x4_Bad.png` puis `Binaro_5x6_Bad.png` (anciennes images, grandes marges blanches) | Mêmes résultats que T5 et T6. |

**Matrice A** (T1, T2) — ce que doit afficher « Matrice reconnue » :

NaN 0 NaN NaN NaN NaN;\
NaN NaN 0 NaN 0 NaN;\
NaN NaN NaN NaN 1 0;\
1 1 NaN NaN NaN NaN;\
NaN 0 NaN 0 NaN NaN;\
NaN NaN NaN NaN 0 NaN;

**Matrice B** (T3, T4) :

NaN 0 0 NaN NaN NaN NaN 0;\
NaN NaN NaN NaN NaN NaN NaN NaN;\
1 NaN 1 NaN 0 NaN NaN NaN;\
NaN NaN NaN NaN NaN NaN NaN 0;\
1 NaN NaN NaN 1 NaN NaN NaN;\
NaN NaN NaN NaN 1 NaN 1 NaN;\
NaN NaN 0 NaN NaN NaN NaN NaN;\
NaN 0 NaN NaN NaN NaN 0 0;

**⚠️ GARDER LES RÉSULTATS (demandé dans le zip)**\
Après **chacun** des tests T1 à T7 et T19, et **avant** le suivant : copie ceux qui existent parmi `Cell.bin`, `CellValue.txt`, `solve.m` et le PDF dans `Resultats\<nom de l'image>\` (une image en erreur n'a ni `solve.m` ni PDF : c'est normal).

# G. Si quelque chose ne marche pas

Les problèmes les plus probables et quoi faire

| Ce que tu vois | Ce que tu fais |
|----|----|
| **La flèche Run est cassée** | Clique sur la flèche cassée → une liste d'erreurs s'ouvre → double-clique sur la **première** erreur : LabVIEW montre l'endroit. Souvent : un fil cassé (Ctrl/⌘+B) ou une entrée obligatoire non reliée. |
| **Un nœud « Unbundle By Name » ou « Bundle By Name » est noir** | Un nom a changé. Clique sur chaque ligne du nœud et choisis le bon nom dans la liste. |
| **LabVIEW demande « Where is … .vi ? »** | Un VI n'est pas dans le même dossier. Remets tous les VIs et `.ctl` dans le même dossier (partie E), puis rouvre. |
| **Un message affiche « Ã© » ou « Ã¨ »** | Il contient un accent tapé sur Mac. Retape-le sans accent. |
| **Visual Studio : « Retarget Projects » ou erreur MSB8020** | Clique OK (ou **Project › Retarget solution**), puis **Build › Build Solution**. |
| **« Le fichier est d'une version plus récente »** | La VM a une version plus ancienne de LabVIEW : fais la fiche L13. |
| **error out = -7008 (MATLAB)** | Lis l'indicateur **Diagnostic** : il contient le message de MATLAB. Vérifie que les 4 fichiers `.m` sont dans le dossier du VI et que `where matlab` trouve MATLAB (fiche A2). |
| **error out = -7006 (OCR)** | Lis **Diagnostic** : il dit quelle case (ligne, colonne) et le message d'OCR. Envoie une capture à la personne C / MATLAB. |
| **Taille grille ≠ 6 avec `Binairo_6x6_rect.v2.png`** | Les traits gris fins de cette image ne sont pas vus. Envoie une capture à la personne C / MATLAB : la correction est décrite au §7.6 de l'ancienne recette (`temp/Recette_LabVIEW_Binairo_audit-16-11`). |
| **Le PDF ne s'ouvre pas tout seul** | Le PDF existe quand même (error out vide) ? Alors note-le ; la solution de secours est de l'ouvrir depuis LabVIEW avec System Exec : `cmd /c start "" "<chemin du pdf>"`. |

**🛑 DANS TOUS LES CAS**\
Fais une capture d'écran de la face avant **avec error out et Diagnostic visibles**, note le numéro de la fiche ou du test, et envoie-les à la personne C / MATLAB. Ne modifie pas le code C ou MATLAB : c'est elle qui s'en occupe.

# H. Après vos modifications

Vérification des VIs par la personne C / MATLAB

Quand la partie D est finie, la personne LabVIEW met les VIs modifiés sur GitHub (version convertie si L13) et prévient la personne C / MATLAB. Elle lance `python3 temp/outils/verifier_vis.py labview` (avec `--version 25` si fiche L13) : le script lit les VIs sans LabVIEW et dit ce qui manque. L5, L12 et L15 se voient seulement en testant (T16, T15, T12).

|  |  |  |  |
|----|----|----|----|
| ☐ | version d'enregistrement (L13) | ☐ | condition d'erreur de LireCase (L5, test T16) |
| ☐ | « Lanceur fourni » supprimé (L1) | ☐ | les 22 codes et messages (L6) |
| ☐ | seuils `vide`, `zero`, `un` (L2) | ☐ | une description dans les 20 VIs (L8) |
| ☐ | aucun texte accentué (L3) | ☐ | des icônes toutes différentes (L10) |
| ☐ | vérification d'OCR.exe, code -7011 (L4) | ☐ | valeurs par défaut 88 / 90 / 90 (L12, test T15) |
| ☐ | étiquettes (L7) et commentaires (L9) | ☐ | MATLAB pas lancé si décoché (L15, test T12) |
