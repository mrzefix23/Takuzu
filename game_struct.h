#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__


#include "game.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"


struct game_s {  // structure du jeu
  square* tab;   // tableau contenant le jeu
  uint width;     // taille du jeu
  uint height;     // taille du jeu
  bool wrapping;
  bool unique;
};


#endif  // __GAME_STRUCT_H__
