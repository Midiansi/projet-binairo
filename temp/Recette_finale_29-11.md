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
| **F. Tests finaux** | tout le monde | VM | T1 à T19 |

**🆕 CE QUI A CHANGÉ LE 9 DÉCEMBRE**

- **C8** : le projet Visual Studio est fourni (`c\OCR.sln`) : on l'ouvre et on compile.
- **M6 + nouvelle fiche L15** : le professeur a tranché (Ed #70) : « Solve with Matlab » décoché = MATLAB **pas lancé**.
- **E1** : le dossier de rendu est créé par le script `temp\outils\assembler_rendu.bat`. **E2** : remise du zip.
- **Tests** : T5 et T6 avec les images recadrées du 1.12 ; T12 modifié ; nouveau T19 (smiley, 3.12).
- **Seulement ce qui est demandé** : LabVIEW garde les 8 erreurs de la liste du prof (codes -8001 à -8008), 3 VIs en moins ; MATLAB en 2 fichiers.
- **Documentation** au format exact du modèle du prof (`temp/docs/Documentation_projet.docx`) ; **partie H** faite par un script ; **transcripts IA** obligatoires (E2).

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

- Code réécrit simplement, avec ce qui a été vu au cours : `fread` de la hauteur et de la largeur, `malloc`, seuils convertis avec `atoi` puis vérifiés (de 1 à 99), codes d'erreur `kErr_…`, `goto` uniquement pour la gestion des erreurs.
- Fonctions de l'exercice OCR : `GetDigitBitmapBit`, `GetCellBit`, et `PrintDigit` / `PrintCell` pour le débogage (activées avec `AFFICHER_DEBUG`).
- Les deux **warnings** de l'addendum ne bloquent plus le programme : pixels en trop ignorés ; si 0 et 1 dépassent tous deux leur seuil, le plus grand écart au seuil est retenu. Message `OCR avertissement : …` sur stderr, code de retour 0.
- Quand un fichier ne s'ouvre pas, `perror` donne la **cause exacte** (fichier absent, droits d'accès).
- `CellValue.txt` est écrit dans le dossier courant, seulement s'il n'y a pas d'erreur. Rien d'autre que ce que demandent la donnée et l'addendum (9.12).
- 3 fichiers au lieu de 4 (`main.c`, `reconnaissance.c`, `reconnaissance.h`), en-têtes complets selon le cours.
- Compilé sans aucun warning ; testé sur les 9 fichiers Moodle et sur les cas d'erreur de l'addendum.

## 0.3 MATLAB (dossier `matlab`) — personne MATLAB

