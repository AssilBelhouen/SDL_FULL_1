#include "mini_map.h"
void initminimap(mini_map*mini,Personne p,background backg,SDL_Surface*screen){
    int size=40;            //<-- taille mta3 il font
    mini->RATIO=0.2;         //<-- valeur mta3 zoom
    mini->background=rotozoomSurface(backg.background,0,mini->RATIO,0);  //<-- sagharna fil background
    mini->person=rotozoomSurface(p.direction_img,0,mini->RATIO,0);               //<--kifkif player (bich mato93edech enti tsagher wahdek walla tkaber)
    mini->enigme[0]=IMG_Load("./mini_map/signe1.png");
    mini->enigme[1]=IMG_Load("./mini_map/signe2.png");
    mini->enigme[2]=IMG_Load("./mini_map/signe3.png");
    if(mini->enigme[0]==NULL)exit(EXIT_FAILURE);
    mini->position_mini_map.x=(screen->w*(1-mini->RATIO))/2;            //<-- minimap tkoun fi wost il ecran
    mini->position_mini_map.y=10;
    mini->position_engime.x=1000;
    mini->position_engime.y=mini->position_mini_map.y+50;

    mini->timer.timer=SDL_GetTicks();
    mini->timer.font=TTF_OpenFont("mini_map/timer.ttf",size);
    mini->timer.position.x=10;
    mini->timer.position.y=screen->h-120;
    mini->timer.color.r=0;
    mini->timer.color.g=0;
    mini->timer.color.b=0;
    mini->chrono_animation=SDL_GetTicks();
    mini->animation=0;
}
void afficherminimap(mini_map*mini,SDL_Surface*screen){
SDL_Rect enigme={
    mini->position_engime.x-mini->camera.x,         //position.x - mini->camera.x, 5ater famma effet mta3 camera(teb3a tache background)
    mini->position_engime.y
};

    SDL_BlitSurface(mini->background,&mini->camera,screen,&mini->position_mini_map);    //affichage lil background
    SDL_BlitSurface(mini->person,&mini->animation_person,screen,&mini->position_person);    //affichage mta3 il perso selon il animation mte3o wil position mte3o
    SDL_BlitSurface(mini->enigme[mini->animation],NULL,screen,&enigme);                     //affichage mta3 il engime fil minimap +animation               
}

void animerMinimap(mini_map*mini,Personne p,background backg,SDL_Surface*screen){
        SDL_Rect camera={       //SDL_Rect camera={x,y,w,h}
                                //camera.x=
                                //camera.y
                        (backg.camera.x)*mini->RATIO*(-1),    //scrolling_mini_map
                        (backg.animation.y*mini->RATIO),                        //scrolling_mini_map
                        mini->background->w,
                        screen->h*mini->RATIO
                    };
            mini->camera=camera;
        SDL_Rect position_mini={
            (screen->w-camera.w)/2+150,          //<-- fi wost il ecran +150 direction lil limin
            mini->position_mini_map.y                   
    };
        mini->position_mini_map=position_mini;      //mise a jour li position
        
    int WIDTH=  p.position.w * mini->RATIO,
        HEIGHT= p.position.h * mini->RATIO
        ;
    SDL_Rect position_person={  
                            //position mta3 perso fil ecran=position mta3 mini +(position_perso - camera)
                            
                        position_mini.x+(p.position.x*mini->RATIO),
                        position_mini.y+(p.position.y*mini->RATIO)
    },
    animation_person={
            ( ((p.numero_animation-1) % COLLUM_PERSO ) * WIDTH ) ,      //hethoum 5thinehoum direct mil tache perso
            ( ((p.numero_animation-1) / COLLUM_PERSO ) * HEIGHT ) ,
            WIDTH,
            HEIGHT
    };
    mini->position_person=position_person;
    mini->animation_person=animation_person;
    if(SDL_GetTicks()-mini->chrono_animation>100)
    {
        mini->animation++;
        mini->chrono_animation=SDL_GetTicks();
        if(mini->animation==3)
            mini->animation=0;
    }
}
void afficher_timer(mini_map*mini,int temps,SDL_Surface*screen){
    SDL_Rect position={
        10,
        screen->h-60
    };
    char chaine[10];
    int duree=temps/1000;
    int minute=duree/60;
    int second=duree%60;
        sprintf(chaine, "%d%d", second/10,second%10);       //nconvertiw mil entier lil chaine de charactere
    SDL_Surface*img_second=TTF_RenderText_Blended(mini->timer.font, chaine, mini->timer.color); //minba3d il nconvertiwha lil image
        sprintf(chaine, "%d", minute);
    SDL_Surface*img_minute=TTF_RenderText_Blended(mini->timer.font,chaine, mini->timer.color);
    SDL_BlitSurface(img_minute,NULL,screen,&position);
    position.x+=img_minute->w+10;       //ba3d mana3mel affichage mta3 minute neb3ed chwaya (wmayjich il tsawer fo9 b3athhoum)
                                        //bich naffichi charactere ":"
    SDL_Surface*img_separateur=TTF_RenderText_Blended(mini->timer.font,":", mini->timer.color);
    SDL_BlitSurface(img_separateur,NULL,screen,&position);
    position.x+=img_separateur->w+10;   //kifkif na3mel translation
    SDL_BlitSurface(img_second,NULL,screen,&position);

    SDL_FreeSurface(img_minute);
    SDL_FreeSurface(img_second);
    SDL_FreeSurface(img_separateur);
}

