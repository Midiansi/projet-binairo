/**
 * reconnaissance.c
 * Lecture de Cell.bin et reconnaissance du symbole d'une case (projet Binairo, ME-213).
 *
 * Format de Cell.bin (donnee r4, Ed #29 et #30) : hauteur puis largeur, chacune sur
 * 4 octets little-endian (unsigned int), puis hauteur x largeur pixels d'un octet
 * (0 = blanc, 1 = noir), ranges ligne par ligne.
 *
 * Algorithme (donnee slides 8 a 18, addendum slide 10) :
 *   1. Pour 0 puis pour 1, le modele 32x32 est deplace d'un pixel a la fois sur toute
 *      la case ; a chaque position on compte les pixels identiques, noirs ET blancs.
 *      Le meilleur compte, divise par 32x32, donne le pourcentage du chiffre.
 *   2. Un chiffre est admis si son pourcentage est >= a son seuil. Si 0 et 1 sont
 *      admis, celui qui depasse le plus son seuil est retenu (avertissement).
 *   3. Seulement si aucun chiffre n'est admis, la case est vide quand son ratio de
 *      pixels blancs est > au seuil vide ; elle s'ecrit alors -1 avec ce ratio.
 *
 * Dependances : reconnaissance.h, parametres_ocr.h, FontRasterized_0_1.h (fourni),
 *               bibliotheque C standard.
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical, 2026
 * Version : 29.11.2026
 * Revisions :
 *   15.09.2026  version initiale
 *   30.10.2026  hauteur lue avant la largeur ; chiffres testes avant la case vide (Ed #28-#30)
 *   16.11.2026  ratio de blancs en simple precision (valeur Moodle 88.166542 %)
 *   29.11.2026  pixels en trop et double reconnaissance traites comme avertissements ;
 *               perror sur l'ouverture ; seuils entiers ; balayage dans une fonction
 */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "reconnaissance.h"
#include "parametres_ocr.h"

#include <stdio.h>
#include <stdlib.h>

#include "FontRasterized_0_1.h"

int EstChiffreDecimal(char caractere);
uint32_t LireEntier32PetitBoutiste(const unsigned char *octets);
unsigned int MeilleureSuperposition(const CelluleOCR *cellule, short_t chiffre);
int ChoisirChiffre(const double scores[2], const SeuilsOCR *seuils);

/**
 * GetDigitBitmapBit - Lire un pixel du modele d'un chiffre.
 * Chaque ligne du modele est un entier de 32 bits ; le pixel de gauche est le bit 31.
 * Entrees : digit : 0 ou 1 ; l, c : ligne et colonne, de 0 a 31.
 * Retour : 0 (blanc) ou 1 (noir).
 */
unsigned char GetDigitBitmapBit(short_t digit, int l, int c)
{
    const uint32_t bits = (uint32_t)DigitBitmap[digit][l];
    return (unsigned char)((bits >> (31u - (unsigned int)c)) & 1u);
}

/**
 * GetCellBit - Lire un pixel de la case, rangee ligne par ligne dans un tableau 1D.
 * Entrees : cell : pixels ; Width : largeur de la case ; line, col : indices valides.
 * Retour : 0 (blanc) ou 1 (noir).
 */
unsigned char GetCellBit(unsigned char *cell, int Width, int line, int col)
{
    return cell[(size_t)line * (size_t)Width + (size_t)col];
}

/**
 * EstChiffreDecimal - Tester si un caractere est un chiffre de '0' a '9'.
 * Retour : 1 si oui, sinon 0.
 */
int EstChiffreDecimal(char caractere)
{
    return caractere >= '0' && caractere <= '9';
}

/**
 * ConvertirSeuil - Convertir un seuil de la ligne de commande en entier de 1 a 99.
 * Contrairement a atoi(), refuse "abc", "90.5" ou "90%" au lieu de les tronquer.
 * Entrees : texte : chiffres decimaux, eventuellement precedes de '+'.
 * Sorties : valeur : seuil converti, 0 en cas d'erreur.
 * Retour : OCR_SUCCES ou OCR_ERREUR_ARGUMENT.
 */
int ConvertirSeuil(const char *texte, int *valeur)
{
    const char *curseur = texte;
    int entier = 0;

    *valeur = 0;
    if (*curseur == '+') {
        ++curseur;
    }
    if (*curseur == '\0') {
        return OCR_ERREUR_ARGUMENT;
    }
    while (*curseur != '\0') {
        if (!EstChiffreDecimal(*curseur)) {
            return OCR_ERREUR_ARGUMENT;
        }
        /* Arreter des que la valeur depasse 99 : pas de depassement possible. */
        entier = 10 * entier + (*curseur - '0');
        if (entier > 99) {
            return OCR_ERREUR_ARGUMENT;
        }
        ++curseur;
    }
    if (entier < 1) {
        return OCR_ERREUR_ARGUMENT;
    }
    *valeur = entier;
    return OCR_SUCCES;
}

/**
 * LireEntier32PetitBoutiste - Decoder 4 octets little-endian, quel que soit le processeur.
 * Entrees : octets : adresse de 4 octets lus dans le fichier.
 * Retour : entier non signe sur 32 bits.
 */
