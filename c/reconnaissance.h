/**
 * reconnaissance.h
 * Types, codes de retour et fonctions de reconnaissance du programme OCR (projet Binairo, ME-213).
 *
 * Une case (CelluleOCR) est lue depuis Cell.bin, puis comparee aux modeles 32x32
 * des chiffres 0 et 1 de FontRasterized_0_1.h. Le resultat (ResultatOCR) contient
 * le symbole reconnu et son pourcentage de pixels identiques.
 *
 * Dependances : stdint.h (entiers de taille fixe), stddef.h (size_t).
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical, 2026
 * Version : 29.11.2026
 * Revisions :
 *   15.09.2026  version initiale
 *   30.10.2026  case vide codee -1 (Ed #16)
 *   29.11.2026  seuils entiers (Ed #19), champs pour les avertissements de l'addendum
 */
#ifndef BINAIRO_RECONNAISSANCE_H
#define BINAIRO_RECONNAISSANCE_H

#include <stddef.h>
#include <stdint.h>

/* Code de retour du programme : 0 = succes, toute autre valeur = erreur (message sur stderr). */
enum EtatOCR {
    OCR_SUCCES = 0,
    OCR_ERREUR_ARGUMENT = 2, /* Nombre d'arguments, chemin ou seuil invalide. */
    OCR_ERREUR_FORMAT = 3,   /* En-tete, dimensions, pixels manquants ou de valeur autre que 0/1. */
    OCR_ERREUR_LECTURE = 4,  /* Ouverture ou lecture de Cell.bin, ou allocation impossible. */
    OCR_AUCUN_CHIFFRE = 5,   /* Ni 0, ni 1, ni case vide : aucun seuil atteint. */
    OCR_ERREUR_ECRITURE = 6, /* Ouverture, ecriture ou fermeture de CellValue.txt impossible. */
    OCR_CHIFFRE_AMBIGU = 7   /* 0 et 1 admis avec le meme pourcentage ou le meme ecart au seuil (Ed #7). */
};

/* Pixels d'une case, ranges ligne par ligne : 0 = blanc, 1 = noir. */
typedef struct {
    uint32_t largeur;
    uint32_t hauteur;
    unsigned char *pixels;       /* tableau dynamique de largeur x hauteur octets */
    unsigned long pixelsEnTrop;  /* octets presents apres le dernier pixel, ignores (avertissement) */
} CelluleOCR;

/* Seuils en pourcentage, entiers de 1 a 99 (addendum, slide 10 ; Ed #19). */
typedef struct {
    int vide;
    int zero;
    int un;
} SeuilsOCR;

typedef struct {
    int symbole;         /* 0, 1, ou -1 pour une case vide */
    double pourcentage;  /* score du chiffre retenu, ou ratio de pixels blancs pour une case vide */
    double scores[2];    /* meilleur pourcentage de pixels identiques pour 0 et pour 1 */
    int deuxChiffres;    /* 1 si 0 et 1 atteignent tous deux leur seuil (avertissement) */
} ResultatOCR;

/* Prototypes proposes par l'exercice Exo.Proj.Binairo.OCR.2026. */
typedef int16_t short_t;
unsigned char GetDigitBitmapBit(short_t digit, int l, int c);
unsigned char GetCellBit(unsigned char *cell, int Width, int line, int col);

int ConvertirSeuil(const char *texte, int *valeur);
/* pixels doit valoir NULL avant la lecture ; LibererCellule libere le tableau et le remet a NULL. */
int LireCellule(const char *chemin, CelluleOCR *cellule, const char **description);
void LibererCellule(CelluleOCR *cellule);
int ReconnaitreCellule(const CelluleOCR *cellule, const SeuilsOCR *seuils,
                       ResultatOCR *resultat, const char **description);

#endif
