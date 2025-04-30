/**
 * @file minimap.c
 * @brief Gestion de la minimap, des obstacles, du background, des collisions et des sauvegardes.
 * @author Ibrahim Hamrouni
 * @version 1.0
 * @date 30 Avril 2025
 *
 * Ce fichier contient toutes les fonctions nécessaires pour gérer la minimap,
 * les obstacles, les collisions (AABB et pixel-perfect), le scrolling de la caméra,
 * et la sauvegarde/chargement de la position du héros.
 */

#include "minimap.h"
#include <SDL/SDL_ttf.h>
#include <stdlib.h>

/**
 * @brief Initialise la minimap.
 * @param map Pointeur vers la structure Map à initialiser.
 * @param minimapFile Chemin de l'image de la minimap.
 * @param x Position X d'affichage.
 * @param y Position Y d'affichage.
 */
void initialiserMap(Map *map, char *minimapFile, int x, int y) {
    map->minimap = IMG_Load(minimapFile);
    
    if (!map->minimap) {
        printf("Failed to load minimap image: %s\n", SDL_GetError());
        exit(1);
    }
    
    map->position.x = x;
    map->position.y = y;
    map->position.w = map->minimap->w;
    map->position.h = map->minimap->h;
    
    map->miniSquare.x = map->position.x;
    map->miniSquare.y = map->position.y;
    map->miniSquare.w = 5;
    map->miniSquare.h = 5;
    
    map->miniSquareImg = SDL_CreateRGBSurface(SDL_SWSURFACE, map->miniSquare.w, map->miniSquare.h, 32, 0, 0, 0, 0);
    Uint32 redDotColor = SDL_MapRGB(map->miniSquareImg->format, 0, 0, 0);
    SDL_FillRect(map->miniSquareImg, NULL, redDotColor);
}

/**
 * @brief Affiche la minimap et le curseur rouge (miniSquare).
 * @param map La structure Map contenant la minimap.
 * @param screen Surface de destination.
 * @param camera La caméra (non utilisée ici car la minimap est fixe).
 */
void afficherMap(Map map, SDL_Surface *screen, SDL_Rect camera) {
    SDL_BlitSurface(map.minimap, NULL, screen, &map.position);
   SDL_BlitSurface(map.miniSquareImg, NULL, screen, &map.miniSquare); 

}

/**
 * @brief Met à jour la position du curseur sur la minimap en fonction de la position réelle.
 * @param pos Position du joueur dans le monde.
 * @param map Pointeur vers la structure Map à mettre à jour.
 */
void miseAJourMap(SDL_Rect pos, Map *map) {
    map->miniSquare.x = map->position.x + (int)(pos.x / MINIMAP_SCALE);
    map->miniSquare.y = map->position.y + (int)(pos.y / MINIMAP_SCALE);
}

/**
 * @brief Libère la mémoire associée à la minimap.
 * @param map Pointeur vers la structure Map à libérer.
 */
void libererMap(Map *map) {
    if (map->minimap) SDL_FreeSurface(map->minimap);
    if (map->miniSquareImg) SDL_FreeSurface(map->miniSquareImg);
    map->minimap = NULL;
    map->miniSquareImg = NULL;
}

/**
 * @brief Détection de collision Axis-Aligned Bounding Box (AABB).
 * @param box1 Premier rectangle.
 * @param box2 Deuxième rectangle.
 * @return 1 s’il y a collision, 0 sinon.
 */
int collisionBB(SDL_Rect box1, SDL_Rect box2) {
    if (box1.x + box1.w < box2.x) return 0;
    if (box1.x > box2.x + box2.w) return 0;
    if (box1.y + box1.h < box2.y) return 0;
    if (box1.y > box2.y + box2.h) return 0;
    return 1;
}

/**
 * @brief Détection de collision pixel-perfect entre une surface masque et un objet.
 * @param mask Surface utilisée comme masque.
 * @param pos_mask Position du masque.
 * @param pos_obj Position de l’objet.
 * @return 1 s’il y a collision, 0 sinon.
 */
