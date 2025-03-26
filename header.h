
#ifndef HEADER_H
#define HEADER_H 

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_ttf.h>
#define MAX_INPUT_LENGTH 100
typedef struct{
    SDL_Surface *ecran;
    SDL_Surface *image1;
    SDL_Surface *image2;
    SDL_Surface *button[2];
    Mix_Music *scoreMusic;  
    Mix_Chunk *buttonmusic;
    Mix_Chunk *buttonmusic2; 
    SDL_Rect buttonArea;
    SDL_Surface *button2[2];
    SDL_Rect buttonAreaquit;
    int btn_selectionner;
    int hoverPlayed;   
    SDL_Surface *button3[2];
    SDL_Rect buttonback;
    SDL_Surface*surfacetext;
    SDL_Rect textarea;
    char userInput[20];
}GameData;

int initSDL(GameData *game);
int loadAssets(GameData *game);
void handleEvents(GameData *game, int *currentScreen, int *quitter);
void renderScreen1(GameData *game);
void renderScreen2(GameData *game);
void cleanup(GameData *game);
int collision_avec_souris(GameData *game, SDL_Rect pos_btn);
int collision_avec_souris2(GameData *game, SDL_Rect pos_btn);
int collision_avec_souris3(GameData *game, SDL_Rect pos_btn);
#endif
