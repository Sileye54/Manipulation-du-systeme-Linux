#ifndef THREADING_H
#define THREADING_H
#include <pthread.h>
#include "extraction.h"
#define MAX_ERREUR 100

/**
 * Reprensente une erreur dans un sudoku avec sa position 
 * et le type d'erreur:
 * 0 pour un doublons dans une grille 9x9
 * 1 pour un caractere speciale
 * 2 pour un caractere non entier
 * 3 pour un doublon dans un sous-grille 3x3
 */
struct Erreur_sudoku {
    struct Position pos;
    int type;
};

/**
 * Represente la liste des erreurs d'un sudoku
 */
struct Liste_erreur {
    struct Erreur_sudoku erreur[MAX_ERREUR];
    int taille; 
};

/**
 * Represente les parametres a fournir aux threads de verification de ligne 
 * ou de colonne; type precise s'il s'agit d'une verification de ligne ou de colonne
 */
struct Parametres {
  int donnees[9][9];
  int type;
  struct Liste_erreur* liste_erreur;
};

/**
 * Represente les parametres a fournir aux thread de verification de sous-sudoku
 */
struct Parametres_sous_sudoku {
  struct Sous_sudoku* sous_sudoku;
  struct Liste_erreur* liste_erreur;
};

/**
 * Cree un thread qui verifie les lignes d'un sudoku
 * @param ligne represente les ligne du sudoku a verifier
 * @param liste_erreur liste dans lequel sera enregistre les erreurs detectes
 * @return 0 s'il y a une erreur ou 1 sinon 
 */
int thread_verificateur_ligne(int ligne[9][9], struct Liste_erreur* liste_erreur);

/**
 * Cree un thread qui verifie les colonnes d'un sudoku
 * @param colonne represente les colonnes du sudoku a verifier
 * @param liste_erreur liste dans lequel sera enregistre les erreurs detectes
 * @return 0 s'il y a une erreur ou 1 sinon 
 */
int thread_verificateur_colonne(int colonne[9][9], struct Liste_erreur* liste_erreur);

/**
 * Cree un thread qui verifie un sous-sudoku d'un sudoku
 * @param sous_sudoku represente un sous_sudoku du sudoku a verifier
 * @param liste_erreur liste dans lequel sera enregistre les erreurs detectes
 * @return 0 s'il y a une erreur ou 1 sinon 
 */
int thread_verificateur_sous_sudoku(struct Sous_sudoku* sous_sudoku, struct Liste_erreur* liste_erreur);

#endif