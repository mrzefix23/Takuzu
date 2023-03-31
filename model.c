#include "model.h"

#include <SDL2/SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* **************************************************************** */

#define FONT "edo.ttf"
#define FONTSIZE 50
#define FONTSIZE2 30
#define BACKGROUND "background.jpg"
#define EMPTY "empty2.png"
#define IMMU_ONE "immu_one.png"
#define IMMU_ZERO "immu_zero.png"
#define ONE "one.jpg"
#define ZERO "zero.png"
#define GAMEOVER "gameover.png"
#define DEFAULT_SIZE 6

/* **************************************************************** */

struct Env_t {
  game g;
  SDL_Texture* background;
  SDL_Texture* immu_one;
  SDL_Texture* immu_zero;
  SDL_Texture* one;
  SDL_Texture* zero;
  SDL_Texture* empty;
  SDL_Texture* gameover;
  SDL_Texture* title;
  SDL_Texture* text;
};

/* **************************************************************** */

/* initializes the game and loads the textures used in the game. */

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  Env* env = malloc(sizeof(struct Env_t));
  if (!env) {
    ERROR("Memory allocation error");
  }
  /* create default game if no file is provided */
  if (argc < 2) {
    env->g = game_default();
  } else {
    /* load game from file */
    env->g = game_load(argv[1]);
  }
  PRINT("Make a move by clicking on a square.\n");
  PRINT("Press ESC to quit. Enjoy the game!\n");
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

  /* init gameover texture from PNG image */
  env->gameover = IMG_LoadTexture(ren, GAMEOVER);
  if (!env->gameover) ERROR("IMG_LoadTexture Error: %s\n", GAMEOVER);

  /* init text texture using Toriko font */
  SDL_Color color = {41, 128, 185, 255};
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  TTF_Font* font2 = TTF_OpenFont(FONT, FONTSIZE2);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);
  SDL_Surface* surf = TTF_RenderText_Blended(font, "TAKUZU", color);  // blended rendering for ultra nice text
  env->title = SDL_CreateTextureFromSurface(ren, surf);
  surf = TTF_RenderText_Blended(font2, "Press h for help", color);
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

  return env;
}
/* **************************************************************** */

/* renders the game on the screen */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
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
  rect.y = h * 9 / 10 - rect.h / 2;
  SDL_RenderCopy(ren, env->text, NULL, &rect);

  /* calculate game grid dimensions*/
  game_grid.x = w / 4;
  game_grid.y = w / 4;
  game_grid.w = w / 2;
  game_grid.h = h / 2;

  /* calculate square dimensions*/
  square.w = game_grid.w / game_nb_cols(g);
  square.h = game_grid.h / game_nb_rows(g);

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      square.x = game_grid.x + j * square.w;
      square.y = game_grid.y + i * square.h;
      /* render the square in order to display them according to the box that is found at position i and j */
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
      /* if there is an error when the user plays a move, we display the wrong squares by coloring them */
      if (game_has_error(g, i, j) != 0) {
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 200);
        /* Draw the rectangle filled with the background color */
        SDL_RenderFillRect(ren, &square);
      }
    }
  }
  if (game_is_over(g)) {
    /* render the image */
    SDL_Rect victory;
    SDL_QueryTexture(env->gameover, NULL, NULL, &victory.w, &victory.h);
    victory.x = game_grid.x + game_grid.w / 2 - victory.w / 2;
    victory.y = game_grid.y + game_grid.h / 2 - victory.h / 2;
    SDL_RenderCopy(ren, env->gameover, NULL, &victory);
  }
  /* present the renderer */
  SDL_RenderPresent(ren);
}

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  int w, h;
  SDL_GetWindowSize(win, &w, &h); /* get current window size */
  game g = env->g;
  SDL_Rect game_grid;
  game_grid.x = w / 4;
  game_grid.y = w / 4;
  game_grid.w = w / 2;
  game_grid.h = h / 2;

  /* calculate square dimensions*/
  int square_w = game_grid.w / game_nb_cols(g);
  int square_h = game_grid.h / game_nb_rows(g);

  switch (e->type) {
    /* handle mouse events */
    case SDL_MOUSEBUTTONDOWN: {
      int x, y;
      SDL_GetMouseState(&x, &y);
      uint row = (y - game_grid.y) / square_h;
      uint col = (x - game_grid.x) / square_w;

      /* play a move according to the square that is found at position row and col */
      if (row < game_nb_rows(env->g) && col < game_nb_cols(env->g) && x >= game_grid.x && y >= game_grid.y) {
        if (game_get_square(env->g, row, col) == S_EMPTY) {
          game_play_move(env->g, row, col, S_ONE);
        } else if (game_get_square(env->g, row, col) == S_ONE) {
          game_play_move(env->g, row, col, S_ZERO);
        } else if (game_get_square(env->g, row, col) == S_ZERO) {
          game_play_move(env->g, row, col, S_EMPTY);
        }
      }
      break;
    }
    case SDL_QUIT: {
      return true;
    }
    /* handle keyboard events */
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
          if (!game_solve(env->g)) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Takuzu", "The game has no solutions!", win);

            break;
          }
          break;

        case SDLK_k:
          game_save(env->g, "takuzu_save.txt");
          break;
        case SDLK_h:
          SDL_ShowSimpleMessageBox(
              SDL_MESSAGEBOX_INFORMATION, "Help",
              "Keyboard shortcuts: \n - 'r' Restarts the game \n - 's' Solves the game \n - 'u' Undoes the last move "
              "\n - 'e' Redoes the last move \n - 'k' Saves the game in a text file \n \n Rules: \n - Fill the boxes "
              "with 0 which corresponds to an orange in the game case or 1 which corresponds to a blue case.\n - Each "
              "row or column must not have more than two 0s or two 1s in a row.\n - The number of 0s and 1s must be "
              "equal on the same row and the same column.\n - Finally, no row or column can be identical.\n \n         "
              "                                Happy "
              "thinking and have fun!",
              win);

          break;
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

/* clean up and free any memory allocated before */

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->immu_one);
  SDL_DestroyTexture(env->immu_zero);
  SDL_DestroyTexture(env->one);
  SDL_DestroyTexture(env->zero);
  SDL_DestroyTexture(env->gameover);
  SDL_DestroyTexture(env->title);
  SDL_DestroyTexture(env->text);

  free(env);
}

/* **************************************************************** */
