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
  if (fscanf(fp, "%u %u ", &nb_rows, &nb_cols) != 2) {
    printf("Error: unable to read number of rows and columns\n");
    fclose(fp);
    return NULL;
  }
  printf("%u %u", nb_rows, nb_cols);

  // Read the wrapping and unique properties
  uint wrapping, unique;
  if (fscanf(fp, "%u %u \n", &wrapping, &unique) != 2) {
    printf("Error: unable to read wrapping and unique properties\n");
    fclose(fp);
    return NULL;
  }
  printf("%u %u", wrapping, unique);

  // Read the squares of the tab
  square tab[nb_cols * nb_rows];
  char c;
  uint y = 0;
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    /* To skip a line in the queue  */
    y++;
    if (y == nb_cols) {
      if (fscanf(fp, "%c \n", &c) != 1) {
        printf("Error: unable to read square at row %u, column %u\n", i / nb_cols, i % nb_cols);
        fclose(fp);
        return NULL;
      }
      y = 0;
    } else {
      if (fscanf(fp, "%c", &c) != 1) {
        printf("Error: unable to read square at row %u, column %u\n", i / nb_cols, i % nb_cols);
        fclose(fp);
        return NULL;
      }
    }
    tab[i] = _str2square(c);
  }
  // to skip a line when we finish reading one line
  if (fscanf(fp, "\n") != 0) {
    printf("Error: unable to read end-of-line character\n");
    fclose(fp);
    return NULL;
  }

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

/* ************************************************************************** */

void game_genSolutions(int pos, int* state, game g, game solution, uint* count)
{
  if (*state == -1) {
    return;
  }
  int i;
  int j;
  uint size = (g->nb_rows) * (g->nb_cols);
  if (pos == size) {
    if (game_is_over(g)) {
      (*count)++;
      if (*state == 1) {
        *state = -1;
        // solution = game_copy(g);
        for (int i = 0; i < g->nb_rows; i++) {
          for (int j = 0; j < g->nb_cols; j++) {
            game_set_square(solution, i, j, game_get_square(g, i, j));
          }
        }
      }
    }
    return;
  }
  i = pos % g->nb_cols;
  j = pos / g->nb_cols;
  while (game_is_immutable(g, i, j) && pos < size - 1) {
    pos++;
    i = pos % g->nb_cols;
    j = pos / g->nb_cols;
  }

  game_set_square(g, i, j, S_ZERO);
  if (game_has_error(g, i, j) == 0) {
    game_genSolutions(pos + 1, state, g, solution, count);
  }
  game_set_square(g, i, j, S_ONE);
  if (game_has_error(g, i, j) == 0) {
    game_genSolutions(pos + 1, state, g, solution, count);
  }
  game_set_square(g, i, j, S_EMPTY);
}

/* ************************************************************************************************* */

bool game_solve(game g)
{
  game_restart(g);
  uint nb_solutions = 0;
  int state = 1;
  game g2 = game_copy(g);
  game_genSolutions(0, &state, g2, g, &nb_solutions);
  if (nb_solutions > 0) {
    return true;
  }
  return false;
}

/* ***************************************************************************************** */

uint game_nb_solutions(cgame g)
{
  game g2 = game_copy(g);
  uint nb_solutions = 0;
  int state = 2;
  game solution = game_new_empty();
  game_genSolutions(0, &state, g2, solution, &nb_solutions);
  return nb_solutions;
}
