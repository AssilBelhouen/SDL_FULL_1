#include "game.h"

int main(){                         
    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO);
    SDL_Surface*window=SDL_SetVideoMode(SCREEN_W,SCREEN_H,32,SDL_HWSURFACE);
    TTF_Init();
    return game(window);
}
int game(SDL_Surface*window){               
SDL_WM_SetCaption("Game",NULL);

Uint32  start_loop,                                 
        duree_loop=0,                                  
        FPS=1000/TARGET_FPS;                             
int Game_loop=1;
SDL_Event event;
background background;
Personne personne;
init_bg(&background,window);
SDL_Rect position={200,400};                        
init_Person(&personne,position);              
SDL_Rect position_absolute={
    personne.position.x+background.camera.x,
    personne.position.y+background.camera.y
};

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
printf("ttt%dttt", personne.position.w);
            if(  (personne.position.x + personne.position.w< window->w  &&
                         personne.direction==1 )||
                         (personne.position.x>=0 &&personne.direction==-1)
                        )
                movePerso (&personne,duree_loop);
    saut_Personnage(&personne,duree_loop);       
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
    //*/
    //*
        printf("animation p img: %d\n",personne.numero_animation);
    //*/
    animation(&personne);
    afficher_bg(background,window);
    afficher_Personne(&personne,window);
    


	SDL_Flip(window);
    duree_loop=SDL_GetTicks()-start_loop;
	if(FPS<duree_loop)                                                 //ken il code ili fi woust il while th9il maya3mel chay
        printf("slow\n");
	else{                                                              //ken il code 5fif barcha ya3malou delay bich il na5eltou lil FPS ili 7achitna bih 
	    SDL_Delay(FPS-duree_loop);                                    
	}
}

SDL_FreeSurface(window);
liberer_bg(&background);
liberepersonne(&personne);
TTF_Quit();
SDL_Quit();
printf("\nsucess\n");
return 0;}