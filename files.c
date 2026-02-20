#include <stdio.h>
#include <stdlib.h>


typedef struct Element {
    int valeur;
    struct Element *suivant;
} Element;

typedef struct File {
    Element *tete;
    Element *queue;
} File;


void initialiser(File *f) {
    f->tete = NULL;
    f->queue = NULL;
}


void enfiler(File *f, int val) {
    Element *n = (Element*)malloc(sizeof(Element));
    n->valeur = val;
    n->suivant = NULL;

    if (f->queue == NULL) { // file vide
        f->tete = n;
        f->queue = n;
    } else {
        f->queue->suivant = n;
        f->queue = n;
    }
}

int defiler(File *f) {
    if (f->tete == NULL) {
        printf("File vide\n");
        return -1;
    }

    Element *tmp = f->tete;
    int val = tmp->valeur;

    f->tete = tmp->suivant;

    if (f->tete == NULL)
        f->queue = NULL;

    free(tmp);
    return val;
}


void afficher(File *f) {
    Element *c = f->tete;
    while (c != NULL) {
        printf("%d ", c->valeur);
        c = c->suivant;
    }
    printf("\n");
}


int taille(File *f) {
    int n = 0;
    Element *c = f->tete;
    while (c != NULL) {
        n++;
        c = c->suivant;
    }
    return n;
}


int identique(File *f1, File *f2) {
    Element *a = f1->tete;
    Element *b = f2->tete;

    while (a != NULL && b != NULL) {
        if (a->valeur != b->valeur)
            return 0;
        a = a->suivant;
        b = b->suivant;
    }

    if (a == NULL && b == NULL)
        return 1;

    return 0;
}


int main() {
    File f1, f2;
    initialiser(&f1);
    initialiser(&f2);

    enfiler(&f1, 1);
    enfiler(&f1, 2);
    enfiler(&f1, 3);

    enfiler(&f2, 1);
    enfiler(&f2, 2);
    enfiler(&f2, 3);

    printf("File 1 : ");
    afficher(&f1);

    printf("Taille : %d\n", taille(&f1));

    if (identique(&f1, &f2))
        printf("Files identiques\n");
    else
        printf("Files differentes\n");

    return 0;
}
