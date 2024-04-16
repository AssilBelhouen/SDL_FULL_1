#ifndef Enigme_H
#define Enigme_H

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>

#define SCREEN_W 1280
#define SCREEN_H 720
#ifndef TARGET_FPS
#define TARGET_FPS 30
#endif

typedef struct text
{
    char text[255];     //contenu mta3 question/reponse
    SDL_Surface*img;    //image :ba3d mta3 text ba3d ma walet image
    SDL_Rect position;  //position mta3 affichage
}text;   
/*
                structure dedie lil contenu (mta3 question wil les reponses)
                les deux constants hethoum mta3 animations ili 
                entourage mta3 les reponses
*/
//hethoum mta3 sprite mta3 animation mta3 il cadre
#define COLLUM_CADRE 9;                   //<!-- badalhoum ken bich tbadel il spritesheet
#define ROW_CADRE 8;                      //<!-- badalhoum
                                    //<!--COLLUM = 9 => 9 tsawer les9in b3athhoum
                                    //<!--ROW =8 => 8 tsawer ta7et b3athhoum
typedef struct{
    SDL_Surface*background;     
    SDL_Rect background_position,   //position mta3 il background fil ecran
            background_animation;   //position mta3 il animation fil spritesheet
    Uint32 timer_background;        //chrono mta3 animation mta3 il backgorund
    Mix_Music*music;
    SDL_Surface*sprite_cadre;         //hethi feha sprite sheet mta3 animation mta3 il cadre
    SDL_Rect animation_cadre;                 //hethi bich t3awini bich ne5ou parti mil spritesheet
    Uint32 animation_time_cadre;              //hethi bich nesta3mlouha lil rapidite mta3 il animation
    text question,
         reponse[3];
    SDL_Rect mouse;                     //cordonnes mta3 il souris           
    TTF_Font *font_question,
             *font_reponse;
    SDL_Color color_reponse,
              color_question;
    SDL_Surface*img_fail,
               *img_win;
    int*historique,                 //<-- tableau dynamique fih les reponses deja repondu
        taille_historique;             //hethi bich tkoun tableau dynamique feha les questions ili deja jawebet 3lihoum(tache blanche)
    int difficulte;
    int reponse_joueur,                //reponse mta3 il utilisateur
        indice_question,         // indice question fil fichier (awel sou2el or theni, or ...)
        solution,         // indice mta3 reponse correct mta3 il question hethaka
        questions;              //hethi just nombre des questions 
    int enigme;             //mta3 il boucle 
    Uint32 chrono;               // chronometre
    int duree_question,         //il wa9et ili lezem joueur yjewib fih
        duree_reponse;          //hetha wa9tech  jaweb
    Uint32 autre_question;      //hethi chrono bich yattendi il question ili ba3do
    int temps_attendre;         //hethi temps mta3 il attendre
}enigme;





int Enigme(SDL_Surface*window);
int init_Enigme(enigme*enigme,SDL_Surface*window);
void afficher_Enigme(enigme*enigme,SDL_Surface*window);
void genererEnigme(enigme *enigme, char *nomfichier);
int question_repondu(int*tab,int taille,int index_question);
void TextWrapper(SDL_Surface *screen, TTF_Font *font, const char *text, SDL_Color textColor, int wrapWidth, int posX, int posY);
void animation(enigme*enigme);
void afficher_timer(enigme e,SDL_Surface*screen);
int validator(enigme e);

void show_decision(enigme e,SDL_Surface*screen);
void autre_question(enigme*e,char*nomfichier);
int*ajouter_question(int*tab,int*taille,int indice_question);
void show_historique(int*tab,int size);
void liberer_enigme(enigme*);
#endif