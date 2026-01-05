#ifndef LISTE_H
#define LISTE_H

#include <stdio.h>
#include <stdlib.h>

/* =============================================================
 * TAD Liste Chaînée simplement chaînée
 * =============================================================
 * Interface indépendante de l'implémentation concrète.
 * Implémentation actuelle: liste simplement chaînée (chaque cellule
 * contient un pointeur vers la suivante).
 * Invariants de représentation:
 *   - Une Liste est soit NULL (liste vide) soit l'adresse d'une Cellule.
 *   - Le dernier noeud a ->suivant == NULL.
 *   - Aucune cellule ne doit être partagée (pas de cycles) pour les
 *     fonctions qui supposent un simple parcours (afficher, inverser).
 * Complexité (n = longueur de la liste):
 *   ajouter (tête ou après p): O(1)
 *   supprimer (par rang): O(n)
 *   enlever (par pointeur direct): O(n) pire cas (recherche du précédent)
 *   keme: O(n)
 *   appartient: O(n)
 *   inverser: O(n) en place, mémoire O(1)
 *   concatener (copie profonde): O(n + m)
 * Erreurs/limitations:
 *   - Pas de vérification d'overflow d'Element (type int simplifié).
 *   - concatener réalise une COPIE des noeuds (pas une fusion destructive).
 *     La libération mémoire ultérieure incombe à l'utilisateur (free sur
 *     chaque cellule via une fonction de destruction non fournie ici).
 */

typedef int Element;          /* Type stocké dans chaque cellule */
typedef struct Cellule *Place; /* Alias vers un pointeur de cellule (position) */

/* Structure de base (noeud) */
typedef struct Cellule {
    Element valeur;            /* Donnée de cette cellule */
    struct Cellule *suivant;   /* Pointeur vers la cellule suivante ou NULL */
} Cellule;

/* Une Liste est représentée par un pointeur sur sa première Cellule */
typedef Cellule *Liste;

/* -------------------------------------------------------------
 * ajouter : (Liste* l, Place p, Element e)
 * -------------------------------------------------------------
 * Insère une nouvelle cellule contenant e.
 *   - Si p == NULL : insertion en tête (nouvel élément devient *l).
 *   - Sinon       : insertion APRES p.
 * Préconditions : l != NULL ; p doit être soit NULL soit une cellule valide
 *                appartenant à la liste pointée par *l.
 * Effets : Alloue dynamiquement une nouvelle Cellule (malloc).
 * Erreurs : Si malloc échoue, aucune modification.
 */
void ajouter(Liste *l, Place p, Element e);

/* -------------------------------------------------------------
 * supprimer : (Liste* l, int rang)
 * -------------------------------------------------------------
 * Supprime la cellule située au rang (1-based).
 *   - rang == 1 : suppression de la tête.
 *   - rang > longueur : aucune opération.
 * Préconditions : l != NULL.
 * Effets : libère la cellule supprimée (free).
 */
void supprimer(Liste *l, int rang);

/* -------------------------------------------------------------
 * enlever : (Liste* l, Place p)
 * -------------------------------------------------------------
 * Supprime directement la cellule p si elle appartient à la liste.
 *   - Nécessite la recherche du précédent pour relier correctement.
 * Préconditions : l != NULL, p != NULL.
 * Effets : libère p (free) si trouvé.
 */
void enlever(Liste *l, Place p);

/* -------------------------------------------------------------
 * keme : (Liste l, int k) -> Element
 * -------------------------------------------------------------
 * Retourne la valeur stockée à la position k (1-based).
 *   - Si k invalide ou l == NULL : retourne 0 (valeur sentinelle).
 * Complexité : O(k) <= O(n).
 */
Element keme(Liste l, int k);

/* -------------------------------------------------------------
 * afficher : (Liste l)
 * -------------------------------------------------------------
 * Affiche tous les éléments sur stdout séparés par des espaces.
 * Termine par un saut de ligne. Liste vide -> imprime juste "\n".
 */
void afficher(Liste l);

/* -------------------------------------------------------------
 * appartient : (Liste l, Element e) -> int
 * -------------------------------------------------------------
 * Retourne 1 si e est présent, 0 sinon. Parcours séquentiel.
 * Complexité : O(n).
 */
int appartient(Liste l, Element e);

/* -------------------------------------------------------------
 * inverser : (Liste l) -> Liste
 * -------------------------------------------------------------
 * Inverse la liste EN PLACE (reliage des pointeurs), retourne la
 * nouvelle tête. La liste originale est modifiée.
 * Complexité : O(n), mémoire additionnelle O(1).
 */
Liste inverser(Liste l);

/* -------------------------------------------------------------
 * concatener : (Liste l1, Liste l2) -> Liste
 * -------------------------------------------------------------
 * Construit une nouvelle liste contenant une COPIE des éléments
 * de l1 suivis de ceux de l2 (aucun partage de noeuds).
 * Complexité : O(n + m).
 * Postcondition : l1 et l2 inchangées.
 */
Liste concatener(Liste l1, Liste l2);

#endif /* LISTE_H */