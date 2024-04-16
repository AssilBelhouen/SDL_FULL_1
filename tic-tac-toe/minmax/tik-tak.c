#include "tik-tak.h"



int main(int argc, char* argv[])
{
    // Initialize SDL
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();  
    SDL_Surface*screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 0, SDL_DOUBLEBUF);
    tik_tak(screen);
    
    // Cleanup
    SDL_Quit();
    return 0;
}

int tik_tak(SDL_Surface*screen){

    mini_game game;
    init_mini_game(&game);
    SDL_WM_SetCaption("Tik-Tak", NULL);
    while (game.game)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    game.game = 0;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                 //   printf("x:%d\ty:%d\n",event.button.x,event.button.y);
                    if (game.turn == 1) //ken il tour mta3 il joueur
                        handle_player_input(event.button.x,event.button.y,&game); // nverifiw ken il blassa hethika m3ibya walla le
                    break;
            }

        }
        if(game.turn==-1 && game.game_over == 0) //ken il jeu mizelt + tour mta3 il AI
                ai_make_move(&game);            
        
        animation(&game);        
        draw_board(game,screen);

        //*
        if(check_game_over(game)){

            int winner = check_win(game);
            if(winner){             //ken famma chkoun rebe7
                if (game.turn==-1) {            //AI rbi7
            //printf("AI Player (X) wins!\n");
                    if(game.start_animation ==0)        //il animation tebda
                    {
                        game.Zoom=0.6;
                        game.start_animation=1;
                        game.animation=SDL_GetTicks();
                    }
            show_result(&game,"AI Player (X) wins!",screen);
            game.game_over=1;
        }

            else if (game.turn==1) {
                if(game.start_animation == 0)
                        {
                            game.Zoom=0.3;
                            game.start_animation=1;
                            game.animation=SDL_GetTicks();
                        }
                game.game_over=1;
                show_result(&game,"player (O) wins!",screen);
                //printf("player (O) wins!\n");
            }
         
        } else {                    //ken mafama had rebi7 donc t3adloou
            game.game_over=1;
            show_result(&game,"Tie game!",screen);
            //printf("Tie game!\n");
        }

        }
        //*/
        SDL_Flip(screen);
        SDL_Delay(100);
    }
    
}

void init_mini_game(mini_game*game){
    for (int i = 0; i < SIZE; i++)
        for (int j = 0;j < SIZE;j++)
            game->game_board[i][j]=0;
    
    game->font=TTF_OpenFont("./src/font.ttf",86);  //taill mta3 il font tnajem tbdalha
    game->result_font=TTF_OpenFont("./src/Norse.ttf",30);
    game->background=IMG_Load("./src/tic-tac_sheet.png");
    game->background_bars=IMG_Load("./src/tic-tac.png");

    if(!game->font)printf("%s","X_O error\n");
    SDL_Color color={255,
                      0,
                      0
                      };
    game->o_img=TTF_RenderText_Blended(game->font,"O",color); //n7athrou il image mta3 il O
    game->result=NULL;
    color.g=255;
    color.b=255;
    game->x_img=TTF_RenderText_Blended(game->font,"X",color); //n7athrou il image mta3 X
    if(!game->background)printf("%s","background error\n");
    if(!game->o_img)printf("%s","o_img error\n");
    if(!game->x_img)printf("%s","x_img error\n");

    game->number_animation_background=0;        //awel taswira mta3 il animation fil spritesheet
    game->timer_animation=SDL_GetTicks();       //chrono mmta3 il animation yebda
    game->turn=1;                               //joueur yebda
    game->game=1;                               //boucle de jeu
    game->pos_screen.x=0;
    game->pos_screen.y=0;
    game->pos_result.x=150;                     //position mta3 il affichage mta3 resultat
    game->pos_result.y=400;
    game->game_over=0;
    game->start_animation=0;                    
    game->Zoom=0.3;
    game->score=0;                              //tache blanch
}
// Function declarations

