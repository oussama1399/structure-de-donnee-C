#include <stdio.h>
#include <stdlib.h>

// ============================================================
// DEFINITION DES STRUCTURES (EXERCICES 1, 2, 3)
// ============================================================

// Structure pour la représentation chaînée des arbres binaires
typedef struct Noeud {
    int donnee;
    struct Noeud *fg;
    struct Noeud *fd;
} Noeud;

typedef struct Arbre {
    int donnee;
    struct Noeud *fg;
    struct Noeud *fd;
}*Arbre;

// ============================================================
// EXERCICE 1 : FONCTIONS DE BASE
// ============================================================

// 1) Taille : Nombre de nœuds
int taille(Arbre a) {
    if (a == NULL)
        return 0;
    return 1 + taille(a->fg) + taille(a->fd);
}

// 2) Hauteur : Nombre d'arêtes sur le plus long chemin racine-feuille
// (Retourne -1 si vide, 0 si c'est une feuille)
int hauteur(Arbre a) {
    if (a == NULL)
        return -1;
    int hg = hauteur(a->fg);
    int hd = hauteur(a->fd);
    int max = hg;
    if (hd > max)
        max = hd;
    return max + 1;
}

// 3) Feuille : Retourne 1 si c'est une feuille, 0 sinon
int est_feuille(Arbre a) {
    if (a == NULL)
        return 0;
    return (a->fg == NULL && a->fd == NULL);
}

// 4) Chercher : Retourne 1 si l'élément existe, 0 sinon
int chercher(Arbre a, int val) {
    if (a == NULL)
        return 0;
    if (a->donnee == val)
        return 1;
    // On cherche dans le sous-arbre gauche OU droit
    if (chercher(a->fg, val))
        return 1;
    return chercher(a->fd, val);
}

// ============================================================
// EXERCICE 2 : PARCOURS ET REPRESENTATION
// ============================================================


// 1) Parcours Préfixe (Racine - Gauche - Droite)
void parcours_prefixe(Arbre a) {
    if (a != NULL) {
        printf("%d ", a->donnee);
        parcours_prefixe(a->fg);
        parcours_prefixe(a->fd);
    }
}

