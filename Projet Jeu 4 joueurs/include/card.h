#ifndef _CARD_H
#define _CARD_H

/**
* Le type \a card permet d'accéder à toutes les informations relatives à une carte
*/
typedef void* card;

/**
* \brief Initialise une carte sans valeur et lui alloue un espace mémoire
* \return Une carte sans valeur avec un identifiant unique entier
*/
card create_card();

/** 
* \brief Libère la mémoire allouée la carte donnée en entrée
* \param c Une carte de type \a card
*/
void free_card(card);

/**
* \brief Récupère l'identifiant d'une carte
* \param c Une carte de type \a card
* \return L'identifiant de la carte
*/
int get_card_id(card);

/**
* \brief Récupère la carte correspondant à l'identifiant donné en entrée
* \param n un entier
* \return La carte associée à l'identifiant
*/
card get_card_by_id(int);

/**
* \brief Récupère la valeur de la carte
* \param c Une carte de type \a card
* \return La valeur de la carte
*/
int get_value(card);

/**
* \brief Remplace la valeur de la carte par l'entier donné en entrée
* \param c,n Une carte de type \a card et un entier
*/
void set_value(card,int);

//Tâche E.2:
/**
* \brief Récupère la couleur de la carte
* \param c Une carte de type \a card
* \return La couleur de la carte
*/
int get_color(card);

//Tâche E.2:
/**
* \brief Remplace la couleur de la carte par l'entier (1:rouge ; 2:noir) donné en entrée
* \param c,n Une carte de type \a card et un entier
*/
void set_color(card,int);

#endif
