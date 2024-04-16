#include "game.h"

int main(){                         
    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO);
    SDL_Surface*window=SDL_SetVideoMode(SCREEN_W,SCREEN_H,32,SDL_HWSURFACE);
    TTF_Init();
    if(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,MIX_DEFAULT_CHANNELS,1024)==-1)
            printf("AUDIO %s\n",Mix_GetError());
    return game(window);
}
int game(SDL_Surface*fenetre){               
SDL_WM_SetCaption("Game",NULL);

Uint32  start_loop,                                 
        duree_loop=0,                                  
        FPS=1000/TARGET_FPS;                             
int Game_loop=1;
SDL_Event event;
background background,background_2;
SDL_Surface*partage_ecran;
Personne personne,personne_2;
SDL_Rect position={100,400};  
init_Person(&personne,position);
if(multijoueur){
    partage_ecran=SDL_CreateRGBSurface(0,fenetre->w/2,fenetre->h,32,0,0,0,0);
    init_bg(&background_2,partage_ecran);
    init_Person(&personne_2,position);
    personne.button[0]=SDLK_q;
    personne.button[1]=SDLK_d;
    personne.button[2]=SDLK_z;
    personne.button[3]=SDLK_RSHIFT;
    personne.button[4]=SDLK_RCTRL;
    init_bg(&background,partage_ecran);
}
else{
    partage_ecran=fenetre;
    init_bg(&background,fenetre);
}

	Mix_PlayMusic(background.son,1);


                      
            


while(Game_loop){                                       //boucle mta3 jeu
	start_loop=SDL_GetTicks();                          //il compteur yebda ye7seb

	while(SDL_PollEvent(&event)){
		switch(event.type)
		{
            case SDL_QUIT:Game_loop=0;break;
            case SDLK_ESCAPE:Game_loop=0;break;
	    }switch (event.key.keysym.sym)
            {
                case SDLK_ESCAPE:Game_loop=0;break;
            }
    controller_Personne(&personne,event);
    if(multijoueur)controller_Personne(&personne_2,event);                        
    }

    if(personne.vitesse.Vy==-VITESSE_SAUT)      //fil tanghiza  yebda il sout
         Mix_PlayChannel(-1, background.saut_son, 0); 

    duree_loop=(1000/TARGET_FPS);
    vitesse_perso(&personne,duree_loop);

    if(multijoueur){
        vitesse_perso(&personne_2,duree_loop);
    if(personne_2.vitesse.Vy==-VITESSE_SAUT)
         Mix_PlayChannel(-1, background_2.saut_son, 0); 
    }    

    if(
         ( personne.direction==1 && personne.position.x<partage_ecran->w/4 ) ||
        ( partage_ecran->w - background.camera.x - background.calque->w == 0 )  && personne.direction==1 ||
         (personne.direction==-1 && personne.position.x>partage_ecran->w*3/4) ||
         background.camera.x ==0 && personne.direction==-1
        )
        {
            if(  personne.position.x+personne.position.w <= partage_ecran->w  && personne.direction==1 ||
                (personne.position.x>partage_ecran->w*3/4 && personne.direction==-1) ||
                background.camera.x==0 &&personne.direction==-1
            )
                movePerso (&personne,duree_loop);
        }
        else{
            scrolling_background(&background,
                            partage_ecran,
                            personne.direction,                   
                            personne.vitesse.Vx* duree_loop,
                            personne.vitesse.Vy
            );
        }
    
    if(multijoueur){
            if(
         ( personne_2.direction==1 && personne_2.position.x<partage_ecran->w/4 ) ||
        ( partage_ecran->w - background_2.camera.x - background_2.calque->w == 0 )  && personne_2.direction==1 ||
         (personne_2.direction==-1 && personne_2.position.x>partage_ecran->w*3/4) ||
         background_2.camera.x ==0 && personne_2.direction==-1
        )
        {
            if(  personne_2.position.x+personne_2.position.w <= partage_ecran->w  && personne_2.direction==1 ||
                (personne_2.position.x>partage_ecran->w*3/4 && personne_2.direction==-1) ||
                background_2.camera.x==0 && personne_2.direction==-1
            )
                movePerso (&personne_2,duree_loop);
        }
        else{
            scrolling_background(&background_2,
                            partage_ecran,
                            personne_2.direction,                   
                            personne_2.vitesse.Vx* duree_loop,
                            personne_2.vitesse.Vy
            );
        }
    }
        
    saut_Personnage(&personne,duree_loop);       
    if(multijoueur)
        saut_Personnage(&personne_2,duree_loop);
   //*

    //*
    printf("character: ax=%.5f Vx=%.2f x=%d | ay=%.5f Vy=%.2f y=%d | dir=%d stop=%d \n",
                                            personne.acceleration.accx,
                                            personne.vitesse.Vx,
                                            personne.position.x,
                                            personne.acceleration.accy,                         //bich tra les stats mta3 il charactere
                                            personne.vitesse.Vy,
                                            personne.position.y,
                                            personne.direction,
                                            personne.arreter
                                            );
    printf("background : x=%d\t width: %d \n\n",background.camera.x,
                                        background.calque->w
    );
    //*/
    /*
        printf("animation p img: %d\n",personne.numero_animation);
    //*/
    animation(&personne);
    animer_background(&background);
    afficher_bg(background,fenetre);
    afficher_Personne(&personne,fenetre);
if(multijoueur){
    animation(&personne_2);
    animer_background(&background_2);
    afficher_bg(background_2,partage_ecran);
    afficher_Personne(&personne_2,partage_ecran);
    SDL_Rect pos_screen={fenetre->w/2,0};
    SDL_BlitSurface(partage_ecran,NULL,fenetre,&pos_screen);
}

    


	SDL_Flip(fenetre);
    duree_loop=SDL_GetTicks()-start_loop;
	if(FPS<duree_loop)                                                 //ken il code ili fi woust il while th9il maya3mel chay
        printf("slow\n");
	else{                                                              //ken il code 5fif barcha ya3malou delay bich il na5eltou lil FPS ili 7achitna bih 
	    SDL_Delay(FPS-duree_loop);                                    
	}
}

SDL_FreeSurface(fenetre);
liberer_bg(&background);
liberepersonne(&personne);
TTF_Quit();
Mix_CloseAudio();
SDL_Quit();
printf("\nsucess\n");
return 0;}