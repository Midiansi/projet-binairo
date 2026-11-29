/**
 * parametres_ocr.h
 * Bornes utilisees par le programme OCR du projet Binairo (ME-213).
 *
 * Les bornes des dimensions d'une case viennent de l'addendum du projet
 * (P00.PPI_Projet_soumission.26.3, slide 9 "Gestion des erreurs & warnings C").
 * La longueur maximale du chemin de Cell.bin suit la reponse du professeur
 * sur Ed (#26) : 260 caracteres, limite par defaut de Windows.
 *
 * Dependances : aucune.
 * Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical, 2026
 * Version : 29.11.2026
 * Revisions :
 *   15.09.2026  version initiale
 *   09.10.2026  bornes 50..1000 de l'addendum
 *   29.11.2026  longueur du chemin limitee a 260 caracteres (Ed #26)
 */
#ifndef BINAIRO_PARAMETRES_OCR_H
#define BINAIRO_PARAMETRES_OCR_H

/* Largeur et hauteur admises pour une case, bornes incluses. */
#define OCR_DIMENSION_MIN 50u
#define OCR_DIMENSION_MAX 1000u

/* Nombre maximal de caracteres du chemin de Cell.bin (Ed #26). */
#define OCR_CHEMIN_MAX 260u

#endif
