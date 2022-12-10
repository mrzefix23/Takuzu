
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
    int L_ZERO=0;
    int L_ONE=0;
    int C_ZERO=0;
    int C_ONE=0;
    int C_tab[]={-1,-1,-1,-1,-1,-1};
    int L_tab[]={-1,-1,-1,-1,-1,-1};
    for(int x=0; x<g->size; x++){
        if(game_get_number( g,  i,  x) == 0){
            L_ZERO++;
            L_tab[x]=0;
        }
        else if(game_get_number( g,  i,  x) == 1){
            L_ONE++;
            L_tab[x]=1;
        }
        


        if(game_get_number( g,  x,  j) == 0){
            C_ZERO++;
            C_tab[x]=0;
        }
        else if(game_get_number( g,  x,  j) == 1){
            C_ONE++;
            C_tab[x]=1;
        }
        
    }
    if(L_ZERO > g->size/2 || L_ONE > g->size/2 || C_ZERO > g->size/2 || C_ONE > g->size/2){
        return EXIT_FAILURE;
    }
    for(int k=0; k<g->size-2;k++){
        if(L_tab[k] != -1){
            if(L_tab[k]==L_tab[k+1] && L_tab[k]==L_tab[k+2]){
                return EXIT_FAILURE;
            }
        }
        if(C_tab[k] != -1 ){
            if(C_tab[k]==C_tab[k+1] && C_tab[k]==C_tab[k+2]){
                return EXIT_FAILURE;
            }
        } 
    } 
    return 0;
}
//game_get_number( g,  i,  k) == game_get_next_number(g, i, k, DOWN, 1) &&  game_get_number( g,  i,  k)== game_get_next_number(g, i, k, DOWN, 2)
//game_get_number( g,  k,  j) == game_get_next_number(g, k, j, RIGHT, 1) &&  game_get_number( g,  k,  j) == game_get_next_number(g, k, j, RIGHT, 2)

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
