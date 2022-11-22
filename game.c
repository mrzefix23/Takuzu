
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

struct game_s{
    square* tab;
}

game game_new(square* squares){

}

game game_new_empty(void){

}

game game_copy(cgame g){

}

bool game_equal(cgame g1, cgame g2){

}

void game_delete(game g){

}

void game_set_square(game g, uint i, uint j, square s){

}

square game_get_square(cgame g, uint i, uint j){

}

int game_get_number(cgame g, uint i, uint j){

}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){

}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){

}

bool game_is_empty(cgame g, uint i, uint j){

}

bool game_is_immutable(cgame g, uint i, uint j){

}

int game_has_error(cgame g, uint i, uint j){

}

bool game_check_move(cgame g, uint i, uint j, square s){

}

void game_play_move(game g, uint i, uint j, square s){

}

bool game_is_over(cgame g){

}

void game_restart(game g){

}
