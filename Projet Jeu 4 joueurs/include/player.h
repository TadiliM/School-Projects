/**
 * \file player.h
 * \date 28/02/2025
 * 
 * \brief Ce fichier décrit le type player et les fonctions
 * manipulant les joueuses et leurs informations relatives
 
*/


#ifndef _PLAYER_H
#define _PLAYER_H

#include "../include/card.h"


/**
* \brief Type abstrait pour une joueuse, permettant d'accéder aux informations relatives à une joueuses.
*/
typedef void* player;

/**
 * \brief Crée un nouveau joueur 
 * Crée un nouveau joueur sans carte en main, sans carte posée sur la table
 * et avec une ardoise vide. La joueuse obitent un identifiant unique entier 
 * \return Un nouveau joueur
 */
player create_player();
 
/**
 * \brief Libère la mémoire alloué pour une joueuse \a p
 * \param p Une joueuse
 * \return rien
 */
void free_player(player* p);

/**
 * \brief Obtient l'identifiant de la joueuse \a p
 * \param p Une joueuse
 * \return n L'identifiant de la joueuse
 */
int get_player_id(player p);

/**
 * \brief Renvoie la joueuse associé à l'identifiant \a n
 * Si l'identifiant ne correspond à aucune joueuse, get_player_by_id renvoie NULL
 * \param n Un entier positif
 * \return p Une joueuse
 */
player* get_player_by_id(int n);


/**
 * \brief Ajoute la carte \a d à la main de la joueuse \a p
 * \param p Une joueuse
 * \param d Une carte
 * \return rien
 */
void add_card_to_hand(player* p, card d);

/**
 * \brief Renvoie la taille de la main de la joueuse \a p
 * \param p Une joueuse
 * \return n Un entier positif
 */
int get_size_of_hand(player p);

/**
 * \brief Renvoie la carte dans la main de la joueuse \a p d'index \a card_index
 * Si l'indice est plus grande que la taille de la main de la joueuse, la carte
 * renvoyé est NULL
 * 
 * \param p Une joueuse
 * \param card_index Un entier
 * \return Une carte de la main de la joueuse \a p
 */
card get_card_in_hand(player p, int card_index);

/**
 * \brief Enlève la carte \a d dans la main de la joueuse \a p
 * \param p Une joueuse
 * \param d Une carte
 * \return rien
 */
void remove_card_from_hand(player* p, card d);

/**
 * \brief Fais jouer la carte \a d par la joueuse \a p
 * Cette ne fonction ne supprime pas la carte de la main de la joueuse \a p,
 * ni ne vérifie si \a d est dans la main de la joueuse \a p.
 * \param p Une joueuse
 * \param d Une carte
 * \return rien
 */
void play_card(player* p, card d);

/**
 * \brief Renvoie le nombre de cartes jouées posées sur la table de la joueuse \a p
 * \param p Une joueuse
 * \return Un entier positif ou nul
 */
int get_number_of_played_cards(player p);

/**
 * \brief Renvoie la carte jouée et posée sur la table par la joueuse \a p
 * dont l'indice est \a card_index
 * La carte NULL est renvoyé si la joueuse n'a jouée aucune carte 
 * \param p Une joueuse
 * \param card_index Un entier positif ou nul
 * \return Une carte
 */
card get_played_card(player p, int card_index);

/**
 * \brief Supprime la carte \d de la table de la joueuse \a p
 * \param p Une joueuse
 * \param d Une carte
 * \return rien
 */
void remove_played_card(player* p, card d);

/**
 * \brief Renvoie le pari de la joueuse \a p écrit sur son ardoise
 * \param p Une joueuse
 * \return Un entier représentant le pari
 */
int get_slate(player p);

/**
 * \brief Remplace le pari de la joueuse \a p par le pari représenté par \a n
 * \param p Une joueuse
 * \param n Un entier représentant un pari
 * \return rien
 */
void set_slate(player* p, int n);

//Tâche E.2:
/**
 * \brief Renvoie la couleur du pari de la joueuse \a p écrit sur son ardoise
 * \param p Une joueuse
 * \return Un entier représentant la couleur du pari
 */
 int get_slate_color(player p);

 //Tâche E.2:
/**
 * \brief Remplace la couleur du pari de la joueuse \a p par la couleur représenté par \a n (1:rouge ; 2:noir)
 * \param p Une joueuse
 * \param n Un entier représentant la couleur du pari
 * \return rien
 */
 void set_slate_color(player* p, int n);

 /* Tache E.3 */
 /**
  * \brief Renvoie le nombre de jetons restants à la joueuse \a p
  * \param p Une joueuse
  * \return Un entier représentant le nombre de jetons restants
  */
 int get_tokens(player p);


 /* Tache E.3 */
 /**
  * \brief Additionne le nombre de jetons de la joueuse \a p par \a n
  * \param p Une joueuse
  * \param n Un entier positif ou négatif
  * \return rien
  */
 void set_tokens(player* p, int n);
#endif
