#include "game_ext.h"
#include "game_struct.h" 




game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique){

}


game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique){
    
}


uint game_nb_rows(cgame g){
    uint r = g->width;
    return r;
}


uint game_nb_cols(cgame g){
    uint c = g->height;
    return c;
}


bool game_is_wrapping(cgame g){

}


bool game_is_unique(cgame g){

}


void game_undo(game g){

}


void game_redo(game g){

}
