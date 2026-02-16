#include "request.h"

#include <ctype.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
void check_account(int *file) {
    struct Client_list client_list;
    load_from_file(file, &client_list);
    struct Client *client = get_client_tokens(&client_list);
    if (client == NULL)
        return;
    if (client->is_locked && client->token[BALANCE].is_locked) {
        printf(
            "L'enregistrement de ce client actuellement "
            "verrouillé Veuillez reesayer plus tard\n");
        return;
    }
    print_client_info(client);
}

void withdraw(int *file) {
    char amount[MAX_TOKEN_LENGTH];
    struct Client_list client_list;
    load_from_file(file, &client_list);
    struct Client *client = get_client_tokens(&client_list);
    if (client == NULL)
        return;
    if (client->is_locked) {
        printf(
            "L'enregistrement de ce client actuellement "
            "verrouillé Veuillez reesayer plus tard\n");
        return;
    }
    lock(file, client->line_length, client->line_pos);

    get_withdraw_amount(amount, client);
    sprintf(client->token[BALANCE].value, "%d", 
        atoi(client->token[BALANCE].value) - atoi(amount));
    rewrite_file(file, &client_list);
    print_client_info(client);
    unlock(file, client->line_length,client->line_pos);
    return;
}

void deposit(int *file) {
    char amount[MAX_TOKEN_LENGTH];
    struct Client_list client_list;
    load_from_file(file, &client_list);
    struct Client *client = get_client_tokens(&client_list);
    if (client == NULL)
        return;
    if (client->is_locked) {
        printf(
            "L'enregistrement de ce client actuellement "
            "verrouillé Veuillez reesayer plus tard\n");
        return;
    }
    lock(file, strlen(client->token[BALANCE].value), 
    client->token[BALANCE].token_pos);

    get_deposit_amount(amount);
    sprintf(client->token[BALANCE].value, "%d",
         atoi(client->token[BALANCE].value) + atoi(amount));
    rewrite_file(file, &client_list);
    print_client_info(client);
    unlock(file, strlen(client->token[BALANCE].value),
client->token[BALANCE].token_pos);
}

void delete_client(int *file) {
    if (is_locked(file, 0, 0)) {
        printf(
            "Le fichier est actuellement "
            "verrouillé Veuillez reesayer plus tard\n");
        return;
    }
    lock(file, 0, 0);
    struct Client_list client_list;
    load_from_file(file, &client_list);
    struct Client *client = get_client_tokens(&client_list);
    if (client == NULL){
        unlock(file, 0,0);
        return;
    }
        

    for (unsigned int i = 0; i < MAX_NUM_TOKEN; i++) {
        strcpy(client->token[i].value, "");
    }
    rewrite_file(file, &client_list);
    unlock(file, 0,0);
}

void show_attribute(int *file) {
    unsigned int choice;
    struct Client_list client_list;
    load_from_file(file, &client_list);
    struct Client *client = get_client_tokens(&client_list);
    if (client == NULL)
        return;
    printf("Quel attribut voulez-vous consulter ?:\n");
    printf("1. Nom\n");
    printf("2. Prenom\n");
    printf("3. Solde\n");
    printf("Faite votre choix: \n");
    choice = get_choice(3);
   switch (choice) {
    case 1:
        if(client->token[NAME].is_locked)
            printf("Le nom est actuellement verrouillé.\n");
        else
            printf("Le nom du client est : %s\n", 
            client->token[NAME].value);
        break;
    case 2:
        if(client->token[FNAME].is_locked)
            printf("Le prenom est actuellement verrouillé.\n");
        else
             printf("Le prenom du client est : %s\n", 
            client->token[FNAME].value);
        break;
    case 3:
        if (client->token[BALANCE].is_locked)
            printf("Le solde est actuellement verrouillé.\n");
        else
            printf("Le solde du client est : %s\n", 
                client->token[BALANCE].value);
        break;
    default:
        return;
}

}

void get_code(char *code) {
    printf("Entrez le code du client:");
    scanf("%s", code);
    while (!is_input_valid(code) && strcmp(code, "q") != 0) {
        printf(
            "Erreur: Le code doit etre un nombre"
            " entier positif;\n"
            "Veuillez recommencez: ou appuyer sur q pour quitter\n");
        while (getchar() != '\n');
        scanf("%s", code);
    }
    return;
}

bool is_input_valid(char *input) {
    if (*input == '0' && *(input + 1) == '\0')
        return true;
    if (*input < '1' || *input > '9'||
        *input == '-')
        return false;
    ++input;
    while (*input != '\0') {
        if (!isdigit(*input))
            return false;
        ++input;
    }
    return true;
}

struct Client *get_client_tokens(struct Client_list *client_list) {
    char code[MAX_TOKEN_LENGTH];
    get_code(code);
    if (strcmp(code, "q") == 0)
        return NULL;

    for (unsigned int i = 0; i < client_list->nb_client; i++) {
        if (strcmp(code, client_list->client[i].token[CODE].value) == 0)
            return &client_list->client[i];
    }
    printf("Désolé ce client n'existe pas\n");
    return NULL;
}

void get_withdraw_amount(char *amount, struct Client *client) {
    printf("Entrez le montant a retirer\n");
    scanf("%s", amount);
    while (!is_input_valid(amount) || atoi(amount)==0) {
        printf(
            "Erreur: Montant invalide; Veuillez recommencez:\n");
        scanf("%s", amount);
    }
    if (atoi(amount) > atoi(client->token[BALANCE].value)) {
        printf("Solde insuffisant, Au revoir\n");
        exit(1);
    }

    

}

