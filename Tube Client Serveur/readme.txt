Fichiers principaux
-------------------
- tube_serveur_sileye_lamine_guisse.c : code source du serveur
- tube_client_sileye_lamine_guisse.c  : code source du client
- Makefile                            : compilation automatique
- archive_clients : fichiers généré contenant les requetes et reponses de chaque client

Compilation
-----------
Utilisez la commande :
    make

Cela génère les exécutables :
    tube_serveur_sileye_lamine_guisse
    tube_client_sileye_lamine_guisse

Utilisation
-----------
1. Lancez le serveur dans un terminal :
    ./tube_serveur_sileye_lamine_guisse

2. Lancez un ou plusieurs clients dans d'autres terminaux (Max 10 clients):
    ./tube_client_sileye_lamine_guisse
    Une fois que le client est connecté au serveur, un numéro de client vous sera assigné
    et vous pourrez envoyer des requêtes au serveur.

3. Envoyez des requêtes depuis le client, par exemple :
    Format des requêtes : entier, entier, VARCHAR(2), VARCHAR(2)
    (Les espaces entre les virgules sont ignorés)
    Exemples de requêtes :
    5,10,Pr,R      (périmètre d'un rectangle)
    7,7,Su*,C*     (surface d'un carré)

4. Pour quitter un client :
    FIN

5. Pour demander au serveur d'afficher le sommaire et de terminer tous les clients :
    FINFIN

Nettoyage
---------
Le serveur supprime automatiquement les fichiers/tubes à chaque démarrage et à la fermeture.
Pour supprimer les fichiers générés par make executer la commande :
    make clean 


