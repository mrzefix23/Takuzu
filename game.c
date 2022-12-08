
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

struct game_s{
    square* tab;
    uint size;
};

////////////////////// YANIS ////////////////////


game game_new(square* squares){
    game g=malloc(sizeof(struct game_s));
    if(g == NULL){
        fprintf(stderr,"Error on allocating memory");
        exit(EXIT_FAILURE);
    }
    square* tab= malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(square));
    if(tab == NULL){
        fprintf(stderr,"Error on allocating memory");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE ; i++) {
        tab[i] = squares[i];
    }
    g->tab = tab;
    g->size= DEFAULT_SIZE;
    return g;
}

game game_new_empty(void){
    game g=malloc(sizeof(struct game_s));
    if(g == NULL){
        fprintf(stderr,"Error on allocating memory");
        exit(EXIT_FAILURE);
    }
    square* tab= malloc(DEFAULT_SIZE*DEFAULT_SIZE*sizeof(square));
    if(tab == NULL){
        fprintf(stderr,"Error on allocating memory");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE ; i++) {
        tab[i] = S_EMPTY;
    }
    g->tab = tab;
    g->size= DEFAULT_SIZE;
    return g;
}

game game_copy(cgame g){
    if(g == NULL){
        fprintf(stderr,"Invalid arguments");
        exit(EXIT_FAILURE);
    }
    game g2 = game_new_empty();
    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j =0;j< DEFAULT_SIZE;j++){
            square s2 = game_get_square(g,i,j);
            game_set_square(g2,i,j,s2);
        }
    }
    return g2;
}

bool game_equal(cgame g1, cgame g2){
    for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE ; i++) {
        if(g1->tab[i] != g2->tab[i]){
            return false;
        }
    }
    return true;
}

void game_delete(game g){
    if(g == NULL){
        fprintf(stderr,"Invalid arguments");
        exit(EXIT_FAILURE);
    }
    free(g->tab);
    free(g);
}

void game_set_square(game g, uint i, uint j, square s){
    if(g == NULL || i >= g->size || j >= g->size){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    g->tab[ i * DEFAULT_SIZE + j] = s;

}

square game_get_square(cgame g, uint i, uint j){
    if(g == NULL || i >= g->size|| j >= g->size ){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
        }
    square s;
    s =g->tab[ i * g->size + j];
    return s;

}

/////////////////////// LORIS ////////////////////////////

int game_get_number(cgame g, uint i, uint j){
    if(g == NULL || i > DEFAULT_SIZE || j > DEFAULT_SIZE){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
        }
    if(g->tab[ i * g->size+ j ] == S_IMMUTABLE_ZERO || g->tab[ i * g->size+ j]== S_ZERO){
        return 0;
    }
    else if(g->tab[ i * g->size+ j ]== S_IMMUTABLE_ONE || g->tab[ i * g->size+ j ]== S_ONE){
        return 1;
    }
    else{
        return -1;
    }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
    if(g == NULL || i > g->size || j > g->size || dist>2){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    if(dir == UP){
        if(i -  dist >= 0)
        return game_get_square(g,i - dist , j);
        
        else if(i - dist >= g->size )
        return -1;
    } else if(dir == DOWN) {
        if(i + dist <= g->size - 1)
        return game_get_square(g, i + dist, j);
    else if(i + dist < 0)
    return -1;
    } else if(dir == LEFT) {
        if (j - dist >= 0)
        return game_get_square(g,i, j - dist);
        else if(j - dist >= g->size)
        return -1;
    } else if(dir == RIGHT){
        if( j + dist <= g->size -1)
        return game_get_square(g,i, j + dist);
    else if(j - dist <= g->size)
    return -1;
    }
    return -1;
}




int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
    if(g == NULL || i > g->size || j > g->size || dist>2){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    int s= game_get_next_square(g, i, j, dir, dist);
    if(s == S_IMMUTABLE_ZERO || s== S_ZERO){
        return 0;
    }
    else if(s== S_IMMUTABLE_ONE || s== S_ONE){
        return 1;
    }
    else{
        return -1;
    }
}


int game_has_error(cgame g, uint i, uint j){
    if(g == NULL || i > g->size || j > g->size){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    int ZERO=0;
    int ONE=0;
    int EMPTY=0;

    for(int x=0; x<g->size; x++){
        if(game_get_number( g,  i,  x) == -1){
            EMPTY++;
        }
        if(game_get_number( g,  i,  x) == 0){
            ZERO++;
        }
        else if(game_get_number( g,  i,  x) == 1){
            ONE++;
        }
        
        if(game_get_next_number(g, i, x, DOWN, 2) != -1){
            if(game_get_number( g,  i,  x) == game_get_next_number(g, i, x, DOWN, 1) ||  game_get_number( g,  i,  x)== game_get_next_number(g, i, x, DOWN, 2)){
                return -1;
            }
        } 
    }
    if(ZERO != ONE && EMPTY == 0){
        return -1;
    }
    ZERO=0;
    ONE=0;
    EMPTY=0;
    for(uint y=0; y<g->size; y++){
        if(game_get_number( g,  y,  j) == -1){
            EMPTY++;
        }
        if(game_get_number( g,  y,  j) == 0){
            ZERO++;
        }
        if(game_get_number( g,  y,  j) == 1){
            ONE++;
        }
        if(game_get_next_number(g, y, j, RIGHT, 2) != -1){
            if(game_get_number( g,  y,  j) == game_get_next_number(g, y, j, DOWN, 1 != -1)||  game_get_number( g,  y,  j) == game_get_next_number(g, y, j, DOWN, 2 != -1)){
                return -1;
            }
        } 
    }
    if(ZERO != ONE && EMPTY == 0){
        return -1;
    }
    return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s){
    if(g == NULL){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    if(i > g->size || j > g->size ){
       return false;
    }
    if(s == S_IMMUTABLE_ONE||  s == S_IMMUTABLE_ZERO){
        return false;
    }
    if(game_get_square(g, i, j) == S_IMMUTABLE_ONE|| game_get_square(g, i, j) == S_IMMUTABLE_ZERO ){
        return false;
    }
    return true;
}




void game_play_move(game g, uint i, uint j, square s){
    if(game_check_move(g, i, j, s)){
            game_set_square(g,i,j,s);
    }
}

bool game_is_over(cgame g){
    if(g == NULL){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    for(int i=0; i<g->size; i++){
        for(int j=0; i<g->size; j++){
            if(game_has_error( g,  i,  j) != 0 || game_get_number( g,  i,  j) == -1){
                return false;
            }
        }
    }
    return true;
}

/////////////////// NOLAN //////////////////////
bool game_is_empty(cgame g, uint i, uint j){
    if( game_get_square(g, i, j) == S_EMPTY){
    return true;
    }
    return false;
}

bool game_is_immutable(cgame g, uint i, uint j){
    if( game_get_square(g, i, j)== S_IMMUTABLE_ZERO || game_get_square(g, i, j)== S_IMMUTABLE_ONE){
        return true;
    }
    return false;
}


void game_restart(game g){
    if (g == NULL){
        fprintf(stderr,"Invalid parameters");
        exit(EXIT_FAILURE);
    }
    for(uint i=0; i <DEFAULT_SIZE; i++){
        for(uint j=0; j <DEFAULT_SIZE; j++){
            square s = game_get_square(g,i,j);
            if((s== S_ONE) || (s == S_ZERO)){
                game_set_square(g,i,j,S_EMPTY);
            }
        }
    }
}
