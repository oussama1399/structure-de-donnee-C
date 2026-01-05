// Inclusion des bibliothèques nécessaires
// Made by Kaddouri Oussama
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Définition de la structure de la pile
typedef struct Pile {
    int valeur; // Valeur stockée dans la pile
    struct Pile *suivant; // Pointeur vers l'élément suivant
} Pile;

// Fonction pour empiler un élément dans la pile
void empiler(Pile *sommet, int valeur) {
    Pile *nouveau = (Pile *)malloc(sizeof(Pile));
    nouveau->valeur = valeur;
    nouveau->suivant = sommet;
    sommet = nouveau;
}

// Fonction pour dépiler un élément de la pile
int depiler(Pile *sommet) {
    if (sommet == NULL) {
        printf("Pile vide!\n");
        return -1; // Indique que la pile est vide
    }
    int valeur = sommet->valeur;
    Pile *temp = sommet;
    sommet = sommet->suivant;
    free(temp);
    return valeur;
}
// Exercice 1.1 : Calcul de la factorielle en utilisant une pile
int factorielle(int n) {
    Pile *pile = NULL;
    for (int i = 1; i <= n; i++) {
        empiler(&pile, i);
    }
    int resultat = 1;
    while (pile != NULL) {
        resultat *= depiler(&pile);
    }
    return resultat;
}

// Exercice 1.2 : Création d'une copie d'une pile
Pile creer_copie(Pile *p) {
    Pile *temp = NULL;
    Pile *copie = NULL;
    while (p != NULL) {
        empiler(temp, p->valeur);
        p = p->suivant;
    }
    while (temp != NULL) {
        empiler(copie, depiler(&temp));
    }
    return copie;
}

// Exercice 1.3 : Recherche d'un élément dans une pile
void chercher_element(Pile *p, int e) {
    while (p != NULL) {
        if (p->valeur == e) {
            printf("L'élément existe dans la pile\n");
            return;
        }
        p = p->suivant;
    }
    printf("L'élément n'existe pas dans la pile\n");
}

// Exercice 2.1 : Vérification si une chaîne est un palindrome
int est_palindrome(const char *chaine) {
    int longueur = strlen(chaine);
    Pile *pile = NULL;
    for (int i = 0; i < longueur; i++) {
        empiler(&pile, chaine[i]);
    }
    for (int i = 0; i < longueur; i++) {
        if (chaine[i] != depiler(&pile)) {
            return 0;
        }
    }
    return 1;
}


// Exercice 2.2 : Inversion d'une chaîne de caractères
void inverser_chaine(const char *chaine) {
    Pile *pile = NULL;
    for (int i = 0; chaine[i] != '\0'; i++) {
        empiler(&pile, chaine[i]);
    }
    while (pile != NULL) {
        printf("%c", depiler(&pile));
    }
    printf("\n");
}

// Exercice 3 : Vérification du parenthésage d'une expression
int parenthesage(const char *expression) {
    Pile *pile = NULL;
    for (int i = 0; expression[i] != '\0'; i++) {
        if (expression[i] == '(') {
            empiler(&pile, '(');
        } else if (expression[i] == ')') {
            if (pile == NULL) {
                return 0;
            }   
        }
    }
    return pile == NULL;
}

// Exercice 4 : Évaluation d'une expression postfixée
int est_operande(char c) {
    // Vérifie si le caractère est un opérande (chiffre)
    return c >= '0' && c <= '9';
}

int effectuer_operation(int a, int b, char operateur) {
    // Effectue l'opération arithmétique spécifiée
    switch (operateur) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default: return 0;
    }
}

int evaluer_postfixe(const char *expression) {
    Pile *pile = NULL;
    for (int i = 0; expression[i] != '\0'; i++) {
        if (est_operande(expression[i])) {
            empiler(&pile, expression[i] - '0');
        } else {
            int b = depiler(&pile);
            int a = depiler(&pile);
            int resultat = effectuer_operation(a, b, expression[i]);
            empiler(&pile, resultat);
        }
    }
    return depiler(&pile);
}

int main() {
    // Tests des différentes fonctions

    // Test de la fonction factorielle
    printf("Factorielle de 5: %d\n", factorielle(5));

    // Création et copie d'une pile
    Pile *pile = NULL;
    empiler(&pile, 1);
    empiler(&pile, 2);
    empiler(&pile, 3);

    Pile *copie = creer_copie(pile);

    // Recherche d'éléments dans une pile
    chercher_element(pile, 2);
    chercher_element(pile, 5);

    // Vérification des palindromes
    printf("Est palindrome (radar): %d\n", est_palindrome("radar"));
    printf("Est palindrome (informatique): %d\n", est_palindrome("informatique"));

    // Inversion d'une chaîne de caractères
    printf("Inversion de 'salam': ");
    inverser_chaine("salam");

    // Vérification du parenthésage
    printf("Parenthesage '(2+6)/(9-3)': %d\n", parenthesage("(2+6)/(9-3)"));
    printf("Parenthesage '((3+6)/(5+9)': %d\n", parenthesage("((3+6)/(5+9)"));

    // Évaluation d'une expression postfixée
    printf("Évaluation postfixée '23+5*': %d\n", evaluer_postfixe("23+5*"));

    return 0;
}