#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"

game game_load(char* filename)
{
  FILE* fp;
  fp = fopen("filename", "r");  // ouvrir un fichier en mode lecture (r)
  assert(fp);
  uint nb_rows, nb_cols, wrapping, unique;
  fscanf(fp, "%d %d %d %d", &nb_rows, &nb_cols, &wrapping, &unique);
  char buffer[nb_cols];
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping, unique);
  for (int i = 0; i < nb_rows; i++) {
    fscanf(fp, "%[^\n]", buffer);
    for (int j = 0; j <= nb_cols; j++) {
      char c = buffer[j];
      game_set_square(g, i, j, _str2square(c));  // fonction qui convertit un char en etat de square
    }
    fgetc(stdin);
  }
  return g;
}

void game_save(cgame g, char* filename)
{
  FILE* fp;
  fp = fopen("filename", "w");

  fprintf(fp, "%d %d %d %d \n", g->nb_rows, g->nb_cols, g->wrapping,
          g->unique);  // printf de ces donnés 1er ligne fichier (forme int)
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {  // boucle for parcourir etat case tout jeu
      square s = game_get_square(g, i, j);
      char c = _square2str(s);
      fprintf(fp, "%c", c);
    }
    fprintf(fp, " \n");
  }
}