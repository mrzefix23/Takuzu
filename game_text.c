#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"


int main(void){
    game g = game_default();
    while ( game_is_over(g)!= true){
        game_print(g);
        for(int i=0; i<DEFAULT_SIZE; i++){
            for(int j=0; j<DEFAULT_SIZE; j++){
                int error=game_has_error(g, i, j);
                if (error==1){
                    printf("error at square (%d,%d)",i,j);
                }
            }
        }
        char c;
        scanf("%c", &c);
        if(c=='h'){
            printf("Comandes:\n-r: restart\n-q: leave\n\nHow to play:\n-w for white\n-b for black\n-e for empty\nand you need to put an x and an y(betwin 0 and %d) after",DEFAULT_SIZE);
        }
        if(c=='r'){
            game_restart(g);
        }
        if(c=='q'){
            printf("shame\n");
            return EXIT_SUCCESS;
        }
        if(c=='w'||'b'||'e'){
            int x, y;
            scanf("%d %d",&x,&y);
            if(x<=DEFAULT_SIZE && y<=DEFAULT_SIZE){
                if(c=='w'&& game_check_move(g, x, y, S_ZERO)){
                    game_play_move(g, x , y , S_ZERO);
                }
                else if (c=='b' && game_check_move(g, x, y, S_ONE)){
                    game_play_move(g, x , y , S_ONE);
                }
                else if (c=='e' && game_check_move(g, x, y, S_EMPTY)){
                    game_play_move(g, x , y , S_EMPTY);

                }
            }
        }
    }
    game_print(g);
    game_delete(g);
    printf("congratulations\n");
    return EXIT_SUCCESS;
}
