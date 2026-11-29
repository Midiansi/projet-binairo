/*
 * reconnaissance.c
 * Projet Binairo 2026 - ME-213 - programme OCR
 * Lecture de Cell.bin et reconnaissance du symbole d'une case : 0, 1 ou case vide.
 *
 * Algorithme : le modele 32 x 32 de chaque chiffre est deplace d'un pixel a la fois
 * sur toute la case. A chaque position, on compte les pixels identiques (noirs et
 * blancs). Le meilleur compte, en pourcentage, est le score du chiffre.
 * Un chiffre est retenu si son score est >= a son seuil ; si 0 et 1 le sont tous
 * les deux, on garde celui qui depasse le plus son seuil. Sinon, la case est vide
 * si son pourcentage de pixels blancs est > au seuil vide.
 *
 * Dependances : reconnaissance.h, FontRasterized_0_1.h (fourni)
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
 * Version : 29.11.2026
 * Revisions :
 *   15.09.2026  version initiale
 *   30.10.2026  hauteur lue avant la largeur, chiffres testes avant la case vide
 *   29.11.2026  version simplifiee, avertissements non bloquants
 */
#define _CRT_SECURE_NO_WARNINGS   /* Visual Studio : autoriser fopen */

#include <stdio.h>
#include <stdlib.h>
#include "reconnaissance.h"
#include "FontRasterized_0_1.h"

/*
 * GetDigitBitmapBit
 * Retourne le pixel (l, c) du modele du chiffre digit : 1 = noir, 0 = blanc.
 * Chaque ligne du modele est un entier de 32 bits ; le pixel de gauche est le bit 31.
 */
unsigned char GetDigitBitmapBit(short_t digit, int l, int c)
{
    uint32_t ligne = (uint32_t)DigitBitmap[digit][l];   /* non signe : decalage sur */
    return (unsigned char)((ligne >> (31 - c)) & 1);
}

/*
 * GetCellBit
 * Retourne le pixel (line, col) de la case, rangee ligne par ligne dans un tableau 1D.
 */
unsigned char GetCellBit(unsigned char *cell, int Width, int line, int col)
{
    return cell[line * Width + col];
}

/*
 * PrintDigit
 * Affiche le modele d'un chiffre ('*' = noir, '.' = blanc). Pour le debogage.
 */
