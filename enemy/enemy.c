#include "enemy.h"

void InitEnemy(Enemy *E,background*bg,SDL_Rect position,int Max_Distance){
int i,j;
char enemy[20];
    for(i=0;i<4;i++)
        for(j=0;j<6;j++){
        sprintf(enemy,"./src/enemy1/ka%d-%d.png",i,j);      //preparation mta3 il chemin:"./src/enemy1/ka2-1.png" chouf esemi mta3 tsawer
        E->image[i][j]=IMG_Load(enemy);             //chargement il image
        if(E->image[i][j]==NULL)
            printf("error image[%d][%d] \n",i,j);
        }
    E->ligne=0;
    E->colonne=0;

    E->position=position;           //position win bich yespawni lil respawn
    E->position_initial=position;   //position il original bich minba3d ki tel9aha il mouvement avance il charactere ynajem yo5rej minblastou il 2asliya minba3d ynajem yarj3ilha
    E->Distance_Max=Max_Distance;     
    E->position.w=E->image[0][0]->w;        //hatina feha il 3oreth mta3 il image wahda barka(5ater deja il tsawer bnafes dimension) lil fonctionet ili mba3ed
    E->position.h=E->image[0][0]->h;
    E->animation=SDL_GetTicks();        //animation tebda
    E->attack=0;           //attack
    E->direction=1;         //enemy lwin m9abel 1 wala -1
    E->sword= Mix_LoadWAV("./src/sword.wav");   //son bref
    if(!E->sword)printf("error sword sound\n");
}
void AfficherEnemy(Enemy E,SDL_Surface*screen,int x,int y){
    SDL_Rect temp={E.position.x-x,E.position.y-y};      //famma effet mta3 il camera donc fil affichage temchi 3alimin ==> donc il enemy yo9reb 3alissar => enemy.x-camera.x
    SDL_BlitSurface(E.image[E.ligne][E.colonne],NULL,screen,&temp);
}

void AnimerEnemy (Enemy *E){ 
    if(E->direction==1)E->ligne=0;          //ligne loul dedie lil enemy m9abel 3alimin (check les images)
    else E->ligne=2;                        //sinon yoghzer lil chira lo5ra
    if(E->hit)E->ligne++;                   //ken il enemy 3mal attaque (ligne = ya  1 ya 3)
    if(SDL_GetTicks()-E->animation>50){     //kul 50 millisec tsir animation jdida
    E->colonne++;
    E->colonne%=6;                          //ki ta5lit lil 6 tarja3 lil 0
    }
}
int collisionTri( Enemy e,  SDL_Rect pose){
    float x1=pose.x+pose.w/2,               //centre mta3 il charactere
        y1=pose.y+pose.h/2,                 //centre mta3 il enemy
        x2=e.position.x+e.position.w/2,
        y2=e.position.y+e.position.h/2;         //centre mta3 il enemy
    float R1=sqrt((pose.w/2,2)+pow(pose.h/2,2)),    //hetha il rayon mta3 il cercle circonscrit (check google ken nsitha)
          R2=sqrt(pow(e.position.w/2,2)+pow(e.position.h/2,2)); //hetha rayon mta3 il cercle ili fil enemy
    float distance=sqrt(pow(x1-x2, 2) + 
                    pow(y1-y2, 2));             //distance hethi
//                    printf("x1:%.2f x2:%.2f y1:%.2f y2:%.2f",x1,x2,y1,y2);
//                    printf("\tR1:%.2f R2:%.2f d:%.2f w:%d\n",R1,R2,distance,pose.w);
    if(distance<R1+R2)              //ken il distance asgher mil soum mta3 il les deux rayons ma3netha famma collision
        {
            if(R1>R2)
                return 1;
            return 2;
        }return 0;                  //sinon le
}
void deplacer(Enemy*E,Personne P,background bg){
    int vitesse=5;
    // printf("%f\n",sin((E->position.x-E->position_initial.x)/10) *vitesse);
   if(collisionBB(*E,P,bg)==0){ //ken mafamech collision il ywalli ya3mel collision aleatoire
    if(E->direction==1 && E->position.x>E->position_initial.x+E->Distance_Max)  //ken il enemy 5raj mil zone ili yet7arek feha
        {
            E->direction=-1;                //yarja3 yod5el lil zone
        }
    else if(E->direction==-1 && E->position.x<E->position_initial.x-E->Distance_Max)    //kiifkife ken 5raj 3allimin il zone
        {
            E->direction=1;
        }
    }else { //sinon  famma collision wil eneymy ywalli yo9reb  lil perso directement
        if(E->position.x>P.pos_perso.x+bg.camera.x )        //ken il enemey imin il perso
            E->direction=-1;                                //enemy y9abel 3alimin
        else E->direction=1;                                //sinon 3allisar
    }

    E->position.x+=vitesse*E->direction;                    //enemy tawa ydeplaci selon il direction
    E->position.y=E->position_initial.y+ (float)sin((float)(E->position.x-E->position_initial.x)/10)*vitesse;
                                        //hethi just 7abou y en fonction sinusidal
}

int collisionBB(Enemy E,Personne p,background bg)
{                   //ken il Enemy d5al  fi perso wa9tha tsir collision bil X w Y w bil 3oreth w bil toul akahaw
if(bg.camera.x+p.pos_perso.x+p.pos_perso.w<E.position.x||
    bg.camera.x+p.pos_perso.x>E.position.x+E.position.w||
    p.pos_perso.y+p.pos_perso.h<E.position.y||
    p.pos_perso.y>E.position.y+E.position.h
    )
        return 0;
return 1;
}


void attackE(Enemy*E,Personne*p,int collision){
    if(collision){  //ken il enemy mass il perso wa9tha y walli famma attaque
        if(SDL_GetTicks()-E->attack>1000){          //ken il attaque deja sar wil enemy be9i fi woust il perso
            {                                       //na3mlou temps d attend 1sec bich hakeka il charactere maymoutech fisa3
                Mix_PlayChannel(-1,E->sword,1);     //son bref
                E->attack=SDL_GetTicks();           //il chrono mata3 il attendre yetlanca
                if(p->life>=1)
                        {p->life--;printf("hayt\n");} //enemy ya5ser HP
                }
        }E->hit=1;
    }else E->hit=0;         //ken mafamech collision mafamech attack

}

//*
void liberation_enemy(Enemy *E) //liberation du memoire
{int i,j;
for(i=0;i<4;i++)
    for(j=0;j<6;j++)
        SDL_FreeSurface(E->image[i][j]);   //liberation des images
Mix_FreeChunk(E->sword);                   //liberation du son
}
//*/
