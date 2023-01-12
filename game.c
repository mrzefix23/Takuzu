
#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

////////////////////// YANIS ////////////////////

game game_new(square* squares)
{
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
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    tab[i] = squares[i];
  }
  g->tab = tab;
  g->width = DEFAULT_SIZE;
  g->height = DEFAULT_SIZE;
  g->unique = false;
  g->wrapping = false;

  g->file_joue = queue_new();
  g->file_supp = queue_new();
  return g;
}

game game_new_empty(void)
{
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
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    tab[i] = S_EMPTY;
  }
  g->tab = tab;
  g->width = DEFAULT_SIZE;
  g->height = DEFAULT_SIZE;
  g->unique = false;
  g->wrapping = false;

  g->file_joue = queue_new();
  g->file_supp = queue_new();
  return g;
}

game game_copy(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  game g2 = game_new_ext(game_nb_rows(g), game_nb_cols(g), g->tab, game_is_wrapping(g), game_is_unique(g));

  return g2;
}


bool game_equal(cgame g1, cgame g2)
{
  for (int i = 0; i < g1->width * g1->height; i++) {
    if (g1->tab[i] != g2->tab[i]) {
      return false;
    }
  }
  return true;
}

void game_delete(game g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid arguments");
    exit(EXIT_FAILURE);
  }
  queue_free_full(g->file_joue, free );
  queue_free_full(g->file_supp, free );
  free(g->tab);
  free(g);
  
}

void game_set_square(game g, uint i, uint j, square s)
{
  if (g == NULL || i >= g->height || j >= g->width) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  g->tab[i * g->height + j] = s;
}

square game_get_square(cgame g, uint i, uint j)
{
  if (g == NULL || i >= g->height || j >= g->width) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  square s;
  s = g->tab[i * g->height + j];
  return s;
}

/////////////////////// LORIS ////////////////////////////

int game_get_number(cgame g, uint i, uint j)
{
  if (g == NULL || i > g->height || j > g->width) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  if (g->tab[i * g->height + j] == S_IMMUTABLE_ZERO || g->tab[i * g->height + j] == S_ZERO) {
    return 0;
  } else if (g->tab[i * g->height + j] == S_IMMUTABLE_ONE || g->tab[i * g->height + j] == S_ONE) {
    return 1;
  } else {
    return -1;
  }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist)
{
  if (g == NULL || i > g->height || j > g->width || dist > 2) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  bool wrap = game_is_wrapping(g);
  if (dir == UP) {
    if (i - dist >= 0)
      return game_get_square(g, i - dist, j);

    else if (i - dist >= g->width || wrap)
      return game_get_square(g, g->height + (i - dist), j);
    else
      return -1;
  } else if (dir == DOWN) {
<<<<<<< HEAD
    if (i + dist <= g->width - 1)
=======
    if (i + dist <= g->height-1)
>>>>>>> 88e2996d1580a00ad480ef8ab9e9a660a5973e04
      return game_get_square(g, i + dist, j);
    else if (i + dist < 0 || wrap)
      return game_get_square(g, g->height - (i + dist), j);
    else
      return -1;
  } else if (dir == LEFT) {
    if (j - dist >= 0)
      return game_get_square(g, i, j - dist);
<<<<<<< HEAD
    else if (j - dist >= g->width || wrap)
      return game_get_square(g, i, g->width + (j - dist));
=======
    else if (wrap)
      return game_get_square(g, i, (g->width) + (j - dist));
>>>>>>> 88e2996d1580a00ad480ef8ab9e9a660a5973e04
    else
      return -1;
  } else if (dir == RIGHT) {
    if (j + dist <= g->width-1)
      return game_get_square(g, i, j + dist);
<<<<<<< HEAD
    else if (j - dist <= g->width || wrap)
      return game_get_square(g, i, g->width - (j + dist));
=======
    else if (wrap)
      return game_get_square(g, i, (j + dist) % g->width);
>>>>>>> 88e2996d1580a00ad480ef8ab9e9a660a5973e04
    else
      return -1;
  }
  return -1;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)
{
  if (g == NULL || i > g->height || j > g->width || dist > 2) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  int s = game_get_next_square(g, i, j, dir, dist);
  if (s == S_IMMUTABLE_ZERO || s == S_ZERO) {
    return 0;
  } else if (s == S_IMMUTABLE_ONE || s == S_ONE) {
    return 1;
  } else {
    return -1;
  }
}

