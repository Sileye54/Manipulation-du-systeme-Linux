#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "threading.h"
#include "verification.h"

int thread_verificateur_ligne(int lignes[9][9], struct Liste_erreur *liste_erreur)
{
    struct Parametres *param_ligne = malloc(sizeof(struct Parametres));
    memcpy(param_ligne->donnees, lignes, sizeof(param_ligne->donnees));
    param_ligne->liste_erreur = liste_erreur;
    param_ligne->type = 0;

    pthread_t thread_ligne;
    void *resultat_ligne;

    pthread_create(&thread_ligne, NULL, verifie_ligne_colonne, param_ligne);
    pthread_join(thread_ligne, &resultat_ligne);

    int resultat = *((int *)resultat_ligne);
    free(resultat_ligne);
    free(param_ligne);
    return resultat;
}

int thread_verificateur_colonne(int colonnes[9][9], struct Liste_erreur *liste_erreur)
{
    struct Parametres *param_colonne = malloc(sizeof(struct Parametres));
    memcpy(&param_colonne->donnees, colonnes, sizeof(param_colonne->donnees));
    param_colonne->liste_erreur = liste_erreur;
    param_colonne->type = 1;

    pthread_t thread_colonne;
    void *resultat_colonne;

    pthread_create(&thread_colonne, NULL, verifie_ligne_colonne, param_colonne);
    pthread_join(thread_colonne, &resultat_colonne);

    int resultat = *((int *)resultat_colonne);
    free(resultat_colonne);
    free(param_colonne);

    return resultat;
}

int thread_verificateur_sous_sudoku(struct Sous_sudoku *sous_sudoku, struct Liste_erreur *liste_erreur)
{
    struct Parametres_sous_sudoku *param_sous_sudoku = malloc(sizeof(struct Parametres_sous_sudoku));
    param_sous_sudoku->sous_sudoku = sous_sudoku;
    param_sous_sudoku->liste_erreur = liste_erreur;
    pthread_t thread_sous_sudoku;
    void *resultat_sous_sudoku;

    pthread_create(&thread_sous_sudoku, NULL, verifie_sous_sudoku, param_sous_sudoku);
    pthread_join(thread_sous_sudoku, &resultat_sous_sudoku);

    int resultat = *((int *)resultat_sous_sudoku);
    free(resultat_sous_sudoku);

    return resultat;
}
