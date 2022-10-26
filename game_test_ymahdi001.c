#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

///////////////       !         ///////////

#define ASSERT(expr)                                                                  \
  do                                                                                  \
  {                                                                                   \
    if ((expr) == 0)                                                                  \
    {                                                                                 \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

/**
 * @brief Standard unsigned integer type.
 **/
typedef unsigned int uint;

/**
 * @brief Size of the default game grid.
 **/
#define DEFAULT_SIZE 6

typedef enum {
  S_EMPTY,          /**< an empty square */
  S_ZERO,           /**< a zero square */
  S_ONE,            /**< a one square */
  S_IMMUTABLE_ZERO, /**< an immutable zero square */
  S_IMMUTABLE_ONE,  /**< an immutable one square */
} square;

///////////////            !             ////////////

bool test_dummy(){
    return true;
}


//nouveaux tests:
square* gaame;
bool test_game_new(){
  game g = game_new(gaame);
  ASSERT(g);
  if(g!= NULL){
    return true;
  }
  return false;
}

bool test_game_new_empty(){
    game game1 = game_new_empty();
    ASSERT(game1);
    if(game1 == NULL){
      return true;
    }
  return false;
}

bool test_game_copy(){
  game game2 = game_default();
  cgame cgame2 = game_copy(game2);
  if(game2 == cgame2){
    return true;
  }
  return false;
}

bool test_game_equal(){
  game game1 = game_default();
  cgame cgame1 = game1;
  if(game_equal(game1,cgame1)){
    return true;
  }
  return false;
}

bool test_game_delete(){
  game game3 = game_default();
  game_delete(game3);
  if(game3 == NULL){
    return true;
  }
  return false;
  
}

bool test_game_set_square(){
  game game4 = game_default();
  ASSERT(game4);
  uint i, j;
  square s;
  square s2;

  game_set_square(game4,i,j,s2);
  if(s == s2){
    return true;
  }
  return false;
}

bool test_game_get_square(){
  game game5 = game_default();
  ASSERT(game5);
  uint i, j;
  square s = game_get_square(game5,i,j);
  if(s != 0){
    return true;
  }
  return false;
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

  // debut des tests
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

  