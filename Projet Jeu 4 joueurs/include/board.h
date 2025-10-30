#ifndef _BOARD_H
#define _BOARD_H
#include "../include/card.h"
#include "../include/player.h"

typedef void* board;

/**
 * \ alloue la mémoire nécessaire pour créer un nouveau plateau 
 * \return un board
 */


board create_board();

/**
 * \ libère toute la mémoire allouée au plateau donné en entrée 
 * \param board un board
 */


void free_board(board);


/**
 * \ ajoute une équipe au plateau 
 * \param board un board
 */


void add_team(board);


/**
 * \ renvoie le nombre d'équipes présentes dans sur le plateau
 * \param board un board
 * \return  le nombre d'équipes présentes sur le plateau
 */

int get_number_of_teams(board);



/**
 * \ ajoute la joueuse à l'équipe dont l'id est \a team_id 
 * \param board un board
 * \param team_id un entier
 */

void add_player_to_team(board, int team_id, player);


/**
 * \ renvoie le nombre de joueuses dans l'équipe dont l'id est \a team_id
 * \param board un board
 * \param team_id un entier
 * \return le nombre de joueuses dans l'équipe dont l'id est \a team_id
 */

int get_number_of_players_in_team(board, int team_id);


/**
 * \  renvoie la joueuse de l'équipe dont l'id est \a team_id et dont l'indice dans l'équipe est \a player_index
 * \param board un board
 * \param team_id un entier
 * \return la joueuse de l'équipe dont l'id est \a team_id
 */

player get_player(board, int team_id, int player_index);



/**
 * \ renvoie le score de l'équipe dont l'id est \a team_id 
 * \param board un board
 * \param team_id un entier
 * \return le score de l'équipe dont l'id est \a team_id
 */

int get_score_of_team(board, int team_id);


/**
 * \ remplace le score de l'équipe dont l'id est \a team_id par la valeur donnée en entrée
 * \param board un board
 * \param team_id un entier
 */

void set_score_of_team(board, int team_id, int);


/**
 * \ ajoute la carte à l'ensemble des cartes mises de côté. Cette fonction ne modifie pas les mains ou les cartes posées sur la table
 * \param board un board
 * \param card cartes hors du jeu
 */

void add_out_of_game_card(board, card);



/**
 * \ renvoie le nombre de cartes mises de côté
 * \param board un board
 * \param team_id un entier
 * \return le nombre de cartes mises de côté
 */

int get_number_of_out_of_game_cards(board);



/**
 * \  renvoie la carte mise de côté dont l'indice est \a card_index
 * \param board un board
 * \param card_index index d'une carte hors du jeu
 */

card get_out_of_game_card(board, int card_index);



/**
 * \  supprime la carte de l'ensemble des cartes mises de côté
 * \param board un board
 * \param card cartes hors du jeu
 */

void remove_out_of_game_cards(board, card);

#endif