void get_deposit_amount(char *amount) {
    printf("Entrez le montant a deposer\n");
    scanf("%s", amount);
    while (!is_input_valid(amount)|| atoi(amount)==0) {
        printf(
            "Erreur: Montant invalide; Veuillez recommencez:\n");
        scanf("%s", amount);
    }
}

unsigned int get_choice(int number_of_choice) {
    char input[MAX_TOKEN_LENGTH];
    bool okay = false;
    do {
        scanf("%s", input);
        if ((atoi(input) >= 1 && atoi(input) <= number_of_choice)) {
            okay = true;
        } else if(strcmp(input,"0")==0){
			okay=true;
		}

		 else {
            printf("Erreur choix invalide; " 
			"Veuillez recommencer ou appuyer "
			 "sur 0 pour quitter:\n");
            while (getchar() != '\n');
        }
    } while (!okay);
    return atoi(input);
}

void rewrite_file(int *file, struct Client_list *client_list) {
    ftruncate(*file, 0);
    lseek(*file, 0, SEEK_SET);

    for (unsigned int i = 0; i < client_list->nb_client; i++) {
        struct Client *client = &client_list->client[i];

        for (unsigned int j = 0; j < MAX_NUM_TOKEN; j++) {
            size_t len = strlen(client->token[j].value);
            if (write(*file, client->token[j].value, len) != (ssize_t)len) {
                fprintf(stderr, "Erreur d'ecriture du fichier\n");
                close(*file);
                exit(1);
            }
            if (j < MAX_NUM_TOKEN - 1) {
                if (strcmp(client->token[j].value, "") != 0) {
                    if (write(*file, ";", 1) != 1) {
                        fprintf(stderr, "Erreur d'ecriture du fichier\n");
                        close(*file);
                        exit(1);
                    }
                }
            } else {
                if (i != client_list->nb_client - 1) {
                    if (strcmp(client->token[j].value, "") != 0) {
                        if (write(*file, "\n", 1) != 1) {
                            fprintf(stderr, "Erreur d'ecriture du fichier\n");
                            close(*file);
                            exit(1);
                        }
                    }
                }
            }
        }
    }
}

void load_from_file(int *file, struct Client_list *client_list) {
    unsigned int buffer = 0;
    unsigned int pos_line = 0;
    client_list->nb_client = 0;
    char c, input[MAX_FILE_LENGTH];
    lseek(*file, 0, SEEK_SET);

    while (read(*file, &c, 1) == 1) {
        input[buffer++] = c;
    }
    input[buffer] = '\0';

    char *line;
    char *ps = input;

    while ((line = strsep(&ps, "\n")) != NULL) {
        char copie[MAX_LINE_LENGTH];
        strncpy(copie, line, MAX_LINE_LENGTH);
        copie[MAX_LINE_LENGTH - 1] = '\0';
        parse_line(file, copie, client_list, &pos_line);
        pos_line += strlen(line) + 1;
    }
}

void parse_line(int *file, char *line, 
    struct Client_list *client_list, unsigned int *pos_line) {
    unsigned int token_index = 0;
    unsigned int token_pos = *pos_line;
    struct Client *client = &client_list->client[client_list->nb_client];
    client->line_pos = *pos_line;
    client->line_length = strlen(line);
    client->is_locked = is_locked(file, *pos_line, strlen(line));
    char *token = strtok(line, ";");
    while (token != NULL) {
        strncpy(client->token[token_index].value, token, MAX_TOKEN_LENGTH);
        client->token[token_index].value[MAX_TOKEN_LENGTH - 1] = '\0';
        client->token[token_index].token_pos = token_pos;
        client->token[token_index].is_locked = is_locked(file, token_pos, strlen(token));
        token_pos += strlen(token) + 1;
        token_index++;
        token = strtok(NULL, ";");
    }

    client_list->nb_client++;
}
void print_client_info(const struct Client *client) {
    printf("%-10s %-10s %-15s %-15s %10s\n", "Code", 
        "Nom", "Prenom", "Type de compte", "Solde");

    printf("%-10s ", client->token[CODE].is_locked 
        ? "VERROUILLE" : client->token[CODE].value);

    printf("%-10s ", client->token[NAME].is_locked 
        ? "VERROUILLE" : client->token[NAME].value);

    printf("%-15s ", client->token[FNAME].is_locked
         ? "VERROUILLE" : client->token[FNAME].value);

    printf("%-15s ", client->token[TYPE].is_locked
         ? "VERROUILLE" : client->token[TYPE].value);

    printf("%10s\n",
           client->token[BALANCE].is_locked
            ? "VERROUILLE" : client->token[BALANCE].value);
}

bool is_locked(int *file, unsigned int pos, unsigned int length) {
    lseek(*file, pos, SEEK_SET);
    return lockf(*file, F_TEST, length) != 0;
}

void unlock(int *file, size_t len,unsigned int pos) {
    lseek(*file, pos, SEEK_SET);
    if (lockf(*file, F_ULOCK, len) == -1) {
        fprintf(stderr, "Deverouillage echoue\n");
        exit(1);
    }
}
void lock(int *file, size_t len, unsigned int pos) {
    lseek(*file, pos, SEEK_SET);
    if (lockf(*file, F_TLOCK, len) == -1) {
        fprintf(stderr, "Echec de verouillage du fichier\n");
        exit(1);
    }
}