int collisionPP(SDL_Surface *mask, SDL_Rect pos_mask, SDL_Rect pos_obj) {
    SDL_Rect points[8];

    points[0].x = pos_obj.x; points[0].y = pos_obj.y;
    points[1].x = pos_obj.x + pos_obj.w / 2; points[1].y = pos_obj.y;
    points[2].x = pos_obj.x + pos_obj.w; points[2].y = pos_obj.y;
    points[3].x = pos_obj.x; points[3].y = pos_obj.y + pos_obj.h / 2;
    points[4].x = pos_obj.x + pos_obj.w; points[4].y = pos_obj.y + pos_obj.h / 2;
    points[5].x = pos_obj.x; points[5].y = pos_obj.y + pos_obj.h;
    points[6].x = pos_obj.x + pos_obj.w / 2; points[6].y = pos_obj.y + pos_obj.h;
    points[7].x = pos_obj.x + pos_obj.w; points[7].y = pos_obj.y + pos_obj.h;

    for (int i = 0; i < 8; i++) {
        int x = points[i].x;
        int y = points[i].y;
        SDL_Color color = getpixel(mask, x, y);
        if (color.r == 0 && color.g == 0 && color.b == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Récupère la couleur d’un pixel à une position donnée.
 * @param surface Surface SDL.
 * @param x Coordonnée X.
 * @param y Coordonnée Y.
 * @return La couleur du pixel.
 */
SDL_Color getpixel(SDL_Surface *surface, int x, int y) {
    SDL_Color color;
    Uint32 col = 0;
    char *pPosition = (char *) surface->pixels;
    pPosition += (surface->pitch * y);
    pPosition += (surface->format->BytesPerPixel * x);
    memcpy(&col, pPosition, surface->format->BytesPerPixel);
    SDL_GetRGB(col, surface->format, &color.r, &color.g, &color.b);
    return color;
}

/**
 * @brief Initialise un obstacle avec son image et sa position.
 * @param obstacle Pointeur vers l'obstacle.
 * @param obstacleFile Chemin de l'image.
 * @param x Position X.
 * @param y Position Y.
 */
void initialiserObstacle(Obstacle *obstacle, char *obstacleFile, int x, int y) {
    obstacle->image = IMG_Load(obstacleFile);
    if (!obstacle->image) {
        printf("Failed to load obstacle image: %s\n", SDL_GetError());
        exit(1);
    }
    obstacle->position.x = x;
    obstacle->position.y = y;
    obstacle->position.w = obstacle->image->w;
    obstacle->position.h = obstacle->image->h;
}

/**
 * @brief Affiche un obstacle à l’écran, en tenant compte de la caméra.
 * @param obstacle Obstacle à afficher.
 * @param screen Surface de l’écran.
 * @param camera Position actuelle de la caméra.
 */
void afficherObstacle(Obstacle obstacle, SDL_Surface *screen, SDL_Rect camera) {
    SDL_Rect destPos = {
        obstacle.position.x - camera.x,
        obstacle.position.y - camera.y,
        obstacle.position.w,
        obstacle.position.h
    };
    SDL_BlitSurface(obstacle.image, NULL, screen, &destPos);
}

/**
 * @brief Libère l’image d’un obstacle.
 * @param obstacle Pointeur vers la structure Obstacle.
 */
void libererObstacle(Obstacle *obstacle) {
    if (obstacle->image) SDL_FreeSurface(obstacle->image);
    obstacle->image = NULL;
}

/**
 * @brief Gère le déplacement de la caméra dans une direction donnée.
 * @param camera Pointeur vers la caméra.
 * @param direction Direction du déplacement (DIR_UP, DIR_DOWN, etc.).
 * @param speed Vitesse de déplacement.
 */
void scrollCamera(SDL_Rect *camera, int direction, int speed) {
    switch (direction) {
        case DIR_UP:    camera->y -= speed; if (camera->y < 0) camera->y = 0; break;
        case DIR_DOWN:  camera->y += speed; break;
        case DIR_LEFT:  camera->x -= speed; if (camera->x < 0) camera->x = 0; break;
        case DIR_RIGHT: camera->x += speed; break;
    }
}

/**
 * @brief Affiche un arrière-plan avec scrolling via la caméra.
 * @param background Surface de fond.
 * @param screen Surface de l’écran.
 * @param camera Position actuelle de la caméra.
 */
void afficherBackgroundWithCamera(SDL_Surface *background, SDL_Surface *screen, SDL_Rect camera) {
    SDL_Rect destRect = {-camera.x, -camera.y, background->w, background->h};
    SDL_BlitSurface(background, NULL, screen, &destRect);
}

/**
 * @brief Applique une animation rouge clignotante en surimpression.
 * @param screen Surface de l’écran.
 * @param redOverlay Surface de surimpression rouge.
 * @param frameCount Nombre d’images depuis le début.
 */
void animerBackground(SDL_Surface *screen, SDL_Surface *redOverlay, int frameCount) {
    if (frameCount % 10 < 5) {
        SDL_SetAlpha(redOverlay, SDL_SRCALPHA, 128);
        SDL_BlitSurface(redOverlay, NULL, screen, NULL);
    }
}

/**
 * @brief Sauvegarde la position du héros dans un fichier.
 * @param heroPos Position actuelle du héros.
 */
void saveGame(SDL_Rect heroPos) {
    FILE *file = fopen("savegame.txt", "w");
    if (file == NULL) {
        printf("Error opening save file for writing: %s\n", SDL_GetError());
        return;
    }
    fprintf(file, "%d %d", heroPos.x, heroPos.y);
    fclose(file);
}

/**
 * @brief Charge la position du héros depuis un fichier.
 * @param heroPos Pointeur vers la structure où stocker la position.
 * @return 1 si le chargement a réussi, 0 sinon.
 */
int loadGame(SDL_Rect *heroPos) {
    FILE *file = fopen("savegame.txt", "r");
    if (file == NULL) {
        printf("No save file found, starting new game.\n");
        return 0;
    }
    int x, y;
    if (fscanf(file, "%d %d", &x, &y) == 2) {
        heroPos->x = x;
        heroPos->y = y;
        fclose(file);
        return 1;
    }
    fclose(file);
    return 0;
}

/**
 * @brief Affiche un message d’accueil et attend une touche de l’utilisateur pour charger ou démarrer une partie.
 * @param screen Surface de l’écran.
 * @return 1 si chargement demandé, 0 sinon.
 */
int displayStartPrompt(SDL_Surface *screen) {
    // Initialize SDL_ttf
    if (TTF_Init() == -1) {
        printf("TTF_Init error: %s\n", TTF_GetError());
        return 0;
    }

    // Load font (ensure you have a .ttf font file in your project directory)
    TTF_Font *font = TTF_OpenFont("avocado.ttf", 36);
    if (!font) {
        printf("Failed to load font: %s\n", TTF_GetError());
        TTF_Quit();
        return 0;
    }

    // Create a black background surface
    SDL_Surface *textSurface = SDL_CreateRGBSurface(SDL_SWSURFACE, SCREEN_WIDTH, SCREEN_HEIGHT, 32, 0, 0, 0, 0);
    SDL_FillRect(textSurface, NULL, SDL_MapRGB(textSurface->format, 0, 0, 0));

    // Define text color (white)
    SDL_Color textColor = {255, 255, 255, 0};

    // Render text
    SDL_Surface *newGameText = TTF_RenderText_Solid(font, "Press N for new game", textColor);
    SDL_Surface *loadGameText = TTF_RenderText_Solid(font, "Press L to load", textColor);
    SDL_Surface *quitText = TTF_RenderText_Solid(font, "Press ESC to quit", textColor);

    if (!newGameText || !loadGameText || !quitText) {
        printf("Failed to render text: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_FreeSurface(textSurface);
        return 0;
    }

    // Position text on screen (centered vertically, spaced out)
    SDL_Rect newGamePos = {SCREEN_WIDTH / 2 - newGameText->w / 2, SCREEN_HEIGHT / 2 - 60, newGameText->w, newGameText->h};
    SDL_Rect loadGamePos = {SCREEN_WIDTH / 2 - loadGameText->w / 2, SCREEN_HEIGHT / 2, loadGameText->w, loadGameText->h};
    SDL_Rect quitPos = {SCREEN_WIDTH / 2 - quitText->w / 2, SCREEN_HEIGHT / 2 + 60, quitText->w, quitText->h};

    int choiceMade = 0;
    int loadGameChoice = 0;
    SDL_Event event;

    while (!choiceMade) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_n: loadGameChoice = 0; choiceMade = 1; break;
                    case SDLK_l: loadGameChoice = 1; choiceMade = 1; break;
                    case SDLK_ESCAPE:
                        SDL_FreeSurface(newGameText);
                        SDL_FreeSurface(loadGameText);
                        SDL_FreeSurface(quitText);
                        SDL_FreeSurface(textSurface);
                        TTF_CloseFont(font);
                        TTF_Quit();
                        SDL_Quit();
                        exit(0);
                    default: break;
                }
            }
        }

        // Draw text on textSurface
        SDL_BlitSurface(newGameText, NULL, textSurface, &newGamePos);
        SDL_BlitSurface(loadGameText, NULL, textSurface, &loadGamePos);
        SDL_BlitSurface(quitText, NULL, textSurface, &quitPos);

        // Blit textSurface to screen
        SDL_BlitSurface(textSurface, NULL, screen, NULL);
        SDL_Flip(screen);
        SDL_Delay(16);
    }

    // Cleanup
    SDL_FreeSurface(newGameText);
    SDL_FreeSurface(loadGameText);
    SDL_FreeSurface(quitText);
    SDL_FreeSurface(textSurface);
    TTF_CloseFont(font);
    TTF_Quit();

    return loadGameChoice;
}

