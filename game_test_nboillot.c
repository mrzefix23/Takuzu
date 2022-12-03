#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"




/* ********** TEST DUMMY ********** */

bool test_dummy(){
    return true;
}

/* ********** TEST game_play_move ********** */

bool test_game_play_move(){
  game g = game_default();
  game_play_move(g, 0 , 0 , S_ZERO);
  bool test1 = game_get_square(g, 0, 0) == S_ZERO;
  game_delete(g);
  if(test1){
    return true;
  }
  return false; 
}

/* ********** TEST game_is_over ********** */

bool test_game_is_over(){
  game g = game_default_solution();
  bool test1 = game_is_over(g)==true;
  game_play_move(g, 1 , 1 , S_ZERO);
  game_play_move(g, 1 , 4 , S_ONE);
  game_play_move(g, 1 , 5 , S_ONE);
  bool test2 = game_is_over(g)!=true;
  game_play_move(g, 1 , 1 , S_ONE);
  bool test3= game_is_over(g)!=true;
  game_delete(g);
  if (test1 && test2 && test3){
    return true;
  }
  return false; 
}

/* ********** TEST game_restart ********** */
bool test_game_restart(){
  game g = game_default_solution();
  game_restart(g);
  bool test1 = game_is_over(g)==1;
  game_delete(g);
  if(test1 == 0){
    return true;
  }
  return false; 
}

/* ********** TEST game_print ********** */
bool test_game_print(){
  game g = game_default_solution();
  game_print(g);
  game_delete(g);
  return true;
}

/* ********** TEST game_default ********** */
bool test_game_default(){
  game g1 = game_default();
  game g2 = game_default();
  bool test1 = g1 == g2;
  if(test1 == 1){
    return true;
  }
  return false; 
}

/* ********** TEST game_default_solution ********** */
bool test_game_default_solution(){
  game g = game_default_solution();
  bool test1 = game_is_over(g)==1;
  game_delete(g);
  if(test1 == 1){
    return true; 
  }
  return false; 
}



/* ********** USAGE ********** */

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

int main(int argc, char *argv[]){
  if (argc == 1)
    usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if(strcmp("game_play_move", argv[1]) == 0){
    ok = test_game_play_move();
  }
  else if(strcmp("game_is_over", argv[1]) == 0){
    ok = test_game_is_over();
  }
  else if(strcmp("game_restart", argv[1]) == 0){
    ok = test_game_restart();
  }
  else if(strcmp("game_print", argv[1]) == 0){
    ok = test_game_print();
  }
  else if(strcmp("game_default", argv[1]) == 0){
    ok = test_game_default();
  }
  else if(strcmp("game_default_solution", argv[1]) == 0){
    ok = test_game_default_solution();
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
