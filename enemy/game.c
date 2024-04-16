#include "backg.h"
#include "perso.h"
#include "enemy.h"
#define frames 20

int main(void)
{	
	int continuer=1;
	SDL_Surface *screen;
	background back;
	Personne perso;
	Enemy enemy,
			enemy_2;
    SDL_Event event;
    SDL_Init(SDL_INIT_EVERYTHING);
	screen=SDL_SetVideoMode(SCREEN_W,SCREEN_H,32,SDL_HWSURFACE|SDL_DOUBLEBUF);
	if(Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,MIX_DEFAULT_CHANNELS,1024)==-1)printf("FAIL AUDIO %s\n",Mix_GetError());
	if(screen==NULL)
	{
		printf("unable to set video mode:%s\n",SDL_GetError());
		return 1;
	}
	initBack(&back);
	initialiserperso(&perso,screen);
	SDL_Rect position={700,400};
	int Max_distance=200;
	InitEnemy(&enemy,&back,position,Max_distance);
	position.x+=300;
	InitEnemy(&enemy_2,&back,position,Max_distance);
	
	uint32_t delay,start_loop;
	while (continuer)
	{
		start_loop=SDL_GetTicks();
		SDL_PollEvent(&event);		
     	switch(event.type)
        {
			
            case SDL_QUIT:
                continuer = 0;
                break;
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym)
                {
			case SDLK_ESCAPE:
				continuer=0;
			break;
			case SDLK_RIGHT:
					scrolling(&back,0,perso.pos_perso,screen);break;
            case SDLK_LEFT:    
              
                	scrolling(&back,1,perso.pos_perso,screen);break;
			 case SDLK_UP:
		  		
					scrolling(&back,2,perso.pos_perso,screen);break;
 			 case SDLK_DOWN:
 		  		
					scrolling(&back,3,perso.pos_perso,screen);break;	
      		 	}break;
 	}		
 			deplacer_perso(&perso,event,back,screen);

			afficheBack(back,screen);
//			affichemask(back,screen);
			afficher_perso(screen,perso);

			SDL_Rect pos=perso.pos_perso;	//position mta3 il perso il shiha (5ater fama effet du camera )
											//ba3d sa3et il position mta3 perso maytbadlouch ,par contre fil camera tetbadel
			pos.x+=back.camera.x;
			pos.y+=back.camera.y;
			//printf("v%d %d %d\n",pos.x,enemy.position.x,collisionTri(enemy,pos));
			AnimerEnemy(&enemy);
				AnimerEnemy(&enemy_2);
			deplacer(&enemy,perso,back);
				deplacer(&enemy_2,perso,back);
			attackE(&enemy,&perso,collisionBB(enemy,perso,back));
			AfficherEnemy(enemy,screen,back.camera.x,back.camera.y);
				attackE(&enemy_2,&perso,collisionBB(enemy_2,perso,back));
				AfficherEnemy(enemy_2,screen,back.camera.x,back.camera.y);

			SDL_Flip(screen);

			
			delay=SDL_GetTicks()-start_loop;
			if(delay>frames)printf("slow\n");
    		else if(delay<frames)SDL_Delay(frames-delay);
	}


	liberation_enemy(&enemy);
	liberation_enemy(&enemy_2);
	liberation(&back,&perso);
	Mix_CloseAudio();
	SDL_Quit();
printf("great success!\n");
	return 0;
}

