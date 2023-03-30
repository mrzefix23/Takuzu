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
#define FONT2 "Toriko.ttf"
#define FONTSIZE 86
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
  SDL_Texture* zero;
  SDL_Texture* empty;
  SDL_Texture* title;
  SDL_Texture* text;
};

/* **************************************************************** */

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]) {
  Env* env = malloc(sizeof(struct Env_t));
  if(!env){
    ERROR("Memory allocation error");
  }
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

  /* init text texture using Arial font */
  SDL_Color color = {0, 0, 255, 255}; // blue color in RGBA
  TTF_Font* font = TTF_OpenFont(FONT2, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT2);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);                                   // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface* surf = TTF_RenderText_Blended(font, "TAKUZU", color);  // blended rendering for ultra nice text
  env->title = SDL_CreateTextureFromSurface(ren, surf);
  surf = TTF_RenderText_Blended(font, "Press h for help", color);
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);


  return env;

}

/* **************************************************************** */
/*
int getGridSize(int w, int h, SDL_Rect *grid){
  SDL_Rect square;
  square->x = game_grid->x;
  square->y = game_grid->y;
  square->w = game_grid->w / game_nb_cols(g);
  square->h = game_grid->h / game_nb_rows(g);
  

}
*/

/* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
void render(SDL_Window* win, SDL_Renderer* ren, Env* env){
  game g = env->g;
  SDL_Rect game_grid;
  SDL_Rect square;
  SDL_Rect rect;

/* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL); /* stretch it */

  /* render title texture */
  SDL_QueryTexture(env->title, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h / 10 - rect.h / 2;
  SDL_RenderCopy(ren, env->title, NULL, &rect);

  /* render text texture */
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h*9 / 10 - rect.h / 2;
  SDL_RenderCopy(ren, env->text, NULL, &rect);

  /* calculate game grid dimensions*/
  game_grid.x = w/4;
  game_grid.y = w/4;
  game_grid.w = w/2;
  game_grid.h = h/2;

  /* calculate square dimensions*/
  square.w = game_grid.w / game_nb_cols(g);
  square.h = game_grid.h / game_nb_rows(g);

 for(uint i = 0; i < game_nb_rows(g);i++){
 for (uint j = 0; j < game_nb_cols(g); j++) {

  square.x = game_grid.x + j * square.w;
  square.y = game_grid.y + i * square.h;

    switch (game_get_square(g, i, j)) {
        case S_IMMUTABLE_ONE:
            SDL_RenderCopy(ren, env->immu_one, NULL, &square);
            break;
        case S_IMMUTABLE_ZERO:
            SDL_RenderCopy(ren, env->immu_zero, NULL, &square);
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
  }
}

<<<<<<< HEAD
SDL_Rect help_rect = {w/4, h-80, w/2, 50}; // define the rectangle for the help message
=======
/*SDL_Rect help_rect = {0, h-80, w, 50}; // define the rectangle for the help message
>>>>>>> b92af94d8da0399accd2cda03701805782be9cee
TTF_Font* font = TTF_OpenFont(FONT2, 30); // load the font
if (!font) ERROR("TTF_OpenFont: %s\n", TTF_GetError());


   SDL_Surface* help_surface = TTF_RenderText_Blended(font, "Press h for help", (SDL_Color){0, 0,0, 255}); // create the surface with the help message

if (!help_surface) ERROR("TTF_RenderText_Blended: %s\n", TTF_GetError());

SDL_Texture* help_texture = SDL_CreateTextureFromSurface(ren, help_surface); // create the texture from the surface
if (!help_texture) ERROR("SDL_CreateTextureFromSurface: %s\n", SDL_GetError());

SDL_RenderCopy(ren, help_texture, NULL, &help_rect); // render the help message texture

SDL_FreeSurface(help_surface); // free the surface
SDL_DestroyTexture(help_texture); // destroy the texture
TTF_CloseFont(font); // close the font

SDL_RenderPresent(ren);
*/
}

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  game g = env->g;
  SDL_Rect game_grid;
  game_grid.x = w/4;
  game_grid.y = w/4;
  game_grid.w = w/2;
  game_grid.h = h/2;

  /* calculate square dimensions*/
  int square_w = game_grid.w / game_nb_cols(g);
  int square_h = game_grid.h / game_nb_rows(g);

  switch (e->type) {
    case SDL_MOUSEBUTTONDOWN: {
      int x,y;
      SDL_GetMouseState(&x,&y);

      uint row = (y-game_grid.y) / square_h;
      uint col = (x -game_grid.x)  / square_w;
      printf("row = %d col = %d\n",row,col);

      if (row < game_nb_rows(env->g) && col < game_nb_cols(env->g)) {
        if (game_get_square(env->g,row,col) == S_EMPTY) {
          game_play_move(env->g,row,col,S_ONE);
        } else if (game_get_square(env->g,row,col) == S_ONE) {
          game_play_move(env->g,row,col,S_ZERO);
        } else if (game_get_square(env->g,row,col) == S_ZERO) {
          game_play_move(env->g,row,col,S_EMPTY);
        }
      }
      break;
    }
    case SDL_QUIT: {
      return true;
    }
    case SDL_KEYDOWN: {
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
        case SDLK_h: {
  // Créer la nouvelle fenêtre
  SDL_Window* new_win = SDL_CreateWindow("help", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN);
  SDL_Renderer* new_ren = SDL_CreateRenderer(new_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  // Charger une police TTF pour le texte
  TTF_Font* font = TTF_OpenFont(FONT, 24);
  if (!font) {
    printf("Erreur lors du chargement de la police : %s\n", TTF_GetError());
    break;
  }

  // Créer une texture avec le texte des raccourcis clavier
  SDL_Surface* text_surface = TTF_RenderText_Solid(font, "Raccourcis clavier :\n r: restart the game", (SDL_Color){255, 255, 255});
  if (!text_surface) {
    printf("Erreur lors de la création de la surface de texte : %s\n", SDL_GetError());
    TTF_CloseFont(font);
    break;
  }
  SDL_Texture* text_texture = SDL_CreateTextureFromSurface(new_ren, text_surface);
  if (!text_texture) {
    printf("Erreur lors de la création de la texture de texte : %s\n", SDL_GetError());
    SDL_FreeSurface(text_surface);
    TTF_CloseFont(font);
    break;
  }

  // Libérer la surface de texte et la police
  SDL_FreeSurface(text_surface);
  TTF_CloseFont(font);

  // Obtenir les dimensions de la texture de texte
  int text_w, text_h;
  SDL_QueryTexture(text_texture, NULL, NULL, &text_w, &text_h);

  // Afficher la texture de texte dans la nouvelle fenêtre
  SDL_Rect text_rect = {20, 20, text_w, text_h};
  SDL_RenderCopy(new_ren, text_texture, NULL, &text_rect);

  // Afficher la nouvelle fenêtre
  SDL_RenderPresent(new_ren);
  break;
}
        case SDLK_ESCAPE:
          return true;
          break;
      }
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
  SDL_DestroyTexture(env->one);
  SDL_DestroyTexture(env->zero);
 
  free(env);
}

/* **************************************************************** */