int game_has_error(cgame g, uint i, uint j)
{
  if (g == NULL || i > g->height || j > g->width) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  int L_ZERO = 0;
  int L_ONE = 0;
  int C_ZERO = 0;
  int C_ONE = 0;
  int C_tab[] = {-1, -1, -1, -1, -1, -1};
  int L_tab[] = {-1, -1, -1, -1, -1, -1};
  for (int x = 0; x < g->width; x++) {
    if (game_get_number(g, i, x) == 0) {
      L_ZERO++;
      L_tab[x] = 0;
    } else if (game_get_number(g, i, x) == 1) {
      L_ONE++;
      L_tab[x] = 1;
    }

    if (game_get_number(g, x, j) == 0) {
      C_ZERO++;
      C_tab[x] = 0;
    } else if (game_get_number(g, x, j) == 1) {
      C_ONE++;
      C_tab[x] = 1;
    }
  }
  if (L_ZERO > g->width / 2 || L_ONE > g->width / 2 || C_ZERO > g->height / 2 || C_ONE > g->height / 2) {
    return EXIT_FAILURE;
  }
  bool wrap = game_is_wrapping(g);
  bool unique = game_is_unique(g);

  for (int k = 0; k < g->width - 1; k++) {
    if (L_tab[k] != -1) {
      if (k < g->width - 2) {
        if (L_tab[k] == L_tab[k + 1] && L_tab[k] == L_tab[k + 2]) return EXIT_FAILURE;
        else if (wrap) {
          if ((L_tab[k] == L_tab[k + 1] && L_tab[k] == L_tab[0]) || (L_tab[k] == L_tab[0] && L_tab[k] == L_tab[1])) {
            return EXIT_FAILURE;
          }
        }
      }
  }
  for (int k = 0; k < g->height - 1; k++) {
    if (C_tab[k] != -1){
      if (k < g->width - 2){
        if (C_tab[k] == C_tab[k + 1] && C_tab[k] == C_tab[k + 2])  return EXIT_FAILURE;
        else if (wrap){
          if ((C_tab[k] == C_tab[k + 1] && C_tab[k] == C_tab[0]) || (C_tab[k] == C_tab[0] && C_tab[k] == C_tab[1]))
            return EXIT_FAILURE;
      }
      }
    }
  }
  }

  if (unique) {
    for (int y = 0; y < g->height; y++) {
      for (int x = 0; x < g->width; x++) {
        if (y != i)
          if (L_tab[x] != game_get_number(g, y, x) || game_get_number(g, y, x) == -1) break;
        if (x == g->width - 1 && y != i) return EXIT_FAILURE;
      }
    }
    for (int y = 0; y < g->width; y++) {
      for (int x = 0; x < g->height; x++) {
        if (y != j)
          if (C_tab[x] != game_get_number(g, y, x) || game_get_number(g, y, x) == -1) break;
        if (x == g->height - 1 && y != j) return EXIT_FAILURE;
      }
    }
  }
  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  if (i > g->height || j > g->width) {
    return false;
  }
  if (s == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO) {
    return false;
  }
  if (game_get_square(g, i, j) == S_IMMUTABLE_ONE || game_get_square(g, i, j) == S_IMMUTABLE_ZERO) {
    return false;
  }
  return true;
}

void game_play_move(game g, uint i, uint j, square s)
{
  if (game_check_move(g, i, j, s)== false) {
    exit(EXIT_FAILURE);
  }
  move* data = malloc(sizeof(struct move));
  if(data == NULL){
    exit(EXIT_FAILURE);
  }
  data->s_before = game_get_square(g,i,j);
  data->s_after = s;
  data->indicei = i;
  data->indicej = j;
  queue_push_tail(g->file_joue, data);
  game_set_square(g, i, j, s);
 }

bool game_is_over(cgame g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      if (game_has_error(g, i, j) != 0 || game_get_number(g, i, j) == -1) {
        return false;
      }
    }
  }
  return true;
}

/////////////////// NOLAN //////////////////////
bool game_is_empty(cgame g, uint i, uint j)
{
  if (game_get_square(g, i, j) == S_EMPTY) {
    return true;
  }
  return false;
}

bool game_is_immutable(cgame g, uint i, uint j)
{
  if (game_get_square(g, i, j) == S_IMMUTABLE_ZERO || game_get_square(g, i, j) == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

void game_restart(game g)
{
  if (g == NULL) {
    fprintf(stderr, "Invalid parameters");
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < g->height; i++) {
    for (uint j = 0; j < g->width; j++) {
      square s = game_get_square(g, i, j);
      if ((s == S_ONE) || (s == S_ZERO)) {
        game_set_square(g, i, j, S_EMPTY);
      }
    }
  }
  queue_clear(g->file_joue);
  queue_clear(g->file_supp);
}
