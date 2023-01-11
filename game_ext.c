#include "game_ext.h"

#include "game.h"
#include "game_struct.h"
#include "queue.c"
#include "queue.h"

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique)
{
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
  g->width = nb_cols;
  g->height = nb_rows;
  for (int i = 0; i < g->height * g->width; i++) {
    tab[i] = squares[i];
  }
  g->tab = tab;

  g->unique = unique;
  g->wrapping = wrapping;

  g->file_joue = queue_new();
  g->file_supp = queue_new();

  return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique)
{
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
  g->width = nb_cols;
  g->height = nb_rows;
  for (int i = 0; i < g->height * g->width; i++) {
    tab[i] = S_EMPTY;
  }
  g->tab = tab;

  g->unique = unique;
  g->wrapping = wrapping;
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
  if (g->wrapping){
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
  if (g->unique){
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
  if (g->file_joue == NULL) {
    fprintf(stderr, "Invalid arguments\n");
    exit(EXIT_FAILURE);
  }

  int *j = queue_pop_tail(g->file_joue);
  queue_push_head(g->file_supp, j);
  

  int *i = queue_pop_tail(g->file_joue);
  queue_push_head(g->file_supp, i);
  

  int *s = queue_pop_tail(g->file_joue);
  queue_push_head(g->file_supp, s);
  

  game_set_square(g, *i, *j, S_EMPTY);
}

void game_redo(game g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments\n");
    exit(EXIT_FAILURE);
  }
  if (g->file_supp == NULL) {
    fprintf(stderr, "Invalid arguments\n");
    exit(EXIT_FAILURE);
  }

  int *s = queue_peek_tail(g->file_supp);
  queue_pop_tail(g->file_supp);

  int *i = queue_peek_tail(g->file_supp);
  queue_pop_tail(g->file_supp);

  int *j = queue_peek_tail(g->file_supp);
  queue_pop_tail(g->file_supp);

  if (*s == 0) {
    game_play_move(g, *i, *j, S_ZERO);
  } else if (*s == 1) {
    game_play_move(g, *i, *j, S_ONE);
  }
  else{
    game_play_move(g, *i, *j, S_EMPTY);
  }
}
