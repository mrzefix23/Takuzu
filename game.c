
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

<<<<<<< HEAD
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
    return true;
    }
}

void game_delete(game g){
    free(g->tab);
    free(g);
}
=======
game game_new_empty(void);

game game_copy(cgame g);

bool game_equal(cgame g1, cgame g2){
    return 1;
}

void game_delete(game g);
>>>>>>> 40ed32e03dc9f1ecbb744a597eaa0ec76eb77106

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
    return 1;
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
    return 1;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
    return 1;
}


int game_has_error(cgame g, uint i, uint j){
    return 1;
}

bool game_check_move(cgame g, uint i, uint j, square s){
    return 1;
}




void game_play_move(game g, uint i, uint j, square s);

bool game_is_over(cgame g){
    return 1;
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
<<<<<<< HEAD
    //square == DEFAULT_SIZE * DEFAULT_SIZE;
    game_delete(g);
    //game_new(square);
=======
     
    game_delete(g);
    game_new(g->tab);
>>>>>>> 40ed32e03dc9f1ecbb744a597eaa0ec76eb77106
}
