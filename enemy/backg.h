#ifndef BACKGROUND_H_INCLUDE
#define BACKGROUND_H_INCLUDE

#include <stdlib.h>
#include <stdio.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#define SCREEN_W 1320
#define SCREEN_H 720
#define nombre_anime 20


typedef struct
{
	SDL_Surface *img_background,*mask_background;
	SDL_Rect pos_background,anime;
	Uint32 temp;
	SDL_Rect camera;
	Mix_Music *son;

}background;

#include "perso.h"

void afficher_back(background b, SDL_Surface *ecran);
void initBack (background *b);
void afficheBack (background b,SDL_Surface *ecran);
void affichemask(background back,SDL_Surface*screen);
void scrolling (background *bac,int direction,SDL_Rect perso, SDL_Surface *screen);
void liberation_background(background*b);
void liberation(background*b,Personne*P);

#endif  
