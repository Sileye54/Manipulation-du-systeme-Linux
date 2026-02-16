#ifndef VERIFICATION_H
#define VERIFICATION_H
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "threading.h"


/**
 * Verifie si une ligne ou un colonne n'a pas de d'erreur
 * @param arg reprensente les parametres necessaire a la verification de ligne
 */
void *verifie_ligne_colonne(void *arg);

/**
 * Verifie si un sous-sudoku n'a pas de d'erreur
 * @param arg reprensente les parametres necessaire a la verification du sous-sudoku
 */
void *verifie_sous_sudoku(void *arg);

/**
 * Valide un sudoku a partir d'un tableau avec des valeurs de retour des threads de verification
 * @param tab un tableau de valeur de retour des thread de verifications
 * @param taille la taille du tableau
 */
bool valider_sudoku(int tab[], int taille);

/**
 * Permt de savoir si une case du sudoku a deja ete signaler par un thread de verification
 * @param liste_erreur contient les cases d'erreurs detecte par les threads de verifications
 * @param position represente la case a verifier dans la liste
 */
bool est_deja_trouve(struct  Liste_erreur *liste_erreur, struct Position position);

/**
 * Permet d'afficher les erreurs d'un sudoku
 * @param liste_erreur contient la liste des erreurs a afficher
 */
void afficher_erreur(struct Liste_erreur* liste_erreur);
#endif