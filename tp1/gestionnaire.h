#ifndef GESTIONNAIRE_H
#define GESTIONNAIRE_H

#define CAPACITE 100

// Définition de la structure Étudiant
typedef struct {
    char nom[50];
    char prenom[50];
    char filiere[50];
    int age;
} Etudiant;

// Définition de la structure GestionnaireEtudiants
typedef struct {
    Etudiant etudiants[CAPACITE];
    int taille;
} GestionnaireEtudiants;

// Déclaration des primitives du TAD GestionnaireEtudiants
GestionnaireEtudiants creer_gestionnaire();

GestionnaireEtudiants ajouter_etudiant(GestionnaireEtudiants gestionnaire, Etudiant etudiant);

GestionnaireEtudiants supprimer_etudiant(GestionnaireEtudiants gestionnaire, const char *nom);

GestionnaireEtudiants modifier_etudiant(GestionnaireEtudiants gestionnaire, const char *nom, Etudiant etudiant);

GestionnaireEtudiants trier_par_nom(GestionnaireEtudiants gestionnaire);

int compter_filiere(GestionnaireEtudiants gestionnaire, const char *filiere);

int taille(GestionnaireEtudiants gestionnaire);

#endif // GESTIONNAIRE_H