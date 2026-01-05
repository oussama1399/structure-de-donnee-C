#include "gestionnaire.h"
#include <stdio.h>
#include <string.h>

int main() {
    GestionnaireEtudiants gestionnaire = creer_gestionnaire();
    int choix;

    do {
        printf("\nMenu :\n");
        printf("1. Ajouter un étudiant\n");
        printf("2. Supprimer un étudiant\n");
        printf("3. Modifier un étudiant\n");
        printf("4. Afficher le nombre total d'étudiants\n");
        printf("5. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            Etudiant etudiant;
            printf("Nom : ");
            scanf("%s", etudiant.nom);
            printf("Prénom : ");
            scanf("%s", etudiant.prenom);
            printf("Filière : ");
            scanf("%s", etudiant.filiere);
            printf("Âge : ");
            scanf("%d", &etudiant.age);
            gestionnaire = ajouter_etudiant(gestionnaire, etudiant);
        } else if (choix == 2) {
            char nom[50];
            printf("Nom de l'étudiant à supprimer : ");
            scanf("%s", nom);
            gestionnaire = supprimer_etudiant(gestionnaire, nom);
        } else if (choix == 3) {
            char nom[50];
            Etudiant etudiant;
            printf("Nom de l'étudiant à modifier : ");
            scanf("%s", nom);
            printf("Nouvelles informations :\n");
            printf("Nom : ");
            scanf("%s", etudiant.nom);
            printf("Prénom : ");
            scanf("%s", etudiant.prenom);
            printf("Filière : ");
            scanf("%s", etudiant.filiere);
            printf("Âge : ");
            scanf("%d", &etudiant.age);
            gestionnaire = modifier_etudiant(gestionnaire, nom, etudiant);
        } else if (choix == 4) {
            printf("Nombre total d'étudiants : %d\n", taille(gestionnaire));
        }
    } while (choix != 5);

    printf("Au revoir !\n");
    return 0;
}