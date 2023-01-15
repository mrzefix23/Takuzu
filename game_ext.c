#include "game_ext.h"

#include "game.h"
#include "game_struct.h"
#include "queue.c"
#include "queue.h"

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique)
{
  if (nb_rows < 2 || nb_rows > 10 || nb_cols < 2 || nb_cols > 10) {
    exit(EXIT_FAILURE);
  }
  if (nb_rows % 2 != 0 || nb_cols % 2 != 0 || squares == NULL) {
    exit(EXIT_FAILURE);
  }

  game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error on allocating memory");
    exit(EXIT_FAILURE);
  }

  square* tab = malloc(nb_rows * nb_cols * sizeof(square));
  if (tab == NULL) {
    fprintf(stderr, "Error on allocating memory");
    free(g);
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < nb_rows * nb_cols; i++) {
    tab[i] = squares[i];
  }
  g->tab = tab;
  g->width = nb_cols;
  g->height = nb_rows;
  g->unique = unique;
  g->wrapping = wrapping;

  g->file_joue = queue_new();
  g->file_supp = queue_new();

  return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique)
{
  if (nb_rows % 2 != 0 || nb_cols % 2 != 0) {
    exit(EXIT_FAILURE);
  }
  square* s[nb_cols * nb_rows];
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      s[i][j] = S_EMPTY;
    }
  }
  game g = game_new_ext(nb_rows, nb_cols, *s, wrapping, unique);
  return g;
}

uint game_nb_rows(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  return g->height;
}

uint game_nb_cols(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  return g->width;
}

bool game_is_wrapping(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  if (g->wrapping) {
    return true;
  }
  return false;
}

bool game_is_unique(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  if (g->unique) {
    return true;
  }
  return false;
}

void game_undo(game g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments\n");
    exit(EXIT_FAILURE);
  }
  if (queue_is_empty(g->file_joue) == true) {
    return;
  }
  move* data = queue_pop_tail(g->file_joue);
  queue_push_tail(g->file_supp, data);
  g->tab[data->indicei * g->height + data->indicej] = data->s_before;
}

void game_redo(game g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments\n");
    exit(EXIT_FAILURE);
  }
  if (queue_is_empty(g->file_supp) == true) {
    return;
  }
  move* data = queue_pop_tail(g->file_supp);
  queue_push_tail(g->file_joue, data);
  g->tab[data->indicei * g->height + data->indicej] = data->s_after;
}
