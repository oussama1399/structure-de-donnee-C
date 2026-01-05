#include "tournoi.h"

int main() {
    printf("=== MODÉLISATION D'UN TOURNOI DE TENNIS ===\n\n");

    // --- Étape 1 : Création des matchs du premier tour (Demi-finales pour 4 joueurs) ---
    printf("1. Création des matchs du premier tour...\n");
    
    // Match 1 : Nadal vs Federer
    Match *m1 = creer_match("Nadal", "Federer");
    enregistrer_gagnant(m1, "Nadal"); // Nadal gagne
    Tournoi t1 = ajouter_match(m1, tournoi_vide(), tournoi_vide()); // C'est une feuille

    // Match 2 : Djokovic vs Murray
    Match *m2 = creer_match("Djokovic", "Murray");
    enregistrer_gagnant(m2, "Djokovic"); // Djokovic gagne
    Tournoi t2 = ajouter_match(m2, tournoi_vide(), tournoi_vide()); // C'est une feuille

    // --- Étape 2 : Création de la finale ---
    printf("2. Création de la finale (Nadal vs Djokovic)...\n");
    
    // Finale : Les gagnants des tours précédents s'affrontent
    Match *finale = creer_match("Nadal", "Djokovic");
    enregistrer_gagnant(finale, "Nadal"); // Nadal gagne le tournoi !

    // Construction de l'arbre complet
    Tournoi tournoi_complet = ajouter_match(finale, t1, t2);

    // --- Étape 3 : Affichage ---
    printf("\n3. Affichage du tournoi (Parcours Postfixe) :\n");
    afficher_postfixe(tournoi_complet);

    // --- Étape 4 : Informations sur l'arbre ---
    printf("\n4. Informations sur l'arbre :\n");
    printf("   - Hauteur du tournoi : %d\n", hauteur(tournoi_complet));
    printf("   - Nombre de matchs (taille) : %d\n", taille(tournoi_complet));

    // --- Étape 5 : Recherche de joueurs ---
    printf("\n5. Recherche de joueurs :\n");
    char *p1 = "Federer";
    char *p2 = "Alcaraz";

    if (rechercher_joueur(p1, tournoi_complet)) {
        printf("   - %s a participé au tournoi.\n", p1);
    } else {
        printf("   - %s n'a pas participé au tournoi.\n", p1);
    }

    if (rechercher_joueur(p2, tournoi_complet)) {
        printf("   - %s a participé au tournoi.\n", p2);
    } else {
        printf("   - %s n'a pas participé au tournoi.\n", p2);
    }

    printf("\n=== Fin de la simulation ===\n");

    // Note : Penser à libérer la mémoire dans un vrai projet complet
    // (Fonction de destruction récursive non demandée mais recommandée)

    return 0;
}
