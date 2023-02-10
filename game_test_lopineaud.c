#define __USE_GNU
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_tools.h"

/* ********** TEST DUMMY ********** */

bool test_dummy() { return true; }

/* ********** TEST game_get_number ********** */

/* Cette fonction test si la fonction game_get_number recupere bien le bon nombre "S_IMMUTABLE_ONE
ou S_IMMUTABLE_ZERO dans un square donné en parametre"*/

bool test_game_get_number()
{
  bool ok;
  game g = game_default();
  game_set_square(g, 1, 1, S_ZERO);
  game_set_square(g, 1, 2, S_ONE);
  bool test1 = game_get_number(g, 1, 1) == 0;
  bool test2 = game_get_number(g, 1, 2) == 1;
  bool test3 = game_get_number(g, 0, 0) == -1;
  bool test4 = game_get_number(g, 1, 1) != 1;
  bool test5 = game_get_number(g, 1, 2) != -1;

  ok = test1 && test2 && test3 && test4 && test5;
  game_delete(g);
  return ok;
}

/* ********** TEST game_get_next_square ********** */

/*Cette fonction test si la foction game_get_next_square a bien récuperé le bon état du square suivant d'un square donné
 * en parametre*/
bool test_game_get_next_square()
{
  bool ok;
  game g = game_default();
  game_set_square(g, 1, 2, S_ONE);
  game_set_square(g, 2, 3, S_ZERO);

  bool test1 = game_get_next_square(g, 2, 2, RIGHT, 1) == S_ZERO;
  bool test2 = game_get_next_square(g, 2, 2, LEFT, 1) == S_IMMUTABLE_ZERO;
  bool test3 = game_get_next_square(g, 2, 2, DOWN, 2) == S_IMMUTABLE_ONE;
  bool test4 = game_get_next_square(g, 2, 2, UP, 1) == S_ONE;
  bool test5 = game_get_next_square(g, 2, 2, LEFT, 2) == S_EMPTY;

  ok = test1 && test2 && test3 && test4 && test5;
  game_delete(g);
  return ok;
}

/* ********** TEST game_get_next_number ********** */

/*Cette fonction test si la foction game_get_next_number a bien récuperé le bon état du square suivant d'un square donné
 * en parametre*/
bool test_game_get_next_number()
{
  bool ok;
  game g = game_default();
  game_play_move(g, 1, 2, S_ONE);
  bool test1 = game_get_next_number(g, 2, 2, RIGHT, 2) == 0;
  bool test2 = game_get_next_number(g, 2, 2, LEFT, 1) == 0;
  bool test3 = game_get_next_number(g, 2, 2, DOWN, 2) == 1;
  bool test4 = game_get_next_number(g, 2, 2, UP, 1) == 1;

  ok = test1 && test2 && test3 && test4;
  game_delete(g);
  return ok;
}

/* ********** TEST game_is_empty ********** */

/* Cette fonction teste si la fonction game_is_empty retourne bien vrai lorsque
la game donné en parametre est bien vide, c'est à dire lorsque elle contient
que des squares d'état S_EMPTY*/
bool test_game_is_empty()
{
  bool ok;
  game g = game_default();
  bool test1 = game_is_empty(g, 0, 0);   // S_EMPTY
  bool test2 = !game_is_empty(g, 5, 5);  // S_IMMUTABLE_ZERO
  ok = test1 && test2;
  game_delete(g);
  return ok;
}
/* ********** TEST game_is_immutable ********** */

/* Test si un square est bien immutable ou pas à l'aide de la fonction game_is_immutable
qui est disponible dans game.c*/
bool test_game_is_immutable()
{
  bool ok;
  game g = game_default();
  bool test1 = !game_is_immutable(g, 0, 0);  // S_EMPTY
  bool test2 = game_is_immutable(g, 5, 5);   // S_IMMUTABLE_ZERO

  ok = test1 && test2;
  game_delete(g);

  return ok;
}

/* ********** TEST game_has_error ********** */

