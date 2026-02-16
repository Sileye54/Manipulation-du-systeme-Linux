#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include <ctype.h>
#include <sys/stat.h>
#include <errno.h>
#include <signal.h>
#include <semaphore.h>
#define POS_NUM_CLIENT 7
#define MAX_CLIENT 10
#define TAILLE_MAX_TOKEN 5
#define TAILLE_MAX_REQUETE 100
#define TAILLE_MAX_FIGURE 20
#define TAILLE_MAX_OPERATION 20
#define NB_TOKENS_VALIDE 5
#define TUBE_CLIENT "tube_client"
#define TUBE_SERVEUR "tube_serveur"
#define ARCHIVE_CLIENTS "archive_clients"

/**
 * Structure représentant une requête du client
 *
 */
struct Requete
{
    float dim1;
    float dim2;
    char figure[TAILLE_MAX_TOKEN];
    char operation[TAILLE_MAX_TOKEN];
    int num_client;
};

/**
 * Structure représentant la réponse du serveur
 */
struct Reponse
{
    float resultat;
    char figure[TAILLE_MAX_FIGURE];
    char operation[TAILLE_MAX_OPERATION];
};

/**
 * Structure pour stocker le nombre de requêtes par client
 */
struct Score
{
    int nb_requete[MAX_CLIENT];
    int nb_client;
};
/**
 * Structure pour stocker les PID des clients
 */
struct Liste_pid
{
    int pid[MAX_CLIENT];
    int nb_pid;
};
struct Liste_client
{
    int nb_client;
    struct Liste_pid liste_pid;
};

/**
 * Envoie un message au client via le tube
 *
 * @param message Le message à envoyer
 */
void envoyer_message(const char *message)
{
    int fd_client = open(TUBE_CLIENT, O_WRONLY);
    if (fd_client == -1)
    {
        fprintf(stderr, "Erreur: Ouverture tube client");
        exit(1);
    }
    if (write(fd_client, message, strlen(message)) == -1)
    {
        fprintf(stderr, "Erreur: Ecriture dans le tube client");
        close(fd_client);
        exit(1);
    }
    close(fd_client);
}

/**
 * Calcul le périmètre ou la surface d'une figure géométrique
 * @param requete La requête contenant les dimensions et la figure
 * @param reponse Structure de donnée qui va contenir le résultat du calcul
 * @return 0 si le calcul a réussi, 1 si une erreur est survenue
 */
int calculer_perimetre(struct Requete *requete, struct Reponse *reponse)
{
    if (strcmp(requete->figure, "C") == 0)
    {
        if (requete->dim1 == requete->dim2)
        {
            reponse->resultat = 4 * requete->dim1;
            char *figure = "carre";
            strncpy(reponse->figure, figure, strlen(figure));
        }
        else
        {
            envoyer_message("Erreur: Les côtés du carre doivent etre egaux\n");
            return 1;
        }
    }
    else if (strcmp(requete->figure, "R") == 0)
    {
        if (requete->dim1 != requete->dim2)
        {
            reponse->resultat = 2 * (requete->dim1 + requete->dim2);
            char *figure = "rectangle";
            strncpy(reponse->figure, figure, strlen(figure));
        }
        else
        {
            envoyer_message("Erreur: Les côtés du rectangle doivent etre differents\n");
            return 1;
        }
    }
    else if (strcmp(requete->figure, "T") == 0)
    {
        envoyer_message("Le calcul du périmètre d'un triangle n'est pas disponible\n");
        return 1;
    }
    else if (strcmp(requete->figure, "Cr") == 0)
    {
        if (requete->dim1 != requete->dim2)
        {
            reponse->resultat = 2 * M_PI * requete->dim1;
            char *figure = "cercle";
            strncpy(reponse->figure, figure, strlen(figure));
        }
        else
        {
            envoyer_message("Erreur: Les rayons du cercle doivent etre egaux \n");
            return 1;
        }
    }
    else
    {
        char message_erreur[100];
        snprintf(message_erreur, sizeof(message_erreur), "Figure '%s' non reconnue\n", requete->figure);
        envoyer_message(message_erreur);

        return 1;
    }
    return 0;
}

/**
 * Calcule la surface d'une figure géométrique
 * @param requete La requête contenant les dimensions et la figure
 * @param reponse Structure de donnée qui va contenir le résultat du calcul
 * @return 0 si le calcul a réussi, 1 si une erreur est survenue
 */
