#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"

game game_load(char* filename)
{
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
  char c;
  uint y = 0;
  square s[nb_rows * nb_cols];
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    /* To skip a line in the queue  */
    y++;
    if (y == nb_rows) {
      fscanf(fp, "%c\n", &c);
      y = 0;
    } else {
      fscanf(fp, "%c", &c);
    }
    if (c == 'e') {
      s[i] = S_EMPTY;

    } else if (c == 'w') {
      s[i] = S_ZERO;

    } else if (c == 'b') {
      s[i] = S_ONE;

    } else if (c == 'W') {
      s[i] = S_IMMUTABLE_ZERO;

    } else if (c == 'B') {
      s[i] = S_IMMUTABLE_ONE;

    } else {
      printf("Error in the Square %d !\n", i);
    }
  }
  // to skip a line when we finish reading one line
  fscanf(fp, "\n");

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