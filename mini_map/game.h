#ifndef game_H
#define game_H
#include <stdlib.h>
#include <stdio.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_rotozoom.h>
#include <SDL/SDL_ttf.h>

#ifndef SCREEN_W
#define SCREEN_W 1420
#endif
#ifndef SCREEN_H
#define SCREEN_H 720
#endif
#ifndef TARGET_FPS
#define TARGET_FPS 30
#endif


int game(SDL_Surface*fenetre);

#include "background/background.h"
#include "player/person.h"
#include "mini_map/mini_map.h"

#endif
