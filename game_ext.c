#include "game_ext.h"
#include "game_struct.h"
#include "queue.c"
#include "queue.h"

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique) {
    game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error on allocating memory");
    exit(EXIT_FAILURE);
  }
  square* tab = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(square));
  if (tab == NULL) {
    fprintf(stderr, "Error on allocating memory");
    exit(EXIT_FAILURE);
  }
  
  for (int i = 0; i < g->height * g->width; i++) {
    tab[i] = squares[i];
  }
  g->tab = tab;
  g->width = nb_cols;
  g->height = nb_rows;
  g->unique = unique;
  g->wrapping = wrapping;
  return g;
}
    
game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique) {
        game g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error on allocating memory");
    exit(EXIT_FAILURE);
  }
  square* tab = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(square));
  if (tab == NULL) {
    fprintf(stderr, "Error on allocating memory");
    exit(EXIT_FAILURE);
  }
  
  for (int i = 0; i < g->height * g->width; i++) {
    tab[i] = S_EMPTY;
  }
  g->tab = tab;
  g->width = nb_cols;
  g->height = nb_rows;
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
  return g->wrapping;
}

bool game_is_unique(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  return g->unique;
}

void game_undo(game g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid arguments");
        exit(EXIT_FAILURE);
    }
}

void game_redo(game g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid arguments");
        exit(EXIT_FAILURE);
    }
}
