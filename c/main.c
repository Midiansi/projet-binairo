/**
 * main.c
 * Programme OCR du projet Binairo (ME-213) : reconnait le symbole d'une case du Binairo.
 *
 * Utilisation : OCR <chemin de Cell.bin> <seuil vide> <seuil 0> <seuil 1>
 *   Exemple : OCR "C:\Binairo\Cell.bin" 88 90 90
 *   Les seuils sont des entiers de 1 a 99 (addendum, slide 10). Le chemin peut etre
 *   entoure d'apostrophes (donnee, slide 23) ou de guillemets.
 *
 * Resultat : CellValue.txt, ecrit dans le dossier de Cell.bin, contient une ligne
 *   d:'<symbole>', <pourcentage>%     (symbole 0, 1, ou -1 pour une case vide)
 *
 * Erreurs (addendum, slide 9) : message "OCR E<code>: ..." sur stderr, code de retour
 *   non nul (EtatOCR, reconnaissance.h) et CellValue.txt vide quand son dossier est
 *   connu, pour qu'un ancien resultat ne soit jamais reutilise.
 * Avertissements (choix documente) : message "OCR avertissement : ..." sur stderr,
 *   le resultat est ecrit et le code de retour vaut 0. Cas : pixels en trop (ignores) ;
 *   0 et 1 au-dessus de leur seuil (le plus grand ecart au seuil est retenu).
 *
 * Dependances : reconnaissance.h, parametres_ocr.h, bibliotheque C standard.
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical, 2026
 * Version : 29.11.2026
 * Revisions :
 *   14.09.2026  version initiale
 *   24.09.2026  chemins entre apostrophes ou guillemets
 *   30.10.2026  case vide ecrite -1 suivie du ratio de blancs (Ed #16)
 *   29.11.2026  avertissements non bloquants ; chemin de sortie simplifie ;
 *               CellValue.txt vide aussi apres un mauvais nombre d'arguments
 */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "reconnaissance.h"
#include "parametres_ocr.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *EnleverApostrophes(char *texte);
int ConstruireCheminSortie(const char *entree, char **sortie, const char **description);
int EcrireResultat(FILE *sortie, const ResultatOCR *resultat, const char **description);
void AfficherAvertissements(const CelluleOCR *cellule, const ResultatOCR *resultat);

static const char NomSortie[] = "CellValue.txt";

/**
 * EnleverApostrophes - Retirer les apostrophes ou guillemets qui entourent un chemin.
 * Sous Windows, cmd transmet les apostrophes telles quelles : 'C:\Binairo\Cell.bin'.
 * Entrees : texte : argument de la ligne de commande (modifiable).
 * Retour : debut du chemin sans les delimiteurs.
 */
char *EnleverApostrophes(char *texte)
{
    const size_t longueur = strlen(texte);

    if (longueur >= 2 && (texte[0] == '\'' || texte[0] == '"') &&
        texte[longueur - 1] == texte[0]) {
        texte[longueur - 1] = '\0';
        return texte + 1;
    }
    return texte;
}

/**
 * ConstruireCheminSortie - Former le chemin de CellValue.txt dans le dossier de Cell.bin.
 * Entrees : entree : chemin de Cell.bin, absolu ou relatif.
 * Sorties : sortie : chemin alloue avec malloc, a liberer par l'appelant (NULL en cas
 *           d'erreur) ; description : message en cas d'erreur.
 * Retour : OCR_SUCCES, OCR_ERREUR_ARGUMENT (chemin vide ou trop long) ou
 *          OCR_ERREUR_LECTURE (allocation impossible).
 */
int ConstruireCheminSortie(const char *entree, char **sortie, const char **description)
{
    const size_t longueur = strlen(entree);
    size_t longueurDossier = 0;   /* caracteres avant le nom du fichier */
    size_t indice;

    *sortie = NULL;
    if (longueur == 0 || longueur > OCR_CHEMIN_MAX) {
        *description = "chemin de Cell.bin vide ou trop long (260 caracteres au maximum)";
        return OCR_ERREUR_ARGUMENT;
    }
    /* Le dossier se termine au dernier separateur : '/' (macOS) ou '\' (Windows). */
    for (indice = 0; indice < longueur; ++indice) {
        if (entree[indice] == '/' || entree[indice] == '\\') {
            longueurDossier = indice + 1;
        }
    }
    *sortie = malloc(longueurDossier + sizeof NomSortie);
    if (*sortie == NULL) {
        *description = "impossible d'allouer le chemin du resultat";
        return OCR_ERREUR_LECTURE;
    }
    memcpy(*sortie, entree, longueurDossier);
    memcpy(*sortie + longueurDossier, NomSortie, sizeof NomSortie);
    return OCR_SUCCES;
}

/**
 * EcrireResultat - Ecrire la ligne attendue par LabVIEW : d:'<symbole>', <pourcentage>%
 * Entrees : sortie : fichier ouvert en ecriture ; resultat : reconnaissance obtenue.
 * Sorties : description : message en cas d'erreur.
 * Retour : OCR_SUCCES ou OCR_ERREUR_ECRITURE.
 */
