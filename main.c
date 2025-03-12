#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include "menu.h"

int main(int argc, char **argv) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

    SDL_Surface *ecran = SDL_SetVideoMode(1920, 1080, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        //printf("Erreur de création de la fenêtre : %s\n", SDL_GetError());
        return 1;
    }

    // Initialize menu
    Menu1 *menu1 = malloc(sizeof(Menu1));
    Menu2 *menu2 = malloc(sizeof(Menu2));
    Menu3 *menu3 = malloc(sizeof(Menu3));
    Menu4 *menu4 = malloc(sizeof(Menu4));
    Menu5 *menu5 = malloc(sizeof(Menu5));
    Menu6 *menu6 = malloc(sizeof(Menu6));

    // Check if memory allocation was successful
    if (!menu1 || !menu2 || !menu3 || !menu4 || !menu5 || !menu6) {
        //printf("Failed to allocate memory for menus\n");
        SDL_Quit();
        return 1;
    }

    // Initialize all menu pointers to NULL
    memset(menu1, 0, sizeof(Menu1));
    memset(menu2, 0, sizeof(Menu2));
    memset(menu3, 0, sizeof(Menu3));
    memset(menu4, 0, sizeof(Menu4));
    memset(menu5, 0, sizeof(Menu5));
    memset(menu6, 0, sizeof(Menu6));

    SDL_Event event;
    int mx = 0, my = 0, mx1 = 0, my1 = 0, mx2 = 0, my2 = 0, mx3 = 0, my3 = 0, mx4 = 0, my4 = 0;
    int quitter = 0;
    int indice_ecran = 0;
    int c = 0, c1 = 0, c2 = 0, c3 = 0, c4 = 0;

    init_menu1(menu1);
    
    while (!quitter) {
        switch (indice_ecran) {
            case 0:
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_QUIT) {
                        quitter = 1;
                        break;
                    }
                    if (event.type == SDL_MOUSEMOTION) {
                        mx = event.motion.x;
                        my = event.motion.y;
                    }
                    if (event.type == SDL_MOUSEBUTTONDOWN) {
                        int mbx = event.button.x;
                        int mby = event.button.y;
                        
                        if (event.button.button == SDL_BUTTON_LEFT) {  // Left click
                            collision(mbx, mby, menu1->posj, menu1->imgj, &c);
                            if (c == 1) {
                                // Play Screen
                                if (menu1->clickSound) {
                                    Mix_PlayChannel(-1, menu1->clickSound, 0);
                                }
                                memset(menu2, 0, sizeof(Menu2));  // Reset menu2 before initialization
                                init_menu2(menu2);
                                indice_ecran = 1;
                                break;
                            }
                            collision(mbx, mby, menu1->poso, menu1->imgo, &c);
                            if (c == 1) {
                                // Options Screen
                                if (menu1->clickSound) {
                                    Mix_PlayChannel(-1, menu1->clickSound, 0);
                                }
                                memset(menu6, 0, sizeof(Menu6));  // Reset menu6 before initialization
                                init_menu6(menu6);
                                indice_ecran = 5;
                                break;
                            }
                            collision(mbx, mby, menu1->posm, menu1->imgm, &c);
                            if (c == 1) {
                                if (menu1->clickSound) {
                                    Mix_PlayChannel(-1, menu1->clickSound, 0);
                                }  // Reset menu4 before initialization
                                init_menu4(menu4);
                                indice_ecran = 3;
                                break;
                            }
                            collision(mbx, mby, menu1->posh, menu1->imgh, &c);
                            if (c == 1) {
                                Mix_PlayChannel(-1, menu1->clickSound, 0);
                                break;
                            }
                            collision(mbx, mby, menu1->posq, menu1->imgq, &c);
                            if (c == 1) {
                                Mix_PlayChannel(-1, menu1->clickSound, 0);
                                quitter = 1;
                                break;
                            }
                        }
                    }
                    if (event.type == SDL_KEYDOWN) {
                        if (event.key.keysym.sym == SDLK_ESCAPE) {
                            Mix_PlayChannel(-1, menu1->clickSound, 0);
                            quitter = 1;
                            break;
                        }
                        if (event.key.keysym.sym == SDLK_j) {
                            Mix_PlayChannel(-1, menu1->clickSound, 0);
                            init_menu2(menu2);
                            indice_ecran = 1;
                            break;
                        }
                        if (event.key.keysym.sym == SDLK_o) {
                            Mix_PlayChannel(-1, menu1->clickSound, 0);
                            init_menu6(menu6);
                            indice_ecran = 5;
                            break;
                        }
                        if (event.key.keysym.sym == SDLK_m) {
                            Mix_PlayChannel(-1, menu1->clickSound, 0);
                            init_menu4(menu4);
                            indice_ecran = 3;
                            break;
                        }
                        if (event.key.keysym.sym == SDLK_q) {
                            Mix_PlayChannel(-1, menu1->clickSound, 0);
                            quitter = 1;
                            break;
                        }
                    }
                }
                // Check menu1 resources before rendering
                int h;
                // Detect hover states with NULL checks
                collision(mx, my, menu1->posj, menu1->imgj, &h);
                update_button1(menu1, h, 0);
                collision(mx, my, menu1->poso, menu1->imgo, &h);
                update_button1(menu1, h, 1);
                collision(mx, my, menu1->posm, menu1->imgm, &h);
                update_button1(menu1, h, 2);
                collision(mx, my, menu1->posh, menu1->imgh, &h);
                update_button1(menu1, h, 3);
                collision(mx, my, menu1->posq, menu1->imgq, &h);
                update_button1(menu1, h, 4);
                afficher_menu1(menu1, ecran);
                break;
                
            case 1:
                handle_menu2(&event, menu2, menu3, &indice_ecran);
                afficher_menu2(*menu2, ecran);
                break;
                
            case 2:
                
                
                handle_menu3(&event, menu3, menu1, menu4, &indice_ecran);
                afficher_menu3(*menu3, ecran);
                break;
                
            case 3:
                handle_menu4(&event, menu4, menu1, menu5, &indice_ecran,&quitter);
                afficher_menu4(menu4, ecran);
                break;
                
            case 4:
                if(!menu5->image){
                    init_menu5(menu5);
                }
                affichage1(&event, &quitter, menu5);
                affichage2(ecran, menu5);
                break;
            case 5:
                handle_menu6(&event, &indice_ecran, menu6, menu1, ecran);
                afficher_menu6(menu6, ecran);
                break;
        }
        
        SDL_Flip(ecran);  // Add this to update the screen
        SDL_Delay(16);    // Cap to ~60 FPS
    }

    // Clean up all menus before exiting
    if (menu1) clean1(menu1);
    if (menu2) clean2(menu2);
    if (menu3) clean3(menu3);
    if (menu4) clean4(menu4);
    if (menu5) clean5(menu5);
    if (menu6) clean6(menu6);

    // Free allocated memory
    free(menu1);
    free(menu2);
    free(menu3);
    free(menu4);
    free(menu5);
    free(menu6);

    Mix_CloseAudio();
    SDL_Quit();
    return 0;
}