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
background background;
mini_map mini_map;
Personne personne;
SDL_Rect position={100,400};  
init_Person(&personne,position);


    init_bg(&background,fenetre);
	Mix_PlayMusic(background.son,1);
initminimap(&mini_map,personne,background,fenetre);

                    
            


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
                    
    }

    duree_loop=(1000/TARGET_FPS);
    vitesse_perso(&personne,duree_loop);


    if(
         ( personne.direction==1 && personne.position.x<fenetre->w/4 ) ||
        ( fenetre->w - background.camera.x - background.calque->w == 0 )  && personne.direction==1 ||
         (personne.direction==-1 && personne.position.x>fenetre->w*3/4) ||
         background.camera.x ==0 && personne.direction==-1
        )
        {
            if(  personne.position.x+personne.position.w <= fenetre->w  && personne.direction==1 ||
                (personne.position.x>fenetre->w*3/4 && personne.direction==-1) ||
                background.camera.x==0 &&personne.direction==-1
            )
                movePerso (&personne,duree_loop);
        }
        else{
            scrolling_background(&background,
                            fenetre,
                            personne.direction,                   
                            personne.vitesse.Vx* duree_loop,
                            personne.vitesse.Vy
            );
        }
    int collistion=collisionPP(personne,background,1);      //Gravity
    if(collistion==0 && personne.vitesse.Vy==0){            //ken mafamech collision fi se9ih(mafama chay ta7t se9ih)
                            personne.acceleration.accy=0.0004;        //bich najmou na3mlou fonction parabolique
                            
                            personne.vitesse.Vy=0.007;
    }else if(collistion==1 && personne.vitesse.Vy>0){               //famma 7eja fi se9ih (9e3a)+ charactere taye7
                            personne.acceleration.accy=0;        //bich najmou na3mlou fonction parabolique
                            personne.vitesse.Vy=0;
    }
    if(collisionPP(personne,background,0)){                 //famma obstacle fi 9odem il charactere(tous depand lil direction ili yoghzrelha)
        personne.acceleration.accx=0;
        personne.vitesse.Vx=0;
    }

        
    saut_Personnage(&personne,duree_loop);




    animation(&personne);
    animer_background(&background);
    afficher_bg(background,fenetre);
    afficher_Personne(&personne,fenetre);
    animerMinimap(&mini_map,personne,background,fenetre);
    afficherminimap(&mini_map,fenetre);
    afficher_timer(&mini_map,SDL_GetTicks()-mini_map.timer.timer,fenetre);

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
liberer_mini(&mini_map);
TTF_Quit();
Mix_CloseAudio();
SDL_Quit();
printf("\nsucess\n");
return 0;}