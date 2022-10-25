#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* ********** TEST DUMMY ********** */

bool test_dummy(){
    return true;
}

/* ********** TEST game_get_number ********** */

bool test_game_get_number(){
  return true;
}

/* ********** TEST game_get_next_square ********** */
bool test_game_get_next_square(){
  return true;
}

/* ********** TEST game_get_next_number ********** */
bool test_game_get_next_number(){
  return true;
}

/* ********** TEST game_is_empty ********** */
bool test_game_is_empty(){
  return true;
}

/* ********** TEST game_is_immutable ********** */
bool test_game_is_immutable(){
  return true;
}

/* ********** TEST game_has_error ********** */
bool test_game_has_error(){
  return true;
}

/* ********** TEST game_check_move ********** */
bool test_game_check_move(){
  return true;
}

/* ********** USAGE ********** */

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

int main(int argc, char *argv[])
{
  if (argc == 1)
    usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if(strcmp("game_get_number", argv[1]) == 0){
    ok = test_game_get_number();
  }
  else if(strcmp("game_get_next_square", argv[1]) == 0){
    ok = test_game_get_next_square();
  }
  else if(strcmp("game_get_next_number", argv[1]) == 0){
    ok = test_game_get_next_number();
  }
  else if(strcmp("game_is_empty", argv[1]) == 0){
    ok = test_game_is_empty();
  }
  else if(strcmp("game_is_immutable", argv[1]) == 0){
    ok = test_game_is_immutable();
  }
  else if(strcmp("game_has_error", argv[1]) == 0){
    ok = test_game_has_error();
  }
  else if(strcmp("game_check_move", argv[1]) == 0){
    ok = test_game_check_move();
  }
  else
  {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok)
  {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else
  {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