int calculer_surface(struct Requete *requete, struct Reponse *reponse)
{
    if (strcmp(requete->figure, "C") == 0)
    {
        if (requete->dim1 == requete->dim2)
        {
            reponse->resultat = requete->dim1 * requete->dim1;
            char *figure = "carre";
            strncpy(reponse->figure, figure, strlen(figure));
        }
        else
        {
            envoyer_message("Erreur: Les côtés du carre doivent etre egaux\n");
            return 1;
        }
    }
    else if (strcmp(requete->figure, "R") == 0)
    {
        if (requete->dim1 != requete->dim2)
        {
            reponse->resultat = requete->dim1 * requete->dim2;
            char *figure = "rectangle";
            strncpy(reponse->figure, figure, strlen(figure));
        }
        else
        {
            envoyer_message("Erreur: Les côtés du rectangle doivent etre differents\n");
            return 1;
        }
    }
    else if (strcmp(requete->figure, "T") == 0)
    {
        reponse->resultat = (requete->dim1 * requete->dim2) / 2.0;
        char *figure = "triangle";
        strncpy(reponse->figure, figure, strlen(figure));
    }
    else if (strcmp(requete->figure, "Cr") == 0)
    {
        if (requete->dim1 == requete->dim2)
        {
            reponse->resultat = M_PI * requete->dim1 * requete->dim1;
            char *figure = "cercle";
            strncpy(reponse->figure, figure, strlen(figure));
        }

        else
        {
            envoyer_message("Erreur: Les rayons du cercle doivent etre egaux \n");
            return 1;
        }
    }
    else
    {
        char message_erreur[100];
        snprintf(message_erreur, sizeof(message_erreur), "Figure '%s' non reconnue\n", requete->figure);
        envoyer_message(message_erreur);

        return 1;
    }
    return 0;
}

/**
 * Ecrit la réponse du serveur dans le tube client
 * @param reponse La structure Reponse contenant le résultat du calcul
 */
void envoyer_reponse_requete(struct Reponse *reponse)
{
    char message[TAILLE_MAX_REQUETE];
    int fd_client = open(TUBE_CLIENT, O_WRONLY);
    if (fd_client == -1)
    {
        fprintf(stderr, "Erreur: Ouverture tube client");
        exit(1);
    }
    sprintf(message, "La %s du %s est %.2f\n",
            reponse->operation, reponse->figure, reponse->resultat);
    if (write(fd_client, message, strlen(message)) == -1)
    {
        fprintf(stderr, "Erreur: Ecriture dans le tube client");
        close(fd_client);
        exit(1);
    }
    close(fd_client);
}

/**
 * Archive la requête et la réponse dans un fichier
 * @param requete La requête du client
 * @param reponse La réponse du serveur
 */
void archiver(struct Requete *requete, struct Reponse *reponse)
{
    char archive[1024];
    snprintf(archive, sizeof(archive),
             "Client_%d a demande la %s d'un %s avec les dimensions %.2f et %.2f et la reponse est %.2f\n",
             requete->num_client,
             reponse->operation,
             reponse->figure,
             requete->dim1,
             requete->dim2,
             reponse->resultat);
    int fd = open(ARCHIVE_CLIENTS, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1)
    {
        fprintf(stderr, "Erreur: Ouverture ou création du fichier");
        exit(1);
    }
    write(fd, archive, strlen(archive));
    close(fd);
}

/**
 * Repond au client en fonction de la requête
 * @param requete La requête du client
 */
void traiter_requete_client(struct Requete *requete)
{
    struct Reponse reponse = {0};
    if (strcmp(requete->operation, "Su") == 0)
    {
        if (calculer_surface(requete, &reponse) == 0)
        {
            sprintf(reponse.operation, "surface");
            envoyer_reponse_requete(&reponse);
            archiver(requete, &reponse);
        }
    }
    else if (strcmp(requete->operation, "Pr") == 0)
    {
        if (calculer_perimetre(requete, &reponse) == 0)
        {
            sprintf(reponse.operation, "perimetre");
            envoyer_reponse_requete(&reponse);
            archiver(requete, &reponse);
        }
    }
    else
    {
        envoyer_message("Erreur: Operation inconnue\n");
    }
}

/**
 * Decoupe la requête en tokens et les stocke dans la structure Requete
 * @param message La requête à découper
 * @param requete La structure Requete pour stocker les tokens
 * @return 0 si la requête est valide, 1 sinon
 */