uint32_t LireEntier32PetitBoutiste(const unsigned char *octets)
{
    return (uint32_t)octets[0] |
           ((uint32_t)octets[1] << 8u) |
           ((uint32_t)octets[2] << 16u) |
           ((uint32_t)octets[3] << 24u);
}

/**
 * LibererCellule - Liberer les pixels et remettre la cellule a zero.
 * Entrees : cellule : adresse de la cellule.
 */
void LibererCellule(CelluleOCR *cellule)
{
    free(cellule->pixels);
    cellule->pixels = NULL;
    cellule->largeur = 0;
    cellule->hauteur = 0;
    cellule->pixelsEnTrop = 0;
}

/**
 * LireCellule - Lire et verifier Cell.bin : dimensions, puis tous les pixels en une fois.
 * Entrees : chemin : fichier Cell.bin ; cellule : structure dont pixels vaut NULL.
 * Sorties : cellule : dimensions, pixels alloues avec malloc et nombre de pixels en trop ;
 *           description : message en cas d'erreur.
 * Retour : OCR_SUCCES, OCR_ERREUR_LECTURE ou OCR_ERREUR_FORMAT. En cas d'erreur,
 *          les pixels sont liberes.
 * Choix documente (warning de l'addendum) : des octets en trop apres le dernier pixel
 * sont comptes dans pixelsEnTrop puis ignores ; la lecture reste un succes.
 */
int LireCellule(const char *chemin, CelluleOCR *cellule, const char **description)
{
    FILE *entree = NULL;
    unsigned char entete[8];
    size_t nombrePixels = 0;
    size_t indice;
    int etat = OCR_SUCCES;

    cellule->largeur = 0;
    cellule->hauteur = 0;
    cellule->pixelsEnTrop = 0;
    entree = fopen(chemin, "rb");
    if (entree == NULL) {
        perror("OCR : ouverture de Cell.bin");   /* precise la cause : absent, droits... */
        *description = "impossible d'ouvrir le fichier de cellule";
        return OCR_ERREUR_LECTURE;
    }
    if (fread(entete, 1, sizeof entete, entree) != sizeof entete) {
        etat = ferror(entree) ? OCR_ERREUR_LECTURE : OCR_ERREUR_FORMAT;
        *description = ferror(entree) ? "echec de lecture de l'entete" :
                                        "l'entete doit contenir 8 octets";
        goto nettoyage;
    }
    /* Ordre ecrit par LabVIEW (Ed #29 et #30) : hauteur puis largeur. */
    cellule->hauteur = LireEntier32PetitBoutiste(entete);
    cellule->largeur = LireEntier32PetitBoutiste(entete + 4);
    if (cellule->largeur < OCR_DIMENSION_MIN || cellule->largeur > OCR_DIMENSION_MAX ||
        cellule->hauteur < OCR_DIMENSION_MIN || cellule->hauteur > OCR_DIMENSION_MAX) {
        etat = OCR_ERREUR_FORMAT;
        *description = "largeur ou hauteur hors de [50..1000] pixels";
        goto nettoyage;
    }

    /* Dimensions validees avant le produit : au plus 1000 x 1000 octets. */
    nombrePixels = (size_t)cellule->largeur * (size_t)cellule->hauteur;
    cellule->pixels = malloc(nombrePixels);
    if (cellule->pixels == NULL) {
        etat = OCR_ERREUR_LECTURE;
        *description = "impossible d'allouer le tableau de pixels";
        goto nettoyage;
    }
    if (fread(cellule->pixels, 1, nombrePixels, entree) != nombrePixels) {
        etat = ferror(entree) ? OCR_ERREUR_LECTURE : OCR_ERREUR_FORMAT;
        *description = ferror(entree) ? "echec de lecture des pixels" :
                                        "pas assez de pixels (moins que largeur x hauteur)";
        goto nettoyage;
    }
    /* Warning de l'addendum "trop de pixels" : compter les octets restants, les ignorer. */
    while (fgetc(entree) != EOF) {
        ++cellule->pixelsEnTrop;
    }
    if (ferror(entree)) {
        etat = OCR_ERREUR_LECTURE;
        *description = "echec de lecture en fin de fichier";
        goto nettoyage;
    }
    for (indice = 0; indice < nombrePixels; ++indice) {
        if (cellule->pixels[indice] > 1u) {
            etat = OCR_ERREUR_FORMAT;
            *description = "chaque pixel doit valoir 0 (blanc) ou 1 (noir)";
            goto nettoyage;
        }
    }

nettoyage:
    if (fclose(entree) != 0 && etat == OCR_SUCCES) {
        etat = OCR_ERREUR_LECTURE;
        *description = "impossible de fermer le fichier de cellule";
    }
    if (etat != OCR_SUCCES) {
        LibererCellule(cellule);
    }
    return etat;
}

