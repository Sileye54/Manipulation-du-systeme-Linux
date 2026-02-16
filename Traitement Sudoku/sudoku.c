#include <stdio.h>
#include <stdlib.h>
#include "extraction.h"
#include "threading.h"
#include "verification.h"
#define NB_THREAD 11
int main()
{

    struct Sudoku tab_sudoku[MAX_SUDOKU];
    int nb_sudoku = extraire_sudoku(tab_sudoku);

    for (int i = 0; i < nb_sudoku; i++)
    {
        printf("Traitement du Sudoku %d: \n", i + 1);
        printf("---------------------\n");
        int tab_verification[NB_THREAD] = {0};
        struct Parsed_sudoku parsed_sudoku;
        struct Liste_erreur liste_erreur;
        liste_erreur.taille = 0;
        if (tab_sudoku[i].est_complet)
        {
            decouper_sudoku(tab_sudoku[i].sudoku, &parsed_sudoku);
            for (int j = 0; j < 9; j++)
            {
                tab_verification[j + 2] = thread_verificateur_sous_sudoku(&parsed_sudoku.tab_sous_sudoku[j], &liste_erreur);
            }
            tab_verification[0] = thread_verificateur_ligne(tab_sudoku[i].sudoku, &liste_erreur);
            tab_verification[1] = thread_verificateur_colonne(parsed_sudoku.tab_colonne, &liste_erreur);

            if (valider_sudoku(tab_verification, NB_THREAD))
            {
                printf("Bravo! Votre Sudoku %d est valide! \n", i + 1);
            }
            else
                afficher_erreur(&liste_erreur);
        }
        else if (!tab_sudoku[i].est_ligne_complet)
            printf("Les lignes du sudoku %d sont incompletes \n", i + 1);
        else
            printf("La taille de la grille de Sudoku devrait être 9x9 \n");
        if(i +1 != nb_sudoku)
            printf("\n");
    }
}
