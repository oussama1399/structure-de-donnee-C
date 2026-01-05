#include <stdio.h>
#include "historique.h"

int main() {
    // 1. Initialiser l'historique.
    Historique *monHistorique = creer_historique();
    printf("Historique initialisé.\n");

    // 2. Simuler des visites de pages web (ajouter/ empiler des pages).
    printf("\nVisite de pages:\n");
    visiter_page(monHistorique, "https://www.google.com");
    printf("Page actuelle: %s\n", page_actuelle(monHistorique));

    visiter_page(monHistorique, "https://www.youtube.com");
    printf("Page actuelle: %s\n", page_actuelle(monHistorique));

    visiter_page(monHistorique, "https://github.com");
    printf("Page actuelle: %s\n", page_actuelle(monHistorique));

    // 3. Afficher la page actuelle après chaque visite (fait ci-dessus).

    // 4. Simuler un retour à la page précédente (dépiler une page).
    printf("\nRetour en arrière:\n");
    retourner_page(monHistorique);
    if (!est_vide(monHistorique)) {
        printf("Page actuelle après retour: %s\n", page_actuelle(monHistorique));
    } else {
        printf("L'historique est vide après retour.\n");
    }

    retourner_page(monHistorique);
    if (!est_vide(monHistorique)) {
        printf("Page actuelle après retour: %s\n", page_actuelle(monHistorique));
    } else {
        printf("L'historique est vide après retour.\n");
    }

    retourner_page(monHistorique); // Should indicate history is empty
    if (!est_vide(monHistorique)) {
        printf("Page actuelle après retour: %s\n", page_actuelle(monHistorique));
    } else {
        printf("L'historique est vide après retour.\n");
    }

    // Try to return again when empty
    retourner_page(monHistorique);

    // 5. Vérifier la taille de l'historique après les opérations.
    printf("\nTaille de l'historique: %d\n", taille(monHistorique));

    // 6. Vérifier si l'historique est vide.
    if (est_vide(monHistorique)) {
        printf("L'historique est vide.\n");
    } else {
        printf("L'historique n'est pas vide.\n");
    }

    // Clean up memory (free remaining pages if any, then free Historique struct)
    while (!est_vide(monHistorique)) {
        retourner_page(monHistorique);
    }
    free(monHistorique);
    printf("\nHistorique nettoyé et mémoire libérée.\n");

    return 0;
}
