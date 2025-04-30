/**
 * @file main.c
 * @brief Programme principal du jeu utilisant SDL avec minimap, scrolling, obstacles et sauvegarde.
 * @author Ibrahim Hamrouni
 * @version 1.0
 * @date 30 Avril 2025
 *
 * Ce programme initialise les ressources du jeu (fond, masque de collision, héros, obstacles, minimap),
 * gère les déplacements du joueur avec scrolling automatique, la détection de collisions AABB et pixel-perfect,
 * et permet la sauvegarde et le chargement de la position du joueur.
 */

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include "minimap.h"
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 1920     /**< Largeur de la fenêtre */
#define SCREEN_HEIGHT 853     /**< Hauteur de la fenêtre */
#define SCROLL_MARGIN 200     /**< Marge de déclenchement du scrolling autour du héros */

/**
 * @brief Point d'entrée du programme.
 * 
 * Ce main initialise SDL, charge les ressources nécessaires,
 * affiche un menu de démarrage, gère les entrées utilisateur,
 * détecte les collisions et effectue les rendus à l'écran.
 * 
 * @param argc Nombre d'arguments
 * @param argv Tableau des arguments
 * @return 0 si succès, 1 sinon
 */
int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) == -1) {
        printf("SDL initialization error: %s\n", SDL_GetError());
        return 1;
    }
    
    SDL_Surface *screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!screen) {
        printf("Screen creation error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Surface *background = IMG_Load("bg.jpg");
    if (!background) {
        printf("Failed to load background image: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Surface *mask = IMG_Load("masque.png");
    if (!mask) {
        printf("Failed to load collision mask: %s\n", SDL_GetError());
        SDL_FreeSurface(background);
        SDL_Quit();
        return 1;
    }
    
    SDL_Surface *redOverlay = SDL_CreateRGBSurface(SDL_SWSURFACE, SCREEN_WIDTH, SCREEN_HEIGHT, 32, 0, 0, 0, 0);
    SDL_FillRect(redOverlay, NULL, SDL_MapRGB(redOverlay->format, 255, 0, 0));
    if (!redOverlay) {
        printf("Failed to create red overlay: %s\n", SDL_GetError());
        SDL_FreeSurface(background);
        SDL_FreeSurface(mask);
        SDL_Quit();
        return 1;
    }
    
    SDL_Rect camera = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    int worldWidth = background->w;
    int worldHeight = background->h;
    
    Map map;
    Obstacle obstacle;
    
    SDL_Surface *heroImg = IMG_Load("hero.png");
    if (!heroImg) {
        printf("Failed to load hero image: %s\n", SDL_GetError());
        SDL_FreeSurface(background);
        SDL_FreeSurface(mask);
        SDL_FreeSurface(redOverlay);
        SDL_Quit();
        return 1;
    }
    
    SDL_Rect heroPos;
    heroPos.w = heroImg->w;
    heroPos.h = heroImg->h;
    
    // Affiche le menu de démarrage (nouvelle partie ou chargement)
    int shouldLoad = displayStartPrompt(screen);
    if (shouldLoad && loadGame(&heroPos)) {
        printf("Loaded game from save file.\n");
    } else {
        heroPos.x = 100;
        heroPos.y = 100;
        printf("Starting new game.\n");
    }
    
    initialiserMap(&map, "mini2.jpg", 570, 0);
    initialiserObstacle(&obstacle, "obstacle.png", 2500, 460);
    
    int running = 1;
    SDL_Event event;
    int animationEnCours = 0;
    int frameCount = 0;
    int speed = 20;
    int scrollSpeed = 15;
    SDL_EnableKeyRepeat(60, 60);
    
    while (running) {
        // Gestion des entrées utilisateur
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            running = 0;
                            break;
                        case SDLK_UP:
                            heroPos.y -= speed;
                            break;
                        case SDLK_DOWN:
                            heroPos.y += speed;
                            break;
                        case SDLK_LEFT:
                            heroPos.x -= speed;
                            break;
                        case SDLK_RIGHT:
                            heroPos.x += speed;
                            break;
                        case SDLK_s:
                            saveGame(heroPos);
                            printf("Game saved.\n");
                            break;
                    }
                    break;
            }
        }
        
        // Empêcher le héros de sortir du monde
        if (heroPos.x < 0) heroPos.x = 0;
        if (heroPos.y < 0) heroPos.y = 0;
        if (heroPos.x + heroPos.w > worldWidth)
            heroPos.x = worldWidth - heroPos.w;
        if (heroPos.y + heroPos.h > worldHeight)
            heroPos.y = worldHeight - heroPos.h;
        
        // Ajustement de la caméra en fonction du héros
        if (heroPos.x - camera.x < SCROLL_MARGIN) {
            camera.x = heroPos.x - SCROLL_MARGIN;
        } else if (heroPos.x - camera.x > SCREEN_WIDTH - SCROLL_MARGIN - heroPos.w) {
            camera.x = heroPos.x - (SCREEN_WIDTH - SCROLL_MARGIN - heroPos.w);
        }
        
        if (heroPos.y - camera.y < SCROLL_MARGIN) {
            camera.y = heroPos.y - SCROLL_MARGIN;
        } else if (heroPos.y - camera.y > SCREEN_HEIGHT - SCROLL_MARGIN - heroPos.h) {
            camera.y = heroPos.y - (SCREEN_HEIGHT - SCROLL_MARGIN - heroPos.h);
        }
        
        if (camera.x < 0) camera.x = 0;
        if (camera.y < 0) camera.y = 0;
        if (camera.x > worldWidth - SCREEN_WIDTH) camera.x = worldWidth - SCREEN_WIDTH;
        if (camera.y > worldHeight - SCREEN_HEIGHT) camera.y = worldHeight - SCREEN_HEIGHT;
        
        // Dessin de la scène
        SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 0, 0, 0));
        
        SDL_Rect maskPos = {0, 0, mask->w, mask->h};
        if (collisionPP(mask, maskPos, heroPos)) {
            heroPos.y -= 20;
        }
        
        if (collisionBB(heroPos, obstacle.position)) {
            animationEnCours = 1;
        } else {
            animationEnCours = 0;
        }
        
        miseAJourMap(heroPos, &map);
        
        afficherBackgroundWithCamera(background, screen, camera);
        afficherMap(map, screen, camera);
        
        SDL_Rect heroScreenPos = {
            heroPos.x - camera.x,
            heroPos.y - camera.y,
            heroPos.w,
            heroPos.h
        };
        SDL_BlitSurface(heroImg, NULL, screen, &heroScreenPos);
        
        afficherObstacle(obstacle, screen, camera);
        
        if (animationEnCours) {
            animerBackground(screen, redOverlay, frameCount);
        }
        
        SDL_Flip(screen);
        SDL_Delay(16);
        frameCount++;
    }
    
    // Libération des ressources
    libererMap(&map);
    libererObstacle(&obstacle);
    SDL_FreeSurface(heroImg);
    SDL_FreeSurface(background);
    SDL_FreeSurface(mask);
    SDL_FreeSurface(redOverlay);
    
    SDL_Quit();
    return 0;
}