void animation(mini_game*game){
    if(SDL_GetTicks()-game->number_animation_background>250){   //koul 250 milli sec background tetbadel
        //printf("%d\n",game->number_animation_background);
        game->number_animation_background++;
        game->timer_animation=SDL_GetTicks();
        if(game->number_animation_background>=36) //ken fetit 36 il animation t3awid milloul
         game->number_animation_background=0;
    }
}
void draw_board(mini_game game,SDL_Surface*screen)
{
    int width=game.background->w/8;     //8 tsawer fard ligne
    int height=game.background->h/6;    //6 tsawer fard cologne
    //width mta3 taswira wahda = 3oreth spritesheet / 8
    SDL_Rect animation={
        width*(game.number_animation_background%8), //awel taswira il x=0 , taswira ili ba3dha x= x le9dima + 3oreth
        height*(game.number_animation_background/8), // kit ki taswira tfout il 8 ma3netha ahna fil taswira ili fi ligne ili ba3dha
        width,
        height
    };
    SDL_BlitSurface(game.background,&animation,screen,&game.pos_screen);        //affichage mta3 il background
    SDL_BlitSurface(game.background_bars,NULL,screen,&game.pos_screen);         //affichage mta3 il bar
//    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 0, 0, 0));
    for (int i = 0; i < SIZE; i++)
        for (int j = 0;j<SIZE;j++)      //na3mlou parcour 3ala tableau kemil
        {
            SDL_Rect pos={
                
                    50+game.pos_screen.x+ j * SPACE_X,  //position mta3 il X wala O
                    50+game.pos_screen.y+ i * SPACE_Y
                };
            if(game.game_board[i][j]==1)        //ken fil cas hethika 3abeha il joueur
                SDL_BlitSurface(game.o_img,NULL,screen,&pos);       //yaffichi O
            
            else if(game.game_board[i][j]==-1)
                SDL_BlitSurface(game.x_img,NULL,screen,&pos);           //sinon il X
            
        }
}

void show_result(mini_game*game,char*result,SDL_Surface*screen){
    game->color_result.r=255;
    game->color_result.g=0;
    game->color_result.b=255;
    game->pos_result.x=screen->w/3;
    game->pos_result.y=screen->h/3;
    if(game->result)
        SDL_FreeSurface(game->result);
game->result=TTF_RenderText_Blended(game->result_font,result,game->color_result);
    
    if(check_win(*game)&&game->turn==-1){   //ken famma chkoun rbi7 + ili rbi7 AI
        if(SDL_GetTicks()-game->animation>200){ //koul 200 fil animation
            if(game->Zoom>2)
                game->Zoom=2;
            game->Zoom+=0.3;
            game->animation=SDL_GetTicks();         //tsir ZOOM
        }
        game->result=rotozoomSurface(game->result,0,game->Zoom,0);
    }
    else if(check_win(*game)&&game->turn==1){   //ken rbi7 il joueur
        if(SDL_GetTicks()-game->animation>50){
            game->result=rotozoomSurface(game->result,game->Zoom,2,0); //tsir rotation
            game->Zoom+=30;
        } //!RQ: les parametre mta3 fonction hethi==> rotozoomSurface(il image,angle mta3 rotation,ZOOM,0)
            //il variable game->Zoom sta3maltou fil Zoom w fil rotation just bich mano93edich ndeclari variable e5ir
    }
   
SDL_BlitSurface(game->result,NULL,screen,&game->pos_result);
}
void handle_player_input(int x, int y,mini_game*game){  //hethi il fonction tverifi il input mta3 il joueur
   int clicked=0;
   int row=0,col=0;
    for (int i = 0; i < SIZE; i++){
        for (int j = 0;j <SIZE;j++){
            printf("%d\t",game->game_board[i][j]);
        }printf("\n");  
    }
   for (int i = 0; i <SIZE; i++)
    for (int j = 0;j < SIZE;j++)
    {
        if((y>game->pos_screen.y+(j*SPACE_Y))&&(y<game->pos_screen.y+(j+1)*SPACE_Y))
            if((x>game->pos_screen.x+(i*SPACE_X))&&(x<game->pos_screen.x+(i+1)*SPACE_X))
            {   //ken il click fi wost il cas 
                if(game->game_board[j][i]==0) // ken il blassa hethika vergha (== 0 )
                        {
                            clicked=1;
                            row=j;
                            col=i;
                            break;
                        }
            }
    }
   

    if(clicked==0)return;     //ken liclick saret mais il cas hethika deja m3ibya ==> maysir chay
    game->game_board[row][col] = game->turn; //ken liblassa fergha n3abyouha bil valeur mta3 il joueur

    //*
    int result = check_game_over(*game); //nverifiw wfat il game walla le
    if (result) {
        game->game_over = 1;        //ken eyh toufa il game
        return;
    }
    //*/
      game->turn=-1;                //sinon il twalli tour lil AI
}
int ai_make_move(mini_game*game)    //il concept mta3 il AI hetha howa ytesti les possibilites il koul
{                                   //yjareb liblayess il koul wkoul marra ya3mel evaluation lil tawla
    int best_score = -1000;         // wi chouf ahsen score fil les possibilites 
    int best_row = -1;
    int best_col = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->game_board[i][j] == 0) {      //keni blassa fergha bich il AI ytesteha ken il choix behi walla le
                game->game_board[i][j] = 1;         //puisque hiya fergha y3abeha 
                int score = minmax(0, game->turn,game); //minba3d ya3mel il score recursivement(ysupposi ili joueur zeda l3ab zeda)
                game->game_board[i][j] = 0;             //ba3d ma3mal prediction y3awed yfase5 il test mte3ou
                if (score > best_score) {               //ken il score mta3 il choix hetha 5ir mil lo5rin ==> y7otha a7sen choix
                    best_score = score;
                    best_row = i;                       //n9aydou a7sen choix
                    best_col = j;
                }
            }
        }
    }
    game->game_board[best_row][best_col] = game->turn;      //matala3 a7sen choix yemchi yal3abha
    int result = check_game_over(*game);                    //nverifiw ken il jeu wfat walla le
    if (result) {
        game->game_over = 1;
        return 0;
    }
    game->turn=1;                                           //tour mta3 il joueur

    return 1;
}
int check_game_over(mini_game game){
    if(check_win(game)==0) //ken mafama had  rebi7
    {
    for (int i = 0; i < SIZE; i++)          //nverifi ken mizel famma blayess walla le
        for (int j = 0; j < SIZE; j++)
            if(game.game_board[i][j]==0)
                return 0;
    }
    return 1;
}







