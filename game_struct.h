#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "queue.h"

struct game_s {   // structure du jeu.
  square* tab;    // tableau contenant le jeu.
  uint width;     // largeur du jeu.
  uint height;    // hauteur du jeu.
  bool wrapping;  // pas la meme lettre 3fois de suite.
  bool unique;    // pas de doublons de lignes, ni de doublons de colonnes.
  queue* file_joue;
  queue* file_supp;
};

struct move{
  uint indicei;
  uint indicej;
  square s_before;
  square s_after;

};

typedef struct move move;

#endif  // __GAME_STRUCT_H__