- Code réécrit simplement : **2 fichiers**, comme dans la donnée (`SolveBinairo.m`, `DisplayBinairo.m`), avec l'en-tête du professeur.
- Seulement des fonctions du cours (`find`, `ind2sub`, `isnan`, `sum`, `any`, `isequal`, `meshgrid`, `text`, `print`…), règles testées sans boucle sur des vecteurs entiers, une seule boucle pour parcourir les cases vides.
- Règles vérifiées aussi sur la grille de départ (`CheckGridOk`, avec les fonctions du header). Solveur vérifié : mêmes solutions que les PDF du professeur (6×6, 8×8), grille `4x4_Bad` bien refusée.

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
3.  Pour chaque ligne (et note toute différence) : tape `OCR.exe NomDuFichier.bin 88 90 90`, puis `echo %errorlevel%` (code de retour), puis `type CellValue.txt`. Pour les 3 dernières lignes, tape d'abord `del CellValue.txt` : en cas d'erreur, OCR n'écrit pas ce fichier.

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
| ☐ | `BadCell_1.bin` | 3 | (pas de fichier) | `OCR : pas assez de pixels dans Cell.bin` |
| ☐ | `Absent.bin` (n'existe pas) | 4 | (pas de fichier) | `OCR : ouverture de Cell.bin: No such file…` |
| ☐ | `Cell0.bin 0 90 90` (seuil 0) | 2 | (pas de fichier) | `OCR : les seuils doivent etre…` |

# C. MATLAB

Personne MATLAB · sur la VM Windows · 15 minutes

## M5 Tester les fonctions MATLAB

**Où :** VM Windows · **Durée :** 10 min

1.  Crée un dossier `TestMatlab` et copie dedans les **2 fichiers** du dossier `matlab`.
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
| **L3** | Retirer les deux VIs de test | 5 min | ☐ |
| **L4** | Vérifier qu'OCR.exe existe avant de commencer | 15 min | ☐ |
| **L5** | **Obligatoire** : LireCase ne s'arrête plus sur un avertissement | 5 min | ☐ |
| **L6** | Erreurs : garder les 8 demandées, enlever les 14 autres | 45 min | ☐ |
| **L7** | Fautes de frappe dans les étiquettes | 5 min | ☐ |
| **L8** | Description + auteurs dans les 17 VIs | 20 min | ☐ |
| **L9** | Commentaires sur les diagrammes | 20 min | ☐ |
| **L10** | Une icône différente pour chaque VI | 25 min | ☐ |
| **L11** | Face avant : enlever 6 éléments en trop, agrandir l'image | 15 min | ☐ |
| **L12** | Valeurs par défaut | 5 min | ☐ |
| **L14** | **Obligatoire** : un `solve.m` simple | 15 min | ☐ |
| **L15** | **Nouveau** : MATLAB pas lancé si « Solve with Matlab » est décoché (**avant** L13) | 20 min | ☐ |
| **L13** | **En dernier** : convertir pour LabVIEW 2025 (si fiche A3) | 10 min | ☐ |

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

## L3 Retirer les deux VIs de test

**Fichiers :** TestComputeRowsCols.vi, TestGeometrie.vi · **Durée :** 5 min

**Pourquoi :** ils ne sont pas demandés et le programme ne les appelle pas.

1.  Ouvre `Binairo.lvproj`. Dans la fenêtre du projet : clic droit sur **TestComputeRowsCols.vi** → **Remove from Project**.
2.  Même chose pour **TestGeometrie.vi**.
3.  Enregistre le projet (Ctrl/⌘+S dans la fenêtre du projet).
4.  Dans l'Explorateur (ou le Finder), supprime ces deux fichiers du dossier des VIs.

**✅ TU DOIS VOIR**\
Le projet ne montre plus ces deux VIs, et la flèche Run de BinairoSolver.vi est entière.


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
13. Clic droit sur l'entrée **Code** d'ErreurSi → **Create › Constant** → tape `-8004`
14. Clic droit sur l'entrée **Message** → **Create › Constant** → tape `OCR.exe introuvable dans le dossier du VI.`
15. Relie **error out** du Check if File or Folder Exists → **error in** d'ErreurSi.
16. Relie **error out** d'ErreurSi → le bord gauche de la boucle For, là où arrivait le fil supprimé à l'étape 4.
17. Flèche Run entière ? Enregistre.

**✅ TEST**\
Renomme `OCR.exe` en `OCR_.exe`, lance BinairoSolver.vi avec `Binairo_6x6.png`.\
Tu dois voir dans error out : code **-8004** et le message ci-dessus. MATLAB ne se lance pas. **Remets ensuite le nom `OCR.exe`.**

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

## L6 Erreurs : garder les 8 demandées, enlever les autres

**Fichiers :** 12 VIs (voir les tableaux) · **Durée :** 45 min · **Source :** addendum slide 5, donnée slides 25 et 27

**Pourquoi :** le prof donne la liste des erreurs à traiter (addendum, slide 5). On garde celles-là, avec un code **négatif** (cours LV2, slide 29 : < 0 = erreur) pris dans la plage que LabVIEW réserve aux codes personnels (**-8999 à -8000**). Les 14 autres contrôles ne sont pas demandés : on les enlève.

**Partie 1 — les 8 erreurs gardées.** Pour chaque ligne du premier tableau :

1.  Ouvre le VI. Ctrl/⌘+F → **Text** → tape un morceau de l'ancien message → **Find**. LabVIEW montre la constante.
2.  Double-clique dans la constante **Code** du même ErreurSi → tape le nouveau code (avec le signe **moins**).
3.  Si le tableau donne un nouveau message : double-clique dans la constante **Message** → Ctrl/⌘+A → tape-le.
4.  Coche la ligne.

| ✓ | VI | Ancien message (à chercher) | Ancien | Nouveau | Nouveau message (à copier) |
|----|----|----|----|----|----|
| ☐ | LireImage | Dimensions PNG invalides. | 6101 | **-8001** | `Image PNG de taille invalide.` |
| ☐ | ComputeRowsCols | La grille doit avoir au moins deux lignes… | 6103 | **-8002** | `Pas un Binairo : lignes et colonnes differentes ou impaires.` |
| ☐ | BinairoSolver | Choisir un fichier PNG sans caractere de controle. | 7010 | **-8003** | `Choisir un fichier .png.` |
| ☐ | BinairoSolver | OCR.exe introuvable (fiche L4) | — | **-8004** | (déjà fait en L4) |
| ☐ | LireCase | (message fabriqué : « Cellule ligne … ») | 7006 | **-8005** | (inchangé) |
| ☐ | SupprimerResultat | Le chemin du resultat est un dossier. | 7002 | **-8006** | (inchangé) |
| ☐ | LancerMatlab | (message fabriqué : « MATLAB code … ») | 7008 | **-8007** | (inchangé) |
| ☐ | VerifierPDF | PDF absent, vide ou remplace par un dossier. | 7007 | **-8008** | (inchangé) |

**Partie 2 — les 14 contrôles à enlever.** Pour chaque ligne du second tableau :

1.  Ouvre le VI. Ctrl/⌘+F → **Text** → tape le message de la ligne → **Find** : LabVIEW montre la constante, branchée sur un **ErreurSi**.
2.  Trace un rectangle autour de cet **ErreurSi** seulement → clic droit dans le rectangle → **Remove and Rewire**. LabVIEW enlève l'ErreurSi et ses constantes, et reconnecte le fil d'erreur.
3.  Les nœuds qui calculaient sa Condition (comparaisons, Or, Not…) n'ont plus de fil en sortie : sélectionne-les → Suppr. Recommence (en supprimer un peut en libérer un autre, par ex. **TexteCheminValide** dans LancerMatlab). Ne supprime rien qui a encore un fil en sortie.
4.  Ctrl/⌘+B. Flèche Run entière ? Enregistre, coche la ligne.

**🛑 SI LA FLÈCHE SE CASSE**\
Ctrl/⌘+Z pour annuler, puis recommence en supprimant moins de nœuds. Voir aussi la partie G.

| ✓ | VI | Message à chercher | Ancien code | Pourquoi on l'enlève |
|----|----|----|----|----|
| ☐ | ComputeRowsCols | `Dimensions d'image hors de 32 a 4096` | 6101 | déjà contrôlé par LireImage |
| ☐ | ComputeRowsCols | `Les lignes d'analyse a bord+10` | 6102 | pas demandé |
| ☐ | ComputeRowsCols | `trait ou rectangle invalide` | 6104 | taille des cases : contrôlée par OCR.exe |
| ☐ | EtendueNoire | `Aucun pixel noir` | 6102 | pas demandé |
| ☐ | ComputeCellRect | `trait ou rectangle invalide` | 6104 | taille des cases : contrôlée par OCR.exe |
| ☐ | ComputeCellRect | `indice case ou taille de tableau` | 6104 | pas demandé |
| ☐ | EcrireCellule | `cellule hors 50-1000` | 7003 | taille des cases : contrôlée par OCR.exe |
| ☐ | CommandeOCR | `trois seuils entier` | 7004 | seuils : contrôlés par OCR.exe |
| ☐ | AnalyserResultatOCR | `symbole OCR invalide` | 7005 | OCR.exe n'écrit que 0, 1 ou -1 |
| ☐ | AnalyserResultatOCR | `ligne OCR trop courte` | 7005 | format garanti par OCR.exe |
| ☐ | AnalyserResultatOCR | `manque \n` | 7005 | format garanti par OCR.exe |
| ☐ | AnalyserResultatOCR | `string format ou le scor` | 7005 | format garanti par OCR.exe |
| ☐ | LancerMatlab | `Choisir le fichier matlab.exe sans guillemet` | 7008 | pas demandé |
| ☐ | LancerMatlab | `dossier exec vide OU contenant un guillemet` | 7008 | pas demandé |

**Partie 3 — TexteCheminValide.vi ne sert plus.**

1.  Ouvre **BinairoSolver.vi**, diagramme. Trouve l'icône **TexteCheminValide** (près du test `.png`) → clic dessus → Suppr.
2.  Le nœud (And, Or ou Not) qui recevait sa sortie a maintenant une entrée vide : trace un rectangle autour de lui → clic droit → **Remove and Rewire**. Recommence tant qu'un nœud a une entrée vide.
3.  Ctrl/⌘+B. Flèche Run entière ? Enregistre.
4.  Dans la fenêtre du projet : clic droit sur **TexteCheminValide.vi** → **Find › Callers**. Il ne doit y en avoir **aucun**. Puis clic droit → **Remove from Project**, et supprime le fichier.

**✅ TEST**\
Lance BinairoSolver.vi avec le champ Image PNG **vide** : error out = **-8003**. Puis avec `Binairo_6x6.png` : pas d'erreur.


## L7 Fautes de frappe dans les étiquettes

**Fichiers :** 6 VIs · **Durée :** 5 min

1.  Pour chaque ligne : ouvre le VI, double-clique sur l'étiquette, Ctrl/⌘+A, tape la nouvelle étiquette, clique à côté.
2.  Enregistre chaque VI. Si une étiquette n'existe plus (enlevée en L6), saute la ligne.

**⚠️ NE TOUCHE À AUCUNE AUTRE ÉTIQUETTE**\
En particulier pas aux noms à l'intérieur des clusters (ex. ` Colonne`, ` bas`) : ça pourrait casser des fils.

| ✓ | VI | Étiquette actuelle | Nouvelle étiquette (à copier) |
|----|----|----|----|
| ☐ | CommandeOCR | `COmmande` (indicateur) | `Commande` |
| ☐ | LireCase | `seuils oCR` (commande) | `Seuils` |
| ☐ | LireCase | `Diagnostic ` et `Dossier ` (espace en trop) | `Diagnostic` et `Dossier` |
| ☐ | ComputeCellRect | `Error in ` et `Error out` | `error in` et `error out` |
| ☐ | ComputeCellRect | `epeseur des traits` | `epaisseur des traits` |
| ☐ | LireImage | `Hauteur ` et `hauteur ` (espace en trop) | `Hauteur` et `hauteur` |
| ☐ | EcrireCellule | `hauteur ` (espace en trop) | `hauteur` |
| ☐ | AnalyserResultatOCR | `longueur -\n` | `longueur - 1` |


## L8 Description + auteurs dans chacun des 17 VIs

**Fichiers :** les 17 VIs · **Durée :** 20 min · **Source :** cours LV1 « Ajouter la documentation du VI »

**Pour chaque VI du tableau :**

1.  Ouvre le VI. Menu **File › VI Properties** → **Category** = **Documentation**.
2.  Dans **VI description**, colle le texte du tableau, puis à la ligne : `Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical (ME-213, 2026).`
3.  **OK**, enregistre, coche la ligne.

**✅ TU DOIS VOIR**\
Ctrl/⌘+H, puis la souris sur l'icône du VI dans BinairoSolver : la description s'affiche.

| ✓ | VI | VI description (à copier) |
|----|----|----|
| ☐ | **BinairoSolver** | `Programme principal du projet Binairo 2026. Lit le png, envoie chaque case a OCR.exe, ecrit solve.m et lance Matlab. Tous les fichiers sont dans le dossier de ce VI.` |
| ☐ | **LireImage** | `Lit le png et le convertit en noir et blanc (TRUE = noir). Erreur -8001 si la taille de l'image est invalide.` |
| ☐ | **ComputeRowsCols** | `Compte les traits 10 pixels apres le bord et donne le nombre de lignes et de colonnes. Erreur -8002 si ce n'est pas un Binairo.` |
| ☐ | **EtendueNoire** | `Donne le premier et le dernier pixel noir d'une ligne de pixels.` |
| ☐ | **IntervallesNoirs** | `Donne le debut et la fin de chaque trait noir d'une ligne de pixels.` |
| ☐ | **ComputeCellRect** | `Calcule le rectangle d'une case, juste a l'interieur des traits.` |
| ☐ | **LireCase** | `Traite une case : Cell.bin, OCR.exe, CellValue.txt, puis 0, 1 ou NaN. Erreur -8005 si OCR.exe renvoie une erreur.` |
| ☐ | **EcrireCellule** | `Ecrit Cell.bin : hauteur, largeur (U32 little-endian) puis un octet par pixel.` |
| ☐ | **CommandeOCR** | `Construit la ligne de commande de OCR.exe avec les trois seuils.` |
| ☐ | **AnalyserResultatOCR** | `Lit la ligne de CellValue.txt et la traduit en 0, 1 ou NaN.` |
| ☐ | **GenererScript** | `Ecrit solve.m avec la matrice B, le nom du png et l'option Open pdf.` |
| ☐ | **LancerMatlab** | `Lance Matlab avec solve.m et attend la fin. Erreur -8007 si Matlab renvoie une erreur.` |
| ☐ | **VerifierPDF** | `Verifie que Matlab a cree le pdf. Erreur -8008 sinon.` |
| ☐ | **SupprimerResultat** | `Supprime un ancien fichier genere avant de le recreer. Erreur -8006 si c'est un dossier.` |
| ☐ | **ErreurSi** | `Cree une erreur (Code, Message) si Condition est vraie et qu'il n'y a pas deja une erreur.` |
| ☐ | **LireTexte** | `Lit un fichier texte.` |
| ☐ | **EcrireTexte** | `Ecrit un fichier texte.` |


## L9 Commentaires sur les diagrammes

**Fichiers :** les 17 VIs · **Durée :** 20 min · **Source :** addendum « Mettez des commentaires dans le code … LabVIEW »

1.  Double-clique dans une zone **vide** du diagramme, tape le texte (sans accents), clique ailleurs.
2.  Fais glisser le commentaire juste à côté de l'étape qu'il décrit.

**BinairoSolver.vi** — 8 commentaires :

| ✓ | À placer près de… | Texte (à copier) |
|----|----|----|
| ☐ | en haut à gauche | `Projet Binairo 2026 - ME-213. Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical.` |
| ☐ | Current VI's Path | `Tous les fichiers sont dans le dossier de ce VI (pas de chemin absolu).` |
| ☐ | test de l'extension .png | `Le chemin doit finir par .png (erreur -8003).` |
| ☐ | LireImage et ComputeRowsCols | `Png en noir et blanc, puis nombre de lignes et de colonnes.` |
| ☐ | les deux SupprimerResultat | `Supprime l'ancien solve.m et l'ancien pdf.` |
| ☐ | la vérification d'OCR.exe (L4) | `OCR.exe doit etre dans le dossier (erreur -8004).` |
| ☐ | les deux boucles For | `Pour chaque case : Cell.bin -> OCR.exe -> CellValue.txt. Matrice et erreur dans des shift registers.` |
| ☐ | le cadre de la fiche L15 | `Si Solve with Matlab : solve.m, Matlab, controle du pdf.` |

**Les 16 autres VIs** — dans chacun :

| ✓ | À placer… | Texte |
|----|----|----|
| ☐ | en haut du diagramme | la **première phrase** de sa description (fiche L8) |
| ☐ | dans le cas **Error** de la grande Case Structure | `Erreur en entree : transmise sans rien faire.` |

**Quatre commentaires en plus :**

| ✓ | VI, près de… | Texte (à copier) |
|----|----|----|
| ☐ | EcrireCellule, près du Build Array | `Hauteur puis largeur, U32 little-endian (Ed #29).` |
| ☐ | AnalyserResultatOCR, près du Scan From String | `%.; : point decimal (addendum, slide 15).` |
| ☐ | ComputeCellRect, près du Bundle | `Case juste a l'interieur des traits.` |
| ☐ | LireCase, près du Not Equal? | `Seul un code de retour non nul est une erreur, stderr va dans Diagnostic.` |


## L10 Une icône différente pour chaque VI

**Fichiers :** les 17 VIs · **Durée :** 25 min · **Source :** MySecondVI « dessiner un icône de votre cru »

**Pourquoi :** aujourd'hui plusieurs sous-VIs ont exactement la même icône : le diagramme principal est illisible.

1.  Ouvre le VI, face avant. Double-clique sur la **petite icône carrée en haut à droite** : l'**Icon Editor** s'ouvre.
2.  Onglet **Icon Text** : écris la **ligne 1** et la **ligne 2** du tableau.
3.  Facultatif : outil seau, une couleur de fond par famille.
4.  **OK**, enregistre, coche la ligne.

| ✓ | VI | Ligne 1 | Ligne 2 | Famille |
|----|----|----|----|----|
| ☐ | BinairoSolver | `BINAIRO` | `MAIN` | principal |
| ☐ | LireImage | `LIRE` | `PNG` | image |
| ☐ | ComputeRowsCols | `LIGNES` | `COLS` | image |
| ☐ | EtendueNoire | `ETENDUE` | `NOIRE` | image |
| ☐ | IntervallesNoirs | `TRAITS` | (vide) | image |
| ☐ | ComputeCellRect | `RECT` | `CASE` | image |
| ☐ | LireCase | `CASE` | `OCR` | OCR |
| ☐ | EcrireCellule | `ECRIRE` | `Cell.bin` | OCR |
| ☐ | CommandeOCR | `CMD` | `OCR` | OCR |
| ☐ | AnalyserResultatOCR | `LIRE` | `CellValue` | OCR |
| ☐ | GenererScript | `ECRIRE` | `solve.m` | MATLAB |
| ☐ | LancerMatlab | `LANCER` | `MATLAB` | MATLAB |
| ☐ | VerifierPDF | `VERIF` | `PDF` | MATLAB |
| ☐ | SupprimerResultat | `SUPPR` | `FICHIER` | fichiers |
| ☐ | LireTexte | `LIRE` | `TEXTE` | fichiers |
| ☐ | EcrireTexte | `ECRIRE` | `TEXTE` | fichiers |
| ☐ | ErreurSi | `ERREUR` | `SI` | erreurs |


## L11 Face avant : enlever ce qui n'est pas demandé, agrandir l'image

**Fichier :** BinairoSolver.vi · **Durée :** 15 min · **Source :** donnée, slides 24-25

**Pourquoi :** la donnée demande le chemin du Binairo, l'image, les options, les seuils et l'affichage des erreurs. Six éléments de la face avant ne servaient qu'à déboguer.

**Partie 1 — enlever 6 éléments**

1.  Ouvre **BinairoSolver.vi**, diagramme (Ctrl/⌘+E). Appuie sur Ctrl/⌘+H : en survolant un terminal, la fenêtre d'aide donne son nom.
2.  Trouve les terminaux de ces 5 indicateurs : `Dossier Execution`, `PDF attendu`, `Script genere`, `Taille Grille`, `bitmap` (tableau 2D de booléens, étiquette cachée, relié à la sortie Bitmap de LireImage).
3.  Pour chacun : clic droit sur le terminal. Si le menu propose **Change to Control**, c'est bien un indicateur : clic sur le terminal → Suppr. S'il propose **Change to Indicator**, n'y touche pas et préviens la personne C / MATLAB.
4.  Trouve le terminal `error in (no error)` → clic droit → **Change to Constant**. Le fil d'erreur reste branché, le contrôle disparaît de la face avant.
5.  Ctrl/⌘+B. Flèche Run entière ? Enregistre.

**✅ TU DOIS VOIR**\
Sur la face avant, seulement : `Image PNG`, `Executable MATLAB`, `Seuils`, `Options`, `Image Originale`, `Matrice reconnue`, `Diagnostic`, `error out`.

**💡 ON GARDE**\
`Matrice reconnue` (les tests la comparent), `Diagnostic` (messages d'OCR et de MATLAB : affichage des erreurs) et `Executable MATLAB` (si MATLAB n'est pas trouvé sur la VM ; addendum : « Matlab … pas dans le bon chemin »).

**Partie 2 — l'image**

6.  Face avant : clique une fois sur la zone d'image `Image Originale`. Tire son coin en bas à droite pour l'agrandir.
7.  Lance le VI avec `Binaro_5x6_Bad.png` (la plus grande image : 862 × 676 pixels). Une erreur est normale ; regarde seulement l'image.
8.  Si des barres de défilement apparaissent, agrandis encore. Recommence jusqu'à ce qu'il n'y en ait plus.
9.  Range la face avant pour que tout tienne sur l'écran de la VM. Enregistre.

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

## L14 Un solve.m simple (obligatoire)

**Fichier :** GenererScript.vi · **Durée :** 15 min

**Pourquoi :** `solve.m` ne doit contenir que l'utile, et il n'y a plus que deux fichiers .m (`SolveBinairo.m`, `DisplayBinairo.m`). Sans cette fiche, « Open pdf » appelle une fonction qui n'existe plus.

1.  Ouvre **GenererScript.vi**, diagramme. Trouve la grande constante rose reliée à **format string** du **Format Into String**.
2.  Remplace tout son contenu par le texte ci-dessous (vrais retours à la ligne) :

    %% Projet Binairo 2026 - ME-213
    %% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
    B = [
    %s];
    fichierSource = '%s';
    [S, ok] = SolveBinairo(B);
    DisplayBinairo(B, S, fichierSource, ok);
    %s

3.  Le Format Into String a 4 entrées en bas ; la **3e** vient du **Select** de `resoudre`. Clic droit sur cette 3e entrée → **Remove Parameter**.
4.  Sélectionne ce Select et ses deux constantes → Suppr. Ctrl/⌘+B.
5.  Select de `afficherPDF` : constante True = `uiopen([fichierSource(1:end-4) '.pdf'], 1);` ; constante False = vide.
6.  Flèche Run entière ? Enregistre.

**✅ TEST**\
Lance BinairoSolver.vi avec `Binairo_6x6.png`, puis ouvre `solve.m` avec le Bloc-notes : les lignes ci-dessus avec la matrice, et `uiopen(…)` à la fin. Le PDF est créé et s'ouvre.

**🛑 SI L'ORDRE DES ENTRÉES N'EST PAS CLAIR**\
Ctrl/⌘+H puis survole chaque fil qui entre dans le Format Into String : la 3e entrée est celle qui vient du Select de `resoudre`.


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

1.  Vérifie que les fiches L1 à L12, L14 et L15 sont toutes cochées.
2.  Ouvre `Binairo.lvproj`.
3.  Dans la fenêtre du **projet** : menu **File › Save for Previous Version…**.
4.  Choisis la version notée à la fiche A2 (par ex. **2025 Q3**) → **Save**.
5.  Choisis un **nouveau dossier vide**, par ex. `Binairo_LV2025`.
6.  Copie ce dossier sur la VM. Ouvre le projet, puis chaque VI.

**✅ TU DOIS VOIR**\
Sur la VM, aucune flèche cassée et aucune fenêtre « fichier introuvable ».

**⚠️ À PARTIR DE MAINTENANT**\
Modifie **seulement** cette copie, sur la VM. Plus jamais la version du Mac.

# E. Assembler le dossier

Tout le monde · sur la VM · 10 minutes

## E1 Créer le dossier de rendu avec le script

**Pourquoi :** BinairoSolver.vi cherche OCR.exe et les fichiers `.m` **dans son propre dossier**. S'ils sont ailleurs, rien ne marche. Le script copie tout au bon endroit.

1.  Sur la VM, dans le projet dézippé, ouvre le dossier `temp\outils` dans l'Explorateur.
2.  Clique dans la barre d'adresse, tape `cmd`, Entrée.
3.  Tape `assembler_rendu.bat` puis Entrée. **Si fiche L13** : tape plutôt `assembler_rendu.bat "chemin du dossier converti"` (par ex. `"C:\Users\…\Binairo_LV2025"`).

**✅ TU DOIS VOIR**\
`Dossier cree`, puis `VIs : 17`, `.ctl : 4`, `.m : 2`, `dossier OCR : 7 fichiers`. À la racine du projet :

    Pedelaborde_MugnierDeAlmeida_Pical\
       BinairoSolver.vi   + 16 autres .vi   + 4 .ctl   + Binairo.lvproj
       OCR.exe
       SolveBinairo.m   DisplayBinairo.m
       OCR\         (OCR.sln, OCR.vcxproj, OCR.vcxproj.filters, 4 fichiers C)
       Resultats\   (vide : rempli pendant la partie F)

**🛑 SI LE SCRIPT ÉCRIT « ERREUR »**\
`OCR.exe introuvable` → fais la fiche C8. `BinairoSolver.vi introuvable` → vérifie le chemin du dossier converti. `le dossier existe deja` → renomme l'ancien dossier.\
Si le script ne se lance pas du tout : crée le dossier à la main, comme ci-dessus.

**⚠️ NE PAS METTRE**\
Les images PNG du cours, le dossier `temp`, les dossiers `.git`, `.vs`, `x64`.

## E2 Remettre le projet — après la partie F

1.  Ouvre `temp\docs\Documentation_projet.docx` dans Word et remplace les six `……` : versions de Windows, Visual Studio, MATLAB et LabVIEW (fiche A2), code d'erreur du test T7, noms des outils IA utilisés.
2.  **File › Save As** → type **PDF** → nom `Documentation_projet.pdf`, dans le dossier de rendu.
3.  Exporte en PDF **toutes** les conversations avec l'IA (ChatGPT, Claude, Codex…) et mets-les dans un sous-dossier `Transcripts_IA` du dossier de rendu.
4.  Vérifie que `Resultats` contient un sous-dossier par image de Moodle (T1, T2, T4 à T7, T19).
5.  Clic droit sur le dossier `Pedelaborde_MugnierDeAlmeida_Pical` → **Send to › Compressed (zipped) folder**.
6.  Dézippe ce zip dans un autre dossier et refais le test T1 depuis là (addendum : « testez que votre archive fonctionne »).
7.  Dépose le zip sur Moodle (seule la dernière soumission compte).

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
| ☐ | T2 | `Binairo_6x6_rect.v2.png` | Matrice A (6 lignes). PDF résolu. |
| ☐ | T3 | `Binairo_8x8.png` (plus sur Moodle : test seulement, pas de résultats à garder) | **Matrice B**. PDF résolu, même solution que `Binairo_8x8.pdf` de Moodle. |
| ☐ | T4 | `Binairo_8x8b.png` (nouvelle image du 25.11) | Matrice B. PDF résolu. |
| ☐ | T5 | `Binairo_4x4_Bad_cropped.png` (image recadrée du 1.12) | PDF avec quatre `0` et **== Error ==**. error out **vide** (c'est un bon résultat). |
| ☐ | T6 | `Binaro_5x6_Bad_cropped.png` (image recadrée du 1.12) | error out = **-8002**. MATLAB ne se lance pas. Pas de PDF. |
| ☐ | T7 | `BadBinairo.png` (fichier Word renommé) | Une erreur de « Read PNG File » dans error out. MATLAB ne se lance pas. **Note le code** : il va dans la documentation. |
| ☐ | T8 | Renomme `OCR.exe` en `OCR_.exe`, lance T1 | error out = **-8004**. **Puis remets le nom `OCR.exe`.** |
| ☐ | T9 | Champ « Executable MATLAB » = un `matlab.exe` qui n'existe pas | une erreur dans error out (System Exec ou **-8007**), MATLAB ne se lance pas. **Puis vide le champ.** |
| ☐ | T10 | Renomme `DisplayBinairo.m` en `DisplayBinairo_.m`, lance T1 | error out = **-8007**, le message de MATLAB est dans Diagnostic. **Puis remets le nom.** |
| ☐ | T11 | Seuil vide = **0**, lance T1 | error out = **-8005** (ligne 0, colonne 0) ; Diagnostic contient `OCR : les seuils doivent etre…`. **Puis remets 88.** |
| ☐ | T12 | Options : ☑☐, puis ☐☑, puis ☐☐ | ☑☐ : PDF résolu, pas ouvert. ☐☑ et ☐☐ : MATLAB **ne se lance pas** (fiche L15), ni `solve.m` ni PDF, matrice A affichée, error out vide. |
| ☐ | T13 | Copie tout le dossier dans un chemin **avec un espace** (ex. `Test Binairo`), refais T1 | Pareil que T1. |
| ☐ | T14 | Refais T1 avec le PDF **encore ouvert** | Ça marche, **ou** une erreur claire (fichier verrouillé). Dans ce cas, écrire dans la documentation : « fermer le PDF avant de relancer ». |
| ☐ | T15 | Ferme LabVIEW, rouvre BinairoSolver.vi | Valeurs de la fiche L12, aucune flèche cassée. |
| ☐ | T16 | Seuils **1 / 1 / 1** (vide, zero, un), `Binairo_6x6.png` — **vérifie la fiche L5** | LabVIEW **ne s'arrête pas** : pas d'erreur -8005, des lignes `OCR avertissement` dans Diagnostic, MATLAB lancé, PDF avec **== Error ==** (toutes les cases sont lues comme des chiffres). **Puis remets 88 / 90 / 90.** |
| ☐ | T17 | Seuils **99 / 99 / 99**, `Binairo_6x6.png` | error out = **-8005** à la **ligne 0, colonne 1** ; Diagnostic contient `OCR : ni 0, ni 1, ni case vide`. MATLAB ne se lance pas. **Puis remets 88 / 90 / 90.** |
| ☐ | T18 | Crée un **dossier** nommé `solve.m` dans le dossier du VI, lance T1 | error out = **-8006** (le script ne peut pas être créé), MATLAB ne se lance pas. **Puis supprime ce dossier.** |
| ☐ | T19 | `Binairo_6x6_smiley.png` (3.12, un 0 remplacé par un smiley) | error out = **-8005** à la **ligne 1, colonne 2** ; Diagnostic contient `OCR : ni 0, ni 1, ni case vide`. MATLAB ne se lance pas. |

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
Après **chacun** des tests T1, T2, T4 à T7 et T19 (les 7 images de Moodle), et **avant** le suivant : copie ceux qui existent parmi `Cell.bin`, `CellValue.txt`, `solve.m` et le PDF dans `Resultats\<nom de l'image>\` (une image en erreur n'a ni `solve.m` ni PDF : c'est normal).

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
| **error out = -8007 (MATLAB)** | Lis l'indicateur **Diagnostic** : il contient le message de MATLAB. Vérifie que les 2 fichiers `.m` sont dans le dossier du VI et que `where matlab` trouve MATLAB (fiche A2). |
| **error out = -8005 (OCR)** | Lis **Diagnostic** : il dit quelle case (ligne, colonne) et le message d'OCR. Envoie une capture à la personne C / MATLAB. |
| **« Matrice reconnue » n'a pas 6 lignes avec `Binairo_6x6_rect.v2.png`** | Les traits gris fins de cette image ne sont pas vus. Envoie une capture à la personne C / MATLAB : la correction est décrite au §7.6 de l'ancienne recette (`temp/Recette_LabVIEW_Binairo_audit-16-11`). |
| **Le PDF ne s'ouvre pas tout seul** | Le PDF existe quand même (error out vide) ? Alors note-le ; la solution de secours est de l'ouvrir depuis LabVIEW avec System Exec : `cmd /c start "" "<chemin du pdf>"`. |

**🛑 DANS TOUS LES CAS**\
Fais une capture d'écran de la face avant **avec error out et Diagnostic visibles**, note le numéro de la fiche ou du test, et envoie-les à la personne C / MATLAB. Ne modifie pas le code C ou MATLAB : c'est elle qui s'en occupe.

# H. Après vos modifications

Vérification des VIs par la personne C / MATLAB

Quand la partie D est finie, la personne LabVIEW met les VIs modifiés sur GitHub (version convertie si L13) et prévient la personne C / MATLAB. Elle lance `python3 temp/outils/verifier_vis.py labview` (avec `--version 25` si fiche L13) : le script lit les VIs sans LabVIEW et dit ce qui manque. L5, L12 et L15 se voient seulement en testant (T16, T15, T12).

|  |  |  |  |
|----|----|----|----|
| ☐ | version d'enregistrement (L13) | ☐ | condition d'erreur de LireCase (L5, test T16) |
| ☐ | « Lanceur fourni » supprimé (L1) | ☐ | 8 erreurs -8001 à -8008, 14 contrôles enlevés (L6) |
| ☐ | seuils `vide`, `zero`, `un` (L2) | ☐ | une description dans les 17 VIs (L8) |
| ☐ | VIs de test retirés (L3), aucun accent | ☐ | des icônes toutes différentes (L10) |
| ☐ | vérification d'OCR.exe, code -8004 (L4) | ☐ | valeurs par défaut 88 / 90 / 90 (L12, test T15) |
| ☐ | étiquettes (L7) et commentaires (L9) | ☐ | MATLAB pas lancé si décoché (L15, test T12) |
| ☐ | `solve.m` simple (L14) | ☐ | `TexteCheminValide.vi` retiré (L6) |
| ☐ | face avant sans les 6 éléments en trop (L11) |  |  |
