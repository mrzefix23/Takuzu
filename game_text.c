#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.c"
#include "game_tools.h"

int main(int argc, char* argv[])
{
  game g;
  if (argc > 1) {
    g = game_load(argv[1]);

  } else {
    g = game_default();
  }

  while (game_is_over(g) != true) {
    game_print(g);
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        int error = game_has_error(g, i, j);
        if (error != 0) {
          printf("error at square (%d,%d)\n", i, j);
        }
      }
    }
    char c;
    if (scanf("%c", &c) != 1) {
      printf("Error: scanf failed to read character\n");
      return EXIT_FAILURE;
    }
    if (c == 'h') {
      printf(
          "Comandes:\n-r: restart\n-q: leave\n\nHow to play:\n-w for white\n-b for black\n-e for empty\nand you need "
          "to put an x and an y(betwin 0 and %d) after",
          DEFAULT_SIZE);
    } else if (c == 'r') {
      game_restart(g);
    } else if (c == 'z') {
      game_undo(g);
    } else if (c == 'y') { /*|| !queue_is_empty(g->file_supp)*/
      game_redo(g);
    } else if (c == 'q') {
      printf("shame\n");
      return EXIT_SUCCESS;
    } else if (c == 's') {
      char filename[80];
      if (scanf("%s", filename) != 1) {
        printf("Error: scanf failed to read filename\n");
        return EXIT_FAILURE;
      }
      char* g_save = filename;
      game_save(g, g_save);
    } else if (c == 'w' || c == 'b' || c == 'e') {
      int x, y;
      if (scanf("%d %d", &x, &y) != 2) {
        printf("Error: scanf failed to read x and y\n");
      }
      if (x <= DEFAULT_SIZE && y <= DEFAULT_SIZE) {
        if (c == 'w' && game_check_move(g, x, y, S_ZERO)) {
          game_play_move(g, x, y, S_ZERO);
        } else if (c == 'b' && game_check_move(g, x, y, S_ONE)) {
          game_play_move(g, x, y, S_ONE);
        } else if (c == 'e' && game_check_move(g, x, y, S_EMPTY)) {
          game_play_move(g, x, y, S_EMPTY);
        }
      }
    }
  }

  game_print(g);
  game_delete(g);
  printf("congratulations\n");
  return EXIT_SUCCESS;
}
