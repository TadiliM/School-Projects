#include <stdio.h>
#include <string.h>
#include "../include/interface.h"
#include "../include/constantes.h"

void display_board(board b){
    int nb_team=get_number_of_teams(b);
    printf("il y a %d équipes:\n\n",nb_team);
    //Boucle pour afficher les informations des équipes
    for(int team_id=0;team_id<nb_team;team_id+=1){
        int score=get_score_of_team(b,team_id);
        printf("équipe %d (score: %d)\n\n",team_id+1,score);
        int nb_player=get_number_of_players_in_team(b,team_id);
        //Boucle pour afficher les informations des joueuses de l'équipe
        for(int player_index=0;player_index<nb_player;player_index+=1){
            player p=get_player(b,team_id,player_index);
            int hand_size=get_size_of_hand(p);
            if(hand_size>1){
                printf("la joueuse %d a %d cartes en main:\n",player_index+1,hand_size);
            }
            else{
                printf("la joueuse %d a %d carte en main:\n",player_index+1,hand_size);
            }
            //Affichage de la main d'une joueuse
            for(int card_index=0;card_index<hand_size;card_index+=1){
                card c=get_card_in_hand(p,card_index);
                int value=get_value(c);
                printf("%d, ",value);
            }
            printf("\n\n");
            int gamble=get_slate(p);
            int nb_played_card=get_number_of_played_cards(p);
            //Affichage des paris
            if(gamble==0){
                if(nb_played_card>1){
                    printf("elle parie sur la Défaite et veut jouer %d cartes:\n",nb_played_card);
                }
                else{
                    printf("elle parie sur la Défaite et veut jouer %d carte:\n",nb_played_card);
                }
            }
            else{
                if(nb_played_card>1){
                    printf("elle parie sur la Victoire et veut jouer %d cartes:\n",nb_played_card);
                }
                else{
                    printf("elle parie sur la Victoire et veut jouer %d carte:\n",nb_played_card);
                }
            }
            //Affichage des cartes que la joueuse veut jouer
            for(int card_index=0;card_index<nb_played_card;card_index+=1){
                card c=get_played_card(p,card_index);
                int value=get_value(c);
                printf("%d, ",value);
            }
            printf("\n\n");
        }
    }
    //Affichage des cartes déjà jouées
    int nb_out_card=get_number_of_out_of_game_cards(b);
    if(nb_out_card>1){
        printf("Dans cette partie, %d cartes ont déjà été jouées:\n",nb_out_card);
    }
    if(nb_out_card==0){
        printf("Aucune carte déjà jouée dans cette partie.");
    }
    else{
        printf("Dans cette partie, 1 seule carte a déjà été jouée:\n");
    }
    for(int card_index=0;card_index<nb_out_card;card_index+=1){
        card c=get_out_of_game_card(b,card_index);
        int value=get_value(c);
        printf("%d, ",value);
    }
    printf("\n\n");
}

int ask_gamble(player p){
    printf("La joueuse %d choisit son pari (Victoire/Défaite): ",get_player_id(p));
    char pari[8]="";
    scanf("%s",pari);
    //On redemande le pari si la réponse n'est pas valide
    while(strcmp(pari,"Victoire")!=0 && strcmp(pari,"Défaite")!=0){
        printf("Choisir le pari parmi les mots 'Victoire' et 'Défaite': ");
        scanf("%s",pari);
    }
    if(strcmp(pari,"Victoire")==0) return 1;
    else return 0;
}

int ask_number_of_played_cards(player p){
    int hand_size=get_size_of_hand(p);
    if (hand_size>2){
        hand_size=2;
    }
    printf("La joueuse %d choisit le nombre de carte qu'elle veut poser (maximum %d): ",get_player_id(p),hand_size);
    int nb_jouees=0;
    scanf("%d",&nb_jouees);
    //On redemande le nombre de cartes à jouer si celui-ci n'est pas possible
    while(nb_jouees<1 || nb_jouees>hand_size){
        printf("Le nombre de cartes jouables doit être compris entre 1 et %d: ",hand_size);
        scanf("%d",&nb_jouees);
    }
    return nb_jouees;
}

