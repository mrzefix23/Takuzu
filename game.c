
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
}


////////////////////// YANIS ////////////////////
game game_new(square* squares){
    return;
}

game game_new_empty(void){
    return;
}

game game_copy(cgame g){
    return;
}

bool game_equal(cgame g1, cgame g2){
    return;
}

void game_delete(game g){
    return;
}

void game_set_square(game g, uint i, uint j, square s){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
    }
    g->tab[ i * columns + j] = s;

}

square game_get_square(cgame g, uint i, uint j){
    if(g == NULL || i > g->columns || j > g->lines){
       fprintf(stderr,"Invalid parameters");
       exit(EXIT_FAILURE);
        }
    return(g->tab[ i * columns + j]);

}

/////////////////////// LORIS ////////////////////////////

int game_get_number(cgame g, uint i, uint j){
    return;
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
    return;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
    return;
}


int game_has_error(cgame g, uint i, uint j){
    return;
}

bool game_check_move(cgame g, uint i, uint j, square s){
    return;
}

void game_play_move(game g, uint i, uint j, square s){
    return; 
}

bool game_is_over(cgame g){
    return;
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
    square == DEFAULT_SIZE * DEFAULT_SIZE;
    game_delete(g);
    game_new(square);
}
