#ifndef CARNET_H
#define CARNET_H

#include <stdbool.h>

/*
 * Contrat du TAD "Carnet" (Type Abstrait de Données)
 * - Le TAD expose une interface (primitives ci‑dessous) indépendante
 *   de l'implémentation (ici, un tableau statique de capacité MAX_CONTACTS).
 * - Invariants de représentation:
 *     1) 0 <= taille <= MAX_CONTACTS
 *     2) Les cases [0..taille-1] contiennent des contacts valides
 *     3) Les cases [taille..MAX_CONTACTS-1] peuvent être initialisées à un contact "vide"
 * - Complexité (implémentation actuelle):
 *     ajouter_contact: O(1) amorti | supprimer_contact: O(n) | chercher_contact: O(n)
 *
 * Validation minimale: les champs nom et prenom doivent être non vides (chaînes != "").
 * Si la validation échoue ou si le carnet est plein, l'ajout est ignoré (carnet inchangé).
 */

#define MAX_CONTACTS 100      /* Capacité maximale du carnet */
#define MAX_STR_LEN 100       /* Longueur maximale des champs chaîne (nom, prenom, etc.) */

/*
 * Structure Contact
 * Champs chaîne terminés par '\0'.
 * Convention: age = -1 signifie "inconnu/non renseigné".
 */
typedef struct {
    char nom[MAX_STR_LEN];
    char prenom[MAX_STR_LEN];
    char telephone[MAX_STR_LEN];
    char email[MAX_STR_LEN];
    int age;
} Contact;

/*
 * Structure Carnet
 * - contacts: zone de stockage
 * - taille  : nombre effectif d'éléments stockés
 */
typedef struct {
    Contact contacts[MAX_CONTACTS];
    int taille; /* nombre actuel de contacts */
} Carnet;

/* Primitives du TAD Carnet d'adresses */

/* creer_carnet : -> Carnet
 * Effet: initialise un carnet vide (taille = 0) et place des "contacts vides"
 *        dans toutes les cases pour obtenir un état déterministe (débogage facilité).
 */
Carnet creer_carnet(void);

/* ajouter_contact : Carnet x Contact -> Carnet
 * Préconditions: c.taille < MAX_CONTACTS
 * Validation: e.prenom et e.nom doivent être non vides
 * Effet: ajoute e en fin si contraintes respectées, sinon retourne c inchangé.
 */
Carnet ajouter_contact(Carnet c, Contact e);

/* supprimer_contact : Carnet x Chaîne -> Carnet
 * Effet: supprime la première occurrence dont c.contacts[i].nom == nom et décale la fin.
 * Si rien trouvé, retourne c inchangé.
 */
Carnet supprimer_contact(Carnet c, const char *nom);

/* ieme_contact : Carnet x entier -> Contact
 * Retourne le contact à l'indice i (0-based). Si i invalide ou c == NULL,
 * renvoie un Contact vide (age = -1), utile comme valeur sentinelle.
 */
Contact ieme_contact(const Carnet *c, int i);

/* est_vide : Carnet -> Booléen
 * Vrai si c == NULL ou c->taille == 0. */
bool est_vide(const Carnet *c);

/* est_plein : Carnet -> Booléen
 * Vrai si c != NULL et c->taille >= MAX_CONTACTS. */
bool est_plein(const Carnet *c);

/* taille : Carnet -> Entier
 * Retourne c->taille ou 0 si c == NULL. */
int taille_carnet(const Carnet *c);

/* chercher_contact : Carnet x Chaîne -> Contact
 * Cherche un contact par nom (égalité stricte, sensible à la casse) et retourne le contact trouvé,
 * ou un contact vide si non trouvé/paramètre invalide.
 * Axiome (si contraintes respectées): chercher_contact(ajouter_contact(c,e), e.nom) = e.
 */
Contact chercher_contact(const Carnet *c, const char *nom);

/* (Optionnel, interne à l'implémentation .c)
 * La validation des noms/prénoms marocains est réalisée par des fonctions statiques.
 */

#endif /* CARNET_H */