card ask_card(player p){
    printf("La joueuse %d choisit une carte de sa main qu'elle souhaite jouer:\nchoix possible: ",get_player_id(p));
    int hand_size=get_size_of_hand(p);
    for(int card_index=0;card_index<hand_size;card_index+=1){
        //Tâche E.2: on montre à la joueuse la couleur de ses cartes en plus de la valeur
        //rouge:
        if(get_color(get_card_in_hand(p,card_index)) == 1){
            printf("%4d (rouge) ",get_value(get_card_in_hand(p,card_index)));
        }
        //noire:
        if(get_color(get_card_in_hand(p,card_index)) == 2){
            printf("%4d (noir) ",get_value(get_card_in_hand(p,card_index)));
        }
    }
    printf(":\n\nValeur de la carte: ");
    int valeur=0;
    scanf("%d",&valeur);
    //Tâche E.2:
    printf("\nCouleur de la carte (rouge/noir): ");
    char couleur[8]="";
    scanf("%s",couleur);
    printf("\n");
    //Tâche E.2: on code la couleur par un entier
    int couleur_int = 0;
    if(strcmp(couleur,"rouge")==0){
        couleur_int = 1;
    }
    else if(strcmp(couleur,"noir")==0){
        couleur_int = 2;
    }
    int flag=1;
    int hand_card_index=0;
    //On redemande la carte à jouer tant que la réponse n'est pas une carte de la main
    while(flag==1){
        if(hand_card_index>=hand_size){
            hand_card_index=0;
            printf("La carte choisie n'est pas dans la main\nchoix possibles: ");
            for(int card_index=0;card_index<hand_size;card_index+=1){
                //Tâche E.2:
                //rouge:
                if(get_color(get_card_in_hand(p,card_index)) == 1){
                    printf("%4d (rouge) ",get_value(get_card_in_hand(p,card_index)));
                }
                //noire:
                if(get_color(get_card_in_hand(p,card_index)) == 2){
                    printf("%4d (noir) ",get_value(get_card_in_hand(p,card_index)));
                }
            }
            printf("\n\nValeur de la carte: ");
            scanf("%d",&valeur);
            //Tâche E.2:
            printf("\nCouleur de la carte (noir/rouge): ");
            scanf("%s",couleur);
            printf("\n");
            if(strcmp(couleur,"rouge")==0){
                couleur_int = 1;
            }
            else if(strcmp(couleur,"noir")==0){
                couleur_int = 2;
            
            }
            else {
                couleur_int = 0; /*couleur non valide*/
            }

        }
        else if(valeur==get_value(get_card_in_hand(p,hand_card_index)) && couleur_int == get_color(get_card_in_hand(p,hand_card_index))){
                flag=0;
        }
        else{
            hand_card_index+=1;
        }
    }
    return get_card_in_hand(p,hand_card_index);
}

void display_end_game(board b){
    int nb_team=get_number_of_teams(b);
    printf("Partie terminée:\n\n");
    int winner=1;
    int score_winner=0;
    int egalite=0;
    //On affiche les équipes et leurs scores
    for(int team_id=0;team_id<nb_team;team_id+=1){
        int score=get_score_of_team(b,team_id);
        printf("équipe %d: score = %d)\n\n",team_id+1,score);
        if(score>score_winner){
            score_winner=score;
            winner=team_id+1;
            egalite=0;
        }
        if(score==score_winner){
            egalite=1;
        }
    }
    if(egalite==0){
        printf("l'équipe %d gagne la partie avec un score de %d\n\n",winner,score_winner);
    }
}

void display_message(char* message){
    printf("%s\n\n",message);
}

/* Tache E.3 */
int ask_tokens(player p) {
    int nb_tokens = get_tokens(p);
    if (nb_tokens == 0) {
        printf("La joueuse n'a plus de jetons à poser.\n");
        return 0;
    }
    else {
        printf("La joueuse %d choisit combien de jetons elle veut poser avec son pari : (entre 0 et %d)\n", get_player_id(p), nb_tokens);

        int nb_tokens_placed;
        scanf("%d", &nb_tokens_placed);

        while(nb_tokens_placed < 0 || nb_tokens_placed > nb_tokens) {
            printf("Le nombre de jetons à placer doit être entre 0 et %d :\n", nb_tokens);
            scanf("%d", &nb_tokens_placed);
        }

        return nb_tokens_placed;
    }
}

// Tâche E.2:
int ask_gamble_color(player p){
    printf("La joueuse %d choisit la couleur sur laquelle porte son pari (multicolore/rouge/noir): ",get_player_id(p));
    char pari[12]="";
    scanf("%s",pari);
    //On redemande le pari si la réponse n'est pas valide
    while(strcmp(pari,"multicolore")!=0 && strcmp(pari,"rouge")!=0 && strcmp(pari,"noir")!=0){
        printf("Choisir le pari parmi les mots 'multicolore' , 'rouge' et 'noir': ");
        scanf("%s",pari);
    }
    if(strcmp(pari,"multicolore")==0) return 0;
    else if(strcmp(pari,"rouge")==0) return 1;
    else return 2;
}