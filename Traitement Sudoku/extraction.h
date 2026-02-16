#ifndef EXTRACTION_H
#define EXTRACTION_H
#include <stdbool.h>
#include <ctype.h>
#define MAX_SUDOKU 100
#define NB_VALEUR_SUDOKU 81

/**
 * Represente un sudoku
 * un tableau a deux dimension pour les valeurs du sudoku
 * et un bool qui indique si le sudo est complet ou pas
 */
struct Sudoku{
    int sudoku[9][9];
    bool est_complet;
    bool est_ligne_complet;
};

/**
 * Represente une position dans un sudoku
 * 
 */
struct Position {
    int x;
    int y;

};

/**
 * Represente un sous-sudoku
 * donnee est un tableau 3x3 avec les valeurs du sous-sudoku
 * position contient la ligne de debut et la colonne de debut du sous-sudoku
 */
struct Sous_sudoku{
    int donnee[3][3];
    struct Position position;
};

/**
 * Represente un sudoku decoupe avec un tableau de sous-sudoku
 *  et un tableau de colonne
 */
struct Parsed_sudoku
{
    struct Sous_sudoku tab_sous_sudoku[9];
    int tab_colonne[9][9];
};

/**
 * Permet d'extraire un ou des sudoku(s) sur l'entree standard
 * @param tab_sudoku un tableau dans lequel les sudokus seront stockes
 * @return le nombre de sudoku extrait
 */
int extraire_sudoku(struct Sudoku tab_sudoku[MAX_SUDOKU]);

/**
 * Permet d'extraire des sous-grille 3x3 d'un sudoku 9x9
 * @param parsed_sudoku structure de donnees dans lequel les sous-sudokus seront stockes
 * @param sudoku a partir du quel les sous-sudoku seront extraits
 */
void extraire_sous_sudoku(int sudoku[9][9], struct Parsed_sudoku *parsed_sudoku);

/**
 * Permet de recuperer les sous-sudokus est les colonnes d'un sudoku
 * @param parsed_sudoku structure de donnees dans lequel les sous-sudokus et les colonnes seront stockes
 * @param sudoku a partir du quel les sous-sudoku seront extraits
 */
void decouper_sudoku(int sudoku[9][9], struct Parsed_sudoku *parsed_sudoku);

#endif