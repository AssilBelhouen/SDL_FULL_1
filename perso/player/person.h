#ifndef PERSON_H
#define PERSON_H
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#define LIGNE_PERSO 5       //nombre de ligne fil spritesheet
#define COLLUM_PERSO 10     //nombre de cologne fil spritesheet

#define RESTER 10           // 1 hatta 10 image mta3 animation RESTER
#define COURRIR 40          // mil 11 hatta 40 image mta3 animation COURRIR
#define SAUT 46             // mil 41 hatta 46 ..
#define CHUTE 50            // mil 47 hatta 50 ...

#define VITESSE_SAUT 0.5    //vitesse initiale mta3 saut(douba maynagez)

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
    SDL_Surface*vies_img,
                *vies_img_vide;
    SDL_Surface*direction_img;      //hethi feha n7out feha il spritesheet ili bich nappliqui 3leha il animation
    SDL_Surface*gauche,     //m9abel lil lissar
                *droite;    //m9abbel lil lemir
    SDL_Rect position,      //position mta3 il charactere
             position_bar;  //position mta3 il bare mta3 health fil ecran


    acceleration acceleration;
    vitesse vitesse;
    int arreter,            //il variable hetha sta3maltou bich najem na3mel deceleration
        direction;          // il charactere lwin m9abel
    int vies,               //nombre de vie
        max_vie,    
        score; 
    Uint32 temp_animation;  //hetha chrono bich nesta3mlou fil animation
    int numero_animation;   //hethi numero mta3 il image ili animation feha
                            // par rapport lil spritesheet
}Personne;

void init_Person(Personne*P,SDL_Rect);

void afficher_Personne(Personne*P,SDL_Surface*window);
void controller_Personne(Personne*,SDL_Event);      
void movePerso (Personne*,Uint32 dt);
void saut_Personnage (Personne*P, Uint32 dt);
void animation(Personne*P);
void liberepersonne(Personne*P);

#endif