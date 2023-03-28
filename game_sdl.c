#include <SDL2/SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "model.h"
#include "game.h"
#include "game_tools.h"
#include "game_ext.h"
#include "game_aux.h"

/* **************************************************************** */

#define FONT "arial.ttf"
#define FONTSIZE 36
#define BACKGROUND "background.png"
#define EMPTY "empty.png"
#define IMMU_ONE "immu_one.png"
#define IMMU_ZERO "immu_zero.png"
#define ONE "one.png"
#define ZERO "zero.png"
#define DEFAULT_SIZE 6

/* **************************************************************** */

/* PUT YOUR VARIABLES HERE */
struct Env_t {
  game g;
  SDL_Texture* background;
  SDL_Texture* immu_one;
  SDL_Texture* immu_zero;
  SDL_Texture* one;
  SDL_Texture* empty;
};

/* **************************************************************** */

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]) {
  Env* env = malloc(sizeof(struct Env_t));
  assert(env);
/* create default game if no file is provided */
  if (argc < 2) {
    env->g = game_default();
  } else {
    /* load game from file */
    env->g = game_load(argv[1]);
  }
  PRINT("make a move by clicking on a square.\n");
  PRINT("Press ESC to quit. Enjoy Takuzu!\n");
  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init background texture from PNG image */
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture Error: %s\n", BACKGROUND);

  /* init immu_zero texture from PNG image */
  env->immu_zero = IMG_LoadTexture(ren, IMMU_ZERO);
  if (!env->immu_zero) ERROR("IMG_LoadTexture Error: %s\n", IMMU_ZERO);

  /* init immu_one texture from PNG image */
  env->immu_one = IMG_LoadTexture(ren, IMMU_ONE);
  if (!env->immu_one) ERROR("IMG_LoadTexture Error: %s\n", IMMU_ONE);

  /* init empty texture from PNG image */
   env->empty = IMG_LoadTexture(ren, EMPTY);
   if (!env->empty) ERROR("IMG_LoadTexture Error: %s\n", EMPTY);

   /* init one texture from PNG image */
   env->one = IMG_LoadTexture(ren, ONE);
   if (!env->one) ERROR("IMG_LoadTexture Error: %s\n", ONE);

   /* init zero texture from PNG image */
   env->zero = IMG_LoadTexture(ren, ZERO);
   if (!env->zero) ERROR("IMG_LoadTexture Error: %s\n", ZERO);


  return env;

}

/* **************************************************************** */

int getGridSize(int w, int h, SDL_Rect *grid){
  SDL_Rect square;
  square->x = game_grid->x;
  square->y = game_grid->y;
  square->w = game_grid->w / game_nb_cols(g);
  square->h = game_grid->h / game_nb_rows(g);

}

/* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
void render(SDL_Window* win, SDL_Renderer* ren, Env* env){
  game g = game_default();
  SDL_Rect game_grid;
  SDL_Rect square;

/* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL); /* stretch it */

 for(uint i = 0; i < game_nb_rows(g);i++){
 for (uint j = 0; j < game_nb_cols(g); j++) {
    switch (game_get_square(g, i, j)) {
        case S_IMMUTABLE_ONE:
            SDL_RenderCopy(ren, env->immu_one, NULL, &square);
            break;
        case S_IMMUTABLE_ZERO:
            SDL_RenderCopy(ren, env->immu_zero NULL, &square);
            break;
        case S_ONE:
            SDL_RenderCopy(ren, env->one, NULL, &square);
            break;
        case S_ZERO:
            SDL_RenderCopy(ren, env->zero, NULL, &square);
            break;
        default:
            SDL_RenderCopy(ren, env->empty, NULL, &square);
            break;
    }
    square.x += square.w;
  }
}
square.y += square.h;

}

/* PUT YOUR CODE HERE TO PROCESS EVENTS */
bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* generic events */
  if (e->type == SDL_QUIT) {
    return true;
  }
  if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_r:
        game_restart(env->g);
        break;
      case SDLK_u:
        game_undo(env->g);
        break;
      case SDLK_e:
        game_redo(env->g);
        break;
      case SDLK_s:
        game_solve(env->g);
        break;
      case SDLK_ESCAPE:
        return true;
        break;
    }
  }

  return false; /* don't quit */
}


/* **************************************************************** */

/* PUT YOUR CODE HERE TO CLEAN MEMORY */
void clean(SDL_Window* win, SDL_Renderer* ren, Env* env) {
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->immu_one);
  SDL_DestroyTexture(env->immu_zero);
 
  free(env);
}

/* **************************************************************** */

