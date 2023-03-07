#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.c"
#include "game_private.h"
#include "game_tools.h"

int main(int argc, char* argv[])
{
  if (argc < 3) {
    return EXIT_FAILURE;
  }
  game input = game_load(argv[2]);
  char* output;
  if (argc == 4) {
    
    output = argv[3];
  }
  if (strcmp(argv[1], "-s") == 0) {
    bool solve = game_solve(input);
    if (!solve) {
      return EXIT_FAILURE;
    } else {
      if (argc == 3) {
        game_print_solutions(input);
      } else if (argc == 4) {
        game_save(input, output);
      }
    }

  } else if (strcmp(argv[1], "-c") == 0) {
    uint nb_solutions = game_nb_solutions(input);

    if (argc == 3) {
      printf("\nnb_solutions = %u\n", nb_solutions);
    } else if (argc == 4) {
      FILE* fp;
      fp = fopen(output, "w");
      fprintf(fp, "%u\n", nb_solutions);
      fclose(fp);
    }
  }
}