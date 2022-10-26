#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


bool test_dummy(){
    return true;
}

//nouveaux tests:
bool test_game_new(){
  return true;
}

bool test_game_new_empty(){
  return true;
}

bool test_game_copy(){
  return true;
}

bool test_game_equal(){
  return true;
}

bool test_game_delete(){
  return true;
}


bool test_game_set_square(){
  return true;
}

bool test_game_get_square(){
  return true;
}

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}


int main(int argc, char *argv[]){
  if (argc == 1){
    usage(argc, argv);
  }

  // commencer les tests
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0){
    ok = test_dummy();
  }
  else if (strcmp("game_new", argv[1]) == 0){
    ok = test_game_new();
  }
  else if (strcmp("game_new_empty", argv[1]) == 0){
    ok = test_game_new_empty();
  }
  else if (strcmp("game_copy", argv[1]) == 0){
    ok = test_game_copy();
  }
  else if (strcmp("game_equal", argv[1]) == 0){
    ok = test_game_equal();
  }
  else if (strcmp("game_delete", argv[1]) == 0){
    ok = test_game_delete();
  }
  else if (strcmp("game_set_square", argv[1]) == 0){
    ok = test_game_set_square();
  }
  else if (strcmp("game_get_square", argv[1]) == 0){
    ok = test_game_get_square();
  }
  else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }

  if(ok){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }

  else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}

  