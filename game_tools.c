#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_private.h"
#include "game_struct.h"

game game_load(char* filename)
{
  FILE* fp;
  fp = fopen("filename", "r");  // ouvrir un fichier en mode lecture (r)
  int nb_rows, nb_cols, wrapping, unique;
  char c;
  square* tab[] = malloc(sizeof(square));
  fscanf(fp, "%d %d %d %d", &nb_rows, &nb_cols, &wrapping, &unique);
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; i < nb_cols; j++) {
      fscanf(fp, "%c", &c);
      tab[i * nb_rows + j] = _str2square(c);  // fonction qui convertit un char en etat de square
    }
  }
  game g = game_new_ext(nb_rows, nb_cols, tab, wrapping, unique);
}

void game_save(cgame g, char* filename)
{
  FILE* fp;
  fp = fopen("filename", "w");

  fprintf(fp, "%d %d %d %d\n", g->nb_rows, g->nb_cols, g->wrapping, g->unique);
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; i < nb_cols; j++) {
      // printf de ces donnés 1er ligne fichier (forme int)

      // boucle for parcourir etat case tout jeu
      // et print en ascii dans fichier
      return;
    }
  }
}