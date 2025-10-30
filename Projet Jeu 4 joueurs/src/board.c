#include <stdio.h>
#include <stdlib.h>
#include "../include/board.h"
#include "../include/card.h"
#include "../include/player.h"
#include "../include/constantes.h"


struct board_struct {
    // Nombre d'équipe dans le jeu
    int num_teams;

    // Tableau des scores de chaque équipe
    // L'indice doit correspondre avec l'indice du tableau teams
    int* scores;

    // Tableau des équipes en jeu
    player** teams;

    // Tableau du nombre de joueuse de chaque équipe
    // L'indice doit correspondre avec l'indice du tableau teams
    int* num_player_in_teams;

    // Tableau des cartes mises de cotés
    card* out_of_game_cards;

    // Nombre de carte mise de coté
    int num_out_of_game_cards;

    /* Tache E.3 */
    /* Nombre de jetons posé sur la table */
    int tokens;
};

typedef struct board_struct board_struct;

board create_board() {
    board_struct* new_board = malloc(sizeof(board_struct));
    
    new_board->num_teams = 0;

    new_board->scores = malloc(MAX_NUM_OF_TEAMS*sizeof(int));
    
    new_board->teams = malloc(MAX_NUM_OF_TEAMS*sizeof(player*));
    for (int i=0; i<MAX_NUM_OF_TEAMS; i++) 
        new_board->teams[i] = malloc(MAX_NUM_OF_PLAYERS_PER_TEAM*sizeof(player));

    new_board->num_player_in_teams = malloc(MAX_NUM_OF_TEAMS*sizeof(int));

    new_board->out_of_game_cards = malloc(MAX_NUM_OUT_OF_GAME_CARDS*sizeof(card));
    new_board->num_out_of_game_cards = 0;
    new_board->tokens = 0;

    return (board)new_board;
}


void free_board(board b) {
    board_struct* brd = b;

    free(brd->scores);
    free(brd->out_of_game_cards);
    
    for (int i = 0; i < brd->num_teams; i++)
        free(brd->teams[i]);
    
    free(brd->teams);
}


void add_team(board b) {
    board_struct* brd = b;
    // Vérifier si il y a suffisament d'équipes
    if (brd->num_teams > MAX_NUM_OF_TEAMS) return;
    
    // Initialisation du score à 0
    brd->scores[brd->num_teams] = 0;

    // Initialisation du nombre de joueurs dans l'équipe
    brd->num_player_in_teams[brd->num_teams] = 0;

    brd->num_teams++;
    
}

int get_number_of_teams(board d) {
    struct board_struct* brd = d;
    
    return brd->num_teams;
}

void add_player_to_team(board b, int team_id, player p) {
    board_struct* brd = b;

    // Vérification de la valeur de team_id
    if (team_id < 0 || team_id >= brd->num_teams) 
        return;

    // Vérification du nombre de joueuse dans l'équipe en question
    if (brd->num_player_in_teams[team_id] > MAX_NUM_OF_PLAYERS_PER_TEAM) 
        return;

    // Ajout de la joueuse dans l'équipe voulue
    brd->teams[team_id][brd->num_player_in_teams[team_id]] = p;

    // Incrémentation du nombre de joueuse dans l'équipe
    brd->num_player_in_teams[team_id]++;
}

int get_number_of_players_in_team(board d, int team_id) {
    struct board_struct* brd = d;

    // Vérification de l'index
    if (team_id >= 0 && team_id < brd->num_teams)
        return brd->num_player_in_teams[team_id];
    return -1;    
}

player get_player(board b, int team_id, int player_index) {
    board_struct* brd = b;

    // Vérification des index
    if (team_id < 0 || team_id >= brd->num_teams || player_index < 0 || player_index >= brd->num_player_in_teams[team_id]) 
        return NULL;
    
    return (player)brd->teams[team_id][player_index];
    
}


int get_score_of_team(board b, int team_id) {
    board_struct* brd = b;

    // Vérification de l'index
    if (brd->num_teams > team_id && team_id>=0)
        return (brd->scores[team_id]);
    return -1;    
}

void set_score_of_team(board b, int team_id, int score) {
    board_struct* brd = b;

    // Vérification de l'index et du score
    if (score > 0 && team_id >= 0 && brd->num_teams > team_id)
        brd->scores[team_id] = score;
} 

void add_out_of_game_cards(board b, card c) {
    board_struct* brd = b;

    brd->out_of_game_cards[brd->num_out_of_game_cards] = c;
    brd->num_out_of_game_cards++;
}

int get_number_of_out_of_game_cards(board b) {
    return ((board_struct*)b)->num_out_of_game_cards;
}


card get_out_of_game_card(board b, int card_index) {
    board_struct* brd = (board_struct*)b;
    
    // Vérification de l'index
    if (card_index >= 0 && card_index < brd->num_out_of_game_cards)
        return brd->out_of_game_cards[card_index];
    return NULL;    
}

void remove_out_of_game_cards(board b, card c) {
    board_struct* brd = (board_struct*)b;

    int index = -1;
    
    for (int i = 0; i < brd->num_out_of_game_cards; i++) {
        if ((get_card_id(c) == get_card_id(brd->out_of_game_cards[i]))) {
            index = i;
            break;
        }
    }
    if (index == -1) return;
    for (int i = index; i < brd->num_out_of_game_cards - 1; i++) {
    brd->out_of_game_cards[i] = brd->out_of_game_cards[i + 1];

    }
    brd->num_out_of_game_cards--;
}
