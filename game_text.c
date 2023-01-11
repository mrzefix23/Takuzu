#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.c"

int main(void)
{
  game g = game_default();
  while (game_is_over(g) != true) {
    game_print(g);
    printf("1");
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        int error = game_has_error(g, i, j);
        if (error != 0) {
          printf("error at square (%d,%d)", i, j);
        }
      }
    }
    printf("2");
    char c;
    scanf("%c", &c);
    if (c == 'h') {
      printf(
          "Comandes:\n-r: restart\n-q: leave\n\nHow to play:\n-w for white\n-b for black\n-e for empty\nand you need "
          "to put an x and an y(betwin 0 and %d) after",
          DEFAULT_SIZE);
    }
    printf("3");
    if (c == 'r') {
      game_restart(g);
    }
    printf("4");
    if (c == 'z') {
      game_undo(g);
    }
    printf("5");
    if (c == 'y') { /*|| !queue_is_empty(g->file_supp)*/
      game_redo(g);
    }
    printf("6");
    if (c == 'q') {
      printf("shame\n");
      return EXIT_SUCCESS;
    }
    printf("7");
    if (c == 'w' || c == 'b' || c == 'e') {
      int x, y;
      scanf("%d %d", &x, &y);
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
    printf("8");
  }

  game_print(g);
  game_delete(g);
  printf("congratulations\n");
  return EXIT_SUCCESS;
}
