#include "enigme.h"

int init_Enigme(enigme*enigme,SDL_Surface*window){
    if((enigme->background=IMG_Load("./Enigme/src/background_enigme.png"))==NULL)
        {
            printf("error cannot load background\n");
            exit(EXIT_FAILURE);
        }
    {
        SDL_Rect temp={0,0};
        enigme->background_position=temp;                   //position mta3 il background
        enigme->background_animation.x=0;
        enigme->background_animation.y=0;
        int nombre_image=23;
        enigme->background_animation.h=enigme->background->h/nombre_image;
        enigme->background_animation.w=enigme->background->w; 
    }
    int taille_font_question=35,            //<!-- tnajem tbadel il taille minhne
        taille_font_reponse=35;             //<!-- kifkif

    if(enigme->background->w!=window->w)                    //itha ken 3orth mta3 background  akber mil ecran
        enigme->background_position.x-=(enigme->background->w - window->w)/2;
                                                            //n7outou il centre il background fil ecran
    if(enigme->background->h!=window->h)
        enigme->background_position.y-=(enigme->background->h - window->h)/2;               //kifkif lihne

    if((
        enigme->font_question=
                TTF_OpenFont("./Enigme/src/font/questionfont.ttf",taille_font_question)
            )==NULL)
        {
            printf("cannot load font question\n");
            exit(EXIT_FAILURE);
        }
    if((
        enigme->font_reponse=
                TTF_OpenFont("./Enigme/src/font/answerfont.ttf",taille_font_reponse)
            )==NULL)
        {
            printf("error font reponse\n");
            exit(EXIT_FAILURE);
        }
    if((
        enigme->music= Mix_LoadMUS("./Enigme/src/audio.mp3")
            )==NULL)
    {
        printf("error load music");
        exit(EXIT_FAILURE);
    }
    	
                                    //ken tlo3 error thatbet fil esem wala fil chemin
    enigme->color_reponse.r=255;
    enigme->color_reponse.g=255;
    enigme->color_reponse.b=255;                //hetha couleur blanche
    
    enigme->color_question.r=255;
    enigme->color_question.g=255;               //hetha couleur blanche
    enigme->color_question.b=255;
    if((enigme->sprite_cadre=IMG_Load("./Enigme/src/sprite.png"))==NULL)
        {
            printf("error load animation\n");
            exit(EXIT_FAILURE);
        }

    enigme->animation_cadre.x=1;
    enigme->animation_cadre.y=1;
    /*
        lihne n7athrou fil animation
        fil spritesheet famma 9  TSAWER wa9fin 7thi b3athhoum
        donc il 3orth mta3 spritesheet (enigme->animation_text->w ) = 9 ( COLLUM )* taswira wahda minhoum ( enigme->animation.w )
        donc tawira wahda= 3orth mta3 spritesheet / 9
    */
    enigme->animation_cadre.w=enigme->sprite_cadre->w/COLLUM_CADRE;
    /*
    kifkif nafes logic fil toul
    */           
    enigme->animation_cadre.h=enigme->sprite_cadre->h/ROW_CADRE;              
    if((enigme->img_fail=IMG_Load("./Enigme/src/you_lose.png"))==NULL)
        {
            printf("cannot load img win\n");
            exit(EXIT_FAILURE);
        }
    if((enigme->img_win=IMG_Load("./Enigme/src/you_win.png"))==NULL)
        {
            printf("cannot load img win\n");
            exit(EXIT_FAILURE);
        }
    enigme->question.img=NULL;      //mizelt ma3 maltech generation mta3 quiz
    for (int i = 0; i <3; i++)
        enigme->reponse[i].img=NULL;        //mizelt ma3 maltech generation mta3 quiz
    
    enigme->difficulte=1;
    enigme->reponse_joueur=0;
    enigme->indice_question=0;      // indice mta3 question fil fichier (1ere ,2eme,....)
    enigme->questions=0;            //nombre total du questions
    enigme->historique=NULL;        // mizelt majawebet 3ala hata question
    enigme->timer_background=SDL_GetTicks();
    enigme->taille_historique=0;
        //tawa les cordonnes mta3 question + les reponses
    enigme->question.position.x=100;                    //<!-- tnajem tbadel kima thib
    enigme->question.position.y=window->h*2/5;

    enigme->reponse[0].position.x=100;
    enigme->reponse[0].position.y=window->h/2+100;
    
    enigme->reponse[1].position.x=window->w*3/5;
    enigme->reponse[1].position.y=enigme->reponse[0].position.y;  //il reponse hethi bich tkoun fard niveau hiya wil reponse loula            
    
    enigme->reponse[2].position.x=100;                      
    enigme->reponse[2].position.y=enigme->reponse[0].position.y+100;       //<- reponse hethi ta7t reponse loula         


}
void genererEnigme(enigme *enigme, char *nomfichier){
    FILE*F=fopen(nomfichier,"r");
    //verifi il fichier fih contenu wala le
    fseek(F, 0, SEEK_END); // yepointi le5ir il ficher
        if (ftell(F) <= 1)      //ethaken il taille mta3 il fichier asgher mil 1 octet ==> fichier ferigh
        {
            printf("empty file\n");
            exit(EXIT_FAILURE);
        }
    fseek(F, 0, SEEK_SET);  // yarja3 miloul bil koul

    enigme->questions=0;
    char ligne[255];
                //%255[^'\n'] => 255 characteres bich ya9rahoum fil ligne hethaka
    while(fscanf(F,"%254[^'\n']\n%99[^'\n']\n%99[^'\n']\n%99[^'\n']\n%99[^'\n']\n",ligne,ligne,ligne,ligne,ligne)!=EOF)
            enigme->questions++;
    fclose(F);




    srand(time(NULL));
    if(enigme->questions==0){           //ken yotla3 fichier ferigh
        printf("il n'y a pas de question dans le fichier\n");
        exit(EXIT_FAILURE);
    }
    else{
    int question_aleatoire=rand()%enigme->questions;   //hethi generation aleatoire mta3 questions
    if(enigme->historique!=NULL){             //ken deja 9bal jaweb 3ala sou2el (tableau historique ywalli m3ibi ma3adech nul)
    
    int question_deja_repondu=enigme->taille_historique;      //longeur mta3 tableau mta3 il historique
                                                                //puisque enigme->historique howa tableau d entier 
                                                                        //donc lengeur_mta3 case whada * nombre des cases = tailles
                                                                        // ==> nombre des cases = tailles(sizeof(enigme->historique))/lengeur_mta3 case whada (sizeof(int))
    if(question_deja_repondu< enigme->questions)                       //ken mizel famma questionet
    {
    while(question_repondu(enigme->historique,enigme->taille_historique,question_aleatoire))           //hethi tverifi il question deja jaweb 3leha walla le (fil tableau historique)
    {                                                                         //tache blanch
        srand(time(NULL));
        question_aleatoire=rand()%enigme->questions;     
    }
    }                                       //yo93ed yboucli hatta lin yil9a question majawebtech 3lih(question mahouch mawjoud fil historique)
    else {      //ken nombre des question il deja repondu = lil nombre des questions il koul
        enigme->enigme=0;
        return;
    }
    }
    enigme->indice_question=question_aleatoire;

    enigme->historique=ajouter_question(enigme->historique,&enigme->taille_historique,enigme->indice_question);         // najouti il question hetha fil historique(tache blanch)
                                                                                                //bich man3awedech njaweb 3lih
    //hethi bich ntal3a il question wil les reponses
    int iteration=0;
    FILE*F=fopen(nomfichier,"r");
    if(!F)printf("error F\n");
    while (iteration <= enigme->indice_question && //iteration = 9adech min marra ya9ra mil fichier  < mil nombre des question
            fscanf(F,"%255[^'\n']\n%99[^'\n']\n%99[^'\n']\n%99[^'\n']\n%d\n",
                                enigme->question.text,
                                enigme->reponse[0].text,
                                enigme->reponse[1].text,
                                enigme->reponse[2].text,
                                &enigme->solution      )!=EOF)// fsanf hethi na9raw bil 5 lignes bil 5 lignes
        {
            iteration++;       //chercher le question
    /*    
        printf("\nquestion d'indice:%d\nquestion:%s\nreponse1:%s\nreponse2:%s\nreponse3:%s\nindeice:%d\n",
                                        iteration,
                                        enigme->question.text,
                                        enigme->reponse[0].text,
                                        enigme->reponse[1].text,
                                        enigme->reponse[2].text,
                                        enigme->solution);
     //*/   //hethi tnajem tna7i il commentaire ywalli yaffichilique kifeh 9e3id ya9ra
        }           

    fclose(F);



    enigme->duree_reponse=0;            //chrono
    enigme->duree_question=30;              // 30 second
    enigme->chrono=SDL_GetTicks();           //chrono yebda ye7seb
    enigme->reponse_joueur=0;
    enigme->autre_question=0;
    enigme->temps_attendre=4000;            //ba3d mayjewib yestana 4sec lil question ili ba3dou
    enigme->enigme=1;
    if(enigme->question.img)        //hethi ken question.img mahech NULL ==> ma3netha feha question 9dim
        SDL_FreeSurface(enigme->question.img);          //donc nfasa5ha
    enigme->question.img=TTF_RenderText_Blended(enigme->font_question,enigme->question.text,enigme->color_question);
                                                        //wnjib jdid
    for (int i = 0; i < 3; i++){
        if(enigme->reponse[i].img)
            SDL_FreeSurface(enigme->reponse[i].img);        //ken deja fama taswira(mta3 question 9dim) nfas5ouha
        enigme->reponse[i].img=TTF_RenderText_Blended(enigme->font_reponse,enigme->reponse[i].text,enigme->color_reponse);  //n3awdou n7outo il jdid
    }
    enigme->animation_cadre.x=0;        //animation mta3 il cadre rja3 miloul
    enigme->animation_cadre.y=0;
    enigme->animation_time_cadre=SDL_GetTicks();
    }
    //*
    printf("indice_question:%d\ttaille:%d\tquestions:%d\n",
                enigme->indice_question,
                enigme->taille_historique,
                enigme->questions);
    printf("\nquestion d'indice:%d\n\tquestion:%s\n\treponse1:%s\n\treponse2:%s\n\tnreponse3:%s\n\treponse_correct:%d\n",
                                        enigme->indice_question,
                                        enigme->question.text,
                                        enigme->reponse[0].text,
                                        enigme->reponse[1].text,
                                        enigme->reponse[2].text,
                                        enigme->solution);
    //*/
    //show_historique(enigme->historique,enigme->taille_historique); 
}
void afficher_Enigme(enigme*enigme,SDL_Surface*window){
    SDL_BlitSurface(enigme->background,&enigme->background_animation,window,&enigme->background_position);
    
   // SDL_BlitSurface(enigme->question.img,NULL,window,&enigme->question.position);
    for(int i=0;i<3;i++)
        {
            SDL_Rect position_cadre=enigme->reponse[i].position;      //ne5thou il position mta3 koul reponse
            position_cadre.x-=50;         //minba3  na9ess minou valeur(10) bich yji fo9 il reponse
            position_cadre.y-=25;
            if(enigme->reponse_joueur==0 && 
                enigme->mouse.x > position_cadre.x && enigme->mouse.x < position_cadre.x + enigme->animation_cadre.w &&
                enigme->mouse.y > position_cadre.y && enigme->mouse.y < position_cadre.y + enigme->animation_cadre.h
                ) //il conditionet hetoum 1 wahda : ken il utilisateur mizel majawebech
                  //2+3 il souris fil cadre mta3 li reponse: 
                    {
                SDL_Color couleur={0,255,255}; //couleur azre9 fete7
                SDL_Surface*reponse_flotter=TTF_RenderText_Blended(enigme->font_reponse,enigme->reponse[i].text,couleur);
                SDL_BlitSurface(reponse_flotter,NULL,window,&enigme->reponse[i].position);     //na3mlou affichage
                SDL_FreeSurface(reponse_flotter);  
            } //sinon si il utilisateur jaweb wjeweb bil shih
            else if(enigme->reponse_joueur==i+1 && enigme->reponse_joueur==enigme->solution){
                SDL_Color couleur={0,255,0};      //couleur vert
                SDL_Surface*reponse_correct=TTF_RenderText_Blended(enigme->font_reponse,enigme->reponse[i].text,couleur);
                SDL_BlitSurface(reponse_correct,NULL,window,&enigme->reponse[i].position);     //na3mlou affichage
                SDL_FreeSurface(reponse_correct);  
            }
              //sinon si il utilisateur jaweb mais bil ghalet
            else if(enigme->reponse_joueur==(i+1))     //ken il joueur jaweb (reponse twali tech3el bil ahmer)
                                {
                                    SDL_Color color={255,0,0};
                                    SDL_Surface*temp=TTF_RenderText_Blended(enigme->font_reponse,enigme->reponse[i].text,color);
                                    SDL_BlitSurface(temp,NULL,window,&enigme->reponse[i].position);     //na3mlou affichage
                                    SDL_FreeSurface(temp);                                              //minba3d nfas5ouha
                                }
            //sinon les condition ili fetou il koul masarouch donc nafichi les reponses bil abyeth
            else SDL_BlitSurface(enigme->reponse[i].img,NULL,window,&enigme->reponse[i].position);          //ken mizel majawebech
            SDL_BlitSurface(enigme->sprite_cadre,&enigme->animation_cadre,window,&position_cadre);                    //hethi mta3 il cadre
        }
   TextWrapper(window,enigme->font_question,enigme->question.text,enigme->color_question,
                window->w-enigme->question.position.x-120,
                enigme->question.position.x,
                enigme->question.position.y);                   //hethi il fonction ken il question 5raj mil ecran  
                                                                // ykamel yektebha fi ligne ili tahtou
    animation(enigme);
    afficher_timer(*enigme,window);
}
void animation(enigme*enigme){
    if(SDL_GetTicks()-enigme->timer_background>50){     //koul 50 milli sec tsir animation
        enigme->timer_background=SDL_GetTicks();
        enigme->background_animation.y+=enigme->background->h/23; //23 images tahet b3athhoum fil spritesheet
        enigme->background_animation.y%=enigme->background->h;
    }
    if(SDL_GetTicks()-enigme->animation_time_cadre>50){              //koul 0.5 second il animation tsir 
        
        int WIDTH=enigme->sprite_cadre->w/COLLUM_CADRE ;            //3orth mta3 taswira wahda (fi spritesheet)
        int HEIGHT=enigme->sprite_cadre->h/ROW_CADRE;               // toul mta3 taswira wahda
        enigme->animation_cadre.x+=WIDTH;                             //tza7li9a b3oreth mta3 taswira wahda
        enigme->animation_cadre.y+=(enigme->animation_cadre.x/enigme->sprite_cadre->w)*HEIGHT;
                            
        enigme->animation_cadre.y%=enigme->sprite_cadre->h;         //hethi ken il y fetit il sprite toul il spritesheet tarja3 miloul
        enigme->animation_cadre.x%=enigme->sprite_cadre->w;         //hethi kifkif binesba lil 3oreth
        enigme->animation_time_cadre=SDL_GetTicks();                //chrono y3awed ye7seb
    }

    if(enigme->reponse_joueur==0&&
            enigme->duree_reponse/1000<enigme->duree_question) 
            //ken mizel joueur majewebech
            //wala il wa9et mawfech(enigme->duree_reponse<enigme->duree_question)
        enigme->duree_reponse=SDL_GetTicks()-enigme->chrono;  //ken sa2letek 3lech 7atitha lihne 9olelha bich na3mel il animation mta3 il barre mta3 il chrono

}

