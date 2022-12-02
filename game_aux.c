#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"

void game_print(cgame g){
    //partie encadrement
    printf("   ");
    for(int i=0; i< DEFAULT_SIZE; i++){
        printf("%d",i);
    }
    printf("\n");
    printf("   ");
    for(int i=0; i< DEFAULT_SIZE; i++){
        printf("-");
    }
    printf("\n");


    //partie tableau
    for(int j=0; j< DEFAULT_SIZE; j++){
        printf("%d |",j);
        for(int i=0; i< DEFAULT_SIZE; i++){


            if(game_get_square(g, i, j) == S_ZERO){
                printf("w");
            }
            else if(game_get_square(g, i, j) == S_ONE){
                printf("b");
            }
            else if(game_get_square(g, i, j) == S_IMMUTABLE_ZERO){
                printf("W");
            }
            else if(game_get_square(g, i, j) == S_IMMUTABLE_ONE){
                printf("B");
            }else{
                printf(" ");
            }
        }
        printf("|\n");
    }

    //partie fin
    printf("   ");
    for(int i=0; i< DEFAULT_SIZE; i++){
        printf("-");
    }
    printf("\n");
}



game game_default(void){
    game g = game_new_empty();
    game_set_square(g, 1, 0, S_IMMUTABLE_ONE);
    game_set_square(g, 2, 0, S_IMMUTABLE_ZERO);
    game_set_square(g, 1, 2, S_IMMUTABLE_ZERO);
    game_set_square(g, 4, 2, S_IMMUTABLE_ZERO);
    game_set_square(g, 1, 3, S_IMMUTABLE_ZERO);
    game_set_square(g, 2, 3, S_IMMUTABLE_ONE);
    game_set_square(g, 2, 4, S_IMMUTABLE_ONE);
    game_set_square(g, 5, 4, S_IMMUTABLE_ZERO);
    game_set_square(g, 5, 5, S_IMMUTABLE_ZERO);
    return g;
}

game game_default_solution(void){
    return NULL;
}