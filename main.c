#include "header.h"
int main(int argc, char** argv) {
    GameData game;
    int currentScreen = 1;
    int quitter = 1;

    if (!initSDL(&game) || !loadAssets(&game)) {
        cleanup(&game);
        return 1;
    }

    while (quitter) {
        handleEvents(&game, &currentScreen, &quitter);

        if (currentScreen == 1) {
            renderScreen1(&game);
        } else if (currentScreen == 2) {
            renderScreen2(&game);
        }

        SDL_Flip(game.ecran);
    }
   

    cleanup(&game);
    return 0;
} 
