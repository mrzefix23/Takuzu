#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

game game_load(char* filename) { return; }

void game_save(cgame g, char* filename) {
    int rows = g->nb_rows;
    int cols = g->nb_cols;
    bool wrap = g->wrapping;
    bool unique = g->unique;
    // printf de ces donnés 1er ligne fichier (forme int)
    
    //boucle for parcourir etat case tout jeu
    //et print en ascii dans fichier
    return; 
    }