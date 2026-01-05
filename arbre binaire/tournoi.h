#ifndef TOURNOI_H
#define TOURNOI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Définition de la structure Match (Nœud de l'arbre)
typedef struct Match {
    char *joueur1;
    char *joueur2;
    char *gagnant;
    struct Match *gauche; // Sous-tournoi gauche (match précédent 1)
    struct Match *droit;  // Sous-tournoi droit (match précédent 2)
} Match;

// Définition du type Tournoi (Pointeur vers la racine)
typedef Match *Tournoi;

// Prototypes des fonctions

// Crée un tournoi vide
Tournoi tournoi_vide();

// Vérifie si le tournoi est vide
bool est_vide(Tournoi t);

// Crée un nouveau match (nœud)
Match *creer_match(const char *j1, const char *j2);

// Crée un tournoi à partir d'un match racine et deux sous-tournois
Tournoi ajouter_match(Match *m, Tournoi fg, Tournoi fd);

// Enregistre le gagnant d'un match
Match enregistrer_gagnant(Match *m, const char *g);

// Calcule la hauteur de l'arbre
int hauteur(Tournoi t);

// Calcule le nombre de matchs (taille de l'arbre)
int taille(Tournoi t);

// Affiche les matchs en ordre postfixe
void afficher_postfixe(Tournoi t);

// Recherche si un joueur a participé au tournoi
bool rechercher_joueur(const char *joueur, Tournoi t);

#endif // TOURNOI_H
