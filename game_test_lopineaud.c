#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

/* ********** TEST DUMMY ********** */

bool test_dummy() { return true; }

/* ********** TEST game_get_number ********** */

bool test_game_get_number()
{
  game g = game_default();
  game_play_move(g, 0, 1, S_ZERO);
  game_play_move(g, 0, 2, S_ONE);
  bool test1 = game_get_number(g, 0, 1) == 1;
  bool test2 = game_get_number(g, 0, 2) == 0;
  bool test3 = game_get_number(g, 0, 0) == -1;
  bool test4 = game_get_number(g, 0, 1) == 0;
  bool test5 = game_get_number(g, 0, 2) == 1;


  if (test1 && test2 && test3 && test4 && test5) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

/* ********** TEST game_get_next_square ********** */
bool test_game_get_next_square()
{
  game g = game_default();
  game_set_square(g, 1, 2, S_ONE);
  game_set_square(g, 2, 3, S_ZERO);

  bool test1 = game_get_next_square(g, 2, 2, RIGHT, 1) == S_ZERO;
  bool test2 = game_get_next_square(g, 2, 2, LEFT, 1) == S_IMMUTABLE_ZERO;
  bool test3 = game_get_next_square(g, 2, 2, DOWN, 2) == S_IMMUTABLE_ONE;
  bool test4 = game_get_next_square(g, 2, 2, UP, 1) == S_ONE;
  bool test5 = game_get_next_square(g, 2, 2, LEFT, 2) == S_EMPTY;
  if (test1 && test2 && test3 && test4 && test5) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

// bool test3 = game_get_next_square(g, 0, 0,RIGHT,3)==0;
/* ********** TEST game_get_next_number ********** */
bool test_game_get_next_number()
{
  game g = game_default();
  game_play_move(g, 1, 2, S_ONE);
  bool test1 = game_get_next_number(g, 2, 2, RIGHT, 2) == 0;
  bool test2 = game_get_next_number(g, 2, 2, LEFT, 1) == 0;
  bool test3 = game_get_next_number(g, 2, 2, DOWN, 2) == 1;
  bool test4 = game_get_next_number(g, 2, 2, UP, 1) == 1;
  if (test1 && test2 && test3 && test4) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

/* ********** TEST game_is_empty ********** */
bool test_game_is_empty()
{
  game g = game_default();
  bool test1 = game_is_empty(g, 0, 0);   // S_EMPTY
  bool test2 = !game_is_empty(g, 5, 5);  // S_IMMUTABLE_ZERO
  if (test1 && test2) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}
/* ********** TEST game_is_immutable ********** */
bool test_game_is_immutable()
{
  game g = game_default();
  bool test1 = !game_is_immutable(g, 0, 0);  // S_EMPTY
  bool test2 = game_is_immutable(g, 5, 5);   // S_IMMUTABLE_ZERO
  game_delete(g);
  if (test1 && test2) {
    return true;
  }
  return false;
}

/* ********** TEST game_has_error ********** */

bool test_game_has_error()
{
  game g = game_default_solution();
  game_set_square(g, 1, 1, S_ZERO);
  game_set_square(g, 1, 4, S_ONE);
  game_set_square(g, 1, 5, S_ONE);
  bool test1 = game_has_error(g, 1, 1) != 0;
  game_set_square(g, 1, 1, S_ONE);
  bool test2 = game_has_error(g, 1, 1) != 0;
  game_delete(g);
  if (test1 && test2) {
    return true;
  }
  return false;
}
/* ********** TEST game_check_move ********** */
bool test_game_check_move()
{
  game g = game_default();
  bool test1 = game_check_move(g, DEFAULT_SIZE, 0, S_ZERO) == false;
  bool test2 = game_check_move(g, 0, DEFAULT_SIZE, S_ZERO) == false;
  bool test3 = game_check_move(g, 0, 0, S_IMMUTABLE_ZERO) == false;
  bool test4 = game_check_move(g, 0, 0, S_IMMUTABLE_ONE) == false;
  bool test5 = game_check_move(g, 5, 5, S_ZERO) == false;
  bool test6 = game_check_move(g, 0, 0, S_ZERO) == true;
  if (test1 && test2 && test3 && test4 && test5 && test6) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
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