SDL_Color GetPixel(SDL_Surface *pSurface,int x,int y)       //il fonction hethi te5ou il color fi blassa mo3ayna mil masque
{
SDL_Color color;
Uint32 col=0;
char* pPosition=(char* )pSurface->pixels;   
pPosition+=(pSurface->pitch *y);            
pPosition+=(pSurface->format->BytesPerPixel *x);
memcpy (&col,pPosition,pSurface->format->BytesPerPixel);
SDL_GetRGB(col,pSurface->format,&color.r,&color.g,&color.b);
return(color);
}
 int collisionPP( Personne persone,background backg,int type)
{                                           //fonction hethi modifitha raditha tverifi 
                                            //famechi obstacle 9odem il charactere
	SDL_Color color;
    SDL_Color color_mask={
                          0,    //R
                          0,    //G
                          0     //B
                        };          //ki yel9a coleur noir = collision +chouf il masque tel9ah fi dossier bckground/source
	Uint32 col=0;
	int i=0;
	char*pos;
    int points=4;                                  // !!!!! nomrbre des points ili tverifi fihoum
                                    //keni =4 exemple:(tverifi 9odem wejhou ,sedrou rokebtou ,swebe3 se9ih)
                                    //koul matala3 fil valeur koul maytesti akkther
    int W_DISTANCE=persone.position.w;
    int H_DISTANCE=persone.position.h;
    if(type==1)
        W_DISTANCE=persone.position.w/points;
    if(type==0)
        H_DISTANCE=persone.position.h/points;

    int x=persone.position.x-backg.camera.x,
        y=persone.position.y-backg.camera.y;

    if(type==0 && persone.direction==1)
        x+=W_DISTANCE;
        
    else if(type==1)
        y+=H_DISTANCE;
    /*    
    printf("person:x:%d | y:%d w:%d h:%d",          x,
                                                    y,
                                                    W_DISTANCE,
                                                    H_DISTANCE);
	*/
    while(i<=points){
                 //   printf(" & x:%d  y:%d ",x,y);
        color=GetPixel(backg.calque,x,y);
        if(type==1)
            x+=W_DISTANCE;
        else if(type==0)
            y+=H_DISTANCE-5;
	if(
        color.r==color_mask.r &&
        color.g==color_mask.g &&
        color.b==color_mask.b
        )return 1;
	i++;
    }
//    printf("\n");
    return 0;
}
void liberer_mini(mini_map*mini){
    SDL_FreeSurface(mini->background);
    SDL_FreeSurface(mini->person);
    SDL_FreeSurface(mini->enigme[0]);
    SDL_FreeSurface(mini->enigme[1]);
    SDL_FreeSurface(mini->enigme[2]);
}