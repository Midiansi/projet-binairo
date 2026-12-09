/*
 * reconnaissance.h
 * Projet Binairo 2026 - ME-213 - programme OCR
 * Constantes, codes d'erreur et prototypes des fonctions de reconnaissance.
 *
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
 * Version : 29.11.2026
 * Revisions :
 *   15.09.2026  version initiale
 *   30.10.2026  hauteur lue avant la largeur, case vide notee -1
 *   29.11.2026  version simplifiee, avertissements non bloquants
 *   09.12.2026  test des valeurs de pixels enleve
 */
#ifndef RECONNAISSANCE_H
#define RECONNAISSANCE_H

#include <stdint.h>

/* Largeur et hauteur admises pour une case, en pixels */
#define TAILLE_MIN 50
#define TAILLE_MAX 1000

/* Codes de retour du programme (0 = pas d'erreur) */
#define kErr_NoErr        0
#define kErr_Arguments    2   /* mauvais nombre d'arguments ou seuil hors de [1..99] */
#define kErr_Format       3   /* en-tete incomplet, taille hors bornes ou pixels manquants */
#define kErr_Lecture      4   /* Cell.bin impossible a ouvrir, ou memoire insuffisante */
#define kErr_AucunSymbole 5   /* ni 0, ni 1, ni case vide */
#define kErr_Ecriture     6   /* CellValue.txt impossible a ecrire */
#define kErr_Ambigu       7   /* 0 et 1 reconnus avec le meme pourcentage */

typedef int16_t short_t;

unsigned char GetDigitBitmapBit(short_t digit, int l, int c);
unsigned char GetCellBit(unsigned char *cell, int Width, int line, int col);
void PrintDigit(short_t digit);
void PrintCell(unsigned char *cell, int largeur, int hauteur);
int LireCellule(const char *chemin, unsigned char **cell, int *largeur, int *hauteur);
double ScoreChiffre(unsigned char *cell, int largeur, int hauteur, short_t digit);
double RatioBlancs(unsigned char *cell, int largeur, int hauteur);
int ReconnaitreSymbole(unsigned char *cell, int largeur, int hauteur,
                       int seuilVide, int seuilZero, int seuilUn,
                       int *symbole, double *pourcentage);

#endif