/* Test si un square donné en parametre a une erreur ou pas, à laide de la fonction
game_has_error qui est disponible dans game.c*/

bool test_game_has_error()
{
  bool ok;
  game g = game_default_solution();
  game_set_square(g, 1, 1, S_ZERO);
  game_set_square(g, 1, 4, S_ONE);
  game_set_square(g, 1, 5, S_ONE);
  bool test1 = game_has_error(g, 1, 1) != 0;
  game_set_square(g, 1, 1, S_ONE);
  bool test2 = game_has_error(g, 1, 1) != 0;

  ok = test1 && test2;
  game_delete(g);
  return ok;
}
/* ********** TEST game_check_move ********** */

/* Test s'il est possible de jouer un coup à une position donnée dans la grille.
 Plus précisément, un coup est dit légal si les coordonnées (i,j) sont à
  l'intérieur de la grille, si le carré s est soit vide,soit zéro,
  soit un, et si le carré actuel en (i,j) n'est pas un carré immutable.*/

bool test_game_check_move()
{
  bool ok;
  game g = game_default();
  bool test1 = game_check_move(g, DEFAULT_SIZE, 0, S_ZERO) == false;
  bool test2 = game_check_move(g, 0, DEFAULT_SIZE, S_ZERO) == false;
  bool test3 = game_check_move(g, 0, 0, S_IMMUTABLE_ZERO) == false;
  bool test4 = game_check_move(g, 0, 0, S_IMMUTABLE_ONE) == false;
  bool test5 = game_check_move(g, 5, 5, S_ZERO) == false;
  bool test6 = game_check_move(g, 0, 0, S_ZERO) == true;

  ok = test1 && test2 && test3 && test4 && test5 && test6;
  game_delete(g);
  return ok;
}

/* ********** TEST game_load ********** */
bool test_game_load()
{
  bool ok;
  game g1 = game_load("default.txt");
  game g2 = game_default();
  game g3 = game_new_empty_ext(6, 6, 1, 0);
  game g4 = game_new_empty_ext(6, 6, 0, 1);
  bool test1 = game_equal(g1, g2);

  game_set_square(g1, 0, 0, S_ONE);
  bool test2 = !game_equal(g1, g2);
  bool test3 = !game_equal(g1, g3);
  bool test4 = !game_equal(g1, g4);

  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  ok = test1 && test2 && test3 && test4;
  return ok;
}

/* ********** TEST game_save ********** */

bool test_game_save()
{
  bool ok;
  game g1 = game_default();
  game g2 = game_default_solution();

  game_save(g1, "test1.txt");
  game g_test1 = game_load("test1.txt");

  game_save(g2, "test2.txt");
  game g_test2 = game_load("test2.txt");

  bool test1 = game_equal(g1, g_test1);
  bool test2 = game_equal(g2, g_test2);
  bool test3 = !game_equal(g1, g_test2);


  ok = test1 && test2 && test3;
  game_delete(g1);
  game_delete(g2);
  return ok;
}

/* ********** USAGE ********** */

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

int main(int argc, char* argv[])
{
  if (argc == 1) usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if (strcmp("game_get_number", argv[1]) == 0) {
    ok = test_game_get_number();
  } else if (strcmp("game_get_next_square", argv[1]) == 0) {
    ok = test_game_get_next_square();
  } else if (strcmp("game_get_next_number", argv[1]) == 0) {
    ok = test_game_get_next_number();
  } else if (strcmp("game_is_empty", argv[1]) == 0) {
    ok = test_game_is_empty();
  } else if (strcmp("game_is_immutable", argv[1]) == 0) {
    ok = test_game_is_immutable();
  } else if (strcmp("game_has_error", argv[1]) == 0) {
    ok = test_game_has_error();
  } else if (strcmp("game_check_move", argv[1]) == 0) {
    ok = test_game_check_move();
  } else if (strcmp("game_load", argv[1]) == 0) {
    ok = test_game_load();
  } else if (strcmp("game_save", argv[1]) == 0) {
    ok = test_game_save();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
