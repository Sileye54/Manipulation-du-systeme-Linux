Ce programme simule les operations d'une application bancaire manipulant un fichier .txt
Le projet est compose des fichier suivants:
* bank.c : le programme principale
* request.c: Les fonctions du programme
* request.h: Les headers du programme
* account.txt: les donnees des clients
* Makefile: permet de compiler le programme
* readme.txt : les instructions du programme
Les dependances du programme sont:
    * gcc
    * make
Une fois les dependances installee vous pouvez compiler le programme avec la commande:
    * make
Une fois la compilation vous aurez un executable nommee: bank que vous pouvez executer avec la commande:
    * ./bank
Pour nettoyer les fichier cree par la compilation vous pouvez executer la commande :
    * make clean
Le format du fichier account.txt contenant les donnees des client est :
    *<Code>;<Nom>;<Prénom>;<Type de compte>;<Solde>