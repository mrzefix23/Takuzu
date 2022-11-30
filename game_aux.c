#include <stdbool.h>
#include <stdlib.h>
#include "game.h"

void game_print(cgame g){
    return;
}

game game_default(void){
    game g = game_new_empty(void);
    game_set_square(g, 1, 0, S_IMMUTABLE_ONE);
    game_set_square(g, 2, 0, S_IMMUTABLE_ZERO);
    game_set_square(g, 1, 2, S_IMMUTABLE_ZERO);
    game_set_square(g, 4, 2, S_IMMUTABLE_ZERO);
    game_set_square(g, 1, 3, S_IMMUTABLE_ZERO);
    game_set_square(g, 2, 3, S_IMMUTABLE_ONE);
    game_set_square(g, 2, 4, S_IMMUTABLE_ONE);
    game_set_square(g, 4, 5, S_IMMUTABLE_ZERO);
    game_set_square(g, 5, 5, S_IMMUTABLE_ZERO);
    return g;
}

game game_default_solution(void){
    return NULL;
}

