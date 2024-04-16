#ifndef PERSON_H
#define PERSON_H
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#define LIGNE_PERSO 5
#define COLLUM_PERSO 10

#define RESTER 10
#define COURRIR 40
#define SAUT 46
#define CHUTE 50

#define VITESSE_SAUT 0.5

typedef struct acceleration
{
    double accx,accy;
}acceleration;
typedef struct vitesse
{
    double Vx,Vy;
}vitesse;

typedef struct Personne
{
    SDL_Surface*vies_img,*vies_img_vide;
    SDL_Surface*direction_img;
    SDL_Surface*gauche,*droite;
    SDL_Rect position,
             position_bar;

    int button[5];
    acceleration acceleration;
    vitesse vitesse;
    int arreter,direction;
    int vies,max_vie,score;
    Uint32 temp_animation;
    int numero_animation;
}Personne;

void init_Person(Personne*P,SDL_Rect);

void afficher_Personne(Personne*P,SDL_Surface*window);
void controller_Personne(Personne*,SDL_Event);
void movePerso (Personne*,Uint32 dt);
void vitesse_perso(Personne*,Uint32 dt);
void saut_Personnage (Personne*P, Uint32 dt);
void animation(Personne*P);
void liberepersonne(Personne*P);


#endif