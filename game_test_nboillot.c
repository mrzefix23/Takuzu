#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

/* ********** TEST DUMMY ********** */
// test basic dummy //

bool test_dummy() { return true; }

/* ********** TEST game_play_move ********** */
// test si un coup a bien été joué grace a game_play_move//
bool test_game_play_move()
{
  bool ok;
  game g = game_default();
  game_play_move(g, 0, 0, S_ZERO);
  bool test1 = game_get_square(g, 0, 0) == S_ZERO;

  ok = test1;
  game_delete(g);
  return ok;
}

/* ********** TEST game_is_over ********** */
// test si la partie est gagné ou non (fonction game_is_over) sur une partie fini et une autre non fini//
bool test_game_is_over()
{
  bool ok;
  game g = game_default_solution();
  bool test1 = game_is_over(g) == true;
  game_play_move(g, 1, 1, S_ZERO);
  game_play_move(g, 1, 4, S_ONE);
  game_play_move(g, 1, 5, S_ONE);
  bool test2 = game_is_over(g) != true;
  game_play_move(g, 1, 1, S_ONE);
  bool test3 = game_is_over(g) != true;

  ok = test1 && test2 && test3;
  game_delete(g);
  return ok;
}

/* ********** TEST game_restart ********** */
// test si game_restart recommence bien la partie aprés utilisation de game_is_over sur une partie gagné//
bool test_game_restart()
{
  bool ok;
  game g = game_default_solution();
  game_restart(g);
  bool test1 = game_is_over(g) != 1;

  ok = test1;

  game_delete(g);
  return ok;
}

/* ********** TEST game_print ********** */
// test seulement si la fonction tourne normalement, ne créé pas de problème de compilation//
bool test_game_print()
{
  game g = game_default_solution();
  game_print(g);
  game_delete(g);
  return true;
}

/* ********** TEST game_default ********** */
// test si les case non modifiable du jeu sont bien placées//
bool test_game_default()
{
  bool ok;
  game g1 = game_default();
  bool test1 = game_get_square(g1, 0, 1) == S_IMMUTABLE_ONE;
  bool test2 = game_get_square(g1, 0, 2) == S_IMMUTABLE_ZERO;
  bool test3 = game_get_square(g1, 2, 1) == S_IMMUTABLE_ZERO;
  bool test4 = game_get_square(g1, 2, 4) == S_IMMUTABLE_ZERO;
  bool test5 = game_get_square(g1, 3, 1) == S_IMMUTABLE_ZERO;
  bool test6 = game_get_square(g1, 3, 2) == S_IMMUTABLE_ONE;
  bool test7 = game_get_square(g1, 4, 2) == S_IMMUTABLE_ONE;
  bool test8 = game_get_square(g1, 4, 5) == S_IMMUTABLE_ZERO;
  bool test9 = game_get_square(g1, 5, 5) == S_IMMUTABLE_ZERO;

  ok = test1 && test2 && test3 && test4 && test5 && test6 && test7 && test8 && test9;
  game_delete(g1);
  return ok;
}

/* ********** TEST game_default_solution ********** */
// test si les cases jouées sont bien celles correspondant a la solution//
bool test_game_default_solution()
{
  bool ok;
  game g = game_default_solution();
  bool test1 = game_get_square(g, 0, 0) == S_ZERO;
  bool test2 = game_get_square(g, 0, 3) == S_ONE;
  bool test3 = game_get_square(g, 0, 4) == S_ZERO;
  bool test4 = game_get_square(g, 0, 5) == S_ONE;

  bool test5 = game_get_square(g, 1, 0) == S_ZERO;
  bool test6 = game_get_square(g, 1, 1) == S_ONE;

  ok = test1 && test2 && test3 && test4 && test5 && test6;
  game_delete(g);
  return ok;
}

/* ********** USAGE ********** */
// affichage//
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
  else if (strcmp("game_play_move", argv[1]) == 0) {
    ok = test_game_play_move();
  } else if (strcmp("game_is_over", argv[1]) == 0) {
    ok = test_game_is_over();
  } else if (strcmp("game_restart", argv[1]) == 0) {
    ok = test_game_restart();
  } else if (strcmp("game_print", argv[1]) == 0) {
    ok = test_game_print();
  } else if (strcmp("game_default", argv[1]) == 0) {
    ok = test_game_default();
  } else if (strcmp("game_default_solution", argv[1]) == 0) {
    ok = test_game_default_solution();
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
