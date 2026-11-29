# Binairo 2026 — ce qu'il reste à faire (recette finale du 29 novembre 2026)

Ce document liste **tout ce que l'équipe doit encore faire sur le code** pour coller aux attentes du professeur. Il remplace les listes précédentes (checklist d'audit du 16.11). La documentation, les transcripts IA et le zip final sont traités à part.

**Déjà fait (branche `corrections-finales-29-11`) :**

- **C** : les deux warnings de l'addendum ne sont plus bloquants (pixels en trop ignorés ; si 0 et 1 dépassent leur seuil, le plus grand écart est retenu), avec un message `OCR avertissement : …` sur stderr et le code de retour 0. `perror` précise la cause quand un fichier ne s'ouvre pas. En-têtes de fichiers complets, seuils entiers, chemin limité à 260 caractères (Ed #26), chemin de sortie simplifié, `CellValue.txt` vidé aussi après un mauvais nombre d'arguments. Compilé sans aucun warning ; les 50 cas du kit de test sont à jour.
- **MATLAB** : en-tête de `SolveBinairo.m` complété (auteurs, versions), blocs « Auteurs » répétés supprimés, commentaire sur `printGrid`. Seuls des commentaires ont changé.
- **Kit de test** : `temp/Tests/TestOCR.bat` (50 cas, dont `Cell_01_rect.bin`), `attendu_ocr.txt` et le README mis à jour. Le tableau des erreurs C du brouillon de documentation est aligné sur le nouveau comportement.

**Ordre de travail :**

1. §0 Préparer (récupérer la branche, relever les versions de la VM).
2. §1 C sur la VM, §2 MATLAB sur la VM.
3. §3 LabVIEW, étapes L1 à L12. **L5 est obligatoire avec le nouveau C**, sinon un simple avertissement arrête LabVIEW.
4. L13 (conversion de version) **en dernier**.
5. §4 Assemblage du dossier, puis §5 Tests finaux sur la VM.

Règle pour tous les textes tapés dans LabVIEW (messages, descriptions, étiquettes) : **pas d'accents**. Un « é » tapé sur Mac s'affiche « Ã© » sous Windows (c'est déjà le cas de deux messages actuels).

---

## 0. Préparer

1. Récupérer la branche `corrections-finales-29-11` (ou la fusionner dans `main`) : elle contient les nouveaux `c/*.c`, `c/*.h`, `matlab/SolveBinairo.m` et `temp/Tests`.
2. Sur la VM, noter (pour la documentation) :
   - LabVIEW : `Help > About LabVIEW` → version exacte (normalement **2025 Q3**).
   - Windows : `Win+R`, `winver`.
   - Visual Studio : `Help > About Microsoft Visual Studio`.
   - MATLAB : taper `version` dans la Command Window.
   - Dans `cmd` : `where matlab`. S'il trouve MATLAB, le champ « Executable MATLAB » du VI peut rester vide.
3. **Si la VM a LabVIEW 2025** : nos VIs sont enregistrés en **LabVIEW 2026** et ne s'ouvriront pas sur la VM. Faites les étapes L1 à L12 sur le Mac (LabVIEW 2026), puis L13. Ensuite, ne travaillez plus que sur la copie convertie (une seule version « maître »).
   **Si la VM a LabVIEW 2026** : travaillez directement sur la VM et sautez L13.

---

## 1. C — sur la VM

### C8. Projet Visual Studio et `OCR.exe` en Release

1. Créer un dossier `OCR` et y copier les cinq fichiers de `c/` : `main.c`, `reconnaissance.c`, `reconnaissance.h`, `parametres_ocr.h`, `FontRasterized_0_1.h`.
2. Visual Studio : `File > New > Project` → **Empty Project** (C++). Nom : `OCR`. Emplacement : le dossier parent de `OCR`. Cocher « Place solution and project in the same directory ».
3. Dans Solution Explorer : clic droit `Source Files > Add > Existing Item…` → `main.c`, `reconnaissance.c`. Clic droit `Header Files > Add > Existing Item…` → les trois `.h`.
4. Barre d'outils : **Release** et **x64**.
5. `Project > Properties` (Configuration : Release, Platform : x64) :
   - `C/C++ > General > Warning Level` : **Level4 (/W4)**.
   - `C/C++ > Advanced > Compile As` : **Compile as C Code (/TC)**.
   - `Linker > System > SubSystem` : **Console**.
6. `Build > Build Solution`. Attendu : **0 erreur, 0 warning**. Si un warning apparaît, envoyez-moi la ligne exacte.
7. L'exécutable est dans `x64\Release\OCR.exe`. Contrôle rapide dans `cmd`, dans un dossier contenant `OCR.exe` et `Cell0.bin` de Moodle :
   ```text
   OCR.exe Cell0.bin 88 90 90
   type CellValue.txt
   ```
   Attendu : `d:'0', 97.167969%`.
8. À garder pour le rendu : `OCR.sln`, `OCR.vcxproj`, `OCR.vcxproj.filters`, les cinq sources, `OCR.exe`. À ne **pas** garder : `x64\`, `.vs\`.

### C9. Kit de test automatique

1. Copier dans `temp\Tests\cellules` les **neuf** fichiers Moodle : `Cell0.bin`, `Cell1.bin`, `CellEmpty.bin`, `Cell0_rect.bin`, `Cell1_rect.bin`, `CellEmpty_rect.bin`, `Cell_01_rect.bin`, `BadCell_1.bin`, `Bad_Cell0_morepx.bin`.
2. Copier `OCR.exe` (Release) dans `temp\Tests`.
3. Double-cliquer sur `TestOCR.bat` (ou le lancer dans `cmd`).
4. Attendu : `RESULTAT : tous les cas sont identiques a attendu_ocr.txt`. Le cas `z1000` prend quelques secondes.
5. Si une ligne diffère : envoyez-moi `resultats_vm.txt`.

---

## 2. MATLAB — sur la VM

### M5. Tester les fonctions

1. Copier dans un même dossier les sept fichiers de `matlab/` et `temp/Tests/TestBinairo.m`.
2. Dans MATLAB, faire de ce dossier le Current Folder, puis taper `TestBinairo`.
3. Attendu : uniquement des lignes `PASS`, puis `Nombre d'echecs : 0`.
4. Ouvrir `Test_6x6.pdf` à côté de `Binairo_6x6.pdf` (Moodle) : mêmes chiffres ; indices noirs gras, ajouts bleus gras ; nom du fichier en haut à gauche, date et heure en haut à droite. `Test_4x4_Bad.pdf` : les quatre `0` et `== Error ==` rouge au centre. Supprimer ensuite les PDF de test.

### M6. Décision à prendre : « Solve with Matlab » décoché

Comportement actuel : MATLAB est quand même lancé et produit un PDF de la grille **reconnue, non résolue** (seulement les chiffres d'origine). C'est défendable (la donnée, slide 26, dit que le script dépend de l'option). **Recommandation : garder ce comportement** et l'écrire tel quel dans la documentation.

---

## 3. LabVIEW

Après **chaque** VI modifié : la flèche Run doit être entière (pas cassée), puis `Ctrl+S`. Après chaque étape, ouvrez aussi `BinairoSolver.vi` pour vérifier que sa flèche est entière.

### L1. Supprimer « Lanceur fourni » (oubli de l'audit du 16.11)

Pourquoi : c'est un interrupteur sur la face avant principale qui ne fait qu'une erreur (7009). Le professeur va le tester.

1. Ouvrir **LancerMatlab.vi**, diagramme (`Ctrl+E`).
2. Trouver la Case Structure dont le sélecteur est relié à la commande `LanceurFourni`. Afficher sa case **False** (flèches du sélecteur).
3. Clic droit sur le **bord** de cette Case Structure → **Remove Case Structure**. LabVIEW garde le contenu de la case affichée (False = le mode direct) et supprime la case True (erreur 7009).
4. Sélectionner le terminal `LanceurFourni` sur le diagramme → `Suppr`. La commande disparaît aussi de la face avant et du connecteur.
5. `Ctrl+B` (supprimer les fils cassés). Si des sorties (Diagnostic, error out) ne sont plus reliées, les recâbler depuis le contenu gardé.
6. Flèche entière, `Ctrl+S`.
7. Ouvrir **BinairoSolver.vi**. Le fil de la commande `Lanceur Fourni` est maintenant cassé : supprimer le terminal `Lanceur Fourni` sur le diagramme, puis `Ctrl+B`. Flèche entière, `Ctrl+S`.

### L2. Corriger les étiquettes des seuils et des options

**Seuils (`SeuilsOCR.ctl`).** Les noms actuels des éléments sont littéralement `vide⏎⏎vide⏎vide⏎` et `zero⏎` (avec des retours à la ligne).

1. Ouvrir **SeuilsOCR.ctl** depuis le projet.
2. Double-cliquer sur l'étiquette du premier élément, `Ctrl+A`, taper `vide`, cliquer à l'extérieur. Pareil pour le deuxième : `zero`. Le troisième, `un`, est correct.
3. Si un élément affiche aussi une caption (`Visible Items > Caption`), mettre la même chose ou la masquer.
4. Vérifier que les valeurs restent 88 / 90 / 90.
5. `File > Apply Changes`, puis `Ctrl+S`.
6. Ouvrir **CommandeOCR.vi** : le `Unbundle By Name` doit montrer `vide`, `zero`, `un`. S'il est cassé, cliquer sur chaque ligne du nœud et choisir le bon nom (dans l'ordre vide, zero, un). Flèche entière, `Ctrl+S`.

**Options sur la face avant de BinairoSolver.vi** (noms du professeur : « Solve with Matlab », « Open pdf ») :

7. Clic droit sur le booléen `resoudre` dans le cluster Options → `Visible Items > Caption`. Taper `Solve with Matlab`. Puis `Visible Items > Label` pour masquer `resoudre`.
8. Même chose pour `afficherPDF` : caption `Open pdf`.
9. Ne pas renommer les étiquettes dans `OptionsBinairo.ctl` (elles servent au `Unbundle By Name` de GenererScript).

### L3. Message accentué d'EtendueNoire

Dans **EtendueNoire.vi**, la constante `Aucun pixel noir sur ce qui est examiné` s'affichera `examinÃ©` sous Windows. La retaper sans accent (texte exact au tableau de L6). L'autre message accentué (dans LancerMatlab) a disparu avec L1.

### L4. Vérifier qu'OCR.exe existe avant de traiter les cases

Pourquoi : le professeur renomme l'exécutable pour voir le message. Aujourd'hui, l'erreur ne sort qu'au moment d'appeler OCR pour la case 0,0.

1. **CommandeOCR.vi** : remplacer la constante `Ocr.exe` par `OCR.exe` (nom de la donnée). `Ctrl+S`.
2. **BinairoSolver.vi**, diagramme, dans la Case `No Error` qui contient les boucles : repérer les deux `SupprimerResultat.vi` (ancien `solve.m`, puis ancien PDF). La sortie `error out` du **second** va aujourd'hui au shift register d'erreur de la boucle des lignes.
3. Supprimer ce fil (entre `SupprimerResultat` du PDF et la boucle).
4. Poser :
   - un **Build Path** : base path = le fil **Dossier** (déjà utilisé pour `solve.m`), name = constante `OCR.exe` ;
   - un **Check if File or Folder Exists.vi** (le même nœud que dans SupprimerResultat.vi ; `Ctrl+Espace`, taper son nom) : path = sortie du Build Path ; error in = error out du `SupprimerResultat` du PDF ;
   - un **Not** sur la sortie `file or folder exists?` ;
   - un **ErreurSi.vi** : Condition = sortie du Not ; Code = constante I32 **-7011** ; Message = `OCR.exe introuvable dans le dossier de BinairoSolver.vi.` ; error in = error out du Check if File or Folder Exists.
5. Relier `error out` d'ErreurSi au shift register d'erreur de la boucle des lignes (là où allait le fil supprimé).
6. Flèche entière, `Ctrl+S`.
7. Test : renommer `OCR.exe` en `OCR_.exe`, lancer avec `Binairo_6x6.png` → error out = **-7011** et le message ci-dessus, MATLAB pas lancé. Remettre le nom `OCR.exe`.

### L5. LireCase : seule une erreur de code de retour arrête le programme (**obligatoire avec le nouveau C**)

Aujourd'hui, LireCase déclare une erreur si le code de retour d'OCR est non nul **ou** si stderr n'est pas vide. Avec le nouveau C, un avertissement (code 0) écrit sur stderr arrêterait tout.

1. Ouvrir **LireCase.vi**, diagramme. Repérer l'`ErreurSi.vi` dont le Code est **7006**. Son entrée Condition vient d'un **Or** qui reçoit :
   - un `Not Equal?` (return code de System Exec ≠ 0) ;
   - un comparateur qui reçoit `String Length` (standard error de System Exec) et la constante 0.
2. Supprimer le **Or**, le comparateur et le **String Length** (pas le fil `standard error` qui va au `Format Into String` : il reste pour Diagnostic).
3. Relier la sortie du `Not Equal?` directement à **Condition** de l'ErreurSi.
4. `Ctrl+B`, flèche entière, `Ctrl+S`.
5. Les avertissements d'OCR restent visibles dans l'indicateur **Diagnostic** de BinairoSolver (la ligne « stderr : … » de chaque case).

### L6. Codes d'erreur négatifs, un par erreur, et messages corrigés

Pourquoi : le cours (LV2, slide 29) dit « code < 0 : erreur, code > 0 : warning », l'exemple de documentation utilise `-222`, et plusieurs erreurs différentes partagent aujourd'hui le même code.

Pour chaque ligne : ouvrir le VI, trouver l'`ErreurSi.vi` qui porte l'ancien message, remplacer la constante **Code** et la constante **Message** (texte exact, sans accents). Les constantes Code restent des **I32**.

| VI | Message actuel | Code actuel | Nouveau code | Nouveau message |
|---|---|---|---|---|
| LireImage | Dimensions PNG invalides. | 6101 | **-6101** | `Dimensions du PNG invalides (32 a 4096 pixels).` |
| ComputeRowsCols | Dimensions d'image hors de 32 a 4096 pixels. | 6101 | **-6102** | `Dimensions d'image hors de 32 a 4096 pixels.` |
| ComputeRowsCols | Les lignes d'analyse a bord+10 sont hors de la grille. | 6102 | **-6103** | `Lignes d'analyse (bord + 10 pixels) hors de l'image.` |
| EtendueNoire | Aucun pixel noir sur ce qui est examiné | 6102 | **-6104** | `Aucun pixel noir sur la ligne examinee.` |
| ComputeRowsCols | La grille doit avoir au moins deux lignes… | 6103 | **-6105** | `Pas un Binairo : il faut autant de lignes que de colonnes, en nombre pair.` |
| ComputeRowsCols | trait ou rectangle invalide ; dim de 50 a 1000 | 6104 | **-6106** | `Grille irreguliere : une case mesure moins de 50 ou plus de 1000 pixels.` |
| ComputeCellRect | trait ou rectangle invalide ; dim de 50 a 1000 | 6104 | **-6107** | `Rectangle de case invalide : trait de moins de 1 pixel ou case hors de 50 a 1000 pixels.` |
| ComputeCellRect | indice case ou taille de tableau invalide | 6104 | **-6108** | `Indice de case hors de la grille.` |
| SupprimerResultat | Le chemin du resultat est un dossier. | 7002 | **-7002** | (inchangé) |
| EcrireCellule | cellule hors 50-1000 | 7003 | **-7003** | `Case hors de 50 a 1000 pixels : Cell.bin non ecrit.` |
| CommandeOCR | trois seuils entierde 1  a 99 | 7004 | **-7004** | `Les trois seuils doivent etre des entiers de 1 a 99.` |
| AnalyserResultatOCR | symbole OCR invalide | 7005 | **-7005** | `CellValue.txt : symbole autre que 0, 1 ou -1.` |
| LireCase | (message construit : Cellule ligne … code OCR …) | 7006 | **-7006** | (ne pas toucher au Format Into String) |
| VerifierPDF | PDF absent, vide ou remplace par un dossier. | 7007 | **-7007** | (inchangé) |
| LancerMatlab | (message construit : MATLAB code …) | 7008 | **-7008** | (ne pas toucher au Format Into String) |
| LancerMatlab | Choisir le fichier matlab.exe sans guillemet ni caractere de controle | 7008 | **-7009** | `Executable MATLAB : choisir le fichier matlab.exe (sans guillemet ni caractere de controle).` |
| BinairoSolver | Choisir un fichier PNG sans caractere de controle. | 7010 | **-7010** | `Choisir un fichier .png (chemin vide ou avec un caractere interdit).` |
| BinairoSolver | (nouvelle erreur de L4) | — | **-7011** | `OCR.exe introuvable dans le dossier de BinairoSolver.vi.` |
| AnalyserResultatOCR | ligne OCR trop courte ( < 2 ) | 7005 | **-7012** | `CellValue.txt : ligne trop courte.` |
| AnalyserResultatOCR | manque \n | 7005 | **-7013** | `CellValue.txt : fin de ligne manquante.` |
| AnalyserResultatOCR | string format ou le scor OCR pas bon | 7005 | **-7014** | `CellValue.txt : format ou pourcentage invalide.` |
| LancerMatlab | dossier exec vide OU contenant un guillemet OU un caractere de controle | 7008 | **-7015** | `Dossier d'execution vide ou contenant un guillemet ou un caractere de controle.` |

Recopiez ce tableau tel quel dans la documentation (section « Gestion des erreurs en LabVIEW »), en ajoutant le comportement observé sur la VM.

### L7. Fautes et espaces dans les étiquettes

Ne touchez qu'aux étiquettes ci-dessous. Elles ne sont pas des éléments de cluster, donc rien ne se casse. Double-clic sur l'étiquette, `Ctrl+A`, retaper.

| VI | Étiquette actuelle | Nouvelle étiquette |
|---|---|---|
| CommandeOCR | `COmmande` (indicateur) | `Commande` |
| CommandeOCR | `verif si dnas interval` (×3) | `verif. dans [1..99]` |
| CommandeOCR | `verif si entier ` (×3) | `verif. entier` |
| CommandeOCR | `erreur si not= true` | `erreur si un seuil est invalide` |
| LireCase | `seuils oCR` (commande) | `Seuils` |
| LireCase | `Diagnostic ` / `Dossier ` | `Diagnostic` / `Dossier` |
| ComputeCellRect | `epeseur des traits` | `epaisseur des traits` |
| ComputeCellRect | `trait doit mesurer au moins 1p` | `un trait doit mesurer au moins 1 pixel` |
| ComputeCellRect | `Error in ` / `Error out` | `error in` / `error out` |
| EtendueNoire | `erreurSI` | `erreur si aucun pixel noir` |
| LireImage | `Hauteur ` / `hauteur ` | `Hauteur` / `hauteur` |
| EcrireCellule | `hauteur ` | `hauteur` |
| AnalyserResultatOCR | `longueur -⏎` | `longueur - 1` |

### L8. Documentation de chaque VI (demandé au cours LV1 et dans MySecondVI)

Pour **chacun des 20 VIs** : `File > VI Properties > Documentation`, coller le texte ci-dessous dans **VI description**, `OK`, `Ctrl+S`. Les textes sont sans accents exprès. Le texte apparaît ensuite dans l'aide contextuelle (`Ctrl+H`).

Ajouter à la fin de **chaque** description la ligne :
`Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical (ME-213, 2026).`

| VI | VI description |
|---|---|
| BinairoSolver | Programme principal du projet Binairo 2026. Lit le PNG choisi, detecte la grille, decoupe chaque case et l'envoie a OCR.exe (Cell.bin -> CellValue.txt), construit la matrice 0/1/NaN, ecrit solve.m, lance MATLAB et verifie le PDF Binairo_XXX.pdf. Tous les fichiers (VIs, OCR.exe, fonctions .m, fichiers generes) sont dans le dossier de ce VI : aucun chemin absolu. Options : Solve with Matlab, Open pdf. Seuils par defaut 88/90/90. Toute erreur s'affiche dans error out et dans Diagnostic. |
| LireImage | Lit le fichier PNG (Read PNG File), verifie ses dimensions (32 a 4096 pixels) et le convertit en image noir et blanc 1 bit. Sorties : Bitmap (TRUE = noir), Image pour l'affichage, Largeur, Hauteur. Un fichier qui n'est pas un vrai PNG (ex. BadBinairo.png) renvoie l'erreur de Read PNG File. Erreur -6101 : dimensions invalides. |
| ComputeRowsCols | Compte les traits noirs sur une ligne et une colonne d'analyse placees 10 pixels apres le bord noir, en deduit le nombre de lignes et de colonnes (traits - 1) et la position de chaque trait (DebutX, finX, DebutY, finY). Erreurs : -6102 image hors 32..4096, -6103 lignes d'analyse hors de l'image, -6105 lignes differentes des colonnes ou nombre impair, -6106 case hors 50..1000 pixels. |
| EtendueNoire | Renvoie l'indice du premier et du dernier pixel noir d'un vecteur de pixels. Erreur -6104 si le vecteur ne contient aucun pixel noir. |
| IntervallesNoirs | Renvoie le debut et la fin de chaque suite de pixels noirs (chaque trait) d'un vecteur de pixels, y compris un trait colle au bord de l'image. |
| ComputeCellRect | Calcule le rectangle (gauche, haut, droite, bas) de la case ligne/colonne, juste a l'interieur des traits, a partir des positions des traits. Droite et bas sont exclus. Erreurs : -6107 trait de moins de 1 pixel ou case hors 50..1000 pixels, -6108 indice de case hors de la grille. |
| LireCase | Traite une case : decoupe son rectangle, supprime l'ancien CellValue.txt, ecrit Cell.bin, lance OCR.exe avec les trois seuils, verifie son code de retour, lit CellValue.txt et renvoie 0, 1 ou NaN pour MATLAB. Erreur -7006 si OCR.exe renvoie un code non nul ; stdout et stderr d'OCR sont recopies dans Diagnostic. |
| EcrireCellule | Ecrit Cell.bin au format attendu par OCR.exe : hauteur puis largeur (entiers 32 bits non signes, little-endian), puis un octet par pixel (0 blanc, 1 noir), ligne par ligne. Erreur -7003 si la case ne mesure pas entre 50 et 1000 pixels. |
| CommandeOCR | Construit la ligne de commande "<dossier>\OCR.exe" "<dossier>\Cell.bin" vide zero un, ou dossier est le dossier du VI principal. Erreur -7004 si un seuil n'est pas un entier de 1 a 99. |
| AnalyserResultatOCR | Verifie la ligne lue dans CellValue.txt (format d:'<symbole>', <pourcentage>%, fin de ligne LF ou CRLF, point decimal) et la traduit en 0, 1 ou NaN pour la matrice MATLAB. Erreurs -7005, -7012, -7013, -7014 si le texte ne respecte pas ce format. |
| GenererScript | Ecrit solve.m dans le dossier du VI : matrice B (0, 1, NaN), nom du PNG, appel de SolveBinairo selon l'option Solve with Matlab, appel de DisplayBinairo pour le PDF, ouverture du PDF selon l'option Open pdf. |
| LancerMatlab | Lance MATLAB en mode batch, matlab -wait -sd "<dossier>" -batch "run('solve.m')" (ou le matlab.exe choisi dans Executable MATLAB), et attend la fin. Erreurs : -7008 si MATLAB renvoie un code non nul (stdout et stderr dans Diagnostic), -7009 matlab.exe invalide, -7015 dossier invalide. |
| VerifierPDF | Verifie qu'apres MATLAB le PDF attendu existe et n'est pas vide. Erreur -7007 sinon. |
| SupprimerResultat | Supprime un ancien fichier genere (CellValue.txt, solve.m ou PDF) avant de le recreer. Un fichier absent n'est pas une erreur ; un dossier n'est jamais supprime (erreur -7002). |
| ErreurSi | Cree une erreur (status TRUE, Code, Message) quand Condition est TRUE et qu'aucune erreur n'arrive en entree ; sinon transmet error in sans le modifier. |
| LireTexte | Lit tout un fichier texte puis le ferme, meme si la lecture echoue. Les erreurs de fichier sont transmises. |
| EcrireTexte | Cree ou remplace un fichier texte avec la chaine recue, puis le ferme. Les erreurs de fichier sont transmises. |
| TexteCheminValide | Renvoie FALSE si le texte est vide ou contient un guillemet, un retour a la ligne ou un caractere nul (chemin inutilisable dans une ligne de commande). |
| TestComputeRowsCols | VI de test, pas appele par le programme principal : lit un PNG, calcule la grille et traite une case pour verifier ComputeRowsCols et LireCase. |
| TestGeometrie | VI de test, pas appele par le programme principal : verifie ComputeRowsCols sur des bitmaps construits sans fichier. |

Optionnel : faire de même pour les quatre `.ctl` (une phrase chacun).

### L9. Commentaires sur les diagrammes (« Mettez des commentaires dans le code … LabVIEW »)

Un commentaire = une étiquette libre : double-clic dans une zone vide du diagramme, taper le texte, cliquer à l'extérieur. Pas d'accents.

**BinairoSolver.vi** (aujourd'hui aucun commentaire) — placer chaque texte près de l'étape concernée :

1. En haut à gauche : `Projet Binairo 2026 - ME-213. Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical. Tous les chemins sont construits a partir du dossier de ce VI (aucun chemin absolu).`
2. Près de Current VI's Path : `Dossier d'execution = dossier de BinairoSolver.vi (OCR.exe, fonctions .m et fichiers generes y sont tous).`
3. Près du test de l'extension : `Refuse un chemin vide ou qui ne finit pas par .png.`
4. Près de LireImage et ComputeRowsCols : `Lecture du PNG, conversion noir/blanc, nombre de lignes et de colonnes (pair et egal, sinon erreur -6105).`
5. Près des deux SupprimerResultat : `Supprime l'ancien solve.m et l'ancien PDF : une execution ratee ne laisse jamais un ancien resultat.`
6. Près de la vérification d'OCR.exe (L4) : `Verifie qu'OCR.exe est present avant de traiter les cases (erreur -7011).`
7. Près des boucles : `Pour chaque ligne puis chaque colonne : Cell.bin -> OCR.exe -> CellValue.txt. La matrice et l'erreur passent par des shift registers ; apres une erreur, les cases suivantes ne sont plus traitees.`
8. Près de GenererScript, LancerMatlab, VerifierPDF : `Ecrit solve.m, lance MATLAB (mode batch) puis verifie que le PDF a bien ete cree.`

**Tous les autres VIs** — au minimum deux étiquettes :

- En haut : la première phrase de sa description (L8).
- Dans la case **Error** de la Case Structure de garde : `Erreur en entree : elle est transmise sans rien executer (convention du cours, LV2).`

Ajouter aussi, là où c'est utile :

- **EcrireCellule**, près du Build Array : `En-tete : hauteur puis largeur, U32 little-endian (Ed #29, #30).`
- **AnalyserResultatOCR**, près du Scan From String : `%.; impose le point decimal, quel que soit le reglage de Windows.`
- **ComputeCellRect**, près du Bundle : `Case decoupee juste a l'interieur des traits : gauche = finX[c], droite = debutX[c+1], haut = finY[l], bas = debutY[l+1].`
- **LireCase**, près du Not Equal? : `Seul un code de retour non nul est une erreur ; stderr (avertissements d'OCR) va dans Diagnostic.`

### L10. Icônes (« Utilisez l'éditeur d'icônes pour dessiner un icône de votre cru »)

Aujourd'hui, huit sous-VIs ont exactement la même icône et quatre autres en partagent une autre : le diagramme principal est illisible.

Pour chaque VI : double-clic sur l'icône en haut à droite de la face avant → **Icon Editor** → onglet **Icon Text**. Taper le texte ci-dessous (ligne 1 et ligne 2), choisir une couleur de fond par famille, `OK`, `Ctrl+S`.

| VI | Ligne 1 | Ligne 2 | Famille / couleur |
|---|---|---|---|
| BinairoSolver | BINAIRO | MAIN | principal |
| LireImage | LIRE | PNG | image |
| ComputeRowsCols | LIGNES | COLS | image |
| EtendueNoire | ETENDUE | NOIRE | image |
| IntervallesNoirs | TRAITS | | image |
| ComputeCellRect | RECT | CASE | image |
| LireCase | CASE | OCR | OCR |
| EcrireCellule | ECRIRE | Cell.bin | OCR |
| CommandeOCR | CMD | OCR | OCR |
| AnalyserResultatOCR | LIRE | CellValue | OCR |
| GenererScript | ECRIRE | solve.m | MATLAB |
| LancerMatlab | LANCER | MATLAB | MATLAB |
| VerifierPDF | VERIF | PDF | MATLAB |
| SupprimerResultat | SUPPR | FICHIER | fichiers |
| LireTexte | LIRE | TEXTE | fichiers |
| EcrireTexte | ECRIRE | TEXTE | fichiers |
| TexteCheminValide | CHEMIN | VALIDE ? | fichiers |
| ErreurSi | ERREUR | SI | erreurs |
| TestComputeRowsCols | TEST | R/C | tests |
| TestGeometrie | TEST | GEOM | tests |

### L11. Taille de l'image affichée

Sur la face avant de BinairoSolver, agrandir la zone de dessin `Image Originale` (tirer le coin inférieur droit) jusqu'à ce que `Binaro_5x6_Bad.png` (862 × 676 pixels, la plus grande image fournie) s'affiche **sans barre de défilement**. Garder le fond blanc. Réorganiser la face avant pour que tout reste visible sur l'écran de la VM.

### L12. Valeurs par défaut (addendum, slides 11 et 14)

Sur BinairoSolver.vi, face avant :

1. Seuils : vide **88**, zero **90**, un **90**.
2. Solve with Matlab : **TRUE**. Open pdf : **TRUE**.
3. Image PNG : **vide** (pas de chemin : un chemin par défaut serait un chemin absolu).
4. Executable MATLAB : **vide**.
5. Si un indicateur (image, matrice, Diagnostic…) montre d'anciennes données : clic droit → `Data Operations > Reinitialize to Default` (pour un tableau : `Data Operations > Empty Array`). Si un indicateur ne se vide pas, ce n'est pas grave tant que error out est vide.
6. `Edit > Make Current Values Default`, puis `Ctrl+S`.
7. Fermer le VI, le rouvrir, vérifier que ces valeurs sont bien là.

### L13. Convertir pour la VM (seulement si la VM a LabVIEW 2025)

À faire **après** L1 à L12, sur le Mac.

1. Ouvrir `Binairo.lvproj`.
2. Dans la fenêtre du projet : `File > Save for Previous Version…`.
3. Choisir la version relevée au §0 (ex. **2025 Q3**), `Save`, choisir un **nouveau dossier vide** (ex. `Binairo_LV2025`).
4. Copier ce dossier sur la VM, ouvrir le projet, ouvrir chaque VI : aucune flèche cassée, aucune fenêtre « fichier manquant ».
5. À partir de maintenant, ne modifier **que** cette copie (sur la VM).

### L14. Optionnel : `solve.m` sans `if true` / `if false`

Aujourd'hui le script généré contient `if true … else … end`. Il est plus propre de n'écrire que les lignes utiles. Dans **GenererScript.vi** :

1. Remplacer la constante de format du `Format Into String` (Normal Display, vrais retours à la ligne, **garder les deux barres** `\\n`) par :
   ```text
   %% Projet Binairo - ME-213
   %% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
   B = [
   %s];
   fichierSource = '%s';
   disp(B);
   %s
   DisplayBinairo(B, S, fichierSource, ok);
   %s
   if ok
       fprintf('Binairo traite.\\n');
   else
       fprintf('Grille contradictoire ou sans solution.\\n');
   end
   ```
2. Dans les deux `Select` qui produisent aujourd'hui `true` / `false`, remplacer les constantes :
   - Select de `resoudre` : True = `[S, ok] = SolveBinairo(B);`. False = `S = B;` puis Entrée puis `ok = GrilleBinairoValide(B);` (deux lignes ; cliquer à l'extérieur pour finir).
   - Select de `afficherPDF` : True = `uiopen(CheminPdfBinairo(fichierSource), 1);`. False = chaîne vide.
3. Contrôle : lancer le programme et ouvrir `solve.m` dans un éditeur de texte. Il ne doit contenir aucun `if true` ni `if false`.

---

## 4. Assembler le dossier d'exécution (pour les tests et pour le rendu)

Le VI construit tous ses chemins à partir de **son propre dossier**, et MATLAB démarre dans ce dossier (`-sd`). Tout doit donc être **côte à côte, dans un seul dossier**. Pas de sous-dossiers `c/`, `matlab/`, `labview/` pour l'exécution.

```text
Pedelaborde_MugnierDeAlmeida_Pical\
  BinairoSolver.vi            (+ les 19 autres VIs, les 4 .ctl, Binairo.lvproj)
  OCR.exe                     (Release x64, celui de C8)
  CheminPdfBinairo.m  CreerFigureBinairo.m  DispBinairo.m  DisplayBinairo.m
  FormatGrilleValide.m  GrilleBinairoValide.m  SolveBinairo.m
  OCR\                        (OCR.sln, OCR.vcxproj, OCR.vcxproj.filters, 5 sources C)
```

Ne mettre ni les PNG du cours, ni `temp/`, ni `.git`, `.vs`, `x64`. La documentation, les résultats par image et les transcripts IA s'ajoutent à part.

---

## 5. Tests finaux sur la VM (dans le dossier du §4)

Lancer `BinairoSolver.vi` une fois par ligne (flèche Run, sans rien toucher pendant l'exécution). Les matrices attendues ont été calculées avec notre algorithme de découpe et le vrai OCR.

| # | Entrée / manipulation | Résultat attendu |
|---|---|---|
| T1 | `Binairo_6x6.png`, options TRUE/TRUE | Matrice ci-dessous ; `Binairo_6x6.pdf` résolu, même solution que Moodle, s'ouvre ; error out vide |
| T2 | `Binairo_6x6_rect.v2.png` | Taille grille **6** (point fragile : traits gris fins), même matrice que T1, PDF résolu |
| T3 | `Binairo_8x8.png` | Matrice 8×8 ci-dessous ; PDF résolu, même solution que `Binairo_8x8.pdf` de Moodle |
| T4 | `Binairo_8x8b.png` (ajouté le 25.11, jamais testé) | Même matrice que T3, PDF résolu |
| T5 | `Binairo_4x4_Bad.png` | PDF avec les quatre `0` et `== Error ==` ; error out vide (c'est un résultat correct) |
| T6 | `Binaro_5x6_Bad.png` | error out **-6105**, MATLAB pas lancé, pas de PDF |
| T7 | `BadBinairo.png` (fichier Word renommé) | Erreur de Read PNG File dans error out, MATLAB pas lancé |
| T8 | Renommer `OCR.exe` en `OCR_.exe` | error out **-7011**, aucune case traitée ; remettre le nom ensuite |
| T9 | Executable MATLAB = un fichier `matlab.exe` qui n'existe pas | error out **-7008** ou **-7009**, message clair ; remettre le champ vide |
| T10 | Renommer `DisplayBinairo.m` en `DisplayBinairo_.m` | error out **-7008**, message de MATLAB dans Diagnostic ; remettre le nom |
| T11 | Seuil vide = 0 | error out **-7004**, OCR pas lancé ; remettre 88 |
| T12 | Options TRUE/FALSE, FALSE/TRUE, FALSE/FALSE | Comportement de M6 : PDF résolu non ouvert ; PDF non résolu ouvert ; PDF non résolu non ouvert |
| T13 | Copier le dossier dans un chemin **avec un espace**, relancer T1 | Identique à T1 |
| T14 | Relancer T1 avec le PDF **encore ouvert** | Fonctionne, ou erreur claire (fichier verrouillé). Dans ce cas, l'écrire dans la documentation (« fermer le PDF avant de relancer ») |
| T15 | Fermer LabVIEW, rouvrir BinairoSolver.vi | Valeurs par défaut de L12, aucune flèche cassée |

Matrice attendue pour T1 et T2 (`Matrice reconnue`) :

```text
NaN 0 NaN NaN NaN NaN;
NaN NaN 0 NaN 0 NaN;
NaN NaN NaN NaN 1 0;
1 1 NaN NaN NaN NaN;
NaN 0 NaN 0 NaN NaN;
NaN NaN NaN NaN 0 NaN;
```

Matrice attendue pour T3 et T4 :

```text
NaN 0 0 NaN NaN NaN NaN 0;
NaN NaN NaN NaN NaN NaN NaN NaN;
1 NaN 1 NaN 0 NaN NaN NaN;
NaN NaN NaN NaN NaN NaN NaN 0;
1 NaN NaN NaN 1 NaN NaN NaN;
NaN NaN NaN NaN 1 NaN 1 NaN;
NaN NaN 0 NaN NaN NaN NaN NaN;
NaN 0 NaN NaN NaN NaN 0 0;
```

Après chacun des tests T1 à T5 : copier `Cell.bin`, `CellValue.txt`, `solve.m` et le PDF dans `Resultats\<nom de l'image>\` (fichiers demandés dans le zip), avant de lancer l'image suivante.

**Si un test échoue** : faire une capture de la face avant (error out et Diagnostic visibles) et de la ligne du tableau, puis me l'envoyer.

---

## 6. Ce que Claude vérifiera après votre push

Poussez les VIs modifiés (version convertie si L13), puis demandez-moi la vérification. Je contrôlerai sans LabVIEW, en décodant les fichiers :

- version d'enregistrement des VIs ;
- disparition de `Lanceur fourni` ;
- présence d'une description dans les 20 VIs ;
- étiquettes de `SeuilsOCR.ctl` ;
- aucun texte accentué ;
- les 22 codes et messages du tableau L6 ;
- condition d'erreur de LireCase (L5) ;
- vérification d'OCR.exe (L4) ;
- icônes toutes différentes ;
- valeurs par défaut 88/90/90.
