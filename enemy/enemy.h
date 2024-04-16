#ifndef enemy_H_INCLUDED
#define enemy_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL/SDL.h>

#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>

typedef struct
{
    SDL_Surface *image[4][6];       //spritesheet
 int ligne,colonne;                 //ligne+colonne mta3 spritesheet
 SDL_Rect position;                 //position mta3 enemy
 SDL_Rect position_initial;         //position ili tesna3 beha
 int Distance_Max;                  //distance maximal ili inajem yemcheha
 int hit;                           //attaque
 int direction;                     //direction mta3 il charactere
 Mix_Chunk *sword;                  //son bref
 Uint32 animation,                  //animation mta3 enemy
        attack;                     //temps d attend mabin il attack wil attack
}Enemy;
#include "backg.h"
void InitEnemy(Enemy *E,background*bg,SDL_Rect position,int Max_Distance);
void AfficherEnemy(Enemy E,SDL_Surface *screen,int x,int y);
void AnimerEnemy(Enemy *E);
void deplacer(Enemy*E,Personne p,background bg);
void attackE(Enemy*E,Personne*p,int collision);
int collisionBB(Enemy E,Personne p,background bg);
int collisionTri( Enemy e,  SDL_Rect pose);
void liberation_enemy(Enemy *E);
#endif

