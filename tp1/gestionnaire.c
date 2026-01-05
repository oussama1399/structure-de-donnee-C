#include "gestionnaire.h"
#include <stdio.h>
#include <string.h>

// Fonction pour créer un nouveau gestionnaire d'étudiants vide
GestionnaireEtudiants creer_gestionnaire() {
    GestionnaireEtudiants gestionnaire;
    gestionnaire.taille = 0;
    return gestionnaire;
}

// Fonction pour ajouter un nouvel étudiant
GestionnaireEtudiants ajouter_etudiant(GestionnaireEtudiants gestionnaire, Etudiant etudiant) {
    if (gestionnaire.taille < CAPACITE) {
        gestionnaire.etudiants[gestionnaire.taille] = etudiant;
        gestionnaire.taille++;
    } else {
        printf("Capacité maximale atteinte. Impossible d'ajouter un nouvel étudiant.\n");
    }
    return gestionnaire;
}

// Fonction pour supprimer un étudiant par son nom
GestionnaireEtudiants supprimer_etudiant(GestionnaireEtudiants gestionnaire, const char *nom) {
    for (int i = 0; i < gestionnaire.taille; i++) {
        if (strcmp(gestionnaire.etudiants[i].nom, nom) == 0) {
            for (int j = i; j < gestionnaire.taille - 1; j++) {
                gestionnaire.etudiants[j] = gestionnaire.etudiants[j + 1];
            }
            gestionnaire.taille--;
            printf("Étudiant supprimé avec succès.\n");
            return gestionnaire;
        }
    }
    printf("Étudiant non trouvé.\n");
    return gestionnaire;
}

// Fonction pour modifier un étudiant par son nom
GestionnaireEtudiants modifier_etudiant(GestionnaireEtudiants gestionnaire, const char *nom, Etudiant etudiant) {
    for (int i = 0; i < gestionnaire.taille; i++) {
        if (strcmp(gestionnaire.etudiants[i].nom, nom) == 0) {
            gestionnaire.etudiants[i] = etudiant;
            printf("Étudiant modifié avec succès.\n");
            return gestionnaire;
        }
    }
    printf("Étudiant non trouvé.\n");
    return gestionnaire;
}

// Fonction pour retourner la taille du gestionnaire
int taille(GestionnaireEtudiants gestionnaire) {
    return gestionnaire.taille;
}