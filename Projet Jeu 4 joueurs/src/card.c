#include <stdio.h>
#include <stdlib.h>
#include "../include/card.h"
#include "../include/constantes.h"

struct card {
    //Valeur de la carte
    int value;

    //Identifiant de la carte
    int id;

    //Tâche E.2: ajout de la couleur de la carte (1:rouge ; 2:noir)
    int color;
};

 
//Variable global pour le nombre de carte en cours de partie
//Pour faciliter la répartition des identifiants uniques
int nb_cards = 0;

//Variable global pour les différentes joueuses de la partie
//Pour faciliter la recherche de joueuse par l'indentifiant
//(J'utilise static pour que le tableau n'est pas modifiable en dehors de card.c)
static struct card** cards;

// Etant donné que malloc ne fonctionne pas en dehors d'une fonction
// J'initialise le tableau players dans la fonction init_cards()
void init_cards() {
  if (cards == NULL) 
    cards = malloc(MAX_CARDS*sizeof(struct card));
}

card create_card() {
    init_cards();
    struct card* d = malloc(sizeof(struct card));

    d->id = nb_cards + 1;
    d->value = 0;      //On initialise la carte sans valeur
    //Tâche E.2: on initialise la carte sans couleur
    d->color = 0;
    // On ajoute la carte au tableau des cartes et on incrémente le conteur de carte
    cards[nb_cards] = d;
    nb_cards++;

    return (card)d;
}

void free_card(card d) {
    struct card* d2 = d;

    free(d2);

    nb_cards--;
}

int get_card_id(card d) {
    struct card* d2 = d; 
    return d2->id;
}

card get_card_by_id(int n) {
    if (n <= 0 || n > nb_cards) return NULL;
  
    // On cherche la joueuse dans le tableau players
    int index = 0;
    while (cards[index]->id != n) index ++;

    return (card)cards[index];
}

int get_value(card d) {
    struct card* d2 = d; 
    return d2->value;
}

void set_value(card d, int n) {
    struct card* d2 = d;
    if (n>0 && n<=5) 
        d2->value = n;
    d = (card)d2;
}

//Tâche E.2:
int get_color(card d) {
    struct card* d2 = d; 
    return d2->color;
}

//Tâche E.2:
void set_color(card d, int n) {
    struct card* d2 = d;
    if (n>0 && n<=2) 
        d2->color = n;
    d = (card)d2;
}