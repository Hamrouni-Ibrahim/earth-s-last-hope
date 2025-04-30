/**
 * @file minimap.h
 * @brief Déclarations des structures et fonctions pour la minimap, les obstacles, la collision et la sauvegarde.
 * @author Ibrahim Hamrouni
 * @version 1.0
 * @date 30 Avril 2025
 *
 * Ce fichier contient les définitions des constantes, structures et prototypes
 * pour gérer la minimap, le scrolling, les collisions, les obstacles, l’arrière-plan,
 * ainsi que les fonctions de sauvegarde/chargement de la partie.
 */

#ifndef MINIMAP_H
#define MINIMAP_H

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#define SCREEN_WIDTH 1920          /**< Largeur de la fenêtre */
#define SCREEN_HEIGHT 853          /**< Hauteur de la fenêtre */
#define MINIMAP_SCALE 4.0          /**< Échelle de réduction pour la minimap */
#define DIR_UP 0                   /**< Direction vers le haut */
#define DIR_DOWN 1                 /**< Direction vers le bas */
#define DIR_LEFT 2                 /**< Direction vers la gauche */
#define DIR_RIGHT 3                /**< Direction vers la droite */
#define SCROLL_MARGIN 150          /**< Marge de défilement autour du joueur */

/**
 * @struct Map
 * @brief Structure représentant la minimap.
 */
typedef struct {
    SDL_Surface *minimap;       /**< Surface de la minimap */
    SDL_Rect position;          /**< Position de la minimap sur l'écran */
    SDL_Rect miniSquare;        /**< Représentation du joueur sur la minimap */
    SDL_Surface *miniSquareImg; /**< Surface du curseur (miniSquare) */
} Map;

/**
 * @struct Obstacle
 * @brief Structure représentant un obstacle dans le jeu.
 */
typedef struct {
    SDL_Surface *image;     /**< Image de l'obstacle */
    SDL_Rect position;      /**< Position de l'obstacle dans le monde */
} Obstacle;

/**
 * @brief Récupère la couleur d’un pixel.
 * @param surface Surface SDL.
 * @param x Coordonnée X.
 * @param y Coordonnée Y.
 * @return Couleur du pixel.
 */
SDL_Color getpixel(SDL_Surface *surface, int x, int y);

/**
 * @brief Initialise la minimap.
 */
void initialiserMap(Map *map, char *minimapFile, int x, int y);

/**
 * @brief Affiche la minimap et le curseur.
 */
void afficherMap(Map map, SDL_Surface *screen, SDL_Rect camera);

/**
 * @brief Met à jour la position du curseur sur la minimap.
 */
void miseAJourMap(SDL_Rect pos, Map *map);

/**
 * @brief Libère les surfaces allouées pour la minimap.
 */
void libererMap(Map *map);

/**
 * @brief Détecte une collision AABB (bounding box).
 * @return 1 s'il y a collision, 0 sinon.
 */
int collisionBB(SDL_Rect box1, SDL_Rect box2);

/**
 * @brief Détecte une collision pixel-perfect.
 * @return 1 s'il y a collision, 0 sinon.
 */
int collisionPP(SDL_Surface *mask, SDL_Rect pos_mask, SDL_Rect pos_obj);

/**
 * @brief Initialise un obstacle avec son image et sa position.
 */
void initialiserObstacle(Obstacle *obstacle, char *obstacleFile, int x, int y);

/**
 * @brief Affiche un obstacle en tenant compte de la caméra.
 */
void afficherObstacle(Obstacle obstacle, SDL_Surface *screen, SDL_Rect camera);

/**
 * @brief Libère la mémoire de l'image de l'obstacle.
 */
void libererObstacle(Obstacle *obstacle);

/**
 * @brief Applique une surimpression rouge pour effet d’animation.
 */
void animerBackground(SDL_Surface *screen, SDL_Surface *redOverlay, int frameCount);

/**
 * @brief Effectue le scrolling de la caméra selon une direction.
 */
void scrollCamera(SDL_Rect *camera, int direction, int speed);

/**
 * @brief Affiche l’arrière-plan avec scrolling.
 */
void afficherBackgroundWithCamera(SDL_Surface *background, SDL_Surface *screen, SDL_Rect camera);

/**
 * @brief Sauvegarde la position du héros dans un fichier.
 */
void saveGame(SDL_Rect heroPos);

/**
 * @brief Charge la position du héros depuis un fichier.
 * @return 1 si succès, 0 sinon.
 */
int loadGame(SDL_Rect *heroPos);

/**
 * @brief Affiche un message de démarrage et attend un choix de l'utilisateur.
 * @return 1 pour charger une partie, 0 pour une nouvelle partie.
 */
int displayStartPrompt(SDL_Surface *screen);

#endif
