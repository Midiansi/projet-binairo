/*
 * main.c
 * Projet Binairo 2026 - ME-213 - programme OCR
 * Reconnait le symbole d'une case du Binairo et l'ecrit dans CellValue.txt.
 *
 * Utilisation : OCR <chemin de Cell.bin> <seuil vide> <seuil 0> <seuil 1>
 *   exemple   : OCR "C:\Binairo\Cell.bin" 88 90 90
 *   Le chemin peut etre entre apostrophes. Les seuils sont des entiers de 1 a 99.
 *
 * Resultat : CellValue.txt, dans le dossier courant, contient une ligne
 *   d:'<symbole>', <pourcentage>%      (symbole 0, 1, ou -1 pour une case vide)
 * Erreur : message sur stderr, code de retour non nul (voir reconnaissance.h)
 *   et CellValue.txt vide, pour ne jamais relire un ancien resultat.
 * Avertissement (pixels en trop, 0 et 1 reconnus) : message sur stderr,
 *   le resultat est ecrit et le code de retour vaut 0.
 *
 * Dependances : reconnaissance.h, reconnaissance.c
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
 * Version : 29.11.2026
 * Revisions :
 *   14.09.2026  version initiale
 *   24.09.2026  chemin entre apostrophes
 *   29.11.2026  version simplifiee
 */
#define _CRT_SECURE_NO_WARNINGS   /* Visual Studio : autoriser fopen */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reconnaissance.h"

/* Mettre 1 pour afficher les modeles et la case dans la console (debogage) */
#define AFFICHER_DEBUG 0

/*
 * EnleverApostrophes
 * Retire les apostrophes (ou guillemets) autour du chemin : sous Windows,
 * cmd laisse les apostrophes dans 'C:\Binairo\Cell.bin'.
 */
char *EnleverApostrophes(char *texte)
{
    int longueur = (int)strlen(texte);
    if (longueur >= 2 && (texte[0] == '\'' || texte[0] == '"') && texte[longueur - 1] == texte[0]) {
        texte[longueur - 1] = '\0';
        return texte + 1;
    }
    return texte;
}

/*
 * SeuilValide
 * Retourne 1 si le texte est un entier de 1 a 99 ecrit uniquement avec des
 * chiffres, sinon 0. Refuse par exemple "88.5", "-5", "90abc" ou "100".
 */
int SeuilValide(const char *texte)
{
    int i;
    int longueur = (int)strlen(texte);

    if (longueur < 1 || longueur > 2) {
        return 0;               /* de 1 a 99 : un ou deux chiffres */
    }
    for (i = 0; i < longueur; i++) {
        if (texte[i] < '0' || texte[i] > '9') {
            return 0;
        }
    }
    return atoi(texte) >= 1;    /* refuse "0" et "00" */
}

int main(int argc, char *argv[])
{
    unsigned char *cell = NULL;
    int largeur = 0, hauteur = 0;
    int seuilVide, seuilZero, seuilUn;
    int symbole = 0;
    double pourcentage = 0.0;
    FILE *sortie;
    int err = kErr_NoErr;

    /* 1. Arguments : chemin de Cell.bin et trois seuils entiers de 1 a 99 */
    if (argc != 5) {
        fprintf(stderr, "OCR : utilisation : OCR <chemin de Cell.bin> <seuil vide> <seuil 0> <seuil 1>\n");
        err = kErr_Arguments;
        goto fin;
    }
    if (!SeuilValide(argv[2]) || !SeuilValide(argv[3]) || !SeuilValide(argv[4])) {
        fprintf(stderr, "OCR : les seuils doivent etre des entiers de 1 a 99\n");
        err = kErr_Arguments;
        goto fin;
    }
    seuilVide = atoi(argv[2]);
    seuilZero = atoi(argv[3]);
    seuilUn = atoi(argv[4]);

    /* 2. Lecture de la case */
    err = LireCellule(EnleverApostrophes(argv[1]), &cell, &largeur, &hauteur);
    if (err != kErr_NoErr) {
        goto fin;
    }
#if AFFICHER_DEBUG
    PrintDigit(0);
    PrintDigit(1);
    PrintCell(cell, largeur, hauteur);
#endif

    /* 3. Reconnaissance : 0, 1, puis case vide */
    err = ReconnaitreSymbole(cell, largeur, hauteur, seuilVide, seuilZero, seuilUn,
                             &symbole, &pourcentage);
    if (err != kErr_NoErr) {
        goto fin;
    }

    /* 4. Ecriture du resultat */
    sortie = fopen("CellValue.txt", "w");
    if (sortie == NULL) {
        perror("OCR : ecriture de CellValue.txt");
        err = kErr_Ecriture;
        goto fin;
    }
    fprintf(sortie, "d:'%d', %f%%\n", symbole, pourcentage);
    if (fclose(sortie) != 0) {
        perror("OCR : ecriture de CellValue.txt");
        err = kErr_Ecriture;
    }

fin:
    free(cell);
    if (err != kErr_NoErr) {
        /* Vider CellValue.txt : un ancien resultat ne doit pas etre relu */
        sortie = fopen("CellValue.txt", "w");
        if (sortie != NULL) {
            fclose(sortie);
        }
    }
    return err;
}
