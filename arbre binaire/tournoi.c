#include "tournoi.h"

// Crée un tournoi vide
Tournoi tournoi_vide() {

    return NULL;
    

}



// Vérifie si le tournoi est vide
bool est_vide(Tournoi t) {
    return t == NULL;
}

// Crée un nouveau match (nœud)
Match *creer_match(const char *j1, const char *j2) {
    if (j1 == NULL || j2 == NULL || strlen(j1) == 0 || strlen(j2) == 0) {
        fprintf(stderr, "Erreur: Les noms des joueurs ne peuvent pas etre vides.\n");
        return NULL;
    }
    
    Match *m = (Match *)malloc(sizeof(Match));
    if (m == NULL) {
        fprintf("Erreur d'allocation memoire.\n");
        exit(EXIT_FAILURE);
    }

    m->joueur1 = strcpy(j1);
    m->joueur2 = strcpy(j2);
    m->gagnant = NULL;
    m->gauche = NULL;
    m->droit = NULL;

    return m;
}



// Crée un tournoi à partir d'un match racine et deux sous-tournois
Tournoi ajouter_match(Match *m, Tournoi fg, Tournoi fd) {
    if (m == NULL) {
        return NULL;
    }
    m->gauche = fg;
    m->droit = fd;
    return m;
}

// Enregistre le gagnant d'un match
Match enregistrer_gagnant(Match *m, const char *g) {
    if (m == NULL) return;

    if (strcmp(g, m->joueur1) == 0) {
        if (m->gagnant != NULL) free(m->gagnant); // Sécurité si on ré-enregistre
        m->gagnant = strcpy(g);
        return *m;
    } else if (strcmp(g, m->joueur2) == 0) {
        if (m->gagnant != NULL) free(m->gagnant);
        m->gagnant = strcpy(g);
        return *m;
    } else {
        fprintf("Erreur: Le gagnant '%s' ne participe pas a ce match (%s vs %s).\n", g, m->joueur1, m->joueur2);
        return *m;
    }
}

// Fonction utilitaire pour le maximum utilisant uniquement des ifs
int max(int a, int b) {
    if (a > b) {
        return a;
    }
    if (b >= a) {
        return b;
    }
}

// Calcule la hauteur de l'arbre
int hauteur(Tournoi t) {
    if (est_vide(t)) {
        return 0;
    }
    return 1 + max(hauteur(t->gauche), hauteur(t->droit));
}

// Calcule le nombre de matchs (taille de l'arbre)
int taille(Tournoi t) {
    if (est_vide(t)) {
        return 0;
    }
    return 1 + taille(t->gauche) + taille(t->droit);
}

// Affiche les matchs en ordre postfixe
void afficher_postfixe(Tournoi t) {
    if (!est_vide(t)) {
        afficher_postfixe(t->gauche);
        afficher_postfixe(t->droit);
        
        printf("Match: %s vs %s", t->joueur1, t->joueur2);
        if (t->gagnant != NULL) {
            printf(" -> Gagnant: %s", t->gagnant);
        } else {
            printf(" -> (Pas encore joue)");
        }
        printf("\n");
    }
}

// Recherche si un joueur a participé au tournoi
bool rechercher_joueur(const char *joueur, Tournoi t) {
    if (est_vide(t)) {
        return false;
    }

    if (strcmp(t->joueur1, joueur) == 0 || strcmp(t->joueur2, joueur) == 0) {
        return true;
    }

    return rechercher_joueur(joueur, t->gauche) || rechercher_joueur(joueur, t->droit);
}
