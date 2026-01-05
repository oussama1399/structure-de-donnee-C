#include <stdio.h>
#include <string.h>
#include "carnet.h"

/* Helper to build a contact quickly */
static Contact make_contact(const char *nom, const char *prenom, const char *tel, const char *email, int age) {
    Contact c;
    strncpy(c.nom, nom, MAX_STR_LEN-1); c.nom[MAX_STR_LEN-1] = '\0';
    strncpy(c.prenom, prenom, MAX_STR_LEN-1); c.prenom[MAX_STR_LEN-1] = '\0';
    strncpy(c.telephone, tel, MAX_STR_LEN-1); c.telephone[MAX_STR_LEN-1] = '\0';
    strncpy(c.email, email, MAX_STR_LEN-1); c.email[MAX_STR_LEN-1] = '\0';
    c.age = age;
    return c;
}

static void print_contact(const Contact *c) {
    if (!c) return;
    if (c->age < 0) {
        printf("<contact vide>\n");
        return;
    }
    printf("Nom: %s, Prenom: %s, Tel: %s, Email: %s, Age: %d\n",
           c->nom, c->prenom, c->telephone, c->email, c->age);
}

int main(void) {
    /* a) Créer un carnet d'adresse */
    Carnet carnet = creer_carnet();

    /* f) Vérifier la taille du carnet avant d'ajouter un contact */
    printf("Taille initiale du carnet: %d\n", taille_carnet(&carnet));
    printf("Est vide? %s\n", est_vide(&carnet) ? "Oui" : "Non");
    printf("Est plein? %s\n", est_plein(&carnet) ? "Oui" : "Non");

    /* b) Créer trois contacts */
    Contact c1 = make_contact("Dupont", "Jean", "0601020304", "jean.dupont@example.com", 30);
    Contact c2 = make_contact("Martin", "Claire", "0605060708", "claire.martin@example.com", 27);
    Contact c3 = make_contact("Bernard", "Paul", "0611121314", "paul.bernard@example.com", 40);

    /* c) Ajouter les contacts au carnet d'adresses */
    carnet = ajouter_contact(carnet, c1);
    carnet = ajouter_contact(carnet, c2);
    carnet = ajouter_contact(carnet, c3);

    /* d) Vérifier si le carnet est plein */
    printf("\nAprès ajout de 3 contacts:\n");
    printf("Taille: %d\n", taille_carnet(&carnet));
    printf("Est vide? %s\n", est_vide(&carnet) ? "Oui" : "Non");
    printf("Est plein? %s\n", est_plein(&carnet) ? "Oui" : "Non");

    /* e) Vérifier si le carnet est vide */
    /* Already printed above */

    /* Afficher le 2ème contact (i=1) */
    printf("\n2ème contact (indice 1):\n");
    Contact second = ieme_contact(&carnet, 1);
    print_contact(&second);

    /* Chercher un contact par nom */
    printf("\nChercher 'Martin':\n");
    Contact found = chercher_contact(&carnet, "Martin");
    print_contact(&found);

    /* Supprimer un contact */
    carnet = supprimer_contact(carnet, "Dupont");
    printf("\nAprès suppression de 'Dupont', taille: %d\n", taille_carnet(&carnet));

    /* Lister tous les contacts restants */
    printf("\nContacts restants:\n");
    for (int i = 0; i < taille_carnet(&carnet); ++i) {
        printf("[%d] ", i);
        Contact cc = ieme_contact(&carnet, i);
        print_contact(&cc);
    }

    /* Test supplémentaire: tentative d'ajout invalide (nom/prenom vides) */
    printf("\nTentative d'ajout d'un contact invalide (nom/prenom vides) ...\n");
    int taille_avant = taille_carnet(&carnet);
    Contact invalide = make_contact("", "", "0700000000", "nope@example.com", 20);
    carnet = ajouter_contact(carnet, invalide);
    int taille_apres = taille_carnet(&carnet);
    printf("Taille avant: %d, taille apres: %d (attendu: inchangée)\n", taille_avant, taille_apres);

    return 0;
}
