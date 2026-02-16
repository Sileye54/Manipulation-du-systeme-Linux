Ce programme permet de vérifier la validité de grilles de Sudoku à l'aide de la programmation multithread.
Il identifie les erreurs suivantes :
- Doublons dans les lignes, colonnes et sous-grilles 3x3
- Caractères spéciaux
- Caractères non entiers
- Cases vides

Structure des fichiers
----------------------
- sudoku.c               : Programme principal
- extraction.c / .h      : Lecture et découpage des grilles
- verification.c / .h    : Vérification des règles du Sudoku
- threading.c / .h       : Gestion des threads
- Makefile               : Pour la compilation
- README.txt       

Compilation
-----------
Pour compiler le projet :

    make build

Cela génère un exécutable appelé `sudoku`.

Pour nettoyer les fichiers compilés :

    make clean

Utilisation
-----------
Le programme lit les grilles de Sudoku depuis l'entrée standard. Il attend :
- 9 lignes par grille
- Une ligne vide entre chaque grille

Exemple d’exécution :

    ./sudoku < grilles.txt

Chaque ligne peut contenir des chiffres, des espaces, ou des caractères spéciaux.
Les caractères invalides seront traités comme erreurs.

Format attendu des grilles
--------------------------
- Chiffres valides : 1 à 9
- Caractère spécial : considéré comme erreur
- Lettre : considéré comme erreur
- Case vide : représentée par un caractère non numérique

Exemple de grille valide :

5 3 4 6 7 8 9 1 2
6 7 2 1 9 5 3 4 8
1 9 8 3 4 2 5 6 7
8 5 9 7 6 1 4 2 3
4 2 6 8 5 3 7 9 1
7 1 3 9 2 4 8 5 6
9 6 1 5 3 7 2 8 4
2 8 7 4 1 9 6 3 5
3 4 5 2 8 6 1 7 9

Vérification avec Threads
--------------------------
- 1 thread pour les lignes
- 1 thread pour les colonnes
- 9 threads pour les sous-grilles 3x3

Soit 11 threads par grille.

Types d’erreurs détectées
--------------------------
Type 0 : Doublon ligne ou colonne
Type 1 : Caractère spécial
Type 2 : Caractère non entier
Type 3 : Doublon dans sous-grille