int EcrireResultat(FILE *sortie, const ResultatOCR *resultat, const char **description)
{
    if (fprintf(sortie, "d:'%d', %.6f%%\n", resultat->symbole, resultat->pourcentage) < 0) {
        *description = "impossible d'ecrire le resultat";
        return OCR_ERREUR_ECRITURE;
    }
    return OCR_SUCCES;
}

/**
 * AfficherAvertissements - Signaler sur stderr les warnings de l'addendum (slide 9),
 * sans arreter le programme.
 * Entrees : cellule : case lue ; resultat : reconnaissance obtenue.
 */
void AfficherAvertissements(const CelluleOCR *cellule, const ResultatOCR *resultat)
{
    if (cellule->pixelsEnTrop > 0) {
        fprintf(stderr, "OCR avertissement : %lu octet(s) en trop apres les %lu x %lu pixels, ignore(s)\n",
                cellule->pixelsEnTrop, (unsigned long)cellule->hauteur,
                (unsigned long)cellule->largeur);
    }
    if (resultat->deuxChiffres) {
        fprintf(stderr, "OCR avertissement : 0 (%.6f%%) et 1 (%.6f%%) atteignent leur seuil, "
                "'%d' retenu (plus grand ecart au seuil)\n",
                resultat->scores[0], resultat->scores[1], resultat->symbole);
    }
}

/**
 * main - Lire Cell.bin, reconnaitre son symbole et ecrire CellValue.txt.
 * Entrees : argc, argv : nom du programme, chemin de Cell.bin et trois seuils.
 * Sorties : CellValue.txt ; messages d'erreur et d'avertissement sur stderr.
 * Retour : code EtatOCR, 0 si le resultat a ete ecrit.
 */
int main(int argc, char *argv[])
{
    CelluleOCR cellule = {0, 0, NULL, 0};
    SeuilsOCR seuils = {0, 0, 0};
    ResultatOCR resultat = {-1, 0.0, {0.0, 0.0}, 0};
    char *cheminEntree = NULL;
    char *cheminSortie = NULL;
    FILE *sortie = NULL;
    const char *description = "erreur OCR non precisee";
    int etat = OCR_SUCCES;

    /* Le chemin de sortie est calcule des que le chemin d'entree est connu : meme
     * avec un mauvais nombre d'arguments, un ancien CellValue.txt pourra etre vide. */
    if (argc >= 2) {
        cheminEntree = EnleverApostrophes(argv[1]);
        etat = ConstruireCheminSortie(cheminEntree, &cheminSortie, &description);
    }
    if (etat == OCR_SUCCES && argc != 5) {
        etat = OCR_ERREUR_ARGUMENT;
        description = "utilisation : OCR <chemin-Cell.bin> <seuil-vide> <seuil-zero> <seuil-un>";
    }
    if (etat != OCR_SUCCES) {
        goto nettoyage;
    }
    if (ConvertirSeuil(argv[2], &seuils.vide) != OCR_SUCCES ||
        ConvertirSeuil(argv[3], &seuils.zero) != OCR_SUCCES ||
        ConvertirSeuil(argv[4], &seuils.un) != OCR_SUCCES) {
        etat = OCR_ERREUR_ARGUMENT;
        description = "les seuils doivent etre des entiers de 1 a 99";
        goto nettoyage;
    }

    etat = LireCellule(cheminEntree, &cellule, &description);
    if (etat != OCR_SUCCES) {
        goto nettoyage;
    }
    etat = ReconnaitreCellule(&cellule, &seuils, &resultat, &description);
    if (etat != OCR_SUCCES) {
        goto nettoyage;
    }

    sortie = fopen(cheminSortie, "w");
    if (sortie == NULL) {
        perror("OCR : ouverture de CellValue.txt");   /* precise la cause : lecture seule... */
        etat = OCR_ERREUR_ECRITURE;
        description = "impossible d'ouvrir le fichier de resultat";
        goto nettoyage;
    }
    etat = EcrireResultat(sortie, &resultat, &description);
    if (etat == OCR_SUCCES) {
        AfficherAvertissements(&cellule, &resultat);
    }

/* Nettoyage commun au succes et a toutes les erreurs (C4, slide 22). */
nettoyage:
    /* fclose vide le tampon : son echec signale une ecriture incomplete. */
    if (sortie != NULL && fclose(sortie) != 0) {
        etat = OCR_ERREUR_ECRITURE;
        description = "impossible de fermer le fichier de resultat";
    }
    /* Apres une erreur, vider CellValue.txt pour qu'un ancien resultat ne soit pas relu. */
    if (etat != OCR_SUCCES && cheminSortie != NULL) {
        sortie = fopen(cheminSortie, "w");
        if (sortie != NULL) {
            fclose(sortie);
        }
    }
    LibererCellule(&cellule);
    free(cheminSortie);
    if (etat != OCR_SUCCES) {
        fprintf(stderr, "OCR E%d: %s\n", etat, description);
    }
    return etat;
}
