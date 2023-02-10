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
  printf("%u %u", nb_rows, nb_cols);

  // Read the wrapping and unique properties
  uint wrapping, unique;
  fscanf(fp, "%u %u \n", &wrapping, &unique);
  printf("%u %u", wrapping, unique);

  // Read the squares of the tab
  square tab[nb_cols * nb_rows];
  char c;
  uint y = 0;
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    /* To skip a line in the queue  */
    y++;
    if (y == nb_rows) {
      fscanf(fp, "%c \n", &c);
      y = 0;
    } else {
      fscanf(fp, "%c", &c);
    }
    if (c == 'e') {
      tab[i] = S_EMPTY;

    } else if (c == 'w') {
      tab[i] = S_ZERO;

    } else if (c == 'b') {
      tab[i] = S_ONE;

    } else if (c == 'W') {
      tab[i] = S_IMMUTABLE_ZERO;

    } else if (c == 'B') {
      tab[i] = S_IMMUTABLE_ONE;

    } else {
      printf("Error in the Square %d !\n", i);
    }
  }
  // to skip a line when we finish reading one line
  fscanf(fp, "\n");

  // Create the game
  game g = game_new_ext(nb_rows, nb_cols, tab, wrapping, unique);
  fclose(fp);
  return g;
}

void game_save(cgame g, char* filename)
{
  FILE* fp;
  fp = fopen("filename", "w");

  fprintf(fp, "%d %d %d %d \n", g->nb_rows, g->nb_cols, g->wrapping,
          g->unique); /* printf of this data 1st line file (int form) */

  uint y = 0;
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) { /* loop to browse the cell state of the whole array */
      square s = game_get_square(g, i, j);
      char c = _square2str(s);
      /* To skip a line in the queue  */
      y++;
      if (y == g->nb_rows) {
        fprintf(fp, "%c \n", c);
        y = 0;
      } else {
        fprintf(fp, "%c", c);
      }
    }
    
  }
  fprintf(fp, " \n");
  
  fclose(fp);
}