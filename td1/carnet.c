/*
 * Implémentation du TAD Carnet d'adresses (version sans listes de noms/prénoms)
 * ---------------------------------------------------------------------------
 * Cette version retire la règle métier qui limitait les ajouts à des
 * noms/prénoms "marocains" prédéfinis. Les noms/prénoms sont désormais
 * acceptés tant qu'ils ne sont pas vides.
 *
 * Les autres fonctions (création, ajout, suppression, accès, tests) conservent
 * leur comportement antérieur. Des commentaires détaillés expliquent chaque
 * fonction.
 */

#include "carnet.h"
#include <string.h>

/*
 * empty_contact
 * -------------
 * Fabrique un contact sentinelle / neutre (toutes chaînes vides, age = -1).
 * Utilisé pour :
 *  - Initialiser les cases non utilisées du tableau
 *  - Signaler une absence de résultat (recherche infructueuse, index invalide)
 */
static Contact empty_contact(void) {
    Contact c;
    c.nom[0] = '\0';
    c.prenom[0] = '\0';
    c.telephone[0] = '\0';
    c.email[0] = '\0';
    c.age = -1;
    return c;
}


/**
 * @brief Crée un carnet de contacts vide.
 * @details Initialise une nouvelle structure Carnet avec une taille de 0.
 *          Les cases sont initialisées avec des contacts vides pour un état
 *          déterministe.
 * @return Le nouveau carnet de contacts initialisé.
 */
Carnet creer_carnet(void) {
    Carnet c;
    c.taille = 0;
    for (int i = 0; i < MAX_CONTACTS; ++i) {
        c.contacts[i] = empty_contact();
    }
    return c;
}

/**
 * @brief Ajoute un contact au carnet.
 * @details Si le carnet n'est pas plein, ajoute le contact à la fin.
 *          Validation minimale : nom et prénom non vides.
 * @param c Le carnet auquel ajouter le contact.
 * @param e Le contact à ajouter.
 * @return Le carnet mis à jour. Si le carnet était plein ou validation échoue,
 *         retourne le carnet non modifié.
 */
Carnet ajouter_contact(Carnet c, Contact e) {
    if (c.taille >= MAX_CONTACTS) {
        /* Carnet plein -> pas d'insertion */
        return c;
    }
    /* Validation minimale : nom et prénom doivent exister */
    if (e.nom[0] == '\0' || e.prenom[0] == '\0') {
        /* Rejet : nom/prénom vide */
        return c;
    }

    c.contacts[c.taille] = e; /* Copie structure */
    c.taille++;
    return c;
}

/**
 * @brief Supprime un contact du carnet par son nom.
 * @details Cherche un contact par son nom et le supprime s'il est trouvé.
 *          Les contacts suivants sont décalés vers la gauche pour combler le vide.
 * @param c Le carnet duquel supprimer le contact.
 * @param nom Le nom du contact à supprimer.
 * @return Le carnet mis à jour. Si le contact n'est pas trouvé ou si le carnet est vide,
 *         il retourne le carnet non modifié.
 */
Carnet supprimer_contact(Carnet c, const char *nom) {
    if (c.taille == 0 || !nom) return c; /* Rien à faire */
    int idx = -1; /* index à supprimer */
    for (int i = 0; i < c.taille; ++i) {
        if (strcmp(c.contacts[i].nom, nom) == 0) { idx = i; break; }
    }
    if (idx == -1) return c; /* non trouvé */
    /* Décalage à gauche */
    for (int j = idx; j + 1 < c.taille; ++j) {
        c.contacts[j] = c.contacts[j + 1];
    }
    c.contacts[c.taille - 1] = empty_contact();
    c.taille--;
    return c;
}

/**
 * @brief Récupère le contact à la i-ème position.
 * @param c Un pointeur constant vers le carnet.
 * @param i L'index du contact à récupérer (commence à 0).
 * @return Le contact trouvé à la position i. Si l'index est invalide ou si le pointeur de carnet est nul,
 *         retourne un contact vide.
 */
Contact ieme_contact(const Carnet *c, int i) {
    if (!c) return empty_contact();
    if (i < 0 || i >= c->taille) return empty_contact();
    return c->contacts[i];
}

/**
 * @brief Vérifie si le carnet est vide.
 * @param c Un pointeur constant vers le carnet.
 * @return `true` si le carnet est vide ou si le pointeur est nul, sinon `false`.
 */
bool est_vide(const Carnet *c) {
    if (!c) return true;
    return c->taille == 0;
}

/**
 * @brief Vérifie si le carnet est plein.
 * @param c Un pointeur constant vers le carnet.
 * @return `true` si le carnet a atteint sa capacité maximale, sinon `false`.
 */
bool est_plein(const Carnet *c) {
    if (!c) return false;
    return c->taille >= MAX_CONTACTS;
}

/**
 * @brief Donne la taille actuelle du carnet.
 * @param c Un pointeur constant vers le carnet.
 * @return Le nombre de contacts dans le carnet. Retourne 0 si le pointeur est nul.
 */
int taille_carnet(const Carnet *c) {
    if (!c) return 0;
    return c->taille;
}

/**
 * @brief Cherche un contact par son nom.
 * @param c Un pointeur constant vers le carnet.
 * @param nom Le nom du contact à chercher.
 * @return Le contact trouvé. Si le contact n'est pas trouvé ou si le pointeur de carnet est nul,
 *         retourne un contact vide.
 */
Contact chercher_contact(const Carnet *c, const char *nom) {
    if (!c || !nom) return empty_contact();
    for (int i = 0; i < c->taille; ++i) {
        if (strcmp(c->contacts[i].nom, nom) == 0) {
            return c->contacts[i];
        }
    }
    return empty_contact();
}
