#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <stdbool.h> // For bool type
#include <stdlib.h>  // For NULL

// Define the maximum length for a URL
#define MAX_URL_LENGTH 256

// Structure for a single page in the history
typedef struct Page {
    char url[MAX_URL_LENGTH];
    struct Page *suivant;
} Page;

// Structure for the history (stack)
typedef struct Historique {
    Page *sommet; // Pointer to the top of the stack
    int taille;   // Number of pages in the history
} Historique;

// Function prototypes
Historique* creer_historique();


void visiter_page(Historique *h, const char *url);


void retourner_page(Historique *h);


const char* page_actuelle(Historique *h);


bool est_vide(Historique *h);


int taille(Historique *h);

#endif // HISTORIQUE_H
