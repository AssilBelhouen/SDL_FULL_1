#ifndef tik_tak_h
#define tik_tak_h

#include <stdio.h>
#include <stdlib.h>
#include <SDL/SDL.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_rotozoom.h>
#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 600
#define SPACE_X 200 //distance mabin il colone wil colone
#define SPACE_Y 200 //kifkif
#define SIZE 3     // 3*3
#define MAX_DEPTH 4 //predection 4 moves il 9odem
typedef struct mini_game{
int game_board[SIZE][SIZE];
TTF_Font*font,  //font mta3 il X/O
        *result_font;
SDL_Surface*x_img,  //taswiret il X
            *o_img, //taswiret il O
            *background,  // spritesheet mta3 il background
            *background_bars, //taswira mta3 il cadre (check il image)
            *result;            //resultat
SDL_Rect pos_screen,            //position fil mta3 il tic tac toe fil ecran
         pos_result;            //position mta3 affchage mta3 resultat fil ecran
SDL_Color color_result; 
int number_animation_background;    //numero mta3 il taswira fil spritesheet
Uint32 timer_animation;         //chrono mta3 il animation bich tetbadel
int turn;                       //chkoun yal3eb (ya  1 ya -1)
int game,                       //boucle mta3 il jeu
    game_over;                  //jeu ken wfet walla le
Uint32 animation;               //chrono mta3 il animation mta3 il resultat
int start_animation;            //ken animation mta3 il resultat bdet walla le
float Zoom;                     
int score;                      // tache blanche
int try;
}mini_game;

void init_mini_game(mini_game*game); //initialisation

int tik_tak(SDL_Surface*screen);        //il jeu

void draw_board(mini_game game,SDL_Surface*screen); //afficherTic
void animation(mini_game*game); //animation
void show_result(mini_game*game,char*result,SDL_Surface*screen);  //resultat
void handle_player_input(int x, int y,mini_game*game);  //verifi il input mta3 il joueur
int evaluate_game_state(mini_game game);                //evaluate teb3a il minmax
int minmax(int depth,int player,mini_game*game);            //minmax
int ai_make_move(mini_game*game);
int check_win(mini_game game);      //atilganer
int check_game_over(mini_game game); //game wfat walla le  
#endif