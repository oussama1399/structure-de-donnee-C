#include "historique.h"
#include <stdio.h>
#include <stdlib.h> // For malloc

// Function to create and initialize an empty history
Historique* creer_historique() {
    Historique *h = (Historique*) malloc(sizeof(Historique));
    if (h == NULL) {
        perror("Erreur d'allocation mémoire pour l'historique");
        exit(EXIT_FAILURE);
    }
    h->sommet = NULL; // Initialize the stack as empty
    h->taille = 0;     // Initialize size to 0
    return h;
}

// Function to add a new page to the history (push onto stack)
void visiter_page(Historique *h, const char *url) {
    if (h == NULL) {
        fprintf(stderr, "Erreur: Historique non initialisé.\n");
        return;
    }

    Page *nouvellePage = (Page*) malloc(sizeof(Page));
    if (nouvellePage == NULL) {
        perror("Erreur d'allocation mémoire pour une nouvelle page");
        exit(EXIT_FAILURE);
    }

    // Copy URL, ensuring it doesn't exceed MAX_URL_LENGTH
    snprintf(nouvellePage->url, MAX_URL_LENGTH, "%s", url);
    nouvellePage->suivant = h->sommet; // New page points to the current top
    h->sommet = nouvellePage;          // New page becomes the top
    h->taille++;                       // Increment history size
}

// Function to remove the current page from the history (pop from stack)
void retourner_page(Historique *h) {
    if (h == NULL) {
        fprintf(stderr, "Erreur: Historique non initialisé.\n");
        return;
    }
    if (h->sommet == NULL) {
        printf("L'historique est vide. Impossible de retourner en arrière.\n");
        return;
    }

    Page *pageASupprimer = h->sommet;
    h->sommet = h->sommet->suivant; // Move top to the next page
    free(pageASupprimer);           // Free memory of the removed page
    h->taille--;                    // Decrement history size
}

// Function to get the URL of the current page (top of the stack)
const char* page_actuelle(Historique *h) {
    if (h == NULL) {
        fprintf(stderr, "Erreur: Historique non initialisé.\n");
        return NULL;
    }
    if (h->sommet == NULL) {
        return NULL; // History is empty
    }
    return h->sommet->url;
}

// Function to check if the history is empty
bool est_vide(Historique *h) {
    
    return h->sommet == NULL;
}

// Function to get the number of pages in the history
int taille(Historique *h) {
    if (h == NULL) {
        fprintf(stderr, "Erreur: Historique non initialisé.\n");
        return 0; 
    }
    return h->taille;
}