void PrintDigit(short_t digit)
{
    int l, c;
    for (l = 0; l < DigitBitmapHeight; l++) {
        for (c = 0; c < DigitBitmapWidth; c++) {
            if (GetDigitBitmapBit(digit, l, c)) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

/*
 * PrintCell
 * Affiche la case ('*' = noir, '.' = blanc). Pour le debogage.
 */
void PrintCell(unsigned char *cell, int largeur, int hauteur)
{
    int l, c;
    for (l = 0; l < hauteur; l++) {
        for (c = 0; c < largeur; c++) {
            if (GetCellBit(cell, largeur, l, c)) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

/*
 * LireCellule
 * Lit Cell.bin : hauteur puis largeur (unsigned int, little-endian), puis
 * hauteur x largeur pixels d'un octet (0 = blanc, 1 = noir), ligne par ligne.
 * Entrees : chemin du fichier
 * Sorties : cell (tableau alloue avec malloc, a liberer), largeur, hauteur
 * Retour  : kErr_NoErr, kErr_Lecture ou kErr_Format (message sur stderr)
 * Pixels en trop : avertissement sur stderr, ils sont ignores.
 */
int LireCellule(const char *chemin, unsigned char **cell, int *largeur, int *hauteur)
{
    FILE *fichier;
    unsigned int h = 0, w = 0;
    size_t nombrePixels;
    size_t i;
    int err = kErr_NoErr;

    *cell = NULL;
    fichier = fopen(chemin, "rb");
    if (fichier == NULL) {
        perror("OCR : ouverture de Cell.bin");
        return kErr_Lecture;
    }

    if (fread(&h, sizeof(unsigned int), 1, fichier) != 1 ||
        fread(&w, sizeof(unsigned int), 1, fichier) != 1) {
        fprintf(stderr, "OCR : en-tete de Cell.bin incomplet\n");
        err = kErr_Format;
        goto fin;
    }
    if (h < TAILLE_MIN || h > TAILLE_MAX || w < TAILLE_MIN || w > TAILLE_MAX) {
        fprintf(stderr, "OCR : largeur %u ou hauteur %u hors de [%d..%d]\n",
                w, h, TAILLE_MIN, TAILLE_MAX);
        err = kErr_Format;
        goto fin;
    }

    /* Tous les pixels en une seule lecture */
    nombrePixels = (size_t)w * h;
    *cell = malloc(nombrePixels);
    if (*cell == NULL) {
        fprintf(stderr, "OCR : memoire insuffisante\n");
        err = kErr_Lecture;
        goto fin;
    }
    if (fread(*cell, 1, nombrePixels, fichier) != nombrePixels) {
        fprintf(stderr, "OCR : pas assez de pixels dans Cell.bin\n");
        err = kErr_Format;
        goto fin;
    }
    for (i = 0; i < nombrePixels; i++) {
        if ((*cell)[i] > 1) {
            fprintf(stderr, "OCR : pixel different de 0 et 1 dans Cell.bin\n");
            err = kErr_Format;
            goto fin;
        }
    }
    if (fgetc(fichier) != EOF) {
        fprintf(stderr, "OCR avertissement : trop de pixels dans Cell.bin, pixels en trop ignores\n");
    }
    *largeur = (int)w;
    *hauteur = (int)h;

fin:
    fclose(fichier);
    if (err != kErr_NoErr) {
        free(*cell);
        *cell = NULL;
    }
    return err;
}

/*
 * ScoreChiffre
 * Deplace le modele du chiffre digit sur toute la case et retourne le meilleur
 * pourcentage de pixels identiques (de 0 a 100).
 */
double ScoreChiffre(unsigned char *cell, int largeur, int hauteur, short_t digit)
{
    int x, y, l, c;
    int identiques;
    int meilleur = 0;

    for (y = 0; y + DigitBitmapHeight <= hauteur; y++) {
        for (x = 0; x + DigitBitmapWidth <= largeur; x++) {
            identiques = 0;
            for (l = 0; l < DigitBitmapHeight; l++) {
                for (c = 0; c < DigitBitmapWidth; c++) {
                    if (GetCellBit(cell, largeur, y + l, x + c) == GetDigitBitmapBit(digit, l, c)) {
                        identiques++;
                    }
                }
            }
            if (identiques > meilleur) {
                meilleur = identiques;
            }
        }
    }
    return 100.0 * meilleur / (DigitBitmapWidth * DigitBitmapHeight);
}

/*
 * RatioBlancs
 * Retourne le pourcentage de pixels blancs (0) de la case.
 */
double RatioBlancs(unsigned char *cell, int largeur, int hauteur)
{
    int i;
    int blancs = 0;
    for (i = 0; i < largeur * hauteur; i++) {
        if (cell[i] == 0) {
            blancs++;
        }
    }
    return 100.0 * blancs / (largeur * hauteur);
}

/*
 * ReconnaitreSymbole
 * Teste d'abord les chiffres 0 et 1, puis seulement la case vide.
 * Sorties : symbole (0, 1 ou -1 pour une case vide) et son pourcentage
 * Retour  : kErr_NoErr, kErr_Ambigu ou kErr_AucunSymbole (message sur stderr)
 */
int ReconnaitreSymbole(unsigned char *cell, int largeur, int hauteur,
                       int seuilVide, int seuilZero, int seuilUn,
                       int *symbole, double *pourcentage)
{
    double score0 = ScoreChiffre(cell, largeur, hauteur, 0);
    double score1 = ScoreChiffre(cell, largeur, hauteur, 1);
    double ecart0 = score0 - seuilZero;   /* >= 0 : le 0 atteint son seuil */
    double ecart1 = score1 - seuilUn;
    double blancs;

    if (ecart0 >= 0 && ecart1 >= 0) {
        /* Les deux chiffres sont reconnus : on garde le plus grand ecart au seuil */
        if (score0 == score1 || ecart0 == ecart1) {
            fprintf(stderr, "OCR : 0 et 1 reconnus avec le meme pourcentage (%f%%)\n", score0);
            return kErr_Ambigu;
        }
        if (ecart0 > ecart1) {
            *symbole = 0;
            *pourcentage = score0;
        } else {
            *symbole = 1;
            *pourcentage = score1;
        }
        fprintf(stderr, "OCR avertissement : 0 (%f%%) et 1 (%f%%) depassent leur seuil, %d retenu\n",
                score0, score1, *symbole);
    } else if (ecart0 >= 0) {
        *symbole = 0;
        *pourcentage = score0;
    } else if (ecart1 >= 0) {
        *symbole = 1;
        *pourcentage = score1;
    } else {
        /* Aucun chiffre : la case est vide si elle est assez blanche */
        blancs = RatioBlancs(cell, largeur, hauteur);
        if (blancs <= seuilVide) {
            fprintf(stderr, "OCR : ni 0, ni 1, ni case vide\n");
            return kErr_AucunSymbole;
        }
        *symbole = -1;
        *pourcentage = blancs;
    }
    return kErr_NoErr;
}