int evaluate_game_state(mini_game game)     //hethi te7seb il score mta3 il tawla
{
    // nverifi ligne 
    for (int i = 0; i < SIZE; i++) {
        int row_sum = 0;
        for (int j = 0; j < SIZE; j++) {
            row_sum += game.game_board[i][j];
        }
        if (row_sum == SIZE) {
            return 10;
        } else if (row_sum == -SIZE) {
            return -10;
        }
    }
    
    // nverifi colonne
    for (int j = 0; j < SIZE; j++) {
        int col_sum = 0;
        for (int i = 0; i < SIZE; i++) {
            col_sum += game.game_board[i][j];
        }
        if (col_sum == SIZE) {
            return 10;
        } else if (col_sum == -SIZE) {
            return -10;
        }
    }
    
    int diag1=0,diag2=0;
    // les diagonals
    for (int i = 0; i < SIZE; i++)
    {
        diag1+=game.game_board[i][i];
        diag2+=game.game_board[SIZE-1-i][i];
    }
    
   // int diag1_sum = game.game_board[0][0] + game.game_board[1][1] + game.game_board[2][2];
   // int diag2_sum = game.game_board[0][2] + game.game_board[1][1] + game.game_board[2][0];
   
    if (diag1 == SIZE || diag2== SIZE) {
        return 10;
    } else if (diag1 == -SIZE || diag2 == -SIZE) {
        return -10;
    }
    
    // No winner yet
    return 0;
}

int minmax(int depth,int player,mini_game*game)
{
    int game_state = evaluate_game_state(*game); //nverifiw score mta3 il tawla
    if (game_state == 10) {                 //ken il joueur rbi7
        return game_state - depth;
    } else if (game_state == -10) {         //ken il AI rbi7
        return game_state + depth;
    } else if (game->game_over) {           //jeu wfat?
        return 0;
    }
    if (depth == MAX_DEPTH) {               //wsilna lil max mta3 prediction
        return 0;
    }
    
    // Recursive case: explore all possible moves and choose the best one
    int best_score;
    if (player == -1) {
        best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->game_board[i][j] == 0) {
                    game->game_board[i][j] =player; //nsupposiw il joueur l3ab fil blaca hethika
                    int score = minmax(depth + 1, -player,game);
                    game->game_board[i][j] = 0;
                    if (score > best_score) {
                        best_score = score;
                    }
                }
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->game_board[i][j] == 0) {
                    game->game_board[i][j] = player;
                    int score = minmax(depth + 1, -player,game);
                    game->game_board[i][j] = 0;
                    if (score < best_score) {
                        best_score = score;
                    }
                }
            }
        }
    }
    
    return best_score;
}//    tfarej fil video khir        https://youtu.be/l-hh51ncgDI





int check_win(mini_game game)
{   //ligne
    for (int i = 0; i < SIZE; i++) {
        int win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (game.game_board[i][j] != game.turn) {
                win = 0;
                break;
            }
        }
        if (win)
        {
            return 1;
        }
    }//colonne
    for (int i = 0; i < SIZE; i++) {
        int win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (game.game_board[j][i] != game.turn) {
                win = 0;
                break;
            }
        }
        if (win)
        {    
            return 1;
        }
        
    }
    //diagonal
    int win = 1;
    for (int i = 0; i <SIZE; i++) {
        if (game.game_board[i][i] != game.turn) {
            win = 0;
            break;
        }
    }
    if (win) 
        {
            return 1;
        }
    win=1;
    //diag
    for (int i = 0; i <SIZE; i++) {
        if (game.game_board[i][SIZE-1-i] != game.turn) {
            win = 0;
            break;
        }
    }
    if (win) 
        {

            return 1;
        }
    return 0;
}