void afficher_timer(enigme e,SDL_Surface*screen){


    float pourcentage=(1-((double)e.duree_reponse/1000)/e.duree_question);        
    if(pourcentage<0)
        pourcentage=0;
    Uint32 color = SDL_MapRGB(screen->format, 255, 255, 0);     //couleur jaune
    SDL_Rect dimension={
                        0,
                        100,
                        pourcentage*screen->w,      //il wa9et ki yebda mizelek 100% wa9et il barr tittaficha 3ala 3oreth l'ecran
                        40
                        };
    SDL_FillRect(screen, &dimension,color);


}


int question_repondu(int*tab,int taille,int index_question){        //tlawej 3ala question ken deja repondu walla le

for(int i=0;i<taille;i++)
    if(*(tab+i)==index_question)
        return 1;
    return 0;
}



void TextWrapper(SDL_Surface *screen, TTF_Font *font, const char *text, SDL_Color textColor, int wrapWidth, int posX, int posY) 
{       //il fonction hehti, maghir matefhemha  hethi bil chat_GPT
    char *copy = strdup(text); //duplication
    char *token = strtok(copy, " ");
    char buffer[1024] = "";
    int lineWidth = 0;

    while (token != NULL) {
        int tokenWidth, tokenHeight;
        TTF_SizeText(font, token, &tokenWidth, &tokenHeight);

        if (lineWidth + tokenWidth >= wrapWidth) {
            
            SDL_Surface *lineSurface = TTF_RenderText_Blended(font, buffer, textColor);
            if (lineSurface) {
                SDL_Rect lineRect = {posX, posY, 0, 0};
                SDL_BlitSurface(lineSurface, NULL, screen, &lineRect);
                SDL_FreeSurface(lineSurface);
            }
            strcpy(buffer, ""); 
            lineWidth = 0;
            posY += tokenHeight; 
        }


        strcat(buffer, token);
        strcat(buffer, " "); 
        lineWidth += tokenWidth;

        token = strtok(NULL, " ");
    }

    if (strlen(buffer) > 0) {
        SDL_Surface *textSurface = TTF_RenderText_Blended(font, buffer, textColor);
        SDL_Rect textRect = {posX, posY, 0, 0};
        SDL_BlitSurface(textSurface, NULL, screen, &textRect);
        SDL_FreeSurface(textSurface);
    }

    free(copy);
}
int validator(enigme e){            //ken il jeueur jaweb bil shih walla le 
                                    //ken fet il wa9et walla le
    return e.reponse_joueur==e.solution&&
            e.duree_question>e.duree_reponse/1000;
}
void show_decision(enigme e,SDL_Surface*screen){
    SDL_Rect position={0,0};
    SDL_Surface*decision=NULL;
    if(validator(e))            //ken jewib bil shih
        decision=e.img_win;         //affichi you win
    else
        decision=e.img_fail;
    position.x-=(decision->w - screen->w)/2;        //centre ecran
    position.y-=(decision->h - screen->h) /2;       //centre ecran
    SDL_BlitSurface(decision,NULL,screen,&position);
    
    
}

void autre_question(enigme*enigme,char*nomfichier){
    if(enigme->autre_question==0)
        enigme->autre_question=SDL_GetTicks();
    if(SDL_GetTicks()-enigme->autre_question > enigme->temps_attendre)
        genererEnigme(enigme,nomfichier);
}
int*ajouter_question(int*tab,int*taille,int indice_question){
    if(tab==NULL)
        {
            tab=malloc(sizeof(int));
            *tab=indice_question;
            *taille=1;
        }else{
            tab=realloc(tab,(*taille+1)*sizeof(int));
            // printf("taille:tab::%d\t",*taille);
            *(tab+*taille)=indice_question;
            (*taille)++;
        }
    return tab;
}
void show_historique(int tab[],int size){
    printf("tab:\n");
    for (int i = 0; i<size; i++)
    {
        printf("\ti=%d | %d\n",i,tab[i]);
    }
    
}
void liberer_enigme(enigme*enigme){
    SDL_FreeSurface(enigme->background);
    SDL_FreeSurface(enigme->sprite_cadre);
    TTF_CloseFont(enigme->font_question);
    TTF_CloseFont(enigme->font_reponse);
    SDL_FreeSurface(enigme->img_fail);
    SDL_FreeSurface(enigme->img_win);
}