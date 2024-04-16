#include "person.h"
void init_Person(Personne*P,SDL_Rect position){
		if((P->vies_img=IMG_Load("./player/source/heart.png"))==NULL)
                printf("vies_img :%s\n","error 404:FILE NOT FOUND\n");
		if((P->vies_img_vide = IMG_Load("./player/source/emptyheart.png"))==NULL)
                printf("vies_img_vide :%s","error 404:FILE NOT FOUND\n");
		if((P->droite=IMG_Load("./player/source/pers.png"))==NULL)
                printf("error pers\n");
		if((P->gauche=IMG_Load("./player/source/pers1.png"))==NULL)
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
        P->position.w=(P->direction_img->w / COLLUM_PERSO);//hethi feha 3orth mta3 taswira wahda mil spritesheet
        P->position.h=(P->direction_img->h / LIGNE_PERSO);//hethi feha  toul mta3 taswira wahda mil spritesheet

}
void afficher_Personne(Personne*P,SDL_Surface*window){
    SDL_Rect person_camera=P->position;
    int WIDTH=  (P->direction_img->w / COLLUM_PERSO),
        HEIGHT= (P->direction_img->h / LIGNE_PERSO)
        ;
    SDL_Rect animation={            //SDL_Rect animation={x,y,w,h}   
            ( ((P->numero_animation-1) % COLLUM_PERSO ) * WIDTH ) , //ken il numero_animation fetit nombre de cologne ywalli y3awid milloul
                                                                    //exemple numero_animation= 11 => ma3netha ena fil taswira numero 11 
                                                                    //  (1 ligne, 1cologne) (awel wahda fil ligne hethaka)
                                                                    // kifeh tala3neha : 11 % 10(COLLUM_PERSO) 
            ( ((P->numero_animation-1) / COLLUM_PERSO ) * HEIGHT ) ,    //ken il numero fet nombre de collum ma3netha d5alna fi ligne jdid
            WIDTH,
            HEIGHT
    };
   // printf("x:%d \t %d \n",animation.x,animation.y);
    SDL_BlitSurface(P->direction_img,
            &animation,
            window,
            &person_camera);
    //*
    P->vies_img_vide->w*=P->max_vie;    // P->vies_img_vide->w * max_vide => bich nimprimiw il hearts il ferghin
                                        //il fonction blitsurface ki tkaber fil dimension mta3 image ywalli y3awed ydupliceha il taswira
    SDL_BlitSurface(P->vies_img_vide,NULL,window,&P->position_bar);
    P->vies_img_vide->w/=P->max_vie;    //ba3d mana3mlou il affichage n3awed nraj3ou il valeur li9dimma
    P->vies_img->w*=P->vies;            //kifkif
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
                                Personne->numero_animation++;       //taswira ili ba3dha
                                Personne->temp_animation=SDL_GetTicks();    //il chrono y3awed yebda ye7seb
                            }
            if(Personne->numero_animation > RESTER || Personne->numero_animation == 0)  //ken il 
                    {
                        Personne->numero_animation= 1 ;     //yebda ya3mel fil animation hethi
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
            switch(Event.key.keysym.sym)
		        {
                    case SDLK_LEFT:
                        Personne->direction=-1;
                        Personne->acceleration.accx=acceleration;                //just lehne na3touh il direction wil accx
                        Personne->arreter=0;                     //hethi bich na3mel deceleration
                        break;
                    case SDLK_RIGHT:
                        Personne->direction=1;
                        Personne->acceleration.accx=acceleration;
                        Personne->arreter=0;
                        break;
                    case SDLK_UP:
                        if(!Personne->acceleration.accy){
                            Personne->acceleration.accy=0.0004;        //bich najmou na3mlou fonction parabolique
                            Personne->vitesse.Vy=-VITESSE_SAUT;            
                        }
                        break;
                    case SDLK_LCTRL:
                        if(Personne->acceleration.accx>0.0002)
                        Personne->acceleration.accx-=0.0001;
                        break;
                    case SDLK_LSHIFT:
                        if(Personne->acceleration.accx!=0 && Personne->acceleration.accx<0.0005)
                        Personne->acceleration.accx+=0.0001;
                        break;
                }
        break;
		case SDL_KEYUP:
			switch(Event.key.keysym.sym){
			case SDLK_LEFT:
                    Personne->acceleration.accx=decceleration;
                    Personne->arreter=1;
                    break;
			case SDLK_RIGHT:
                    Personne->acceleration.accx=decceleration;
                    Personne->arreter=1;
                    break;
			}
        break;
}


}
void movePerso(Personne*P,Uint32 dt){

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


    int pas=
        P->vitesse.Vx*dt*P->direction
    ;
        P->position.x+=pas;
    if( P->position.x < 0 )
            P->position.x=0;    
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
