#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED
#include <string.h>
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_rotozoom.h>
#include <SDL/SDL_ttf.h>
#define MAX_INPUT_LENGTH 100
// Structure for the menu
typedef struct {
    SDL_Surface *bgp;
    SDL_Surface *imgj, *imgj2;
    SDL_Surface *imgo, *imgo2;
    SDL_Surface *imgm, *imgm2;
    SDL_Surface *imgh, *imgh2;
    SDL_Surface *imgq, *imgq2;

    SDL_Rect posj, posj1;
    SDL_Rect poso, poso1;
    SDL_Rect posm, posm1;
    SDL_Rect posh, posh1;
    SDL_Rect posq, posq1;

    float scj, sco, scm, sch, scq;

    // Audio elements
    Mix_Music *bgMusic;
    Mix_Chunk *hoverSound;
    Mix_Chunk *clickSound;

} Menu1;
typedef struct {
    SDL_Surface *image,*oui,* non,* partie,* charger,* ouiHover,* nonHover,* partieHover,* chargerHover;
    Mix_Music *musique;
    Mix_Chunk* clickSound;
    TTF_Font* police;
    SDL_Rect posecranimg,posoui,posnon,pospartie,poscharger;
    int sousMenu,hoverCharger,hoverPartie,hoverNon,hoverOui;

} Menu2;
typedef struct {
    SDL_Surface *image,*background2,*monoButton,*multiButton,*backButton,*button1,*button2,*button3,*button4,*button5;
    SDL_Rect posMono, posMulti, posBack, posButton1, posButton2, posButton3, posButton4, posButton5;
    Mix_Music *clickSound ;
    Mix_Music *music;
    int inSubMenu,inMultiMenu,hoverMono,hoverMulti,hoverBack,hoverButton1,hoverButton2,hoverButton3,hoverButton4,hoverButton5;
} Menu3;
typedef struct {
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
    int s1,s2,s3;
    int s;
} Menu4;
typedef struct {
    SDL_Surface *AA, *BB, *CC;
    SDL_Surface *img_puzzle2, *image, *saroukh, *saroukh2;
    SDL_Surface *img_puzzle, *img_quiz, *img_quiz2;
    SDL_Surface *A, *B, *C;
    SDL_Surface *text, *text1;
    Mix_Chunk *musique;
    Mix_Music *tombour;
    TTF_Font *police;
    SDL_Color textColor, textColor1;
    SDL_Rect pospuzzle, posquiz, posquiz2;
    SDL_Rect posecranimg, posA, posB, posC, postext, postext1;
    SDL_Rect possaroukh, possaroukh2;
    char *message, *message1;
    int displayText;
    int hide;
} Menu5;
typedef struct{
    SDL_Surface *fond;
    SDL_Surface *overlay;
    SDL_Surface *bouton_augmenter;
    SDL_Surface *bouton_augmenter_survol;
    SDL_Surface *bouton_diminuer;
    SDL_Surface *bouton_diminuer_survol;
    SDL_Surface *bouton_plein_ecran;
    SDL_Surface *bouton_plein_ecran_survol;
    SDL_Surface *bouton_mode_normal;
    SDL_Surface *bouton_mode_normal_survol;
    SDL_Surface *bouton_retour;
    SDL_Surface *bouton_retour_survol;
    Mix_Music *musique;
    Mix_Chunk *son_clic;
    TTF_Font *police;

    SDL_Rect position_overlay;
    SDL_Rect position_bouton_augmenter;
    SDL_Rect position_bouton_diminuer;
    SDL_Rect position_bouton_plein_ecran;
    SDL_Rect position_bouton_mode_normal;
    SDL_Rect position_bouton_retour;
    int hover_states[5];
    int hover_previous[5];
    int volume,plein_ecran;
}Menu6;
// Function declarations
void init_menu1(Menu1 *m);
void init_menu2(Menu2 *m);
void init_menu3(Menu3 *m);
void init_menu4(Menu4 *m);
void init_menu5(Menu5 *m);
void init_menu6(Menu6 *opt);
void afficher_menu1(Menu1 *m, SDL_Surface *ecran);
void afficher_menu2(Menu2 m, SDL_Surface *ecran);
void afficher_menu3(Menu3 m , SDL_Surface *ecran);
int collision_avec_souris(Menu4 *game, SDL_Rect pos_btn);
int collision_avec_souris2(Menu4 *game, SDL_Rect pos_btn);
int collision_avec_souris3(Menu4 *game, SDL_Rect pos_btn);
void renderScreen1(Menu4 *game,SDL_Surface *ecran);
void renderScreen2(Menu4 *game,SDL_Surface *ecran);
void afficher_menu4(Menu4 *m ,SDL_Surface *ecran);
int isHover1(SDL_Rect* posobj, int x, int y, Mix_Chunk *op) ;
void affichage1(SDL_Event* event, int* quitter,Menu5 *m);
void affichage2(SDL_Surface* ecran,Menu5 *menu);
void afficher_menu5(Menu5 *m ,SDL_Surface *ecran);
void collision(int mx, int my, SDL_Rect pos, SDL_Surface *img,int *c);
void update_button1(Menu1 *m, int hover, int n);
int estSurBouton(SDL_Rect position_bouton);
void handle_menu2(SDL_Event* event,Menu2 *m,Menu3 *m1,int *n);
void handle_menu6(SDL_Event * event,int *quitter, Menu6 *opt,Menu1 *m,SDL_Surface * ecran);
void afficher_menu6(Menu6 *opt,SDL_Surface *ecran);
void handle_menu4(SDL_Event *event, Menu4 *game, Menu1 *m, Menu5 *m1, int *currentScreen, int *q);
void handle_menu3(SDL_Event *event, Menu3 *m,Menu1 *m1,Menu4 *m2, int *n);

void update_button3(Menu3 *m, int hover, int n);
void update_button4(Menu4 *m, int hover, int n);
void update_button5(Menu5 *m, int hover, int n);
void clean1(Menu1 *m);
void clean2(Menu2 *m);
void clean3(Menu3 *m);
void clean4(Menu4 *game);
void clean5(Menu5 *menu);
void clean6(Menu6 *opt);
#endif
