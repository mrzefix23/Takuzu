#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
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
    if (y == nb_cols) {
      fscanf(fp, "%c \n", &c);
      y = 0;
    } else {
      fscanf(fp, "%c", &c);
    }
    tab[i] = _str2square(c);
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
  fp = fopen(filename, "w");

  fprintf(fp, "%u %u %u %u \n", g->nb_rows, g->nb_cols, g->wrapping,
          g->unique); /* printf of this data 1st line file (int form) */

  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) { /* loop to browse the cell state of the whole array */
      square s = game_get_square(g, i, j);
      char c = _square2str(s);
      fprintf(fp, "%c", c);
    }
    fprintf(fp, "\n");
  }

  fclose(fp);
}

/* Fonction qui affiche toutes les solutions d'un jeu dans terminal (juste un test pr le moment) */

void game_print_solutions(game g)
{
  uint size = (g->nb_cols) * (g->nb_rows);
  int c = 1;
  for (int i = 0; i < size; i++) {
    if (g->squares[i] == S_ZERO || g->squares[i] == S_IMMUTABLE_ZERO) {
      printf("0");
    } else {
      printf("1");
    }
  }
  if (c < g->nb_cols) {
    printf("|");
  }
  c++;
}

void game_genSolutions(int pos, int max; game g, uint *count)
{

  uint size = (g->nb_rows) * (g->nb_cols);
  if (pos == size) {
    if (game_is_over(g) && max == -1) {
      *(count)++;
      game_print_solutions(g);
    }
    else if(game_is_over(g) && count<= max) {
      *(count)++;
      game_print_solutions(g);
    }
    return;
  }
  int i = pos % g->nb_cols;
  int j = pos / g->nb_cols;
  if (game_get_square(g, i, j) != S_IMMUTABLE_ONE || game_get_square(g, i, j) != S_IMMUTABLE_ZERO) {
    game_set_square(g, i, j, S_ZERO);
    game_genSolutions(pos + 1, g, count);
  } else {
    game_genSolutions(pos + 1, g, count);
  }
  if (game_get_square(g, i, j) != S_IMMUTABLE_ONE || game_get_square(g, i, j) != S_IMMUTABLE_ZERO) {
    game_set_square(g, i, j, S_ONE);
    game_genSolutions(pos + 1, g, count);
  } else {
    game_genSolutions(pos + 1, g, count);
  }
}

bool game_solve(game g){
  uint nb_solutions;
  game_genSolutions(0, g, 1, &nb_solutions);
  return g;
}

uint game_nb_solutions(cgame g){
  uint nb_solutions = 0;
  game_genSolutions(0, g, -1, &nb_solutions);
  return nb_solutions;
}