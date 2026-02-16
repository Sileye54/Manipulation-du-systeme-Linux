#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include <regex.h>
#include <sys/file.h>
#include <semaphore.h>
#include <poll.h>
#include <pthread.h>

#define TAILLE_LIGNE_MAX 1024
#define TAILLE_MAX_REQUETE 100
#define TUBE_CLIENT "tube_client"
#define TUBE_SERVEUR "tube_serveur"
#define SERVEUR_NON_DISPONIBLE "Erreur aucun serveur disponible\n"
#define ECHEC_CONNEXION "Connexion échouée veuillez réessayer\n"

// Semaphore pour gérer l'accès au tube
sem_t *sem = NULL;

/**
 * Supprime les espaces et les tabulations d'un message
 * @param message Le message à traiter
 */
void supprimer_espaces(char *message)
{
    char temp[TAILLE_LIGNE_MAX];
    int j = 0;
    for (int i = 0; message[i] != '\0'; i++)
    {
        if (message[i] != ' ' && message[i] != '\t')
        {
            temp[j++] = message[i];
        }
    }
    temp[j] = '\0';
    strcpy(message, temp);
}

/**
 * Vérifie la connexion au serveur en créant un thread
 * qui vérifie a chaque seconde si le tube serveur est accessible
 */
void* verifier_connexion_serveur()
{
    while (1)
    {
        int fd_serveur = open(TUBE_SERVEUR, O_WRONLY | O_NONBLOCK);

        if (fd_serveur == -1 && errno == ENXIO)
        {
            fprintf(stderr, "Erreur: Connexion au serveur perdue\n");
            exit(1);
        }

            close(fd_serveur);

        sleep(1);
    }

    return NULL;
}

/**
 * Vérifie si le format du message est valide
 * Le format attendu est: "dim1, dim2, figure, operation"
 * où dim1 et dim2 sont des entiers, figure et operation sont des mots
 * @param message Le message à vérifier
 * @return true si le format est valide, false sinon
 */
bool verifier_format(const char *message)
{
    regex_t regex;
    const char *pattern = "^\\s*[0-9]+\\s*,\\s*[0-9]+\\s*,\\s*\\w+\\W?\\s*,\\s*\\w+\\W?\\s*$";

    if (regcomp(&regex, pattern, REG_EXTENDED | REG_NOSUB) != 0)
        return false;

    int ret = regexec(&regex, message, 0, NULL, 0);
    regfree(&regex);
    return ret == 0;
}

/**
 * Envoie une requête au serveur via le tube
 * @param requete La requête à envoyer
 */
void envoyer_requete(const char *requete)
{
    int fd_serveur = open(TUBE_SERVEUR, O_WRONLY | O_NONBLOCK);
    if (fd_serveur == -1)
    {
        if (errno == ENXIO)
        {
            fprintf(stderr, SERVEUR_NON_DISPONIBLE);
            exit(1);
        }
        fprintf(stderr, "Erreur d'ouverture tube serveur");
        exit(1);
    }

    sem_wait(sem);

    if (write(fd_serveur, requete, strlen(requete)) == -1)
    {
        fprintf(stderr, "Erreur d'écriture tube serveur");
        exit(1);
    }
    close(fd_serveur);
}

/**
 * Récupère la réponse du serveur depuis le tube client
 * @return La réponse du serveur
 */
char *recuperer_reponse()
{
    int fd_client = open(TUBE_CLIENT, O_RDONLY | O_NONBLOCK);
    if (fd_client == -1)
    {
        fprintf(stderr, "Erreur d'ouverture tube client");
        exit(1);
    }

    char reponse[TAILLE_MAX_REQUETE];
    ssize_t n;
    do
    {
        n = read(fd_client, reponse, sizeof(reponse) - 1);
    } while (n <= 0);
    reponse[n] = '\0';
    close(fd_client);
    sem_post(sem);
    return strdup(reponse);
}

/**
 * Établit la connexion au serveur en recevant le numero du client
 * fournis par le serveur
 * @return Le numéro du client
 */
int connection_serveur()
{
    printf("Connexion au serveur...\n");
    sleep(1);
    if (access(TUBE_SERVEUR, F_OK) == -1)
    {
        fprintf(stderr, SERVEUR_NON_DISPONIBLE);
        exit(1);
    }
    if (access(TUBE_CLIENT, F_OK) == -1)
    {
        fprintf(stderr, SERVEUR_NON_DISPONIBLE);
        exit(1);
    }
    envoyer_requete("CONNEXION");
    char *reponse = recuperer_reponse();
    if (strcmp(reponse, "OK") != 0)

    {
        fprintf(stderr, ECHEC_CONNEXION);
        printf("reponse_ok: %s\n", reponse);
        free(reponse);
        exit(1);
    }
    free(reponse);
    char pid_client[TAILLE_MAX_REQUETE];
    snprintf(pid_client, sizeof(pid_client), "%d", getpid());
    envoyer_requete(pid_client);
    reponse = recuperer_reponse();
    int num_client = atoi(reponse);
    free(reponse);
    if (num_client < 1)
    {
        fprintf(stderr, ECHEC_CONNEXION);
        printf("reponse num: %d\n", num_client);
        exit(1);
    }
    printf("Connexion reussie\n");
    printf("Vous êtes le client numéro %d\n", num_client);
    printf("Veuillez entrer votre requête:\n");
    return num_client;
}

int main()
{
    char message[TAILLE_MAX_REQUETE];
    char requete[TAILLE_LIGNE_MAX];
    sem = sem_open("/acces_serveur", O_CREAT, 0666, 1);
    if (sem == SEM_FAILED)
    {
        fprintf(stderr, "Erreur ouverture du sémaphore\n");
        exit(1);
    }
    int num_client = connection_serveur();

    while (1)
    {
        pthread_t thread_verifieur_connexion;
        pthread_create(&thread_verifieur_connexion, NULL, verifier_connexion_serveur, NULL);
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        if (strcmp(message, "FIN") == 0)
        {
            envoyer_requete(message);
            sem_post(sem);
            printf("Au revoir\n");
            break;
        }
        else if (strcmp(message, "FINFIN") == 0)
        {
            envoyer_requete(message);
            sem_post(sem);
        }
        else
        {
            if (verifier_format(message))
            {
                supprimer_espaces(message);
                snprintf(requete, sizeof(requete), "%s,%d", message, num_client);
                envoyer_requete(requete);
                char *reponse = recuperer_reponse();
                printf("%s", reponse);
                free(reponse);
            }
            else
            {
                fprintf(stderr, "Format de requête invalide Veuillez recommencer\n");
            }
        }
    }

    return 0;
}
