#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_private.h"
#include "game_aux.h"
#include "game_ext.c"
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

    if (!game_solve(input)) {
      return EXIT_FAILURE;
    } else {
      game solution = game_genSolutions(0, false, g, solution, &nb_solutions);
      game_save(solution, output);
    }

  } else if (strcmp(argv[1], "-c") == 0) {
    uint nb_solutions = game_nb_solutions(input);
    FILE* fp;
    fp = fopen(output, "w");
    fprintf(fp, "%u\n", nb_solutions);
    fclose(fp);
  }
}