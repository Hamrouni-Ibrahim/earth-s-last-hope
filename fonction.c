#include "header.h"
#include <stdio.h>


int initSDL(GameData *game) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        printf("Erreur SDL : %s\n", SDL_GetError());
        return 0;
    }

    if (TTF_Init() < 0) {
        printf("Erreur SDL_ttf : %s\n", TTF_GetError());
        return 0;
    }
   
       if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur audio : %s\n", Mix_GetError());
        return 0;	
    }

    game->ecran = SDL_SetVideoMode(1280, 720, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!game->ecran) {
        printf("Erreur fenêtre : %s\n", SDL_GetError());
        return 0;
      
    }
    TTF_Init();

    return 1;
}


int loadAssets(GameData *game) {
    game->image1 = IMG_Load("meilleur score 1.png");
    if (!game->image1) {
        printf("Erreur image test.jpg : %s\n", IMG_GetError());
        return 0;
    }

    game->image2 = IMG_Load("score.jpg");
    if (!game->image2) {
        printf("Erreur image score.jpg : %s\n", IMG_GetError());
        return 0;
    }

    game->scoreMusic=Mix_LoadMUS("music.mp3");
    if (!game->scoreMusic) {
        printf("Erreur musique music.mp3 : %s\n", Mix_GetError());
        return 0;
    }
    game->buttonmusic=Mix_LoadWAV("buttonclick.wav");
    if (!game->buttonmusic){
    printf("Erreur chargement son : %s\n", Mix_GetError());
    return 0;
}
    game->button[0]=IMG_Load("confirm1.png");
    game->button[1]=IMG_Load("confirm 2.png");
    game->button2[0]=IMG_Load("buttonquiter 2(1).png");
    game->button2[1]=IMG_Load("buttonquitter1(1).png");
    game->buttonmusic2=Mix_LoadWAV("quit.wav");
    game->button3[0]=IMG_Load("back11.png");
    game->button3[1]=IMG_Load("back2.png");
    TTF_Font *police=TTF_OpenFont("arial.ttf",40);
    SDL_Color couleurdetext={0,0,0};

    game->surfacetext=TTF_RenderText_Solid(police,"ENTER YOUR NAME :",couleurdetext);
    memset(game->userInput, 0, MAX_INPUT_LENGTH);  


    return 1;
}



void handleEvents(GameData *game, int *currentScreen, int *quitter) {
    int *lastKey = 0;
    int i = 0;
    int indice_ecran;
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                *quitter = 0;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    *quitter = 0;
                } else if (event.key.keysym.sym == SDLK_RETURN && *currentScreen == 1) {
                    *currentScreen = 2;
                   
                } else if (event.key.keysym.sym == SDLK_BACKSPACE) {
                 
                    int len = strlen(game->userInput);
                    if (len > 0) {
                        game->userInput[len - 1] = '\0';
                    }
                } else if (event.key.keysym.sym >= SDLK_SPACE && event.key.keysym.sym <= SDLK_z) {
                    
                    int len = strlen(game->userInput);
                    if (len < MAX_INPUT_LENGTH - 1) {  
                        game->userInput[len] = (char)event.key.keysym.sym;
                        game->userInput[len + 1] = '\0';
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    int mouseX = event.button.x;
                    int mouseY = event.button.y;

                    if (*currentScreen == 1 && mouseX >= 850 && mouseX <= 1200 && mouseY >= 400 && mouseY <= 600) {
                        *currentScreen = 2;
                       
                       
                    }

                    if (mouseX >= 720 && mouseX <= 720 + game->buttonAreaquit.w &&
                        mouseY >= 400 && mouseY <= 400 + game->buttonAreaquit.h) {
                        *quitter = 0;
                    }
                }
                break;
        }
    }
}







