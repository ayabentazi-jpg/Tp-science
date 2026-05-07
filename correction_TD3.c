#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// --- Structures de données ---

typedef struct Element {
    int valeur;
    struct Element *suivant;
} Element, *Liste;

// --- 3.1 & 3.2 : Création et Recherche ---

// Complexité O(n)
Liste creerListeAleatoire() {
    Liste L = NULL;
    for (int i = 0; i < 100; i++) {
        Element *nouveau = malloc(sizeof(Element));
        nouveau->valeur = rand() % 100; // Intervalle [0, 100[
        nouveau->suivant = L;
        L = nouveau;
    }
    return L;
}

// Complexité O(n)
int rechercher(Liste L, int val) {
    while (L != NULL) {
        if (L->valeur == val) return 1;
        L = L->suivant;
    }
    return 0;
}

// --- 3.3 : Suppression du Minimum ---

// Complexité O(n)
Liste supprimerMin(Liste L) {
    if (L == NULL) return NULL;

    // 1. Trouver la valeur minimale
    int min = L->valeur;
    Element *temp = L;
    while (temp != NULL) {
        if (temp->valeur < min) min = temp->valeur;
        temp = temp->suivant;
    }

    // 2. Supprimer le premier nœud possédant cette valeur
    Element *curr = L, *prev = NULL;
    while (curr != NULL && curr->valeur != min) {
        prev = curr;
        curr = curr->suivant;
    }

    if (prev == NULL) { // Le min est en tête
        L = L->suivant;
    } else {
        prev->suivant = curr->suivant;
    }
    free(curr);
    return L;
}

// --- 3.4 : Fusion de deux listes ---

Liste ajouterFin(Liste L, int val) {
    Element *nouveau = malloc(sizeof(Element));
    nouveau->valeur = val;
    nouveau->suivant = NULL;
    if (L == NULL) return nouveau;
    Element *temp = L;
    while (temp->suivant != NULL) temp = temp->suivant;
    temp->suivant = nouveau;
    return L;
}

Liste fusionner(Liste A, Liste B) {
    Liste C = NULL;
    while (A != NULL || B != NULL) {
        if (A != NULL) {
            C = ajouterFin(C, A->valeur);
            A = A->suivant;
        }
        if (B != NULL) {
            C = ajouterFin(C, B->valeur);
            B = B->suivant;
        }
    }
    return C;
}

// --- 3.5 : Destruction ---

void detruireListe(Liste *L) {
    Element *temp;
    while (*L != NULL) {
        temp = *L;
        *L = (*L)->suivant;
        free(temp);
    }
}

// --- 3.6 : Piles (LIFO) ---

void push(Liste *P, int val) {
    Element *nouveau = malloc(sizeof(Element));
    nouveau->valeur = val;
    nouveau->suivant = *P;
    *P = nouveau;
}

int pop(Liste *P) {
    if (*P == NULL) return -1;
    Element *temp = *P;
    int v = temp->valeur;
    *P = (*P)->suivant;
    free(temp);
    return v;
}

void PairImpair(Liste *P1, Liste *P2) {
    Liste P3 = NULL;
    int v;
    // On sépare : pairs vers P2, impairs vers P3
    while (*P1 != NULL) {
        v = pop(P1);
        if (v % 2 == 0) push(P2, v);
        else push(&P3, v);
    }
    // On remet les impairs par-dessus les pairs dans P2
    while (P3 != NULL) {
        push(P2, pop(&P3));
    }
}

// --- 3.7 : Files (FIFO) et Palindrome ---

typedef struct {
    Liste front;
    Liste rear;
} File;

void enfiler(File *F, int val) {
    Element *nouveau = malloc(sizeof(Element));
    nouveau->valeur = val;
    nouveau->suivant = NULL;
    if (F->rear == NULL) {
        F->front = F->rear = nouveau;
    } else {
        F->rear->suivant = nouveau;
        F->rear = nouveau;
    }
}

int defiler(File *F) {
    if (F->front == NULL) return -1;
    Element *temp = F->front;
    int v = temp->valeur;
    F->front = F->front->suivant;
    if (F->front == NULL) F->rear = NULL;
    free(temp);
    return v;
}

int EstPalindrome() {
    File F = {NULL, NULL};
    Liste P = NULL;
    char c;
    printf("Entrez un mot (terminez par Entrée) : ");
    while ((c = getchar()) != '\n') {
        enfiler(&F, c);
        push(&P, c);
    }

    int valide = 1;
    while (F.front != NULL) {
        if (defiler(&F) != pop(&P)) valide = 0;
    }
    return valide;
}

// --- Main pour tester ---

int main() {
    srand(time(NULL));

    // Test Recherche
    Liste maListe = creerListeAleatoire();
    printf("Recherche de 50 : %s\n", rechercher(maListe, 50) ? "Trouvé" : "Absent");

    // Test Palindrome
    if (EstPalindrome()) printf("C'est un palindrome !\n");
    else printf("Ce n'est pas un palindrome.\n");

    detruireListe(&maListe);
    return 0;
}