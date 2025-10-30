#include "../include/player.h"
#include "../include/card.h"
#include "../include/interface.h"
#include "../include/board.h"
#include "../include/constantes.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>


void shuffle_pack(card *paquet, int taille) {
    for (int i = 0; i < taille; i++) {
        int j = rand() % taille;
        card temp = paquet[i];
        paquet[i] = paquet[j];
        paquet[j] = temp;
    }
}
int main(){
	/*Début du jeu
	*On commence par créer la table de jeu*/

	board game_board =  create_board();
	//Ajout d'une première équipe
	add_team(game_board);
	//Joueuse n°1 de la team et son id
	player team_1_member_1 =  create_player();
	
	//int member_1_id =  get_player_id(team_1_member_1);
	
	//Joueuse n°2 de la team_1 et son id
	player team_1_member_2 = create_player();
	//int member_2_id =  get_player_id(team_1_member_2);
	//Ajout des membres de la team_1
	add_player_to_team(game_board, 0, team_1_member_1);
	add_player_to_team(game_board, 0, team_1_member_2);

	//Deuxième équipe
	add_team(game_board);
	//Joueuse n°1 de la team_2 et son id
	player team_2_member_1 =  create_player();
	//int member_3_id =  get_player_id(team_2_member_1);
	
	//Joueuse n°2 de la team et son id
	player team_2_member_2 = create_player();
	//int member_4_id =  get_player_id(team_2_member_2);
	//Ajout des membres de la team_1
	add_player_to_team(game_board, 1, team_2_member_1);
	add_player_to_team(game_board, 1, team_2_member_2);
	//Création du paquet de cartes (20 au total)
	card *paquet =  malloc(20*sizeof(card));
	for(int i = 0; i <  5; i++){
		for(int j = 0; j < 4; j++){
			card c =  create_card();
			set_value(c, i + 1);
			//Tâche E.2:
			set_color(c, (j%2)+1);
			paquet[i*4 + j] = c;
		}
	}
	
	//Distribution des cartes de jeu
	srand(time(NULL));
	shuffle_pack(paquet, 20);
 
	//Distribution des cartes 
	int index = 0;
	for(int i = 0; i < 5; i++){
		add_card_to_hand(&team_1_member_1, paquet[index++]);
		add_card_to_hand(&team_1_member_2, paquet[index++]);
			
		//Distribuer les cartes aux membres de l'équipe 2
		add_card_to_hand(&team_2_member_1, paquet[index++]);
		add_card_to_hand(&team_2_member_2, paquet[index++]);
	}
	
	free(paquet);
	//On vérifie si chaque joueuse a 5 cartes
	int i = get_size_of_hand(team_1_member_1); 
	int j = get_size_of_hand(team_1_member_2);
	int k = get_size_of_hand(team_2_member_1);
	int l = get_size_of_hand(team_2_member_2);
	if(i == 5 && j == 5 && k == 5 && l == 5){
		//Ici toutes les joueuses ont 5 cartes, on peut donc commencer le jeu
		//On s'assure qu'on a bien deux teams
		//int *paris =  malloc(2*sizeof(int));
		
		if(get_number_of_teams(game_board) == 2 ){
			//Tours de jeu
			/* Tache E.3 */
			/* Le score est désormais compté avec le nombre de jetons restans et non le nombre de gains */
			int final_score_1 = get_tokens(team_1_member_1) + get_tokens(team_1_member_2);
			int final_score_2 = get_tokens(team_2_member_1) + get_tokens(team_2_member_2);
			for(int t = 1; t <= 3; t++){
				//scores lors du tour en cours
				//Tâche E.2: On differencie les scores obtenus selon la couleur des cartes
				//multicolore:
				int score_1 = 0; 
				int score_2 = 0;
				//rouge:
				int score_1_red = 0;
				int score_2_red = 0;
				//noir:
				int score_1_black = 0;
				int score_2_black = 0;
				//Gérer les paris-soit 0 pour un Défaite soit 1 pour une VIctoire
				int i1 = rand()%2; set_slate(&team_1_member_1, i1);
				int i2 = rand()%2; set_slate(&team_1_member_2, i2);
				int i3 = rand()%2; set_slate(&team_2_member_1, i3);
				int i4 = rand()%2; set_slate(&team_2_member_2, i4);

				//Placement  des cartes et comparaison
				//Le nombre de cartes que les joueuses veulent jouer
				int play_nb_card_1 = ask_number_of_played_cards(team_1_member_1);
				for(int i = 0; i < play_nb_card_1; i++){
					card c =  ask_card(team_1_member_1);
					remove_card_from_hand(&team_1_member_1, c);
					play_card(&team_1_member_1, c);
					score_1 += get_value(c);
					//Tâche E.2: On modifie les scores selon la couleur de la carte
					if (get_color(c)==1){
						score_1_red += get_value(c);
					}
					if (get_color(c)==2){
						score_1_black += get_value(c);
					}
					//add_out_of_game_cards(game_board, c);
				}
				//Pour le joueur 2 de la team 1
				int n2 = ask_number_of_played_cards(team_1_member_2);
				for(int i = 0; i < n2; i++){
					card c =  ask_card(team_1_member_2);
					remove_card_from_hand(&team_1_member_2, c);
					play_card(&team_1_member_2, c);
					score_1 += get_value(c);
					//Tâche E.2: On modifie les scores selon la couleur de la carte
					if (get_color(c)==1){
						score_1_red += get_value(c);
					}
					if (get_color(c)==2){
						score_1_black += get_value(c);
					}
					//add_out_of_game_cards(game_board, c);
				}
				//Pour les joueuses de la team 2
				int n3 = ask_number_of_played_cards(team_2_member_1);
				for(int i = 0; i < n3; i++){
					card c =  ask_card(team_2_member_1);
					remove_card_from_hand(&team_2_member_1, c);
					play_card(&team_2_member_1, c);
					score_2 += get_value(c);
					//Tâche E.2: On modifie les scores selon la couleur de la carte
					if (get_color(c)==1){
						score_2_red += get_value(c);
					}
					if (get_color(c)==2){
						score_2_black += get_value(c);
					}
					//add_out_of_game_cards(game_board, c);
				}
				int n4 = ask_number_of_played_cards(team_2_member_2);
				for(int i = 0; i < n4; i++){
					card c =  ask_card(team_2_member_2);
					remove_card_from_hand(&team_2_member_2, c);
					play_card(&team_2_member_2, c);
					score_2 += get_value(c);
					//Tâche E.2: On modifie les scores selon la couleur de la carte
					if (get_color(c)==1){
						score_2_red += get_value(c);
					}
					if (get_color(c)==2){
						score_2_black += get_value(c);
					}
					//add_out_of_game_cards(game_board, c);
				}
				
				// Récupérer les scores des équipes
				 /*int score_1 = get_score_of_team(game_board, 0);
				 int score_2 = get_score_of_team(game_board, 1);*/

				//Tâche E.2:
				// Demande des paris pour chaque joueuse en incluant les couleurs
                int a1_color = ask_gamble_color(team_1_member_1);
				int a1 = ask_gamble(team_1_member_1); 
                int a2_color = ask_gamble_color(team_1_member_2);
				int a2 = ask_gamble(team_1_member_2); 
				int a3_color = ask_gamble_color(team_2_member_1); 
                int a3 = ask_gamble(team_2_member_1); 
				int a4_color = ask_gamble_color(team_2_member_2); 
                int a4 = ask_gamble(team_2_member_2);


				/* Tache E.3 */
				/* Demande des placements de jetons */
				int token1 = ask_tokens(team_1_member_1);
				set_tokens(&team_1_member_1, -token1);
                int token2 = ask_tokens(team_1_member_2); 
				set_tokens(&team_1_member_2, -token2);
                int token3 = ask_tokens(team_2_member_1); 
				set_tokens(&team_2_member_1, -token3);
                int token4 = ask_tokens(team_2_member_2);
				set_tokens(&team_2_member_2, -token4);

				/** A faire :
				 * Il faut ensuite gérer les scores et les jetons pour que les joueuses gagnantes regagnent leurs 
				 * jetons et se double en +
				 * et que les finals score soient par rapport aux jetons de l'équipe et l'équipe avec le + de 
				 * jetons gagne
				 */

                // Mise à jour des scores en fonction des paris
				//La team_1 est l'équipe victorieuse
				/* Tache E.3 : les scores finaux sont modifiés en fontions du nombre de jetons parié par chaque joueuses.
				Si une joueuse gagne, elle reprendre le double des jetons qu'elle a posé et le score final se met à jour également */
				//Tâche E.2 comparaison des scores selon les couleurs choisies pour chaque pari
				//multicolore:
				if(score_1 > score_2){
					if(a1 == 1 && a1_color == 0) { set_tokens(&team_1_member_1, token1*2); final_score_1 += token1; }
					if(a2 == 1 && a2_color == 0) { set_tokens(&team_1_member_2, token2*2); final_score_1 += token2; }
					if(a3 == 1 && a3_color == 0) { final_score_2 -= token3; }
					if(a4 == 1 && a4_color == 0) { final_score_2 -= token4; }
				}else if(score_2 > score_1){
					//Ici la team_2  est victorieuse
					if(a1 == 1 && a1_color == 0) { final_score_1 -= token1; }
					if(a2 == 1 && a2_color == 0) { final_score_1 -= token2; }
					if(a3 == 1 && a3_color == 0) { set_tokens(&team_2_member_1, token3*2); final_score_2 += token3; }
					if(a4 == 1 && a4_color == 0) { set_tokens(&team_2_member_2, token4*2); final_score_2 += token4; }
				}
				//rouge:
				if(score_1_red > score_2_red){
					if(a1 == 1 && a1_color == 1) { set_tokens(&team_1_member_1, token1*2); final_score_1 += token1; }
					if(a2 == 1 && a2_color == 1) { set_tokens(&team_1_member_2, token2*2); final_score_1 += token2; }
					if(a3 == 1 && a3_color == 1) { final_score_2 -= token3; }
					if(a4 == 1 && a4_color == 1) { final_score_2 -= token4; }
				}else if(score_2 > score_1){
					//Ici la team_2  est victorieuse sur les cartes rouges
					if(a1 == 1 && a1_color == 1) { final_score_1 -= token1; }
					if(a2 == 1 && a2_color == 1) { final_score_1 -= token2; }
					if(a3 == 1 && a3_color == 1) { set_tokens(&team_2_member_1, token3*2); final_score_2 += token3; }
					if(a4 == 1 && a4_color == 1) { set_tokens(&team_2_member_2, token4*2); final_score_2 += token4; }
				}
				//noir:
				if(score_1_black > score_2_black){
					if(a1 == 1 && a1_color == 2) { set_tokens(&team_1_member_1, token1*2); final_score_1 += token1; }
					if(a2 == 1 && a2_color == 2) { set_tokens(&team_1_member_2, token2*2); final_score_1 += token2; }
					if(a3 == 1 && a3_color == 2) { final_score_2 -= token3; }
					if(a4 == 1 && a4_color == 2) { final_score_2 -= token4; }
				}else if(score_2_black > score_1_black){
					//Ici la team_2  est victorieuse sur les cartes noires
					if(a1 == 1 && a1_color == 2) { final_score_1 -= token1; }
					if(a2 == 1 && a2_color == 2) { final_score_1 -= token2; }
					if(a3 == 1 && a3_color == 2) { set_tokens(&team_2_member_1, token3*2); final_score_2 += token3; }
					if(a4 == 1 && a4_color == 2) { set_tokens(&team_2_member_2, token4*2); final_score_2 += token4; }
				}
			}
			/*int final_score_1 = get_score_of_team(game_board, 0);
			int final_score_2 = get_score_of_team(game_board, 1);*/
			set_score_of_team(game_board, 0, final_score_1);
			set_score_of_team(game_board, 1, final_score_2);
			
		}

	}
	display_end_game(game_board);
	free_board(game_board);
	
	return 0;
	
}