
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

struct game_s{
    square* tab;
    uint columns;
    uint lines;
};


game game_new(square* squares);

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
    g->columns= DEFAULT_SIZE;
    g->lines= DEFAULT_SIZE;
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
    g->columns= DEFAULT_SIZE;
    g->lines= DEFAULT_SIZE;
    return g;
}

game game_copy(cgame g){
    game g2 = game_new(g->tab);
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
    free(g->tab);
    free(g);
}

void game_set_square(game g, uint i, uint j, square s){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    g->tab[ i * g->columns + j] = s;

}

square game_get_square(cgame g, uint i, uint j){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
        }
    return(g->tab[ i * g->columns + j]);

}

/////////////////////// LORIS ////////////////////////////

int game_get_number(cgame g, uint i, uint j){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
        }
    if(g->tab[ i * g->columns + j] == S_IMMUTABLE_ZERO || g->tab[ i * g->columns + j]== S_ZERO){
        return 0;
    }
    if(g->tab[ i * g->columns + j]== S_IMMUTABLE_ONE || g->tab[ i * g->columns + j]== S_ONE){
        return 1;
    }
    return -1;
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
    if(g == NULL || i > g->columns || j > g->lines || dist<=2){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    uint i2;
    uint j2;
    if(dir == UP){
        i2= i-dist;
    }
    if(dir == DOWN){
        i2= i+dist;
    }
    if(dir == LEFT){
        j2= j-dist;
    }
    if(dir== RIGHT){
        j2= j+dist;
    }
    if(i2 > g->columns || j2 > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    return(g->tab[ i2 * g->columns + j2]);
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
    if(g == NULL || i > g->columns || j > g->lines || dist<=2){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    uint i2;
    uint j2;
    if(dir == UP){
        i2= i-dist;
    }
    if(dir == DOWN){
        i2= i+dist;
    }
    if(dir == LEFT){
        j2= j-dist;
    }
    if(dir== RIGHT){
        j2= j+dist;
    }
    if(i2 > g->columns || j2 > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    if(g->tab[ i2 * g->columns + j2] == S_IMMUTABLE_ZERO || g->tab[ i2 * g->columns + j2] == S_ZERO){
        return 0;
    }
    if(g->tab[ i2 * g->columns + j2]== S_IMMUTABLE_ONE || g->tab[ i2 * g->columns + j2] == S_ONE){
        return 1;
    }
    return -1;
}


int game_has_error(cgame g, uint i, uint j){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    int cpt=1;
    int ZERO=0;
    int ONE=0;
    int s=2;

    for(uint x=0; x<g->lines; x++){
        if(game_get_next_number( g,  i,  0,  RIGHT,  x) == 0){
            ZERO++;
        }
        if(game_get_next_number( g,  i,  0,  RIGHT,  x) == 1){
            ONE++;
        }
        if(s != game_get_next_number(g, i, 0, RIGHT, x)){
            s= game_get_next_number(g, i, 0, RIGHT, x);
            cpt=1;
        }else{
            cpt++;
            if(cpt == 3){
                return -1;
            }
        }
    }
    if(ZERO != ONE){
        return -1;
    }
    ZERO=0;
    ONE=0;
    cpt=1;
    s=2;
    for(uint y=0; y<g->columns; y++){
        if(game_get_next_number( g,  0,  j,  DOWN,  y) == 0){
            ZERO++;
        }
        if(game_get_next_number( g,  0,  j,  DOWN,  y) == 1){
            ONE++;
        }
        if(s != game_get_next_number(g, 0, j, DOWN, y)){
            s= game_get_next_number(g, 0, j, DOWN, y);
            cpt=1;
        }else{
            cpt++;
            if(cpt == 3){
                return -1;
            }
        }
    }
    if(ZERO != ONE){
        return -1;
    }
    return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s){
    if(g == NULL || i > g->columns || j > g->lines ){
       return false;
    }
    if(s != S_IMMUTABLE_ONE && s != S_IMMUTABLE_ZERO){
        return false;
    }
    if(g->tab[ i * g->columns + j] == S_IMMUTABLE_ONE || g->tab[ i * g->columns + j] == S_IMMUTABLE_ZERO){
        return false;
    }
    return true;

}




void game_play_move(game g, uint i, uint j, square s){
    if(game_check_move(g, i, j, s)){
            g->tab[ i * g->columns + j] = s;
    }
}

bool game_is_over(cgame g){
    if(g == NULL){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    for(uint i=0; i<g->columns; i++){
        for(uint j=0; i<g->lines; j++){
            if(game_has_error( g,  i,  j) != 0 || game_get_square( g,  i,  j) == S_EMPTY){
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
    //square == DEFAULT_SIZE * DEFAULT_SIZE;
    game_delete(g);
    //game_new(square);
}
