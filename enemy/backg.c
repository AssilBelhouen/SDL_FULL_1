#include "backg.h"


	void initBack(background*b){
	b->img_background=IMG_Load("./src/background1.png");
		if(!b->img_background)printf("%s\n","error failed to load background");
	b->mask_background=IMG_Load("./src/mask1.png");
		if(!b->mask_background)printf("%s\n","error failed to load mask");
	b->pos_background.x=0;
	b->pos_background.y=0;
	b->camera.x=0;
	b->camera.y=0;
	b->anime.y=0;
	b->temp=0;
	b->son=Mix_LoadMUS("./src/music.mp3");
	if(!b->son)printf("no sound\n");

	int volume=10;

}
void afficheBack (background back, SDL_Surface *ecran)
{

		back.anime.x=back.camera.x;
		back.anime.y+=back.camera.y;
		back.anime.w=back.img_background->w;
		back.anime.h=back.img_background->h;
		printf("%d %d %d %d\n",back.anime.x,
back.anime.y,
back.anime.w,
back.anime.h);
SDL_BlitSurface(back.img_background,&back.anime,ecran,NULL);
}

void affichemask(background back,SDL_Surface*ecran){
		back.anime.x=back.camera.x;
		back.anime.y+=back.camera.y;

SDL_BlitSurface(back.img_background,NULL,ecran,NULL);
}
void scrolling (background*back,int direction,SDL_Rect perso,SDL_Surface *screen)
{
const int speed=10;
if (direction ==0 && back->camera.x+15+screen->w<back->mask_background->w)
	{if(perso.x>0)
	back->camera.x+= speed;
	}
else if (direction ==1 && back->camera.x>5)
{
	if(screen->w>perso.x+perso.w)
	back->camera.x-=speed; 
}
else if (direction ==2 && back->camera.y-10>0){
    back->camera.y-= speed;
}
    else if (direction ==3 && back->camera.y+15+screen->h<back->mask_background->h)
        back->camera.y+= speed;
}
void liberation_background(background*b){
	SDL_FreeSurface(b->img_background);
	SDL_FreeSurface(b->mask_background);
	Mix_FreeMusic(b->son);
}
void liberation(background*b,Personne*P){
	liberation_background(b);
	SDL_FreeSurface(P->image_p);
}