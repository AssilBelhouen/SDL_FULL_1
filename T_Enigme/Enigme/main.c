#include "enigme.h"
int main(){
    SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO);
    SDL_Surface*window=SDL_SetVideoMode(SCREEN_W,SCREEN_H,32,SDL_HWSURFACE);
        if(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,MIX_DEFAULT_CHANNELS,1024)==-1)
            printf("AUDIO %s\n",Mix_GetError());
    TTF_Init();
    return Enigme(window);
}

int Enigme(SDL_Surface*window){
    SDL_WM_SetCaption("Game",NULL);
    Uint32  start_loop,
        duree_loop=0,                                  
        FPS=1000/TARGET_FPS;
    SDL_Event event;
    enigme enigme;
    init_Enigme(&enigme,window);
    genererEnigme(&enigme,"./Enigme/question2.txt");
    Mix_PlayMusic(enigme.music,1);

    while (enigme.enigme)
    {
        start_loop=SDL_GetTicks();
        while(SDL_PollEvent(&event)){
		    switch(event.type)
            {
                case SDL_QUIT:enigme.enigme=0;break;
                case SDLK_ESCAPE:enigme.enigme=0;break;
                case SDL_MOUSEMOTION:
                    enigme.mouse.x=event.motion.x;
                    enigme.mouse.y=event.motion.y;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if(enigme.reponse_joueur==0 && 
                            enigme.duree_question > enigme.duree_reponse/1000)
        for(int i=0;i<3;i++){
            if((enigme.mouse.x>enigme.reponse[i].position.x)&&
                (enigme.mouse.x<(enigme.reponse[i].position.x+enigme.animation_cadre.w)))
                    if((enigme.mouse.y>enigme.reponse[i].position.y)&&
                        (enigme.mouse.y<(enigme.reponse[i].position.y+enigme.animation_cadre.h))
                        )
                                {
                                    enigme.reponse_joueur=i+1;

                                    break;
                                }
                    }  
                break;
            }switch (event.key.keysym.sym)
                {
                    case SDLK_ESCAPE:enigme.enigme=0;break;
                    case SDLK_a:
                        if(enigme.reponse_joueur==0 && 
                            enigme.duree_question > enigme.duree_reponse/1000)
                            enigme.reponse_joueur=1;
                    break;
                    case SDLK_b:
                        if(enigme.reponse_joueur==0 && 
                            enigme.duree_question > enigme.duree_reponse/1000){
                            enigme.reponse_joueur=2;

                        }
                    break;
                    case SDLK_c:
                       if(enigme.reponse_joueur==0 && 
                            enigme.duree_question > enigme.duree_reponse/1000){
                            enigme.reponse_joueur=3;
                        }
                    break;
                }
        }
        afficher_Enigme(&enigme,window);
        if(enigme.reponse_joueur!=0||
                enigme.duree_question==enigme.duree_reponse/1000)
                {
                    show_decision(enigme,window);
                    autre_question(&enigme,"./Enigme/question2.txt");
                }

        SDL_Flip(window);
        duree_loop=SDL_GetTicks()-start_loop;
	    if(FPS>duree_loop)                                                 //ken il code ili fi woust il while th9il maya3mel chay
 	        SDL_Delay(FPS-duree_loop);
    }
    liberer_enigme(&enigme);
    TTF_Quit();
    Mix_CloseAudio();
    SDL_Quit();
    return 0;
}