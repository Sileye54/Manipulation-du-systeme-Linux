#include <stdio.h>
#include <stdlib.h>
#include "extraction.h"

int extraire_sudoku(struct Sudoku tab_sudoku[MAX_SUDOKU]) {
    char ligne[100];
    int nb_sudoku = 0;
    int ligne_courante = 0;
    int nb_valeur = 0;

    while (fgets(ligne, sizeof(ligne), stdin)) {
        if (ligne[0] == '\n' || ligne[0] == '\r') {
            if (ligne_courante == 9) {
                tab_sudoku[nb_sudoku].est_complet = (nb_valeur == NB_VALEUR_SUDOKU);
                nb_valeur = 0;
                nb_sudoku++;
                ligne_courante = 0;
            }
            else{
                tab_sudoku[nb_sudoku].est_complet = false;
                nb_valeur = 0;
                nb_sudoku++;
                ligne_courante = 0;
            }
            continue;
        }

        int colonne = 0;
        for (int i = 0; ligne[i] != '\0' && colonne < 9; i++) {
            char c = ligne[i];
            if (isspace(c))
                continue;

            if (c >= '1' && c <= '9') {
                tab_sudoku[nb_sudoku].sudoku[ligne_courante][colonne] = c - '0';
                colonne++;
                nb_valeur++;
            } else if (!isalpha(c) && !isdigit(c)) {
                tab_sudoku[nb_sudoku].sudoku[ligne_courante][colonne] = -1;
                colonne++;
                nb_valeur++;
            } else {
                tab_sudoku[nb_sudoku].sudoku[ligne_courante][colonne] = -2;
                colonne++;
                nb_valeur++;
            }
        }

        ligne_courante++;
    }

    if (ligne_courante == 9) {
        tab_sudoku[nb_sudoku].est_complet = (nb_valeur == NB_VALEUR_SUDOKU);
        tab_sudoku[nb_sudoku].est_ligne_complet = true;
        nb_sudoku++;
    } else if (ligne_courante < 9) {
        tab_sudoku[nb_sudoku].est_complet = false;
        tab_sudoku[nb_sudoku].est_ligne_complet = false;
        nb_sudoku++;
    }

    return nb_sudoku;
}


void extraire_sous_sudoku(int sudoku[9][9], struct Parsed_sudoku *parsed_sudoku)
{
    for (int i = 0; i < 9; i++)
    {
        int debut_ligne = (i / 3) * 3;
        int debut_colonne = (i % 3) * 3;

        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                parsed_sudoku->tab_sous_sudoku[i].donnee[j][k] =
                    sudoku[debut_ligne + j][debut_colonne + k];
            }
        }

        parsed_sudoku->tab_sous_sudoku[i].position.x = debut_ligne;
        parsed_sudoku->tab_sous_sudoku[i].position.y = debut_colonne;
    }
}


void decouper_sudoku(int sudoku[9][9], struct Parsed_sudoku *parsed_sudoku)
{
    extraire_sous_sudoku(sudoku, parsed_sudoku);
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            parsed_sudoku->tab_colonne[j][i] = sudoku[i][j];
        }
    }
}