void renderScreen1(GameData *game) {
    SDL_Rect position = {0, 0, game->image1->w, game->image1->h};
    SDL_BlitSurface(game->image1, NULL, game->ecran, &position);

    game->textarea.x = 160;
    game->textarea.y = 80;
    game->textarea.w = 80;
    game->textarea.h = 80;

   
    SDL_BlitSurface(game->surfacetext, NULL, game->ecran, &game->textarea);


    TTF_Font *font = TTF_OpenFont("arial.ttf", 40);
    SDL_Color textColor = {0, 0, 0};  
    SDL_Surface *inputSurface = TTF_RenderText_Solid(font, game->userInput, textColor);
    SDL_Rect inputPosition = {350, 270};  
    SDL_BlitSurface(inputSurface, NULL, game->ecran, &inputPosition);
    SDL_FreeSurface(inputSurface);
    
    
    game->buttonArea.x = 700;
    game->buttonArea.y = 350;
    game->buttonArea.w = 80;
    game->buttonArea.h = 80;

    if (collision_avec_souris(game, game->buttonArea) == 0) {
        SDL_BlitSurface(game->button[0], NULL, game->ecran, &game->buttonArea);
    } else {
        SDL_BlitSurface(game->button[1], NULL, game->ecran, &game->buttonArea);
        Mix_PlayChannel(-1, game->buttonmusic, 0);
    }
}



void renderScreen2(GameData *game) {
    SDL_Rect position = {0, 0, game->image2->w, game->image2->h};
    SDL_BlitSurface(game->image2, NULL, game->ecran, &position);
    game-> buttonAreaquit.x =720;
    game-> buttonAreaquit.y = 400;
    game-> buttonAreaquit.w = 80;  
    game-> buttonAreaquit.h = 80;
    game->buttonback.x=-700;
    game->buttonback.y=400;
    game->buttonback.w=80;
    game->buttonback.h=80;
    if (collision_avec_souris2(game,game->buttonAreaquit) == 0) {
       
        SDL_BlitSurface(game->button2[0], NULL, game->ecran, &game->buttonAreaquit);
    } else {
        SDL_BlitSurface(game->button2[1], NULL, game->ecran, &game->buttonAreaquit);
         Mix_PlayChannel(-1, game->buttonmusic2, 0);
    }
     if (collision_avec_souris3(game,game->buttonback) == 0) {
       
        SDL_BlitSurface(game->button3[0], NULL, game->ecran, &game->buttonback);
    } else {
        SDL_BlitSurface(game->button3[1], NULL, game->ecran, &game->buttonback);
         Mix_PlayChannel(-1, game->buttonmusic2, 0);
    }
     

}
int collision_avec_souris(GameData *game, SDL_Rect pos_btn) {
    int x_souris, y_souris;
    SDL_GetMouseState(&x_souris, &y_souris);

    if (x_souris >= 850 && x_souris <= 1200 &&
        y_souris >= 400 && y_souris <= 600) {
        
        
            Mix_PlayChannel(-1, game->buttonmusic, 0);
            
             
        
        return 1;  
    } else { 
      
       
        return 0;  
    }
}
int collision_avec_souris2(GameData *game, SDL_Rect pos_btn) {
    int x_souris, y_souris;
    SDL_GetMouseState(&x_souris, &y_souris);

    if (x_souris >=850 && x_souris <= 1200 &&
        y_souris >= 550 && y_souris <= 600) {
        
        
            Mix_PlayChannel(-1, game->buttonmusic2, 0);
            
             
        
        return 1;  
    } else { 
      
       
        return 0;  
    }
}
int collision_avec_souris3(GameData *game, SDL_Rect pos_btn) {
    int x_souris, y_souris;
    SDL_GetMouseState(&x_souris, &y_souris);

    if (x_souris >=-180 && x_souris <= 260&&
        y_souris >= 500 && y_souris <=620) {
        
        
            Mix_PlayChannel(-1, game->buttonmusic2, 0);
            
             
        
        return 1;  
    } else { 
      
       
        return 0;  
    }
}



void cleanup(GameData *game) {
    if (game->scoreMusic) Mix_FreeMusic(game->scoreMusic);
    Mix_CloseAudio();
    
    if (game->image1) SDL_FreeSurface(game->image1);
    if (game->image2) SDL_FreeSurface(game->image2);
    if (game->ecran) SDL_FreeSurface(game->ecran);
    SDL_FillRect(game->ecran, &game->buttonArea, SDL_MapRGB(game->ecran->format, 0, 0, 255));
    if (game->buttonmusic) Mix_FreeChunk(game->buttonmusic);
    if (game->surfacetext) SDL_FreeSurface(game->surfacetext);
    
    TTF_Quit();
    SDL_Quit();
    }
