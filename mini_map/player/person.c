#include "person.h"
void init_Person(Personne*P,SDL_Rect position){
char Path[][40]={"./player/source/pers.png",                 
                 "./player/source/heart.png",
                 "./player/source/emptyheart.png",
                 "error 404:FILE NOT FOUND\n"
                };
		if(!(P->vies_img=IMG_Load(Path[1])))
                printf("vies_img :%s\n",Path[3]);
		if(!(P->vies_img_vide = IMG_Load(Path[2])))
                printf("vies_img_vide :%s",Path[3]);
		//if(!(P->body=IMG_Load(Path[0])))printf("%s",Path[3]);
		if(!(P->droite=IMG_Load("./player/source/pers.png")))
                printf("error pers\n");
		if(!(P->gauche=IMG_Load("./player/source/pers1.png")))
                printf("error pers\n");



		P->max_vie=5;
        P->vies=P->max_vie-1;
		P->direction_img=P->droite;
		P->temp_animation=0;
		P->score=0;
        P->acceleration.accx=0;
        P->acceleration.accy=0;
        P->vitesse.Vx=0;
        P->vitesse.Vy=0;
		P->arreter=1;
		P->direction=0;
		P->position_bar.x=10;
		P->position_bar.y=20;
        P->numero_animation=1;
		P->position=position;
        P->position.w =P->direction_img->w / COLLUM_PERSO;
        P->position.h =P->direction_img->h / LIGNE_PERSO;
                
        P->button[0]=SDLK_LEFT;
        P->button[1]=SDLK_RIGHT;
        P->button[2]=SDLK_UP;
        P->button[3]=SDLK_LCTRL;
        P->button[4]=SDLK_LSHIFT;

}
void afficher_Personne(Personne*P,SDL_Surface*window){
    SDL_Rect person_camera=P->position;   
    int WIDTH=  P->position.w,
        HEIGHT= P->position.h
        ;
    SDL_Rect animation={
            ( ((P->numero_animation-1) % COLLUM_PERSO ) * WIDTH ) ,
            ( ((P->numero_animation-1) / COLLUM_PERSO ) * HEIGHT ) ,
            WIDTH,
            HEIGHT
    };
   // printf("x:%d \t %d \n",animation.x,animation.y);
    SDL_BlitSurface(P->direction_img,
            &animation,
            window,
            &person_camera);
    //*
    P->vies_img_vide->w*=P->max_vie;
    SDL_BlitSurface(P->vies_img_vide,NULL,window,&P->position_bar);
    P->vies_img_vide->w/=P->max_vie;
    P->vies_img->w*=P->vies;
    SDL_BlitSurface(P->vies_img,NULL,window,&P->position_bar);
    P->vies_img->w/=P->vies;
//*/
}
void animation(Personne*Personne){

    int duree_rester=280,                //temps mta3 il animation
        duree_courrir=30,
        duree_saut=80,
        duree_chute=80
    ;
    if(Personne->direction==-1)
        Personne->direction_img=Personne->gauche;        //charactere m9abel 3alisar
    else if(Personne->direction==1)
        Personne->direction_img=Personne->droite;       //charactere m9abel 3alimin
    
    if(Personne->vitesse.Vy == 0){                            
        if(Personne->vitesse.Vx == 0){
            if(
                SDL_GetTicks()-Personne->temp_animation > duree_rester  )    //ken deja il animation mawjouda fil 
                            {                                                               //animation mta3 charactere we9if
                                Personne->numero_animation++;
                                Personne->temp_animation=SDL_GetTicks();
                            }
            if(Personne->numero_animation > RESTER || Personne->numero_animation == 0)
                    {
                        Personne->numero_animation= 1 ;
                        Personne->temp_animation=SDL_GetTicks();
                    }

        }else
        {
            if(SDL_GetTicks()-Personne->temp_animation > duree_courrir ){
                    Personne->numero_animation++;
                    Personne->temp_animation=SDL_GetTicks();
                }
            if( Personne->numero_animation <= RESTER ||
                    Personne->numero_animation > COURRIR
                        )
                {
                    Personne->numero_animation=RESTER+1;
                    Personne->temp_animation=SDL_GetTicks();
                }
              
        }
    }
    else {
        if(Personne->vitesse.Vy<0){                   //itha ken il charactere tale3 il fou9
            if(SDL_GetTicks()-Personne->temp_animation > duree_saut){
                Personne->numero_animation++;
                Personne->temp_animation=SDL_GetTicks();
            }
            if( Personne->numero_animation<=COURRIR || Personne->numero_animation > SAUT
                    )
			{
                Personne->numero_animation=COURRIR+1;
                Personne->temp_animation=SDL_GetTicks();
            }
        }else{
            if(SDL_GetTicks()-Personne->temp_animation>duree_chute){
                Personne->numero_animation++;
                Personne->temp_animation=SDL_GetTicks();
            }
            if( Personne->numero_animation<=SAUT || Personne->numero_animation > CHUTE
                    )
			{
                Personne->numero_animation=SAUT+1;
                Personne->temp_animation=SDL_GetTicks();
            }

        }
    }
        


}

