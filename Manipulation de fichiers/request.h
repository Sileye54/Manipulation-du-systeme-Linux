#ifndef REQUEST_H_
#define REQUEST_H_
#define MAX_LINE_LENGTH 100
#define MAX_TOKEN_LENGTH 15
#define MAX_NUM_TOKEN 5
#define MAX_NUM_CLIENT 5
#define MAX_FILE_LENGTH 1024
#define CODE 0
#define FNAME 1
#define NAME 2
#define TYPE 3
#define BALANCE 4
#include <stdbool.h>
#include <stdlib.h>
struct Token {
    char value[MAX_TOKEN_LENGTH];
    unsigned int token_pos;
    bool is_locked;
};
struct Client {
    struct Token token[MAX_NUM_TOKEN];
    size_t line_length;
    unsigned int line_pos;
    bool is_locked;
};
struct Client_list {
    struct Client client[MAX_NUM_CLIENT];
    unsigned int nb_client;
};
/**
 * Affiche les details d'un compte client
 * @param file le fichier contenant les donnees du clients
 */
void check_account(int *file);

/**
 * Retire un montant du compte
 * @param file le fichier contenant les donnees du clients
 */
void withdraw(int *file);

/**
 * Dépose un montant dans le compte
 * @param file le fichier contenant les donnees du clients
 */
void deposit(int *file);

/**
 * Supprime un client du fichier
 * @param file le fichier contenant les donnees du clients
 */
void delete_client(int *file);

/**
 * Affiche un attribut du client
 * @param file le fichier contenant les donnees des clients
 */
void show_attribute(int *file);

/**
 * Recupére le montant a retiré du compte
 * @param amount pointeur qui va contenir l'adresse du montant a retiré
 * @param client_list compte du client a debité
 */
void get_withdraw_amount(char *amount, struct Client *client);

/**
 * Recupére le montant a ajouté dans le compte
 * @param amount pointeur qui va contenir l'adresse du montant a ajouté
 * @param client_list compte du client a debité
 */
void get_deposit_amount(char *amount);

/**
 * Vérifie si une entrée de l'utilisateur est valide
 * @param input l'entree a vérifier
 * @return true si valide et false sinon
 */
bool is_input_valid(char *input);

/**
 * Recupere le code du client saisi par l'utilisateur
 * @param code pointeur contenant l'adresse du code saisi
 */
void get_code(char *code);

/**
 * Recupére tous les attributs de tous les clients
 * @param file le fichier contenant les donnees des clients
 * @param client_list un tableau de clients contenant les donnees extraites du fichier
 */
void get_all_tokens(int *file, struct Client_list *client_list);

/**
 * Recupére les attribut d'un client a partir de la liste des client
 * @param file le fichier contenant les donnees des clients
 * @param client_list un tableau de clients contenant les donnees extraites du fichier
 * @return les attributs d'un client
 */
struct Client *get_client_tokens(struct Client_list *client_list);

/**
 * Vérifie si le fichier est verouillé
 * @param file le fichier a vérifié
 * @return true si verrouillé false sinon
 */
bool is_file_locked(int *file);

/**
 * Vérifie si une partie du fichier est verouillé
 * @param file le fichier a vérifié
 * @param pos position de debut de la partie a verifie
 * @param length la taille a verifie
 * @return true si verrouillé false sinon
 */
bool is_locked(int *file, unsigned int pos, unsigned int length);

/**
 * Réecris le fichier avec de nouvelles donnees
 * @param file le fichier a modife
 * @param client_list les donnees a ecrire dans le fichier
 */
void rewrite_file(int *file, struct Client_list *client_list);

/**
 * Recupere les donnees a partir d'une ligne
 * @param file le fichier
 * @param line la ligne a decoupe
 * @param client_list qui va contenir tous les client de la ligne
 * @param pos_line la position de debut de la ligne dans le fichier
 *
 */
void parse_line(int *file, char *line, struct Client_list
     *client_list, unsigned int *pos_line);


/**
 * Recupere les donnees a partir d un fichier
 * @param file le fichier
 * @param client_list qui va contenir tous les client du fichier
 */
void load_from_file(int *file, struct Client_list *client_list);

/**
 * Recupere le choix de l'utilisateur
 * @param number_of_choice le nombre de choix valide
 */
unsigned int get_choice(int number_of_choice);

/**
 * Affiche les informations du client
 * @param client les donnees du client
 */
void print_client_info(const struct Client *client);

/**
 * Verrouille un nombre d'octet du fichier a partir d'une position du fichier
 * @param file le fichier
 * @param len la taille d'octet a verouiller
 * @param pos position de depart du verrouillage
 */
void lock(int *file, size_t len, unsigned int pos);

/**
 * Deverrouille un nombre d'octet du fichier a partir d'une position du fichier
 * @param file le fichier
 * @param len le nombre d'octet a deverouiller
 * @param pos position de depart du deverrouillage
 */
void unlock(int *file, size_t len,unsigned int pos);

#endif
