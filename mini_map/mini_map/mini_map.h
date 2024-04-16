#ifndef mini_H
#define mini_H

#include <stdlib.h>
#include <stdio.h>

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_rotozoom.h>
#include<SDL/SDL_ttf.h>

typedef struct 
{                       
   SDL_Rect position;       //position mta3 il chrono
   TTF_Font *font;          //il font mt3 il chrono
   Uint32 timer;            //chrono
   SDL_Color color;         //color mta3 il font  
} time;

typedef struct
{
    SDL_Surface *background; 
    SDL_Surface *person;
    SDL_Surface*enigme[3];  //just Animation enigme
    Uint32 chrono_animation;
    int animation;
    SDL_Rect position_mini_map;
    SDL_Rect position_person;
    SDL_Rect animation_person;     
    SDL_Rect position_engime;       //position mta3 il enigme
    SDL_Rect camera;
    float RATIO;        //<-- ZOOM
    time timer;
} mini_map;

#include "../player/person.h"
#include "../background/background.h"

void initminimap(mini_map*,Personne,background,SDL_Surface*);
void afficherminimap(mini_map*mini,SDL_Surface*screen);
void afficher_timer(mini_map*mini,int temps,SDL_Surface*screen);
int collisionPP(Personne persone,background backg,int type);
void animerMinimap(mini_map*mini,Personne p,background backg,SDL_Surface*screen);
void liberer_mini(mini_map*mini);
#endif