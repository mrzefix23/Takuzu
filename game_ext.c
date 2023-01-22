#include "game_ext.h"

#include "game.h"
#include "game_struct.h"
#include "queue.c"
#include "queue.h"

// Fonction assert qui servira à tester si la game crée est NULL ou pas dans les différents tests

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique)
{
  if (nb_rows < 2 || nb_rows > 10 || nb_cols < 2 || nb_cols > 10) {
    exit(EXIT_FAILURE);
  }
  if (nb_rows % 2 != 0 || nb_cols % 2 != 0 || squares == NULL) {
    exit(EXIT_FAILURE);
  }

  game g = malloc(sizeof(struct game_s));
  ASSERT(g);

  square* tab = malloc(nb_rows * nb_cols * sizeof(square));
  ASSERT(tab);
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
  square s[nb_cols * nb_rows];
  for (int i = 0; i < nb_cols * nb_rows; i++) {
    s[i] = S_EMPTY;
  }
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping, unique);
  return g;
}

uint game_nb_rows(cgame g)
{
  ASSERT(g);
  return g->height;
}

uint game_nb_cols(cgame g)
{
  ASSERT(g);
  return g->width;
}

bool game_is_wrapping(cgame g)
{
  ASSERT(g);
  if (g->wrapping) {
    return true;
  }
  return false;
}

bool game_is_unique(cgame g)
{
  ASSERT(g);
  if (g->unique) {
    return true;
  }
  return false;
}

void game_undo(game g)
{
  ASSERT(g);
  if (queue_is_empty(g->file_joue) == true) {
    return;
  }
  move* data = queue_pop_tail(g->file_joue);
  queue_push_tail(g->file_supp, data);
  g->tab[data->indicei * g->height + data->indicej] = data->s_before;
}

void game_redo(game g)
{
  ASSERT(g);
  if (queue_is_empty(g->file_supp) == true) {
    return;
  }
  move* data = queue_pop_tail(g->file_supp);
  queue_push_tail(g->file_joue, data);
  g->tab[data->indicei * g->height + data->indicej] = data->s_after;
}