/**
 * MeilleureSuperposition - Deplacer le modele d'un chiffre sur toute la case, un pixel
 * a la fois en X et en Y, et garder le plus grand nombre de pixels identiques.
 * Entrees : cellule : pixels valides ; chiffre : 0 ou 1.
 * Retour : meilleur nombre de pixels identiques (noirs et blancs), de 0 a 32 x 32.
 *          Une case plus petite que le modele donne 0.
 */
unsigned int MeilleureSuperposition(const CelluleOCR *cellule, short_t chiffre)
{
    unsigned int meilleur = 0;
    size_t y;
    size_t x;
    size_t ligne;
    size_t colonne;

    for (y = 0; y + DigitBitmapHeight <= cellule->hauteur; ++y) {
        for (x = 0; x + DigitBitmapWidth <= cellule->largeur; ++x) {
            unsigned int identiques = 0;
            for (ligne = 0; ligne < DigitBitmapHeight; ++ligne) {
                for (colonne = 0; colonne < DigitBitmapWidth; ++colonne) {
                    identiques += GetCellBit(cellule->pixels, (int)cellule->largeur,
                                             (int)(y + ligne), (int)(x + colonne)) ==
                                  GetDigitBitmapBit(chiffre, (int)ligne, (int)colonne);
                }
            }
            if (identiques > meilleur) {
                meilleur = identiques;
            }
        }
    }
    return meilleur;
}

/**
 * ChoisirChiffre - Appliquer la regle de selection de la donnee (slide 18).
 * Un chiffre est admis si score >= seuil ; si les deux sont admis, celui dont
 * l'ecart "score - seuil" est le plus grand est retenu.
 * Entrees : scores : pourcentages de 0 et de 1 ; seuils : seuils entiers.
 * Retour : 0 ou 1 ; -1 si aucun chiffre n'est admis ;
 *          -2 si les deux sont admis avec le meme score ou le meme ecart (Ed #7 : erreur).
 */
int ChoisirChiffre(const double scores[2], const SeuilsOCR *seuils)
{
    const double ecartZero = scores[0] - seuils->zero;
    const double ecartUn = scores[1] - seuils->un;

    if (ecartZero >= 0.0 && ecartUn >= 0.0) {
        if (scores[0] == scores[1] || ecartZero == ecartUn) {
            return -2;
        }
        return ecartZero > ecartUn ? 0 : 1;
    }
    if (ecartZero >= 0.0) {
        return 0;
    }
    if (ecartUn >= 0.0) {
        return 1;
    }
    return -1;
}

/**
 * ReconnaitreCellule - Chercher 0 et 1 dans la case, puis tester la case vide.
 * Entrees : cellule : pixels valides ; seuils : entiers de 1 a 99.
 * Sorties : resultat : symbole (0, 1 ou -1 pour une case vide), pourcentage, scores
 *           des deux chiffres et indicateur d'avertissement ; description : message d'erreur.
 * Retour : OCR_SUCCES, OCR_AUCUN_CHIFFRE ou OCR_CHIFFRE_AMBIGU.
 * Choix documente (warning de l'addendum) : une case ni vide, ni 0, ni 1 est une erreur.
 */
int ReconnaitreCellule(const CelluleOCR *cellule, const SeuilsOCR *seuils,
                       ResultatOCR *resultat, const char **description)
{
    const size_t nombrePixels = (size_t)cellule->largeur * (size_t)cellule->hauteur;
    const double pixelsModele = DigitBitmapWidth * DigitBitmapHeight;
    size_t blancs = 0;
    size_t indice;
    float ratioBlancs;
    int choisi;

    resultat->symbole = -1;
    resultat->pourcentage = 0.0;
    resultat->scores[0] = 100.0 * MeilleureSuperposition(cellule, 0) / pixelsModele;
    resultat->scores[1] = 100.0 * MeilleureSuperposition(cellule, 1) / pixelsModele;
    resultat->deuxChiffres = resultat->scores[0] >= seuils->zero &&
                             resultat->scores[1] >= seuils->un;

    choisi = ChoisirChiffre(resultat->scores, seuils);
    if (choisi == -2) {
        *description = "0 et 1 atteignent leur seuil avec le meme score ou le meme ecart";
        return OCR_CHIFFRE_AMBIGU;
    }
    if (choisi >= 0) {
        resultat->symbole = choisi;
        resultat->pourcentage = resultat->scores[choisi];
        return OCR_SUCCES;
    }

    /* Addendum r3 et Ed #28/#30 : la case vide n'est testee qu'apres les chiffres. */
    for (indice = 0; indice < nombrePixels; ++indice) {
        blancs += cellule->pixels[indice] == 0u;
    }
    /* Simple precision, comme les exemples Moodle : CellEmpty.bin donne 88.166542 %. */
    ratioBlancs = 100.0f * (float)blancs / (float)nombrePixels;
    if (ratioBlancs > (float)seuils->vide) {
        resultat->pourcentage = (double)ratioBlancs;   /* Ed #16 : -1 suivi du ratio */
        return OCR_SUCCES;
    }
    *description = "ni 0, ni 1, ni case vide : aucun seuil n'est atteint";
    return OCR_AUCUN_CHIFFRE;
}
