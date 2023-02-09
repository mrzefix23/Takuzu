#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"

game game_load(char* filename) {
  FILE* fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error: unable to open file %s\n", filename);
    return NULL; 
  }

  // Read the number of rows and cols
  uint nb_rows, nb_cols;
  fscanf(fp, "%u %u ", &nb_rows, &nb_cols);

  // Read the wrapping and unique properties
  bool wrapping, unique;
  fscanf(fp, "%u %u\n", (uint*)&wrapping, (uint*)&unique);

  // Read the squares of the tab 
  square* squares = (square*)malloc(nb_rows * nb_cols * sizeof(square));
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      uint s;
      fscanf(fp, "%u ", &s);
      if(s == 'e'){
          squares[i * nb_cols + j] = S_EMPTY;
      }
      if(s == 'B'){
          squares[i * nb_cols + j] = S_IMMUTABLE_ONE;
      }
      if(s == 'W'){
          squares[i * nb_cols + j] = S_IMMUTABLE_ZERO;
      }
      if(s == 'w'){
          squares[i * nb_cols + j] = S_ZERO;
      }
      if(s == 'b'){
          squares[i * nb_cols + j] = S_ONE;
      }
      if(j == nb_cols -1){
        fscanf(fp, "\n");
      }
      
    }
    fscanf(fp, "\n");
  }
  fclose(fp);
  // Create the game
  game g = game_new_ext(nb_rows, nb_cols, squares, wrapping, unique);
  free(squares);

  return g;
}

void game_save(cgame g, char* filename)
{
  FILE* fp;
  fp = fopen("filename", "w");

  fprintf(fp, "%d %d %d %d \n", g->nb_rows, g->nb_cols, g->wrapping,
          g->unique);  // printf de ces donnés 1er ligne fichier (forme int)
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {  // boucle for parcourir etat case tout jeu
      square s = game_get_square(g, i, j);
      char c = _square2str(s);
      fprintf(fp, "%c", c);
    }
    fprintf(fp, " \n");
  }
  fclose(fp);
}