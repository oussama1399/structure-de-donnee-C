/*
 * Implémentation liste simplement chaînée
 * ---------------------------------------
 * Chaque cellule référence uniquement la suivante.
 * Aucune fonction ici ne crée de cycles; on suppose une structure linéaire.
 * Les opérations sont réalisées en complexité indiquée dans liste.h.
 */
#include "liste.h"
#include <stdlib.h> /* malloc, free */
#include <stdio.h>  /* printf */

/**
 * @brief Ajoute un élément dans une liste chaînée.
 * @details Insère un nouvel élément après la position spécifiée par `p`.
 *          Si `p` est NULL, l'élément est inséré au début de la liste.
 * @param l Pointeur vers la tête de la liste (Liste*).
 * @param p Pointeur vers la cellule après laquelle insérer le nouvel élément (Place).
 *          Si NULL, l'insertion se fait en tête de liste.
 * @param e L'élément à ajouter (Element).
 */
void ajouter(Liste *l, Place p, Element e) {
    /* Alloue une nouvelle cellule */
    Cellule *nouvelle = (Cellule *)malloc(sizeof(Cellule));
    if (!nouvelle) return; /* Allocation échouée -> abandon */
    nouvelle->valeur = e;
    /* Elle pointe pour l'instant vers NULL; sera ajustée ensuite */
    nouvelle->suivant = NULL;
    
    if (p == NULL) {
        /* Insertion en tête: chaîne nouvelle -> ancienne tête */
        nouvelle->suivant = *l;
        *l = nouvelle;
    } else {
        /* Insertion après p: nouvelle->suivant devient p->suivant puis p->suivant = nouvelle */
        nouvelle->suivant = p->suivant;
        p->suivant = nouvelle;
    
    }
}

/**
 * @brief Supprime un élément de la liste à un rang donné.
 * @details Le rang est 1-basé (le premier élément est au rang 1).
 * @param l Pointeur vers la tête de la liste.
 * @param rang Le rang de l'élément à supprimer.
 */
void supprimer(Liste *l, int rang) {
    if (!l || *l == NULL) return; /* Cas dégénéré */
    if (rang == 1) {
        /* Retrait de la tête */
        Cellule *temp = *l;
        *l = temp->suivant;
        free(temp);
        return;
    }
    /* Recherche du noeud précedant celui à supprimer */
    Cellule *prev = *l;
    for (int i = 1; i < rang - 1; ++i) {
        prev = prev->suivant;
    }
    if (!prev || !prev->suivant) return; /* Rang hors limites */
    Cellule *cible = prev->suivant;
    prev->suivant = cible->suivant; /* Retrait logique */
    free(cible); /* Libération */
}

/**
 * @brief Supprime une cellule spécifique de la liste.
 * @param l Pointeur vers la tête de la liste.
 * @param p Pointeur vers la cellule à supprimer (Place).
 */
void enlever(Liste *l, Place p) {
    if ( !p || *l == NULL) return;
    if (*l == p) {
        /* Cas où p est la tête */
        *l = p->suivant;
        free(p);
        return;
    }
    /* Recherche du précédent de p */
    Cellule *prev = *l;
    while (prev && prev->suivant != p) {
        prev = prev->suivant;
    }
    if (!prev) return; /* p non trouvé */
    prev->suivant = p->suivant;
    free(p);
}

/**
 * @brief Récupère le k-ième élément de la liste.
 * @details Le rang est 1-basé.
 * @param l La tête de la liste.
 * @param k Le rang de l'élément à récupérer.
 * @return La valeur de l'élément au rang k. Retourne 0 (ou une valeur par défaut) si k est invalide ou si la liste est vide.
 */
Element keme(Liste l, int k) {
    if (!l || k < 0) return 0;
    Cellule *cur = l;
    for (int i = 1; i < k; ++i) cur = cur->suivant;
    if (!cur) return 0; /* k dépasse la longueur */
    return cur->valeur;
}

/**
 * @brief Affiche les éléments de la liste.
 * @param l La tête de la liste.
 */
void afficher(Liste l) {
    Cellule *cur = l;
    while (cur) {
        printf("%d ", cur->valeur);
        cur = cur->suivant;
    }
    printf("\n");
}

/**
 * @brief Vérifie si un élément appartient à la liste.
 * @param l La tête de la liste.
 * @param e L'élément à rechercher.
 * @return 1 si l'élément est trouvé, sinon 0.
 */
int appartient(Liste l, Element e) {
    int i =0;
    for (Cellule *cur = l; cur; cur = cur->suivant) {

        if (cur->valeur == e)
            printf("Element %d trouvé à la position %d\n", e, i+1);
            return 1;
        i++;
    }
    return 0;
}

/**
 * @brief Inverse l'ordre des éléments d'une liste.
 * @details Crée une nouvelle liste qui est l'inverse de la liste originale.
 *          Cette version modifie la liste en place (itérative).
 * @param l La tête de la liste à inverser.
 * @return La tête de la nouvelle liste inversée.
 */
Liste inverser(Liste l) {
    Cellule *prev = NULL;
    Cellule *cur = l;
    while (cur) {
        Cellule *next = cur->suivant; /* Sauvegarde avant de briser le lien */
        cur->suivant = prev;          /* Inversion */
        prev = cur;                   /* Avancement de prev */
        cur = next;                   /* Avancement de cur */
    }
    return prev; /* Nouvelle tête */
}

/**
 * @brief Concatène deux listes.
 * @details Crée une NOUVELLE liste contenant tous les éléments de l1 suivis de tous les éléments de l2.
 *          La fonction alloue de la mémoire pour chaque élément de la nouvelle liste.
 * @param l1 La première liste.
 * @param l2 La deuxième liste.
 * @return Une nouvelle liste qui est la concaténation de l1 et l2.
 */
Liste concatener(Liste l1, Liste l2) {
    Liste res = NULL;           /* tête résultat */
    Cellule *tail = NULL;       /* dernier noeud de res */

    /* Copie l1 */
    for (Cellule *c = l1; c; c = c->suivant) {
        Cellule *n = (Cellule*)malloc(sizeof(Cellule));
        if (!n) return res; /* OOM: retourne ce qui a pu être construit */
        n->valeur = c->valeur;
        n->suivant =c->suivant;
        if (!res) { res = n; tail = n; }
        else { tail->suivant = n; tail = n; }
    }

    /* Copie l2 */
    for (Cellule *c = l2; c; c = c->suivant) {
        Cellule *n = (Cellule*)malloc(sizeof(Cellule));
        if (!n) return res; /* OOM: retourne ce qui a pu être construit */
        n->valeur = c->valeur;
        n->suivant =c->suivant;
        if (!res) { res = n; tail = n; }
        else { tail->suivant = n; tail = n; }
    }

    return res;
}
