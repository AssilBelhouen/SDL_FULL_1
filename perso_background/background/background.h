#ifndef Background_H
#define Background_H
#include <stdlib.h>
#include <stdio.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_rotozoom.h>


#ifndef SCREEN_W
#define SCREEN_W 1080
#endif
#ifndef SCREEN_H
#define SCREEN_H 720
#endif
#define ROW_background 20
typedef struct background
{
	SDL_Surface *background,
				*calque;
	SDL_Rect camera,
			 animation;
	Uint32 animation_time;
	Mix_Music *son;
	Mix_Chunk*saut_son;
}background;
#include "../player/person.h"
#define multijoueur 1

void init_bg(background*,SDL_Surface*);
void afficher_bg(background,SDL_Surface*);
void liberer_bg(background*);
void scrolling_background(background*,SDL_Surface*screen,int direction,int x,int y);
void animer_background(background*backg);

#endif