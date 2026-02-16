#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "request.h"
int main() {
    int file = open("account.txt", O_RDWR);
    if (file == -1) {
        fprintf(stderr, "Erreur d'ouverture de file");
        return 1;
    }
    unsigned int choice;
    while (choice != 6) {
        printf("1. Consulter compte\n");
        printf("2. Retirer de compte\n");
        printf("3. Deposer au compte\n");
        printf("4. Detruire compte\n");
        printf("5. Afficher attribut\n");
        printf("6. Quitter\n");
        choice = get_choice(6);
        switch (choice) {
            case 1:
                check_account(&file);
                break;
            case 2:
                withdraw(&file);
                break;
            case 3:
                deposit(&file);
                break;
            case 4:
                delete_client(&file);
                break;
            case 5:
                show_attribute(&file);
                break;

        }
    }

    return 0;
}
