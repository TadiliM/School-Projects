#ifndef _INTERFACE_H
#define _INTERFACE_H

#include "player.h"
#include "board.h"

/**
* \brief Affiche toutes les informations du jeu
* \param b Un plateau de de jeu de type \a board
*/
void display_board(board);

/**
* \brief Demande son pari à une joueuse
* \param p Une joueuse de type \a player
* \return Un entier encodant le pari (1=Victoire et 0=Défaite)
*/
int ask_gamble(player);

/**
* \brief Demande à une joueuse le nombre de carte qu'elle veut poser sur la table
* \param p Une joueuse de type \a player
* \return Le nombre de cartes que la joueuse veut poser
*/
int ask_number_of_played_cards(player);

/**
* \brief Demande à une joueuse la carte qu'elle souhaite jouer
* \param p Une joueuse de type \a player
* \return La carte que la joueuse souhaite jouer
*/
card ask_card(player);

/**
* \brief Affiche un message avec les informations de fin de jeu
* \param b Un plateau de type \a board
*/
void display_end_game(board);

/**
* \brief Affiche le message donné en entrée
* \param c une chaine de caractères de type \a char*
* \return Un entier encodant le pari
*/
void display_message(char*);

/* Tache E.3 */
/**
 * \brief Demande à une joueuse le nombre de jetons voulant poser avec son paris
 * \param p Une joueuse
 * \return Un entier qui est le nombre de jetons posé
 */
int ask_tokens(player p);

//Tâche E.2:
/**
* \brief Demande à une joueuse la couleur sur laquelle porte sont pari.
* \param p Une joueuse de type \a player
* \return Un entier encodant la couleur (0=multicolore , 1=rouge et 2=noir)
*/
int ask_gamble_color(player);

#endif