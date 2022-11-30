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

bool test_dummy(){
    return true;
}


////nouveaux tests:

///////////// TEST GAME_NEW ///////////////

bool test_game_new(){
  square gamegrid[6][6];
  for(int i =0;i<6;i++){
    for(int j = 0;j<6;j++){
      gamegrid[i][j]= S_EMPTY;
    }
  }
  game g = game_new(gamegrid);
  ASSERT(g);
  if(g == 0){
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_new_empty(){
  game game1 = game_new_empty();
  for(int i =0;i<6;i++){
    for(int j = 0;j<6;j++){
      if (!game_get_square(game1,i,j)==S_EMPTY){
        return false;
    }
    }
  }
  game_delete(game1);
  return true;
}
///////////// TEST GAME_EQUAL ///////////////

bool test_game_copy(){
  game game2 = game_default();
  game gamecopy = game_copy(game2);
  for(int i=0;i<DEFAULT_SIZE;i++){
      for(int j=0;j<DEFAULT_SIZE;j++){
        if(game_get_square(game2,i,j) != game_get_square(gamecopy,i,j)){
          game_delete(game2);
          return false;
        }
      }
  }
  game_set_square(game2,0,0,S_ONE);
  if(game_get_square(gamecopy,0,0)==S_ONE){
     game_delete(game2);
    return false;
  }
  game_delete(game2);
  return true;
}
///////////// TEST GAME_EQUAL ///////////////

bool test_game_equal(){
  game game1 = game_new_empty();
  game game2 = game_new_empty();
  
  if(!game_equal(game1,game2)){
    return false;
  }

  game_set_square(game1,0,4,S_ONE);
  game_set_square(game1,0,0,S_ZERO);
  game_set_square(game1,2,1,S_IMMUTABLE_ZERO);
  game_set_square(game1,4,1,S_IMMUTABLE_ONE);

  if(game_equal(game1,game2)){
    return false;
  }
  
  game_set_square(game2,0,4,S_ONE);
  game_set_square(game2,0,0,S_ZERO);
  game_set_square(game2,2,1,S_IMMUTABLE_ZERO);
  game_set_square(game2,4,1,S_IMMUTABLE_ONE);

  if(!game_equal(game1,game2)){
    return false;
  }

  game_set_square(game1,3,2,S_IMMUTABLE_ONE);
  game_set_square(game2,3,2,S_ONE);

  if(game_equal(game1,game2)){
    return false;
  }

  game_set_square(game1,4,2,S_IMMUTABLE_ZERO);
  game_set_square(game2,4,2,S_ZERO);
  
  if(game_equal(game1,game2)){
    return false;
  }

  game_delete(game1);
  game_delete(game2);
  return true;
}

///////////// TEST GAME_DELETE ///////////////

bool test_game_delete(){
  game game3 = game_default();
  ASSERT(game3);
  game_delete(game3);
  return true;
}

///////////// TEST GAME_SET_SQUARE ///////////////
bool test_game_set_square(){
  game game = game_default();
  ASSERT(game);
  game_set_square(game,0,0,S_ZERO);
  if(!game_get_square(game,0,0)==S_ZERO){
    return false;
  }
  game_set_square(game,3,1,S_ONE);
  if(!game_get_square(game,3,1)==S_ONE){
    return false;
  }
  game_set_square(game,3,1,S_EMPTY);
  if(!game_get_square(game,3,1)==S_EMPTY){
    return false;
  }
  game_set_square(game,2,5,S_IMMUTABLE_ZERO);
  if(!game_get_square(game,2,5)==S_IMMUTABLE_ZERO){
    return false;
  }
  game_set_square(game,4,1,S_IMMUTABLE_ONE);
  if(!game_get_square(game,4,1)==S_IMMUTABLE_ONE){
    return false;
  }
 
  game_delete(game);
  return true;
}



////////////////: TEST_GAME_GET_SQUARE ////////

bool test_game_get_square(){
  game game= game_default();
  ASSERT(game);

  game_set_square(game,0,0,S_EMPTY);
  game_set_square(game,3,2,S_ONE);
  game_set_square(game,0,1,S_IMMUTABLE_ZERO);
  game_set_square(game,3,3,S_IMMUTABLE_ONE);

  bool test1 = game_get_square(game,0,0) == S_EMPTY;
  bool test2 = game_get_square(game,3,2) == S_ONE;
  bool test3 = game_get_square(game,0,0) != S_ONE;
  bool test4 = game_get_number(game,0,1) == S_IMMUTABLE_ZERO;
  bool test5 = game_get_number(game,3,3) == S_IMMUTABLE_ONE;
  bool test6 = game_get_number(game,0,1) != S_IMMUTABLE_ONE;

  if (test1 && test2 && test3 && test4 && test5 && test6){
    game_delete(game);
    return true;
  }
  game_delete(game);
  return false;
}


void usage(int argc, char *argv[]){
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

  