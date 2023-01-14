#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

///////////////       !         ///////////

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

bool test_dummy() { return true; }

////nouveaux tests:

///////////// TEST GAME_NEW ///////////////

bool test_game_new()
{
  square gamegrid[DEFAULT_SIZE][DEFAULT_SIZE];
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      gamegrid[i][j] = S_EMPTY;
    }
  }
  game g = game_new(*gamegrid);
  ASSERT(g);
  if (g == 0) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_new_empty()
{
  game game1 = game_new_empty();
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      if (!game_get_square(game1, i, j) == S_EMPTY) {
        game_delete(game1);
        return false;
      }
    }
  }
  game_delete(game1);
  return true;
}
///////////// TEST GAME_COPY ///////////////

bool test_game_copy()
{
  game game2 = game_default();
  game gamecopy = game_copy(game2);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(game2, i, j) != game_get_square(gamecopy, i, j)) {
        game_delete(gamecopy);
        game_delete(game2);
        return false;
      }
    }
  }
  game_set_square(game2, 0, 0, S_ONE);
  if (game_get_square(gamecopy, 0, 0) == S_ONE) {
    game_delete(gamecopy);
    game_delete(game2);
    return false;
  }
  game_delete(gamecopy);
  game_delete(game2);

//// test sur les nouvelles régles game_copy_ext ///
    uint nb_rows = 2;
    uint nb_cols = 4;
    bool wrapping = false;
    bool unique = false;
    square tab[8] ={S_ONE,S_ONE,S_ONE,S_ONE,S_ONE,S_ONE,S_ONE,S_ONE}; 

    game game3 = game_new_ext(nb_rows,nb_cols, tab, wrapping, unique);
    game gamecopyext = game_new_ext(nb_rows,nb_cols, game3->tab, game3->wrapping, game3->unique);
    /*for (int i = 0; i < game3->width; i++) {
        for (int j = 0; j < game3->height; j++) {
            if (game_get_square(game3, i, j) != game_get_square(gamecopyext, i, j)) {
              game_delete(gamecopyext);
              game_delete(game3);
            return false;
      }
    }
  } */

  if(game_is_wrapping(game3) != game_is_wrapping(gamecopyext) || game_is_unique(game3) != game_is_unique(gamecopyext)){
            game_delete(gamecopyext);
            game_delete(game3);
            return false;
  }

  if(game_nb_rows(game3) != game_nb_rows(gamecopyext) || game_nb_cols(game3) != game_nb_cols(gamecopyext)){
            game_delete(gamecopyext);
            game_delete(game3);
            return false;
  }
            game_delete(gamecopyext);
            game_delete(game3);
  return true;
}
///////////// TEST GAME_EQUAL ///////////////

bool test_game_equal()
{
  game game1 = game_new_empty();
  game game2 = game_new_empty();

  if (!game_equal(game1, game2)) {
    game_delete(game1);
    game_delete(game2);
    return false;
  }

  game_set_square(game1, 0, 4, S_ONE);
  game_set_square(game1, 0, 0, S_ZERO);
  game_set_square(game1, 2, 1, S_IMMUTABLE_ZERO);
  game_set_square(game1, 4, 1, S_IMMUTABLE_ONE);

  if (game_equal(game1, game2)) {
    game_delete(game1);
    game_delete(game2);
    return false;
  }

  game_set_square(game2, 0, 4, S_ONE);
  game_set_square(game2, 0, 0, S_ZERO);
  game_set_square(game2, 2, 1, S_IMMUTABLE_ZERO);
  game_set_square(game2, 4, 1, S_IMMUTABLE_ONE);

  if (!game_equal(game1, game2)) {
    game_delete(game1);
    game_delete(game2);
    return false;
  }

  game_set_square(game1, 3, 2, S_IMMUTABLE_ONE);
  game_set_square(game2, 3, 2, S_ONE);

  if (game_equal(game1, game2)) {
    game_delete(game1);
    game_delete(game2);
    return false;
  }

  game_set_square(game1, 4, 2, S_IMMUTABLE_ZERO);
  game_set_square(game2, 4, 2, S_ZERO);

  if (game_equal(game1, game2)) {
    game_delete(game1);
  game_delete(game2);
    return false;
  }

  game_delete(game1);
  game_delete(game2);
  return true;
  }



