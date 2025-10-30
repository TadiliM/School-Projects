#include <stdio.h>
#include <stdlib.h>
#include "../include/player.h"
#include "../include/constantes.h"



struct player {
  // Identifiant de la joueur
  int id;

  // Main de la joueuse
  card* hand;
  
  // Taille de la main de la joueuse
  int hand_size;

  // Cartes jouées jusqu'à présent (posées sur la table)
  card* played_card; 
  
  //Pari de la joueuse
  // slate = 1 <=> Victoire et slate = 0 <=> Défaite
  // slate = -1 si l'ardoise est vide
  int slate;

  //Tâche E.2:
  //couleur du pari de la joueuse
  // slate_color = 0 <=> multicolore , slate_color = 1 <=> rouge et slate_color = 2 <=> noir
  // slate = -1 si l'ardoise est vide
  int slate_color;

  /* Tache E.3 */
  /* Nombre de jetons restants à la joueuse*/
  int tokens;
};

//Variable global pour le nombre de joueuses en cours de partie
//Pour faciliter la répartition des identifiants uniques
int nb_joueuses = 0;

//Variable global pour les différentes joueuses de la partie
//Pour faciliter la recherche de joueuse par l'indentifiant
//(J'utilise static pour que le tableau n'est pas modifiable en dehors de player.c)
static struct player** players;

// Etant donné que malloc ne fonctionne pas en dehors d'une fonction
// J'initialise le tableau players dans la fonction init_players()
void init_players() {
  if (players == NULL) 
    players = malloc(MAX_PLAYERS*sizeof(struct player));
}



player create_player() {
  init_players();

  struct player* p = malloc(sizeof(struct player));

  p->id = nb_joueuses+1;
  p->hand= malloc(5*sizeof(card));
  p->hand_size = 0;
  p->played_card = malloc(5*sizeof(card));
  p->slate = -1;
  //Tâche E.2:
  p->slate_color = -1;

  /* Tache E.3 */
  p->tokens = 20;

  // On ajoute la nouvelle joueuse à players
  players[nb_joueuses] = p;

  // On incrémente le nombre de joueuses dans la partie
  nb_joueuses++;

  player resultat = p;
  return resultat;
} 

void free_player(player* p) {
  struct player* p2 = *p;

  // On libère la mémoire
  free(p2->hand);
  free(p2->played_card);

  // On supprime la joueuse du tableau players
  // Etape 1 : trouver l'indice de cette joueuse dans le tableau
  int index = 0;
  while (players[index] != p2) index++;

  // Etape 2 : reculer d'un cran dans le tableau toutes les joueuses se situant après la joueuse enlevé
  while (index < nb_joueuses - 1 ) players[index] = players[index + 1];

  // Etape 3 : enlever la dernière joueuse du tableau (qui est maintenant en double)
  players[nb_joueuses - 1] = NULL;


  // On décrémente le nombre de joueuses dans la partie
  nb_joueuses--;

  free(p2);
}

int get_player_id(player p) {
  struct player* p2 = p;
  return p2->id;
}

player* get_player_by_id(int n) {
  if (n <= 0 || n > nb_joueuses) return NULL;
  
  // On cherche la joueuse dans le tableau players
  int index = 0;
  while (players[index]->id != n) index ++;
  
  return (player*)players[index];
}

void add_card_to_hand(player* p, card d) {
  struct player* p2 = *p;
  if (p2->hand_size < 5) {
    p2->hand[p2->hand_size] = d;
    p2->hand_size++;
  }
  p = (player*)p2;
}

int get_size_of_hand(player p) {
  struct player* p2 = p;
  return p2->hand_size;
}

card get_card_in_hand(player p, int card_index) {
  struct player* p2 = p;
  if (card_index < 0 || card_index >= p2->hand_size) 
    return NULL;
  return p2->hand[card_index];
}

void remove_card_from_hand(player* p, card d) {
  struct player* p2 = *p;

  // Le but est de trouver l'indice de la carte d dans la main de p
  // Ensuite, si cette carte est trouvé, je décrémente d'un cran en arrière 
  // chaque carte se trouvant après la carte d
  // (et en remplant par cela la carte d par la carte se trouvant juste après)
  // Si la carte était la dernière dans la main de la joueuse, je décrémente seulement
  // le nombre de carte dans la main de la joueuse

  int Taille_main = p2->hand_size;

  int i=0;
  while (i < Taille_main && p2->hand[i] != d) i++;
  
  // Si i est entre 0 et hand_size - 1, alors la carte est dans la main de la joueuse
  if (i >= 0 && i < Taille_main) {

    // Le cas où la carte était à la fin de la main :
    if (i == Taille_main-1) 
      Taille_main--;
    else {

      // Remplcament des cartes :
      while (i != Taille_main - 1) {
        p2->hand[i] = p2->hand[i+1];
        i++;
      }

      // On finit par décrémenter le nombre de carte dans la main
      Taille_main--;
    }
  }

  p2->hand_size = Taille_main;

  p = (player*)p2;
}

void play_card(player* p, card d) {
  struct player* p2 = *p;

  // On vérifie que la main de la joueuse n'est pas vide
  if (p2->hand_size > 0) {

    int index = 5 - p2->hand_size ;

    p2->played_card[index] = d;

  }
  p = (player*)p2;
}

int get_number_of_played_cards(player p) {
  struct player* p2 = p;

  return 5 - p2->hand_size; // Car il y a 5 cartes initialement
}

card get_played_card(player p, int card_index) {
  struct player* p2 = p;

  int nombre_carte_jouee = 5 - p2->hand_size;

  if (card_index >= 0 && card_index < nombre_carte_jouee) 
    return p2->played_card[card_index];

  return NULL;

}

void remove_played_card(player* p, card d) {
  struct player* p2 = *p;
  
  // J'applique le même principe que pour remove_card_from_hand()

  int Taille_main_jouee = 5 - p2->hand_size;

  int i=0;
  while ( i < Taille_main_jouee && p2->played_card[i] != d) i++;
  
  // Si i est entre 0 et Taille_main_jouee - 1, alors la carte est parmis les cartes jouées par la joueuse
  if (i >= 0 && i < Taille_main_jouee) {

    // Remplcament des cartes :
    while (i != Taille_main_jouee - 1) {
      p2->hand[i] = p2->hand[i+1];
      i++;
    }

    // j'enlève la dernière carte jouée
    p2->played_card[i] = NULL;
  
  }
  p = (player*)p2;
}

int get_slate(player p) {
  struct player* p2 = p;
  return p2->slate;
}

void set_slate(player* p, int n) {
  struct player* p2 = *p;

  // Vérification que n est soit 0 soit 1
  if (n == 0 ) p2->slate = 0;
  if (n == 1 ) p2->slate = 1;

  p = (player*)p2;
}

//Tâche E.2:
int get_slate_color(player p) {
  struct player* p2 = p;
  return p2->slate_color;
}

//Tâche E.2:
void set_slate_color(player* p, int n) {
  struct player* p2 = *p;

  // Vérification que n est soit 0 soit 1 soit 2
  if (n == 0 ) p2->slate_color = 0;
  if (n == 1 ) p2->slate_color = 1;
  if (n == 2 ) p2->slate_color = 2;

  p = (player*)p2;
}

/* Tache E.3 */
int get_tokens(player p) {
  struct player* p2 = p;
  return p2->tokens;
}

/* Tache E.3 */
void set_tokens(player* p, int n) {
  struct player* p2 = *p;
  p2->tokens += n;
}
















