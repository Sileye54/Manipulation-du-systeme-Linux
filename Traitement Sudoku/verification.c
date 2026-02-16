#include "verification.h"
void *verifie_ligne_colonne(void *arg)
{
    struct Parametres *parametres = (struct Parametres *)arg;
    int *resultat = malloc(sizeof(int));

    *resultat = 1;

    for (int i = 0; i < 9; i++)
    {
        int n[10] = {0};
        for (int j = 0; j < 9; j++)
        {
            struct Position pos;

            if (parametres->type == 0)
            {
                pos.x = i;
                pos.y = j;
            }
            else
            {
                pos.x = j;
                pos.y = i;
            }

            if (parametres->donnees[i][j] >= 1 && parametres->donnees[i][j] <= 9)
            {
                if (n[parametres->donnees[i][j]] > 0)
                {
                    if (!est_deja_trouve(parametres->liste_erreur, pos))
                    {
                        parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.x = pos.x;
                        parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.y = pos.y;
                        parametres->liste_erreur->erreur[parametres->liste_erreur->taille++].type = 0;
                    }
                    *resultat = 0;
                }

                n[parametres->donnees[i][j]]++;
            }

            if (parametres->donnees[i][j] == -1)
            {
                if (!est_deja_trouve(parametres->liste_erreur, pos))
                {
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.x = pos.x;
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.y = pos.y;
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille++].type = 1;
                }
                *resultat = 0;
            }
            else if (parametres->donnees[i][j] == -2)
            {
                if (!est_deja_trouve(parametres->liste_erreur, pos))
                {
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.x = pos.x;
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille].pos.y = pos.x;
                    parametres->liste_erreur->erreur[parametres->liste_erreur->taille++].type = 2;
                }
                *resultat = 0;
            }
        }
    }
    return resultat;
}

void *verifie_sous_sudoku(void *arg)
{
    struct Parametres_sous_sudoku *parametres_sous_sudoku = (struct Parametres_sous_sudoku *)arg;
    int *resultat = malloc(sizeof(int));
    *resultat = 1;
    int n[10] = {0};
    struct Position pos = parametres_sous_sudoku->sous_sudoku->position;

    for (int i = 0; i < 3; i++)
    {

        for (int j = 0; j < 3; j++)
        {

            int valeur = parametres_sous_sudoku->sous_sudoku->donnee[i][j];
            if (valeur >= 1 && valeur <= 9)
            {
                if (n[valeur] > 0)
                {
                    if (!est_deja_trouve(parametres_sous_sudoku->liste_erreur, pos))
                    {
                        int index = parametres_sous_sudoku->liste_erreur->taille;
                        parametres_sous_sudoku->liste_erreur->erreur[index].pos.x = i + pos.x;
                        parametres_sous_sudoku->liste_erreur->erreur[index].pos.y = j + pos.y;
                        parametres_sous_sudoku->liste_erreur->erreur[index].type = 3;
                        parametres_sous_sudoku->liste_erreur->taille++;
                    }
                    *resultat = 0;
                }
                n[valeur]++;
            }
        }
    }
    return resultat;
}

bool valider_sudoku(int tab[], int taille)
{
    for (int i = 0; i < taille; i++)
    {
        if (tab[i] != 1)
        {
            return false;
        }
    }
    return true;
}

bool est_deja_trouve(struct Liste_erreur *liste_erreur, struct Position pos)
{
    for (int i = 0; i < liste_erreur->taille; i++)
    {
        if (liste_erreur->erreur[i].pos.x == pos.x && liste_erreur->erreur[i].pos.y == pos.y)
        {
            return true;
        }
    }
    return false;
}

#include <stdio.h>

void afficher_erreur(struct Liste_erreur *liste_erreur)
{
    for (int i = 0; i < liste_erreur->taille; i++)
    {
        switch (liste_erreur->erreur[i].type)
        {
        case 0:
            printf("Il y a un doublon dans la grille 9 x 9 a la case %d %d »\n",
                   liste_erreur->erreur[i].pos.x + 1, liste_erreur->erreur[i].pos.y + 1);
            break;
        case 1:
            printf("La case (%d, %d) contient un caractère spécial non admis\n",
                   liste_erreur->erreur[i].pos.x + 1, liste_erreur->erreur[i].pos.y + 1);
            break;
        case 2:
            printf("La case (%d, %d) contient un caractère non-entier\n",
                   liste_erreur->erreur[i].pos.x + 1, liste_erreur->erreur[i].pos.y + 1);
            break;
        case 3:
            printf("Il y a un doublon dans une sous-grilles 3 x 3 a la case %d %d »\n",
                   liste_erreur->erreur[i].pos.x + 1, liste_erreur->erreur[i].pos.y + 1);
            break;
        }
    }
}