void controller_Personne(Personne*Personne,SDL_Event Event){    
    double acceleration= 0.0001,
            decceleration=-0.0006;
    switch (Event.type)                                         
    {                                                           
        
        case SDL_KEYDOWN:
            if(Personne->button[0]==Event.key.keysym.sym){
                        Personne->direction=-1;
                        Personne->acceleration.accx=acceleration;                //just lehne na3touh il direction wil accx
                        Personne->arreter=0;                     //hethi bich na3mel deceleration
            }
            else if(Personne->button[1]==Event.key.keysym.sym){
                        Personne->direction=1;
                        Personne->acceleration.accx=acceleration;
                        Personne->arreter=0;
            }
            else if(Personne->button[2]==Event.key.keysym.sym){
                        if(!Personne->acceleration.accy){
                            Personne->acceleration.accy=0.0004;        //bich najmou na3mlou fonction parabolique
                            Personne->vitesse.Vy=-VITESSE_SAUT;            
                        }
            }
            else if(Personne->button[3]==Event.key.keysym.sym){
                        if(Personne->acceleration.accx>0.0002)
                        Personne->acceleration.accx-=0.0001;
            }
            else if(Personne->button[4]==Event.key.keysym.sym){
                        if(Personne->acceleration.accx!=0 && Personne->acceleration.accx<0.0005)
                        Personne->acceleration.accx+=0.0001;
                }
            break;
		case SDL_KEYUP:

            if(Personne->button[0]==Event.key.keysym.sym){
                    Personne->acceleration.accx=decceleration;
                    Personne->arreter=1;
            }
			if(Personne->button[1]==Event.key.keysym.sym){
                    Personne->acceleration.accx=decceleration;
                    Personne->arreter=1;
                    break;
			
        }
        break;
}


}
void movePerso(Personne*P,Uint32 dt){
    int pas=
        P->vitesse.Vx*dt*P->direction
    ;
        P->position.x+=pas;
    if( P->position.x < 0 )
            P->position.x=0;    
}
void vitesse_perso(Personne*P,Uint32 dt){
    P->vitesse.Vx+=P->acceleration.accx*dt;
    if(P->arreter&&P->vitesse.Vx*P->acceleration.accx>0){
        P->arreter=0;
        P->vitesse.Vx=0;
        P->acceleration.accx=0;
        P->direction=0;
        }
    float vitesse_max=0.3;
    if(fabs(P->vitesse.Vx)>vitesse_max){            
        P->acceleration.accx=0;
        P->vitesse.Vx=vitesse_max;
        }
}
void saut_Personnage (Personne*P, Uint32 dt)
{
    P->vitesse.Vy+=P->acceleration.accy*dt;
    if(P->vitesse.Vy>VITESSE_SAUT)
        {
            P->vitesse.Vy=0;
            P->acceleration.accy=0;
            P->position.y-=3; //marge d error
        }

    int pas=P->vitesse.Vy*dt;
    P->position.y+=pas;
    if( P->position.y < 0 )
        P->position.y=0;

}
void liberepersonne(Personne*Personne){
if(Personne){
        SDL_FreeSurface(Personne->vies_img);
        SDL_FreeSurface(Personne->vies_img_vide);
        SDL_FreeSurface(Personne->droite);
        SDL_FreeSurface(Personne->gauche);
}
}