int decouper_requete(const char *message, struct Requete *requete)
{
    char buffer[TAILLE_MAX_REQUETE];
    strncpy(buffer, message, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    char *tokens[NB_TOKENS_VALIDE];
    int nb_tokens = 0;
    char *token = strtok(buffer, ",");
    while (token != NULL && nb_tokens < NB_TOKENS_VALIDE)
    {
        tokens[nb_tokens++] = token;
        token = strtok(NULL, ",");
    }
    if (nb_tokens != NB_TOKENS_VALIDE || token != NULL)
    {
        envoyer_message("Nombre de tokens invalide\n");
        return 1;
    }
    requete->dim1 = atoi(tokens[0]);
    requete->dim2 = atoi(tokens[1]);
    if (requete->dim1 == 0 || requete->dim2 == 0)
    {
        envoyer_message("La dimension doit être superieur a 0\n");
        return 1;
    }
    strncpy(requete->operation, tokens[2], sizeof(requete->operation) - 1);
    requete->operation[sizeof(requete->operation) - 1] = '\0';
    strncpy(requete->figure, tokens[3], sizeof(requete->figure) - 1);
    requete->figure[sizeof(requete->figure) - 1] = '\0';
    requete->num_client = atoi(tokens[4]);
    return 0;
}

int recuperer_score(struct Score *score)
{
    FILE *fichier = fopen(ARCHIVE_CLIENTS, "r");
    if (!fichier)
    {
        if (errno == ENOENT)
        {
            fprintf(stderr, "Aucune requête effectuée par le serveur\n");
            return 1;
        }
        else
        {
            fprintf(stderr, "Erreur: Ouverture du fichier archive_client");
            exit(1);
        }
    }
    char ligne[TAILLE_MAX_REQUETE];
    while (fgets(ligne, TAILLE_MAX_REQUETE, fichier))
    {
        int num_client;
        if (sscanf(ligne, "Client_%d", &num_client) == 1)
        {
            score->nb_requete[num_client]++;
        }
    }
    fclose(fichier);
    return 0;
}

/**
 *  Affiche le nombre de requêtes effectuées par chaque client
 *  et arrete le serveur et les processus clients
 *  @param liste_pid La liste des PID des clients
 */
void eteindre_serveur(struct Liste_pid *liste_pid)
{
    struct Score score = {0};
    if (recuperer_score(&score) == 0)
    {
        for (int i = 0; i < MAX_CLIENT; i++)
        {
            if (score.nb_requete[i] > 0)
                printf("Client %d : %d questions\n", i, score.nb_requete[i]);
        }
    }
    for (int i = 0; i < liste_pid->nb_pid; i++)
    {
        kill(liste_pid->pid[i], SIGTERM);
    }
    printf("Merci d’utiliser mon service\n");
}

/**
 * Connecte le client au serveur en lisant son PID depuis le tube serveur
 * et lui assigne un numéro de client unique
 * @param fd_serveur Le descripteur de fichier du tube serveur
 */
void connecter_client(const int fd_serveur, struct Liste_client *liste_client)
{
    char pid_client[TAILLE_MAX_REQUETE];
    envoyer_message("OK");
    int n;
    do
    {
        n = read(fd_serveur, pid_client, sizeof(pid_client) - 1);
    } while (n == 0);
    pid_client[n] = '\0';
    liste_client->liste_pid.pid[liste_client->liste_pid.nb_pid] = atoi(pid_client);
    liste_client->liste_pid.nb_pid++;
    char num_client[TAILLE_MAX_REQUETE];
    snprintf(num_client, sizeof(num_client), "%d", ++liste_client->nb_client);
    envoyer_message(num_client);
}

/**
 * Crée un tube nommé si il n'existe pas
 *
 * @param nom_tube Le nom du tube à créer
 */
void creer_tube(const char *nom_tube)
{
    if (access(nom_tube, F_OK) == -1)
    {
        if (mkfifo(nom_tube, 0666) != 0)
        {
            fprintf(stderr, "Erreur: Création du tube %s", nom_tube);
            exit(1);
        }
    }
}

/**
 * Supprime les fichiers temporaires et les tubes
 */
void nettoyer_fichiers()
{
    unlink(TUBE_CLIENT);
    unlink(TUBE_SERVEUR);
    sem_unlink("/acces_serveur");
}

int main()
{
    unlink(ARCHIVE_CLIENTS);
    nettoyer_fichiers();
    struct Liste_client liste_client = {0};
    struct Requete requete;
    char message[TAILLE_MAX_REQUETE];
    creer_tube(TUBE_CLIENT);
    creer_tube(TUBE_SERVEUR);
    printf("Serveur en cours d'exécution...\n");
    int fd_serveur = open(TUBE_SERVEUR, O_RDONLY);
    if (fd_serveur == -1)
    {
        fprintf(stderr, "Erreur: Ouverture du tube serveur\n");
        exit(1);
    }
    while (1)
    {
        memset(message, 0, sizeof(message));
        ssize_t n = read(fd_serveur, message, sizeof(message) - 1);
        if (n > 0)
        {
            message[n] = '\0';
            if (strcmp(message, "CONNEXION") == 0)
                connecter_client(fd_serveur, &liste_client);
            else if (strcmp(message, "FINFIN") == 0)
            {
                eteindre_serveur(&liste_client.liste_pid);
                break;
            }
            else if (strcmp(message, "FIN") == 0)
                printf("Un client a fermé la connexion\n");
            else if (decouper_requete(message, &requete) == 0)
                traiter_requete_client(&requete);
        }
        else if (n < 0)
        {
            fprintf(stderr, "Erreur de lecture de la requete client\n");
            exit(1);
            break;
        }
        else
        {
            continue;
        }
    }
    close(fd_serveur);
    nettoyer_fichiers();
    return 0;
}