// 2) Parcours Postfixe (Gauche - Droite - Racine)
void parcours_postfixe(Arbre a) {
    if (a != NULL) {
        parcours_postfixe(a->fg);
        parcours_postfixe(a->fd);
        printf("%d ", a->donnee);
    }
}
// 3) Parcours Infixe (Gauche - Racine - Droite)
void parcours_infixe(Arbre a) {
    if (a != NULL) {
        parcours_infixe(a->fg);
        printf("%d ", a->donnee);
        parcours_infixe(a->fd);
    }
}
// Fonction utilitaire pour créer un nœud (pour les tests dans le main)
Arbre creer_noeud(int val) {
    Arbre n = (Arbre)malloc(sizeof(Noeud));
    n->donnee = val;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

// Fonction pour construire l'arbre de l'exemple de l'Exercice 2
// Structure : Racine(2) a FilsG(1) et FilsD(3). (Exemple hypothétique car image manquante)
Arbre construire_exo2() {
    Arbre racine = creer_noeud(2);
    racine->fg = creer_noeud(1);
    racine->fd = creer_noeud(3);
    return racine;
}

// ============================================================
// EXERCICE 3 : ARBRES BINAIRES DE RECHERCHE (ABR)
// ============================================================

// Fonction d'insertion dans un ABR
Arbre inserer_abr(Arbre a, int val) {
    if (a == NULL) {
        return creer_noeud(val);
    }
    if (val < a->donnee)
        a->fg = inserer_abr(a->fg, val);
    else
        a->fd = inserer_abr(a->fd, val);
    return a;
}

// 4) Chercher de manière itérative
int chercher_iterative(Arbre a, int val) {
    while (a != NULL) {
        if (a->donnee == val)
            return 1; // Trouvé
        else if (val < a->donnee)
            a = a->fg;
        else
            a = a->fd;
    }
    return 0; // Non trouvé
}

// ============================================================
// EXERCICE 4 : TAS (HEAP)
// ============================================================
// Note : L'Exercice 4 est théorique et algorithmique. 
// Le code ci-dessous implémente l'algorithme de Tri par Tas 
// pour répondre à la question 3 de l'exercice.

void echanger(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Fonction pour maintenir la propriété du Tas (Max-Heap)
// n est la taille du tas, i est l'index du nœud à "tamiser"
void tamiser(int tab[], int n, int i) {
    int max = i;        // Initialise le plus grand comme la racine
    int gauche = 2 * i + 1;
    int droit = 2 * i + 2;

    // Si le fils gauche est plus grand que la racine
    if (gauche < n && tab[gauche] > tab[max])
        max = gauche;

    // Si le fils droit est plus grand que le plus grand actuel
    if (droit < n && tab[droit] > tab[max])
        max = droit;

    // Si le plus grand n'est pas la racine
    if (max != i) {
        echanger(&tab[i], &tab[max]);
        // Tamiser récursivement le sous-arbre affecté
        tamiser(tab, n, max);
    }
}

// Fonction principale du Tri par Tas
void tri_par_tas(int tab[], int n) {
    // 1. Construire le tas (réorganiser le tableau)
    // On commence par le dernier nœud non-feuille (n/2 - 1)
    for (int i = n / 2 - 1; i >= 0; i--)
        tamiser(tab, n, i);

    // 2. Extraire les éléments un par un du tas
    for (int i = n - 1; i > 0; i--) {
        // Déplacer la racine actuelle (max) à la fin
        echanger(&tab[0], &tab[i]);
        // Appeler tamiser sur le tas réduit
        tamiser(tab, i, 0);
    }
}

// ============================================================
// FONCTION MAIN (TESTS)
// ============================================================

int main() {
    // --- TEST EXERCICE 1 ---
    printf("=== EXERCICE 1 ===\n");
    Arbre racine = creer_noeud(10);
    racine->fg = creer_noeud(5);
    racine->fg->fg = creer_noeud(2);
    racine->fd = creer_noeud(15);
    racine->fd->fd = creer_noeud(20);

    printf("Taille de l'arbre : %d\n", taille(racine));
    printf("Hauteur de l'arbre : %d\n", hauteur(racine));
    printf("Racine est une feuille ? %d (1=oui, 0=non)\n", est_feuille(racine));
    printf("Chercher 15 : %d\n", chercher(racine, 15));
    printf("Chercher 99 : %d\n", chercher(racine, 99));
    printf("\n");

    // --- TEST EXERCICE 2 ---
    printf("=== EXERCICE 2 ===\n");
    Arbre arbre_ex2 = construire_exo2(); // Construit un arbre 2 -> 1, 3
    printf("Parcours Infixe : ");
    parcours_infixe(arbre_ex2);
    printf("\n");
    printf("Représentation statique (tableau) pour l'arbre (2, 1, 3) :\n");
    printf("Indice 0: 2 (Racine)\n");
    printf("Indice 1: 1 (Fils gauche de 2 -> 2*0+1)\n");
    printf("Indice 2: 3 (Fils droit de 2  -> 2*0+2)\n");
    printf("Tableau = {2, 1, 3}\n");
    printf("\n");

    // --- TEST EXERCICE 3 ---
    printf("=== EXERCICE 3 ===\n");
    Arbre abr = NULL;
    int elements[] = {45, 25, 60, 15, 30, 50, 70, 10, 20, 35};
    int n_elems = 10;

    printf("Construction de l'ABR...\n");
    for (int i = 0; i < n_elems; i++) {
        abr = inserer_abr(abr, elements[i]);
    }

    printf("Parcours Infixe de l'ABR (Trié) : ");
    parcours_infixe(abr);
    printf("\n");

    printf("Recherche iterative de 30 : %d\n", chercher_iterative(abr, 30));
    printf("Recherche iterative de 99 : %d\n", chercher_iterative(abr, 99));
    printf("(Les suppressions sont des opérations qui modifient la structure, non implémentées ici pour garder le code concis)\n");
    printf("\n");

    // --- TEST EXERCICE 4 ---
    printf("=== EXERCICE 4 ===\n");
    int T[] = {9, 3, 8, 5, 4, 7, 6, 12, 11, 10};
    int n = sizeof(T) / sizeof(T[0]);

    printf("Tableau initial : ");
    for (int i = 0; i < n; i++) printf("%d ", T[i]);
    printf("\n");

    printf("Application du Tri par Tas (Heap Sort)...\n");
    tri_par_tas(T, n);

    printf("Tableau trie : ");
    for (int i = 0; i < n; i++) printf("%d ", T[i]);
    printf("\n");

    return 0;
}