///////////// TEST GAME_SET_SQUARE ///////////////
bool test_game_set_square(void)
{
  game g = game_new_empty();
  ASSERT(g);

  game_set_square(g, 1, 3, S_ZERO);
  if (game_get_square(g, 1, 3) != S_ZERO) {
    game_delete(g);
    return false;
  }
  game_set_square(g, 1, 3, S_EMPTY);
  if (game_get_square(g, 1, 3) != S_EMPTY) {
    game_delete(g);
    return false;
  }
  game_set_square(g, 5, 3, S_ONE);
  if (game_get_square(g, 5, 3) != S_ONE) {
    game_delete(g);
    return false;
  }
  game_set_square(g, 2, 5, S_IMMUTABLE_ZERO);
  if (game_get_square(g, 2, 5) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  game_set_square(g, 4, 1, S_IMMUTABLE_ONE);
  if (game_get_square(g, 4, 1) != S_IMMUTABLE_ONE) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

////////////////: TEST_GAME_GET_SQUARE ////////

bool test_game_get_square()
{
  bool ok;

  game g = game_new_empty();

  game_set_square(g, 0, 0, S_ONE);
  game_set_square(g, 1, 3, S_ZERO);

  bool test1 = game_get_square(g, 0, 0) == S_ONE;
  bool test2 = game_get_square(g, 1, 3) == S_ZERO;
  bool test3 = game_get_square(g, 1, 3) != S_ONE;

  ok = test1 && test2 && test3;

  game_delete(g);
  return ok;
}

///////////// TEST GAME_UNDO ///////////

bool test_game_undo(){
    uint nb_rows = 8;
    uint nb_cols = 6;
    bool wrapping = false;
    bool unique = false;
    game g = game_new_empty_ext( nb_rows,  nb_cols, wrapping, unique);

    game_play_move(g,5,3,S_ONE);
    game_undo(g);
    if(game_get_square(g,5,3) == S_ONE){
      game_delete(g);
      return false;
    }

move* last_move = (move*)queue_peek_tail(g->file_joue);
int indicei = last_move->indicei;
int indicej = last_move->indicej;
square s_before = last_move->s_before;

game_undo(g);
move* current_move = (move*)queue_peek_tail(g->file_joue);

    if(current_move == last_move) {
    return false;
    }
    else if(indicei != current_move->indicei || indicej != current_move->indicej || s_before != current_move->s_before) {
      return false;
    } 
    
  else{
    game_delete(g);
    return true;
  }  
}

////////////// TEST GAME_REDO //////////////

bool test_game_redo(){
    uint nb_rows = 6;
    uint nb_cols = 4;
    bool wrapping = false;
    bool unique = false;
    game g = game_new_empty_ext( nb_rows,  nb_cols, wrapping, unique);

    game_play_move(g,0,4,S_ONE);
    game_undo(g);
    game_redo(g);
    if(game_get_square(g,0,4) != S_ONE){
      game_delete(g);
      return false;
    }
    game_delete(g);
    return true;
} 

///// TEST ACCESSEURS /////

bool test_swipe(){
  bool ok;
    uint nb_rows = 6;
    uint nb_cols = 4;
    bool unique = false;
    bool wrapping = false;
    game g = game_new_empty_ext(nb_rows,nb_cols,  wrapping,  unique);
     wrapping = game_is_wrapping(g);
     unique = game_is_unique(g);
    // On inverse les valeurs
    g->wrapping = true;
    g->unique = true;
    bool new_wrapping = game_is_wrapping(g);
    bool new_unique = game_is_unique(g);
    // On vérifie si les valeurs ont été inversées
    bool test1 = new_wrapping == wrapping;
    bool test2 = new_unique == unique;
    // On remet les valeurs d'origine
    g->wrapping = false;
    g->unique = false;

    ok = test1 && test2;
    game_delete(g);

    return ok;
} 

//////////////// TEST GAME NEW EXT /////////////////

bool test_game_new_ext(){
    uint nb_rows = 2;
    uint nb_cols = 4;
    bool wrapping = false;
    bool unique = false;
    square tab[8] ={S_ONE,S_EMPTY,S_ONE,S_EMPTY,S_ONE,S_EMPTY,S_ONE,S_EMPTY}; 

    game g = game_new_ext(nb_rows,nb_cols, tab, wrapping, unique);

    if(test_swipe()==true){
      game_delete(g);
      return true;
    } 

    if(g == 0){
      game_delete(g);
      return false;
    }
    if(game_is_wrapping(g) == true || game_is_unique(g) == true || game_nb_rows(g) != 2 || game_nb_cols(g) != 4){
      game_delete(g);
      return false;
    }
    if(game_get_square(g,0,0) != S_ONE){
      game_delete(g);
      return false;
    }

    game_delete(g);
    return true;
}

bool test_game_equal_ext(){
  // nouveaux tests sur game equal ext //
  uint nb_rows = 6;
  uint nb_cols = 4;
  bool unique = false;
  bool wrapping = false;
  game game1ext = game_new_empty_ext(nb_rows,nb_cols,  wrapping,  unique);
  game game2ext = game_new_empty_ext( nb_rows,  nb_cols,  wrapping,  unique);

  if (!game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game_set_square(game1ext, 0, 4, S_ONE);
  game_set_square(game1ext, 0, 0, S_ZERO);
  game_set_square(game1ext, 2, 1, S_IMMUTABLE_ZERO);
  game_set_square(game1ext, 4, 1, S_IMMUTABLE_ONE);

  if (game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game_set_square(game2ext, 0, 4, S_ONE);
  game_set_square(game2ext, 0, 0, S_ZERO);
  game_set_square(game2ext, 2, 1, S_IMMUTABLE_ZERO);
  game_set_square(game2ext, 4, 1, S_IMMUTABLE_ONE);

  if (!game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game_set_square(game1ext, 3, 2, S_IMMUTABLE_ONE);
  game_set_square(game2ext, 3, 2, S_ONE);

  if (game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game_set_square(game1ext, 4, 2, S_IMMUTABLE_ZERO);
  game_set_square(game2ext, 4, 2, S_ZERO);

  if (game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game1ext->wrapping = true;
  game1ext->unique = true;

  if (game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

  game2ext->wrapping = true;
  game2ext->unique = true;

   if (!game_equal(game1ext, game2ext)) {
    game_delete(game1ext);
    game_delete(game2ext);
    return false;
  }

if (queue_length(game1ext->file_joue) != queue_length(game2ext->file_joue)) {
  game_delete(game1ext);
    game_delete(game2ext);
        return false;
    }
    if (queue_length(game1ext->file_supp) != queue_length(game2ext->file_supp)) {
      game_delete(game1ext);
      game_delete(game2ext);
        return false;
    }

  game_delete(game1ext);
  game_delete(game2ext);
  return true;
}

///////////// TEST GAME_DELETE ///////////////

bool test_game_delete()
{
  game game3 = game_default();
  ASSERT(game3);
  game_delete(game3);
  return true;
}



void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char* argv[])
{
  if (argc == 1) {
    usage(argc, argv);
  }
  // debut des tests
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("game_new", argv[1]) == 0) {
    ok = test_game_new();
  } else if (strcmp("game_new_empty", argv[1]) == 0) {
    ok = test_game_new_empty();
  } else if (strcmp("game_copy", argv[1]) == 0) {
    ok = test_game_copy();
  } else if (strcmp("game_equal", argv[1]) == 0) {
    ok = test_game_equal();
  } else if (strcmp("game_delete", argv[1]) == 0) {
    ok = test_game_delete();
  } else if (strcmp("game_set_square", argv[1]) == 0) {
    ok = test_game_set_square();
  } else if (strcmp("game_get_square", argv[1]) == 0) {
    ok = test_game_get_square();
  } else if (strcmp("game_undo", argv[1]) == 0) {
    ok = test_game_undo();
  } else if (strcmp("game_redo", argv[1]) == 0) {
    ok = test_game_redo();
  } else if (strcmp("game_new_ext", argv[1]) == 0) {
    ok = test_game_new_ext();
  }else if (strcmp("game_equal_ext", argv[1]) == 0) {
    ok = test_game_equal_ext();
  }else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }

  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
