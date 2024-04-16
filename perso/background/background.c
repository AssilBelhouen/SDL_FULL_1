#include "background.h"

void init_bg(background*backg,SDL_Surface*screen){
	char M[][40]={"./background/source/background.png","./background/source/mask.png"};
	backg->background=IMG_Load(M[0]);
	backg->calque=IMG_Load(M[1]);
	float ZOOM=((float)screen->h/backg->calque->h);		//puisque il background kbira barcha
	backg->background=rotozoomSurface(backg->background,0,ZOOM,0);	// donc sagharet feha
	backg->calque=rotozoomSurface(backg->calque,0,ZOOM,0);
	
	backg->camera.x=0;
	backg->camera.y=0;
	backg->camera.w=screen->w;
	backg->camera.h=screen->h;
	
	backg->animation_time=SDL_GetTicks();			//hethi responsable 3al rapidite mta3 animation
	SDL_Rect temp={0,0,backg->calque->w,screen->h};		//<-- awel image fil spritesheet
	backg->animation=temp;
}
void afficher_bg(background backg,SDL_Surface*screen){
	SDL_BlitSurface(backg.background,&backg.animation,screen,&backg.camera);
}
void animer_background(background*backg){
	if(SDL_GetTicks() - backg->animation_time > 100 ){  //<--koul 0.1 sec tetbadel taswira
		backg->animation.y+=backg->calque->h+1;		//kifeh na3mlou translation a droite
		backg->animation.y%=backg->background->h+20;		//ken il translation fetit il spritesheet t3awed miloul
													// il +1 wil +20 tnajem matrakazech 3lihoum barcha
													// 5ate il spritesheet feha ghaltet
		backg->animation_time=SDL_GetTicks();
	}
}
void liberer_bg(background*backg){
    SDL_FreeSurface(backg->background);
    SDL_FreeSurface(backg->calque);
    backg->background=NULL;
    backg->calque=NULL;
}
void scrolling_background(background*backg,SDL_Surface*screen,int direction,int x){ //direction 1 ou -1
		backg->camera.x-=x*direction;		//x*direction ==> vitesste mta3 il scrolling
	if(backg->camera.x>0)					//camera.x >0 bich mayo5rejech mil ecran 3alimin
		backg->camera.x=0;
 	else if( 
		screen->w-backg->camera.x > backg->calque->w		//3oreth fenetre +camera.x lezim 
															//ikoun akber mil background sinon twalli tokhrej mil background
		)
			backg->camera.x=(backg->calque->w-screen->w)*-1;
				//tnajem t5dem backg->calque wala backg->background kifkif 5aterhoum deja fard 3orth
}