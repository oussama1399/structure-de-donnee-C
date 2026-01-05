TAD Carnet d'adresses - TD1

Fichiers:
- `carnet.h` - déclarations du type Contact et Carnet et prototypes des fonctions.
- `carnet.c` - implémentation des opérations du TAD.
- `main.c` - exemple d'utilisation (crée 3 contacts, ajoute, recherche, supprime, affiche).
- `build.ps1` - script PowerShell pour compiler et exécuter l'exemple (essaie `gcc` puis `cl.exe`).

Compiler (PowerShell) avec GCC (MinGW/MSYS2):

    cd 'c:\\Users\\najib\\Desktop\\Cours de soutien fsr\\td1'
    gcc -Wall -Wextra -std=c11 -o main.exe main.c carnet.c
    .\\main.exe

Ou utiliser le script présent :

    .\\build.ps1

Remarque: Si vous utilisez Visual Studio (cl.exe), ouvrez un "Developer Command Prompt" ou chargez l'environnement avant d'exécuter le script.
