#include "menu.h"
#include <SDL/SDL_mixer.h>

void init_menu1(Menu1 *m) {
    // Load images
    m->bgp = IMG_Load("images/menu.png");
    m->imgj = IMG_Load("images/play_1.png");
    m->imgo = IMG_Load("images/option.png");
    m->imgm = IMG_Load("images/score.png");
    m->imgh = IMG_Load("images/story.png");
    m->imgq = IMG_Load("images/bomb.png");

    if (!m->bgp || !m->imgj || !m->imgo || !m->imgm || !m->imgh || !m->imgq) {
        //printf("Failed to load images: %s\n", IMG_GetError());
        exit(1);
    }
    m->posj.w = m->imgj->w;
    m->posj.h = m->imgj->h;
    m->poso.w = m->imgo->w;
    m->poso.h = m->imgo->h;
    m->posm.w = m->imgm->w;
    m->posm.h = m->imgm->h;
    m->posh.w = m->imgh->w;
    m->posh.h = m->imgh->h;
    m->posq.w = m->imgq->w;
    m->posq.h = m->imgq->h;

    // Set button positions
    m->posj.x =(m->bgp->w / 2) -300;
    m->posj.y =((m->bgp->h) /2) -100;
    m->posj.x=m->posj.x - (m->imgj->w / 2);
    m->posj.y = m->posj.y - (m->imgj->h / 2);
    m->poso.x = ((1920 * 6) / 10) - (m->imgo->w / 2);
    m->poso.y = ((1080 * 2) / 4) - (m->imgo->h / 2);
    m->poso.x=m->poso.x - (m->imgo->w / 2);
    m->poso.y = m->poso.y - (m->imgo->h / 2);
    m->posm.x = (1920 / 2) - (m->imgm->w / 2);
    m->posm.y = ((1080 * 3) / 4) - (m->imgm->h / 2);
    m->posm.x=m->posm.x - (m->imgm->w / 2);
    m->posm.y = m->posm.y - (m->imgm->h / 2);
    m->posh.x = ((1920 * 2) / 3) - (m->imgh->w / 2);
    m->posh.y = ((1080 * 2) / 5) - (m->imgh->h / 2);
    m->posh.x=m->posh.x - (m->imgh->w / 2);
    m->posh.y = m->posh.y - (m->imgh->h / 2);
    m->posq.x = ((1920 * 3) / 4) - (m->imgq->w / 2);
    m->posq.y = ((1080 * 3) / 4) - (m->imgq->h / 2);
    m->posq.x=m->posq.x - (m->imgq->w / 2);
    m->posq.y = m->posq.y - (m->imgq->h / 2);

    // Initialize scale factors
    m->scj = m->sco = m->scm = m->sch = m->scq = 1.0;

    // Initialize SDL_mixer
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        //printf("Failed to initialize SDL_mixer: %s\n", Mix_GetError());
        exit(1);
    }

    //init ttf
    TTF_Init();
    // Load hover sound
    /**m->hoverSound = Mix_LoadWAV("sounds/hover.wav");
    if (!m->hoverSound) {
        //printf("Failed to load hover sound: %s\n", Mix_GetError());
        exit(1);
    }**/
    m->clickSound = Mix_LoadWAV("sounds/hover.wav");
    if (!m->clickSound) {
        //printf("Failed to load click sound: %s\n", Mix_GetError());
        exit(1);
    }

    // Load and play background music (looping)
    m->bgMusic = Mix_LoadMUS("sounds/background_music.mp3");
    if (!m->bgMusic) {
        //printf("Failed to load background music: %s\n", Mix_GetError());
        exit(1);
    }
    Mix_PlayMusic(m->bgMusic, -1); // Loop indefinitely
}
void init_menu3(Menu3 *m) {
    // Load images
    m->image = IMG_Load("images/background.jpg");
    m->background2 = IMG_Load("images/background.jpg");
    m->monoButton = IMG_Load("images/single.png");
    m->multiButton = IMG_Load("images/multi.png");
    m->backButton = IMG_Load("images/back1.png");
    m->button1 = IMG_Load("images/av1.png");
    m->button2 = IMG_Load("images/av2.png");
    m->button3 = IMG_Load("images/inputt1.png");
    m->button4 = IMG_Load("images/inputt2.png");
    m->button5 = IMG_Load("images/validerr.png");
    if (!m->image || !m->background2 || !m->monoButton || !m->multiButton || !m->backButton ||
        !m->button1 || !m->button2 || !m->button3 || !m->button4 || !m->button5) {

        //fprintf(stderr, "Erreur de chargement des images: %s\n", IMG_GetError());
        SDL_Quit();
        exit(1);
    }

    // Set button positions
    m->posMono.x = (m->image->w) /2  -500;    m->posMono.y = (m->image->h)/2;    m->posMono.w = 0;    m->posMono.h = 0;
    m->posMulti.x = (m->image->w) /2  +50;  m->posMulti.y = (m->image->h)/2;   m->posMulti.w = 0;   m->posMulti.h = 0;
    m->posBack.x = (m->image->w) - (m->backButton->w) -20;   m->posBack.y = (m->image->h) - (m->backButton->h) -20;   m->posBack.w = 0;    m->posBack.h = 0;

    m->posButton1.x = (m->image->w) /2  -500;  m->posButton1.y = (m->image->h)/2 -100;  m->posButton1.w = 400; m->posButton1.h = 320;
    m->posButton2.x = (m->image->w) /2  +50; m->posButton3.y = (m->image->h)/2 +100;  m->posButton3.w = 0;   m->posButton3.h = 0;
    m->posButton3.x = (m->image->w) /2  -500;  m->posButton2.y = (m->image->h)/2 -100; m->posButton2.w = 0;   m->posButton2.h = 0;
    m->posButton4.x = (m->image->w) /2  +50; m->posButton4.y = (m->image->h)/2 +100; m->posButton4.w = 0;   m->posButton4.h = 0;
    m->posButton5.x = (m->image->w) -(m->image->w)/4 - (m->button5->w); m->posButton5.y = (m->image->h)-300; m->posButton5.w = 0;   m->posButton5.h = 0;

    m->clickSound = Mix_LoadMUS("sounds/clickSound.mp3");
    if (!m->clickSound) {
        //printf("Failed to load click sound: %s\n", Mix_GetError());
        exit(1);
    };
    m->music = Mix_LoadMUS("sounds/background_music3.mp3");
    if (!m->music) {
        //printf("Failed to load click sound: %s\n", Mix_GetError());
        exit(1);
    };
    if(Mix_PlayingMusic()){
        Mix_HaltMusic();
    }
    Mix_PlayMusic(m->music,-1);
    m->inSubMenu=1;
    m->inMultiMenu=0;

}
void init_menu4(Menu4 *game) {
    //printf("Starting Menu4 initialization...\n");

    if (!game) {
        //printf("Error: Invalid Menu4 pointer\n");
        return;
    }

    // Charger l'image de fond
    //printf("Loading background image...\n");
    game->image1 = IMG_Load("images/meilleur score 1.png");
    if (!game->image1) {
        //printf("Failed to load background image: %s\n", IMG_GetError());
        return;
    }
    //printf("Background image loaded successfully\n");

    // Charger l'image de fond pour l'écran 2
    //printf("Loading background image 2...\n");
    game->image2 = IMG_Load("images/score2.png");
    if (!game->image2) {
        //printf("Failed to load background image 2: %s\n", IMG_GetError());
        SDL_FreeSurface(game->image1);
        return;
    }
    //printf("Background image 2 loaded successfully\n");

    // Charger les boutons
    //printf("Loading button images...\n");
    game->button[0] = IMG_Load("images/confirm1.png");
    game->button[1] = IMG_Load("images/confirm 2.png");
    game->button2[0] = IMG_Load("images/buttonquiter 2(1).png");
    game->button2[1] = IMG_Load("images/buttonquitter1(1).png");
    game->button3[0] = IMG_Load("images/back11.png");
    game->button3[1] = IMG_Load("images/back2.png");

    // Vérifier que tous les boutons sont chargés
    if (!game->button[0] || !game->button[1] || !game->button2[0] || !game->button2[1] ||
        !game->button3[0] || !game->button3[1]) {
        //printf("Failed to load one or more button images: %s\n", IMG_GetError());
        clean4(game);
        return;
    }
    //printf("All button images loaded successfully\n");

    // Charger la musique et les effets sonores
    //printf("Loading audio files...\n");
    game->scoreMusic = Mix_LoadMUS("sounds/music4.mp3");
    game->buttonmusic = Mix_LoadWAV("sounds/buttonclick.wav");
    game->buttonmusic2 = Mix_LoadWAV("sounds/quit.wav");

    if (!game->scoreMusic || !game->buttonmusic || !game->buttonmusic2) {
        //printf("Failed to load one or more audio files: %s\n", Mix_GetError());
        clean4(game);
        return;
    }
    //printf("All audio files loaded successfully\n");

    // Initialiser les positions des boutons
    game->buttonArea.x = (game->image1->w)-500;
    game->buttonArea.y = (game->image1->h) - (game->button[0]->h) -50;
    game->buttonArea.w = 80;
    game->buttonArea.h = 80;

    game->buttonAreaquit.x = (game->image1->w)-500;
    game->buttonAreaquit.y = (game->image1->h) - (game->button[0]->h) -50;
    game->buttonAreaquit.w = 80;
    game->buttonAreaquit.h = 80;

    game->buttonback.x = 0;
    game->buttonback.y = (game->image1->h) - (game->button[0]->h) -50;
    game->buttonback.w = 80;
    game->buttonback.h = 80;

    // Charger la police et créer le texte
    //printf("Loading font...\n");
    TTF_Font *police = TTF_OpenFont("arial.ttf", 40);
    if (!police) {
        //printf("Failed to load font: %s\n", TTF_GetError());
        clean4(game);
        return;
    }
    //printf("Font loaded successfully\n");

    SDL_Color couleurdetext = {0, 0, 0};

    game->surfacetext = TTF_RenderText_Solid(police, "ENTER YOUR NAME :", couleurdetext);
    if (!game->surfacetext) {
        //printf("Failed to render text: %s\n", TTF_GetError());
        TTF_CloseFont(police);
        clean4(game);
        return;
    }
    //printf("Text rendered successfully\n");

    TTF_CloseFont(police);
    memset(game->userInput, 0, MAX_INPUT_LENGTH);
    //printf("Menu4 initialization completed successfully\n");
    game->s = 1;
}
void handle_menu4(SDL_Event *event, Menu4 *game, Menu1 *m, Menu5 *m1, int *currentScreen, int *q) {
    if (!event || !game || !m || !m1 || !currentScreen) {
        //printf("Error: Invalid parameters in handle_menu4\n");
        return;
    }

    // Vérifier si le menu est initialisé
    if (!game->image1) {
        //printf("Initializing Menu4...\n");
        init_menu4(game);
    }

    //printf("Handling Menu4 events, current state: %d\n", game->s);

    // Traiter tous les événements en attente
    while (SDL_PollEvent(event)) {
        //printf("Event type: %d\n", event->type);
        
        switch (event->type) {
            case SDL_QUIT:
                //printf("Quit event received\n");
                *currentScreen = 0;
                return;

            case SDL_KEYDOWN:
                //printf("Key pressed: %d\n", event->key.keysym.sym);
                if (event->key.keysym.sym == SDLK_RETURN && game->s == 1) {
                    //printf("Enter pressed, changing to state 2\n");
                    game->s = 2;
                    Mix_PlayChannel(-1, game->buttonmusic, 0);
                } else if (event->key.keysym.sym == SDLK_BACKSPACE) {
                    int len = strlen(game->userInput);
                    if (len > 0) {
                        game->userInput[len - 1] = '\0';
                        //printf("Backspace pressed, new input: %s\n", game->userInput);
                    }
                } else if (event->key.keysym.sym == SDLK_e && game->s ==2) {
                    if(!m1->image){
                        init_menu5(m1);
                    }
                    *currentScreen=4;
                    game->s=1;
                } else if (event->key.keysym.sym >= SDLK_SPACE && event->key.keysym.sym <= SDLK_z) {
                    int len = strlen(game->userInput);
                    if (len < MAX_INPUT_LENGTH - 1) {
                        game->userInput[len] = (char)event->key.keysym.sym;
                        game->userInput[len + 1] = '\0';
                        //printf("Character added, new input: %s\n", game->userInput);
                    }
                }
                break;

            case SDL_MOUSEBUTTONDOWN:
                //printf("Mouse button pressed at x:%d y:%d\n", event->button.x, event->button.y);
                if (event->button.button == SDL_BUTTON_LEFT) {
                    if (game->s == 1) {
                        // Check confirm button
                        if (event->button.x >= game->buttonArea.x && 
                            event->button.x <= game->buttonArea.x + game->buttonArea.w &&
                            event->button.y >= game->buttonArea.y && 
                            event->button.y <= game->buttonArea.y + game->buttonArea.h) {
                            //printf("Confirm button clicked, changing to state 2\n");
                            game->s = 2;
                            Mix_PlayChannel(-1, game->buttonmusic, 0);
                            if (Mix_PlayingMusic()) {
                                Mix_HaltMusic();
                            }
                            Mix_PlayMusic(game->scoreMusic, -1);
                            
                        }
                    } else if (game->s == 2) {
                        // Check quit button
                        if (event->button.x >= game->buttonAreaquit.x && 
                            event->button.x <= game->buttonAreaquit.x + game->buttonAreaquit.w &&
                            event->button.y >= game->buttonAreaquit.y && 
                            event->button.y <= game->buttonAreaquit.y + game->buttonAreaquit.h) {
                            //printf("Quit button clicked, returning to main menu\n");
                            Mix_PlayChannel(-1, game->buttonmusic2, 0);
                            *q=1;
                            return;
                        }
                        // Check back button
                        if (event->button.x >= game->buttonback.x && 
                            event->button.x <= game->buttonback.x + game->buttonback.w &&
                            event->button.y >= game->buttonback.y && 
                            event->button.y <= game->buttonback.y + game->buttonback.h) {
                            //printf("Back button clicked, returning to state 1\n");
                            *currentScreen = 0;
                            game->s=1;
                            game->s1=0;
                            game->s2=0;
                            game->s3=0;
                            Mix_PlayChannel(-1, game->buttonmusic, 0);
                            if (Mix_PlayingMusic()) {
                                Mix_HaltMusic();
                            }
                            Mix_PlayMusic(m->bgMusic, -1);
                            
                        }
                    }
                }
                break;
        }
    }
}
void init_menu5(Menu5 *menu) {
    // Load images
    menu->image = IMG_Load("images/backback.png");
    menu->img_puzzle = IMG_Load("images/puzzle.png");
    menu->img_puzzle2 = IMG_Load("images/PUZZLE2.png");
    menu->img_quiz = IMG_Load("images/QUIZ.png");
    menu->img_quiz2 = IMG_Load("images/QUIZ2.png");
    menu->saroukh = IMG_Load("images/saroukh.png");
    menu->saroukh2 = IMG_Load("images/saroukh2.png");
    menu->A = IMG_Load("images/A.png");
    menu->B = IMG_Load("images/B.png");
    menu->C = IMG_Load("images/C.png");
    menu->AA = IMG_Load("images/AA.png");
    menu->BB = IMG_Load("images/BB.png");
    menu->CC = IMG_Load("images/CC.png");


    menu->musique = Mix_LoadWAV("sounds/mixkit-gaming-lock-2848.wav");
    menu->tombour = Mix_LoadMUS("sounds/tombour.mp3");
    menu->police = TTF_OpenFont("ravie.ttf", 50);
    menu->posecranimg.x = 0;
    menu->posecranimg.y = 0;
    menu->posecranimg.w = 1920;
    menu->posecranimg.h = 1080;
    menu->posquiz.x = (menu->image->w)/2 - 300;
    menu->posquiz.y = (menu->image->h)/2;
    menu->posquiz.w = 100;
    menu->posquiz.h = 100;
    menu->pospuzzle.x = (menu->image->w)/2;
    menu->pospuzzle.y = (menu->image->h)/2;
    menu->pospuzzle.w = 100;
    menu->pospuzzle.h = 100;
    menu->posA.x = 200;
    menu->posA.y = (menu->image->h)/2 - 250;
    menu->posA.w = 100;
    menu->posA.h = 100;
    menu->posB.x = 200;
    menu->posB.y = (menu->image->h)/2;
    menu->posB.w = 100;
    menu->posB.h = 100;
    menu->posC.x = 200;
    menu->posC.y = (menu->image->h)/2 + 250;
    menu->posC.w = 100;
    menu->posC.h = 100;
    menu->posquiz2.x = (menu->image->w)/2 - (menu->img_quiz->w)/2;
    menu->posquiz2.y = 20;
    menu->posquiz2.w = 100;
    menu->posquiz2.h = 100;
    menu->possaroukh.x = (menu->image->w) - (menu->saroukh->w);
    menu->possaroukh.y = 20;
    menu->possaroukh.w = 100;
    menu->possaroukh.h = 100;
    menu->possaroukh2.x = 0;
    menu->possaroukh2.y = (menu->image->h) - 140;
    menu->possaroukh2.w = 100;
    menu->possaroukh2.h = 100;
    menu->postext.x = (menu->image->w)/4;
    menu->postext.y = 150;
    menu->postext.w = 100;
    menu->postext.h = 100;
    menu->postext1.x = (menu->image->w)/2 - (menu->img_quiz->w)/2;
    menu->postext1.y = 150;
    menu->postext1.w = 100;
    menu->postext1.h = 100;
    menu->textColor.r = 255;
    menu->textColor.g = 0;
    menu->textColor.b = 0;
    menu->textColor1.r = 0;
    menu->textColor1.g = 255;
    menu->textColor1.b = 0;
    menu->message = malloc(50 * sizeof(char));
    menu->message1 = malloc(50 * sizeof(char));

    if (menu->message == NULL || menu->message1 == NULL) {
        //fprintf(stderr, "Erreur : Allocation mémoire échouée\n");
        exit(1);
    }
    strcpy(menu->message,"QUESTION");
    strcpy(menu->message1,"-------------------");

}
void init_menu6(Menu6 *opt){

    opt->fond = IMG_Load("images/background.jpg");
    opt->overlay = IMG_Load("images/back_option.png");
    opt->bouton_augmenter = IMG_Load("images/btn_plus.png");
    opt->bouton_augmenter_survol = IMG_Load("images/btn_plus_hover.png");
    opt->bouton_diminuer = IMG_Load("images/btn_moins.png");
    opt->bouton_diminuer_survol = IMG_Load("images/btn_moins_hover.png");
    opt->bouton_plein_ecran = IMG_Load("images/btn_plein_ecran.png");
    opt->bouton_plein_ecran_survol = IMG_Load("images/btn_plein_ecran_hover.png");
    opt->bouton_mode_normal = IMG_Load("images/btn_mode_normal.png");
    opt->bouton_mode_normal_survol = IMG_Load("images/btn_mode_normal_hover.png");
    opt->bouton_retour = IMG_Load("images/btn_retour.png");
    opt->bouton_retour_survol = IMG_Load("images/btn_retour_hover.png");
    opt->son_clic = Mix_LoadWAV("sounds/click.WAV");
    opt->police = TTF_OpenFont("StarJediRounded-jW3R.ttf", 40);


    opt->position_overlay.x = 370;
    opt->position_overlay.y = 0;
    opt->position_overlay.h = 0;
    opt->position_overlay.w = 0;
    opt->position_bouton_augmenter.x = 750;
    opt->position_bouton_augmenter.y = 350;
    opt->position_bouton_augmenter.h = 0;
    opt->position_bouton_augmenter.w = 0;
    opt->position_bouton_diminuer.x = 950;
    opt->position_bouton_diminuer.y = 350;
    opt->position_bouton_diminuer.h = 0;
    opt->position_bouton_diminuer.w = 0;
    opt->position_bouton_plein_ecran.x = 650;
    opt->position_bouton_plein_ecran.y = 600;
    opt->position_bouton_plein_ecran.h = 0;
    opt->position_bouton_plein_ecran.w = 0;
    opt->position_bouton_mode_normal.x = 900;
    opt->position_bouton_mode_normal.y = 600;
    opt->position_bouton_mode_normal.h = 0;
    opt->position_bouton_mode_normal.w = 0;
    opt->position_bouton_retour.x = 1155;
    opt->position_bouton_retour.y = 200;
    opt->position_bouton_retour.h = 0;
    opt->position_bouton_retour.w = 0;
    opt->volume=100;
    opt->plein_ecran=0;
}
void affichage1(SDL_Event* event, int* quitter,Menu5 *m) {
    int mouseX, mouseY;

    // Déplacement de l'image 1
    if (m->possaroukh.x > 0) {
        m->possaroukh.x -= 1;
    } else {
        m->possaroukh.x = (m->image->w);
    }

    // Déplacement de l'image 2
    if (m->possaroukh2.x < m->image->w) {
        m->possaroukh2.x += 1;
    } else {
        m->possaroukh2.x = 0;
    }
    printf("event handling menu enigme\n");
    // Gestion des événements SDL
    while (SDL_PollEvent(event)) {
        switch (event->type) {
            case SDL_KEYDOWN:
                if (event->key.keysym.sym == SDLK_ESCAPE) {
                    *quitter = 1;
                }
                break;

            case SDL_MOUSEBUTTONDOWN:
                mouseX = event->motion.x;
                mouseY = event->motion.y;

                // Vérifie si la souris est sur le bouton "quiz"
                if (mouseX >= m->posquiz.x && mouseX <= m->posquiz.x + m->posquiz.w &&
                    mouseY >= m->posquiz.y && mouseY <= m->posquiz.y + m->posquiz.h) {
                    m->hide = 1;  // Cache l'élément
                    m->hide = 1;  // Cache l'élément
                    if (Mix_PlayingMusic()) {
                        Mix_HaltMusic();
                        printf("music pausé \n");
                    }
                    Mix_PlayMusic(m->tombour, -1);
                }
                break;

            default:
                break;
        }
    }
}
int isHover1(SDL_Rect* posobj, int x, int y, Mix_Chunk *op) {
    if (x >= posobj->x && x <= posobj->x + posobj->w &&
        y >= posobj->y && y <= posobj->y + posobj->h) {
        Mix_PlayChannel(-1,op,0)
        return 1;
    }
    return 0;
}
void affichage2(SDL_Surface* ecran,Menu5 *menu) {

    static int lastHover1 = -1, lastHover2 = -1, lastHover3 = -1;
    SDL_BlitSurface(menu->image, NULL, ecran, NULL);

    if (menu->hide == 0) {
        int x, y;
        SDL_GetMouseState(&x, &y);

        SDL_BlitSurface(isHover1(&menu->posquiz, x, y,menu->musique) ? menu->img_quiz2 : menu->img_quiz, NULL, ecran, &menu->posquiz);
        SDL_BlitSurface(isHover1(&menu->pospuzzle, x, y,menu->musique) ? menu->img_puzzle2 : menu->img_puzzle, NULL, ecran, &menu->pospuzzle);
        SDL_BlitSurface(menu->saroukh, NULL, ecran, &menu->possaroukh);
        SDL_BlitSurface(menu->saroukh2, NULL, ecran, &menu->possaroukh2);
    } else {
        int x, y;
        SDL_GetMouseState(&x, &y);
        SDL_BlitSurface(isHover1(&menu->posA, x, y,menu->musique) ? menu->AA : menu->A, NULL, ecran, &menu->posA);
        SDL_BlitSurface(isHover1(&menu->posB, x, y,menu->musique) ? menu->BB : menu->B, NULL, ecran, &menu->posB);
        SDL_BlitSurface(isHover1(&menu->posC, x, y,menu->musique) ? menu->CC : menu->C, NULL, ecran, &menu->posC);
        SDL_BlitSurface(menu->img_quiz, NULL, ecran, &menu->posquiz2);
        SDL_BlitSurface(menu->saroukh, NULL, ecran, &menu->possaroukh);
        SDL_BlitSurface(menu->saroukh2, NULL, ecran, &menu->possaroukh2);
        menu->text = TTF_RenderText_Blended(menu->police, menu->message, menu->textColor);
        SDL_BlitSurface(menu->text, NULL, ecran, &menu->postext);
        SDL_Surface* text1 = TTF_RenderText_Blended(menu->police, menu->message1, menu->textColor1);
        SDL_BlitSurface(text1, NULL, ecran, &menu->postext1);
        SDL_FreeSurface(text1);
    }
    SDL_Flip(ecran);
}


void collision(int mx, int my, SDL_Rect pos, SDL_Surface *img,int *c) {
    int cx = pos.x + img->w / 2; // Center x-coordinate of the button
    int cy = pos.y + img->h / 2; // Center y-coordinate of the button
    int radius = (img->w + img->h) / 4; // Radius for collision detection

    // Calculate distance between mouse and center
    int dx = mx - cx; // Distance in x-direction
    int dy = my - cy; // Distance in y-direction

    // Check if within radius
    *c = (dx * dx + dy * dy) <= (radius * radius);
}
void clean1(Menu1 *m) {
    SDL_FreeSurface(m->bgp);
    SDL_FreeSurface(m->imgh);
    SDL_FreeSurface(m->imgj);
    SDL_FreeSurface(m->imgo);
    SDL_FreeSurface(m->imgm);
    SDL_FreeSurface(m->imgq);

    // Free sound resources
    Mix_FreeMusic(m->bgMusic);
    Mix_FreeChunk(m->hoverSound);
    Mix_FreeChunk(m->clickSound);
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }
}
void clean2(Menu2 *m) {
    if (m->image) SDL_FreeSurface(m->image);
    if (m->oui) SDL_FreeSurface(m->oui);
    if (m->non) SDL_FreeSurface(m->non);
    if (m->partie) SDL_FreeSurface(m->partie);
    if (m->charger) SDL_FreeSurface(m->charger);
    if (m->ouiHover) SDL_FreeSurface(m->ouiHover);
    if (m->nonHover) SDL_FreeSurface(m->nonHover);
    if (m->partieHover) SDL_FreeSurface(m->partieHover);
    if (m->chargerHover) SDL_FreeSurface(m->chargerHover);
    if (m->musique) Mix_FreeMusic(m->musique);
    if (m->clickSound) Mix_FreeChunk(m->clickSound);
    if (m->police) TTF_CloseFont(m->police);
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }


}
void clean3(Menu3 *m) {
    Mix_FreeMusic(m->clickSound);
    Mix_FreeMusic(m->music);
    SDL_FreeSurface(m->image);
    SDL_FreeSurface(m->background2);
    SDL_FreeSurface(m->monoButton);
    SDL_FreeSurface(m->multiButton);
    SDL_FreeSurface(m->backButton);
    SDL_FreeSurface(m->button1);
    SDL_FreeSurface(m->button2);
    SDL_FreeSurface(m->button3);
    SDL_FreeSurface(m->button4);
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }

}
void clean4(Menu4 *game) {
    if (game->scoreMusic) Mix_FreeMusic(game->scoreMusic);
    if (game->image1) SDL_FreeSurface(game->image1);
    if (game->image2) SDL_FreeSurface(game->image2);
    if (game->buttonmusic) Mix_FreeChunk(game->buttonmusic);
    if (game->buttonmusic2) Mix_FreeChunk(game->buttonmusic2);
    if (game->surfacetext) SDL_FreeSurface(game->surfacetext);

    // Free button surfaces
    for (int i = 0; i < 2; i++) {
        if (game->button[i]) SDL_FreeSurface(game->button[i]);
        if (game->button2[i]) SDL_FreeSurface(game->button2[i]);
        if (game->button3[i]) SDL_FreeSurface(game->button3[i]);
    }

    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }
}
void clean5(Menu5 *menu) {
    SDL_FreeSurface(menu->image);
    SDL_FreeSurface(menu->img_quiz);
    SDL_FreeSurface(menu->img_puzzle);
    SDL_FreeSurface(menu->saroukh);
    SDL_FreeSurface(menu->saroukh2);
    SDL_FreeSurface(menu->A);
    SDL_FreeSurface(menu->B);
    SDL_FreeSurface(menu->C);
    SDL_FreeSurface(menu->text);
    Mix_FreeChunk(menu->musique);
    Mix_FreeMusic(menu->tombour);
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }
}
int estSurBouton(SDL_Rect position_bouton) {
    int x, y;
    SDL_GetMouseState(&x, &y);
    return (x >= position_bouton.x && x <= position_bouton.x + position_bouton.w &&
            y >= position_bouton.y && y <= position_bouton.y + position_bouton.h);
}
void handle_menu6(SDL_Event * event,int *quitter, Menu6 *opt,Menu1 *m,SDL_Surface * ecran){
    int survol_augmenter = 0, survol_diminuer = 0, survol_plein_ecran = 0, survol_mode_normal = 0, survol_retour = 0;

    // Utilisation de 'opt' pour accéder aux positions des boutons
    survol_augmenter = estSurBouton(opt->position_bouton_augmenter);
    survol_diminuer = estSurBouton(opt->position_bouton_diminuer);
    survol_plein_ecran = estSurBouton(opt->position_bouton_plein_ecran);
    survol_mode_normal = estSurBouton(opt->position_bouton_mode_normal);
    survol_retour = estSurBouton(opt->position_bouton_retour);

    while (SDL_PollEvent(event)) {
        switch (event->type) {
            case SDL_MOUSEMOTION:
                if (survol_augmenter && !opt->hover_previous[0]) Mix_PlayChannel(-1, opt->son_clic, 0);
                if (survol_diminuer && !opt->hover_previous[1]) Mix_PlayChannel(-1, opt->son_clic, 0);
                if (survol_plein_ecran && !opt->hover_previous[2]) Mix_PlayChannel(-1, opt->son_clic, 0);
                if (survol_mode_normal && !opt->hover_previous[3]) Mix_PlayChannel(-1, opt->son_clic, 0);
                if (survol_retour && !opt->hover_previous[4]) Mix_PlayChannel(-1, opt->son_clic, 0);
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event->button.button == SDL_BUTTON_LEFT) {
                    if (survol_augmenter) {
                        Mix_PlayChannel(-1, opt->son_clic, 0);
                        opt->volume += 10;
                        if (opt->volume > MIX_MAX_VOLUME) opt->volume = MIX_MAX_VOLUME;
                        Mix_Volume(-1,opt->volume);
                    } else if (survol_diminuer) {
                        Mix_PlayChannel(-1, opt->son_clic, 0);
                        opt->volume -= 10;
                        if (opt->volume < 0) opt->volume = 0;
                        Mix_Volume(-1,opt->volume);
                        Mix_Vo
                    } else if (survol_plein_ecran) {
                        Mix_PlayChannel(-1, opt->son_clic, 0);
                        opt->plein_ecran = 1;
                        ecran = SDL_SetVideoMode(1920, 1080, 32, SDL_HWSURFACE | SDL_DOUBLEBUF | SDL_FULLSCREEN);
                    } else if (survol_mode_normal) {
                        Mix_PlayChannel(-1, opt->son_clic, 0);
                        opt->plein_ecran = 0;
                        ecran = SDL_SetVideoMode(1920, 1080, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
                    } else if (survol_retour) {
                        Mix_PlayChannel(-1, opt->son_clic, 0);
                        init_menu1(m);
                        *quitter=0;
                        break;
                    }
                }
            case SDL_KEYDOWN:
                if (event->key.keysym.sym == SDLK_PLUS) {
                    Mix_PlayChannel(-1, opt->son_clic, 0);
                    opt->volume += 10;
                    if (opt->volume > MIX_MAX_VOLUME) opt->volume = MIX_MAX_VOLUME;
                    Mix_Volume(-1,opt->volume);
                    break;
                }
                if (event->key.keysym.sym == SDLK_MINUS) {
                    Mix_PlayChannel(-1, opt->son_clic, 0);
                    opt->volume -= 10;
                    if (opt->volume < MIX_MAX_VOLUME) opt->volume = MIX_MAX_VOLUME;
                    Mix_Volume(-1,opt->volume);
                    break;
                }

        }
    }
    // Mise à jour des états de survol
    opt->hover_states[0] = survol_augmenter;
    opt->hover_states[1] = survol_diminuer;
    opt->hover_states[2] = survol_plein_ecran;
    opt->hover_states[3] = survol_mode_normal;
    opt->hover_states[4] = survol_retour;
    opt->hover_previous[0] = survol_augmenter;
    opt->hover_previous[1] = survol_diminuer;
    opt->hover_previous[2] = survol_plein_ecran;
    opt->hover_previous[3] = survol_mode_normal;
    opt->hover_previous[4] = survol_retour;
}
void clean6(Menu6 *opt){
    Mix_FreeChunk(opt->son_clic);
    Mix_FreeMusic(opt->musique);
    SDL_FreeSurface(opt->overlay);
    SDL_FreeSurface(opt->fond);
    SDL_FreeSurface(opt->bouton_augmenter);
    SDL_FreeSurface(opt->bouton_diminuer);
    SDL_FreeSurface(opt->bouton_plein_ecran);
    SDL_FreeSurface(opt->bouton_mode_normal);
    SDL_FreeSurface(opt->bouton_retour);
    SDL_FreeSurface(opt->bouton_augmenter_survol);
    SDL_FreeSurface(opt->bouton_diminuer_survol);
    SDL_FreeSurface(opt->bouton_plein_ecran_survol);
    SDL_FreeSurface(opt->bouton_mode_normal_survol);
    SDL_FreeSurface(opt->bouton_retour_survol);
    TTF_CloseFont(opt->police);
}
void afficher_menu6(Menu6 *opt,SDL_Surface *ecran) {
    // Affichage du fond et de l'overlay
    SDL_BlitSurface(opt->fond, NULL, ecran, NULL);
    SDL_BlitSurface(opt->overlay, NULL, ecran, &opt->position_overlay);

    // Affichage du bouton "augmenter" avec gestion du survol
    if (opt->hover_states[0]) {
        SDL_BlitSurface(opt->bouton_augmenter_survol, NULL, ecran, &opt->position_bouton_augmenter);
    } else {
        SDL_BlitSurface(opt->bouton_augmenter, NULL, ecran, &opt->position_bouton_augmenter);
    }

    // Affichage du bouton "diminuer" avec gestion du survol
    if (opt->hover_states[1]) {
        SDL_BlitSurface(opt->bouton_diminuer_survol, NULL, ecran, &opt->position_bouton_diminuer);
    } else {
        SDL_BlitSurface(opt->bouton_diminuer, NULL, ecran, &opt->position_bouton_diminuer);
    }

    // Affichage du bouton "plein écran" avec gestion du survol
    if (opt->hover_states[2]) {
        SDL_BlitSurface(opt->bouton_plein_ecran_survol, NULL, ecran, &opt->position_bouton_plein_ecran);
    } else {
        SDL_BlitSurface(opt->bouton_plein_ecran, NULL, ecran, &opt->position_bouton_plein_ecran);
    }

    // Affichage du bouton "mode normal" avec gestion du survol
    if (opt->hover_states[3]) {
        SDL_BlitSurface(opt->bouton_mode_normal_survol, NULL, ecran, &opt->position_bouton_mode_normal);
    } else {
        SDL_BlitSurface(opt->bouton_mode_normal, NULL, ecran, &opt->position_bouton_mode_normal);
    }

    // Affichage du bouton "retour" avec gestion du survol
    if (opt->hover_states[4]) {
        SDL_BlitSurface(opt->bouton_retour_survol, NULL, ecran, &opt->position_bouton_retour);
    } else {
        SDL_BlitSurface(opt->bouton_retour, NULL, ecran, &opt->position_bouton_retour);
    }

    // Affichage du volume
    char texte_volume[10];
    //sprintf(texte_volume, "%d%%", opt->volume);
    SDL_Color couleur_blanche = {255, 255, 255};
    SDL_Surface *texte = TTF_RenderText_Solid(opt->police, texte_volume, couleur_blanche);
    SDL_Rect position_texte = {930, 310, 0, 0};
    SDL_BlitSurface(texte, NULL, ecran, &position_texte);
    SDL_FreeSurface(texte);
    // Mise à jour de l'écran
    SDL_Flip(ecran);
}
void afficher_menu1(Menu1 *m, SDL_Surface *ecran) {
    SDL_BlitSurface(m->bgp, NULL, ecran, NULL);

    SDL_Rect buttons[] = {m->posj, m->poso, m->posm, m->posh, m->posq};
    SDL_Surface *images[] = {m->imgj, m->imgo, m->imgm, m->imgh, m->imgq};
    float scales[] = {m->scj, m->sco, m->scm, m->sch, m->scq};

    for (int i = 0; i < 5; i++) {
        SDL_Surface *scaledImage = rotozoomSurface(images[i], 0, scales[i], 1);
        SDL_Rect position = buttons[i];

        // Adjust position to center scaled images
        position.x -= (scaledImage->w - images[i]->w) / 2;
        position.y -= (scaledImage->h - images[i]->h) / 2;

        SDL_BlitSurface(scaledImage, NULL, ecran, &position);
        SDL_FreeSurface(scaledImage); // Free memory for scaled surface
    }

    SDL_Flip(ecran);
}
void afficher_menu3(Menu3 m, SDL_Surface *ecran) {
    if (!m.inMultiMenu) {
        SDL_BlitSurface(m.image, NULL, ecran, NULL);

        // Afficher les boutons avec animation si le curseur est dessus
        if (m.hoverMono) {
            SDL_Rect hoverPosMono = {m.posMono.x - 15, m.posMono.y - 15, m.monoButton->w + 30, m.monoButton->h + 30};
            SDL_BlitSurface(m.monoButton, NULL, ecran, &hoverPosMono);
        } else {
            SDL_BlitSurface(m.monoButton, NULL, ecran, &m.posMono);
        }

        if (m.hoverMulti) {
            SDL_Rect hoverPosMulti = {m.posMulti.x - 15, m.posMulti.y - 15, m.multiButton->w + 30, m.multiButton->h + 30};
            SDL_BlitSurface(m.multiButton, NULL, ecran, &hoverPosMulti);
        } else {
            SDL_BlitSurface(m.multiButton, NULL, ecran, &m.posMulti);
        }

        if (m.hoverBack) {
            SDL_Rect hoverPosBack = {m.posBack.x - 15, m.posBack.y - 15, m.backButton->w + 30, m.backButton->h + 30};
            SDL_BlitSurface(m.backButton, NULL, ecran, &hoverPosBack);
        } else {
            SDL_BlitSurface(m.backButton, NULL, ecran, &m.posBack);
        }
    } else {
        SDL_BlitSurface(m.background2, NULL, ecran, NULL);

        // Afficher les boutons du sous-menu
        if (m.hoverButton1) {
            SDL_Rect hoverPosButton1 = {m.posButton1.x - 15, m.posButton1.y - 15, m.button1->w + 30, m.button1->h + 30};
            SDL_BlitSurface(m.button1, NULL, ecran, &hoverPosButton1);
        } else {
            SDL_BlitSurface(m.button1, NULL, ecran, &m.posButton1);
        }

        if (m.hoverButton2) {
            SDL_Rect hoverPosButton2 = {m.posButton2.x - 15, m.posButton2.y - 15, m.button2->w + 30, m.button2->h + 30};
            SDL_BlitSurface(m.button2, NULL, ecran, &hoverPosButton2);
        } else {
            SDL_BlitSurface(m.button2, NULL, ecran, &m.posButton2);
        }

        if (m.hoverButton3) {
            SDL_Rect hoverPosButton3 = {m.posButton3.x - 15, m.posButton3.y - 15, m.button3->w + 30, m.button3->h + 30};
            SDL_BlitSurface(m.button3, NULL, ecran, &hoverPosButton3);
        } else {
            SDL_BlitSurface(m.button3, NULL, ecran, &m.posButton3);
        }

        if (m.hoverButton4) {
            SDL_Rect hoverPosButton4 = {m.posButton4.x - 15, m.posButton4.y - 15, m.button4->w + 30, m.button4->h + 30};
            SDL_BlitSurface(m.button4, NULL, ecran, &hoverPosButton4);
        } else {
            SDL_BlitSurface(m.button4, NULL, ecran, &m.posButton4);
        }

        if (m.hoverButton5) {
            SDL_Rect hoverPosButton5 = {m.posButton5.x - 15, m.posButton5.y - 15, m.button5->w + 30, m.button5->h + 30};
            SDL_BlitSurface(m.button5, NULL, ecran, &hoverPosButton5);
        } else {
            SDL_BlitSurface(m.button5, NULL, ecran, &m.posButton5);
        }
    }

    SDL_Flip(ecran);
}
void renderScreen1(Menu4 *game, SDL_Surface *ecran) {
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }
    Mix_PlayMusic(game->scoreMusic, -1);
    //printf("Rendering screen 1...\n");

    // Afficher l'image de fond
    SDL_BlitSurface(game->image1, NULL, ecran, NULL);
    //printf("Background image blitted\n");

    // Position de la zone de texte
    game->textarea.x = 680;
    game->textarea.y = 762;
    game->textarea.w = 80;
    game->textarea.h = 80;

    // Afficher le texte "ENTER YOUR NAME"
    SDL_BlitSurface(game->surfacetext, NULL, ecran, &game->textarea);
    //printf("'ENTER YOUR NAME' text blitted\n");

    // Charger la police pour l'entrée utilisateur
    TTF_Font *font = TTF_OpenFont("arial.ttf", 40);
    if (!font) {
        //printf("Failed to load font: %s\n", TTF_GetError());
        return;
    }

    // Afficher l'entrée utilisateur
    SDL_Color textColor = {0, 0, 0};
    SDL_Surface *inputSurface = TTF_RenderText_Solid(font, game->userInput, textColor);
    if (!inputSurface) {
        //printf("Failed to render user input text: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        return;
    }

    SDL_Rect inputPosition = {680, 762};
    SDL_BlitSurface(inputSurface, NULL, ecran, &inputPosition);
    //printf("User input text blitted: %s\n", game->userInput);

    SDL_FreeSurface(inputSurface);
    TTF_CloseFont(font);

    // Position du bouton de confirmation
    game->buttonArea.x = 700;
    game->buttonArea.y = 350;
    game->buttonArea.w = 80;
    game->buttonArea.h = 80;

    // Afficher le bouton de confirmation avec effet de survol
    int mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    if (mouseX >= game->buttonArea.x && mouseX <= game->buttonArea.x + game->buttonArea.w &&
        mouseY >= game->buttonArea.y && mouseY <= game->buttonArea.y + game->buttonArea.h) {
        SDL_BlitSurface(game->button[1], NULL, ecran, &game->buttonArea);
        //printf("Confirm button blitted (hover state)\n");
    } else {
        SDL_BlitSurface(game->button[0], NULL, ecran, &game->buttonArea);
        //printf("Confirm button blitted (normal state)\n");
    }

    //printf("Screen 1 rendering completed\n");
}
void renderScreen2(Menu4 *game, SDL_Surface *ecran) {
    if (Mix_PlayingMusic()) {
        Mix_HaltMusic();
    }
    Mix_PlayMusic(game->scoreMusic, -1);
    SDL_Rect position = {0, 0, game->image2->w, game->image2->h};
    SDL_BlitSurface(game->image2, NULL, ecran, &position);

    if (collision_avec_souris2(game, game->buttonAreaquit) == 0) {
        SDL_BlitSurface(game->button2[0], NULL, ecran, &game->buttonAreaquit);
    } else {
        SDL_BlitSurface(game->button2[1], NULL, ecran, &game->buttonAreaquit);
        Mix_PlayChannel(-1, game->buttonmusic2, 0);
    }

    if (collision_avec_souris3(game, game->buttonback) == 0) {
        SDL_BlitSurface(game->button3[0], NULL, ecran, &game->buttonback);
    } else {
        SDL_BlitSurface(game->button3[1], NULL, ecran, &game->buttonback);
        Mix_PlayChannel(-1, game->buttonmusic2, 0);
    }
}
void afficher_menu4(Menu4 *game, SDL_Surface *ecran) {
    //printf("Starting afficher_menu4...\n");

    if (!game || !ecran) {
        //printf("Error: Invalid parameters in afficher_menu4\n");
        return;
    }

    //printf("Current state (s): %d\n", game->s);

    // Effacer l'écran
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 0, 0, 0));
    //printf("Screen cleared\n");

    if (game->s == 1) {
        //printf("Rendering screen 1...\n");
        // Afficher l'image de fond
        SDL_Rect position = {0, 0, game->image1->w, game->image1->h};
        if (SDL_BlitSurface(game->image1, NULL, ecran, &position) < 0) {
            //printf("Error blitting background image1: %s\n", SDL_GetError());
        } else {
            //printf("Background image1 blitted successfully\n");
        }

        // Position de la zone de texte
        game->textarea.x = 160;
        game->textarea.y = 80;
        game->textarea.w = 80;
        game->textarea.h = 80;

        // Afficher le texte "ENTER YOUR NAME"
        if (SDL_BlitSurface(game->surfacetext, NULL, ecran, &game->textarea) < 0) {
            //printf("Error blitting text: %s\n", SDL_GetError());
        } else {
            //printf("'ENTER YOUR NAME' text blitted\n");
        }

        // Charger la police pour l'entrée utilisateur
        TTF_Font *font = TTF_OpenFont("arial.ttf", 40);
        if (!font) {
            //printf("Failed to load font: %s\n", TTF_GetError());
        } else {
            // Afficher l'entrée utilisateur
            SDL_Color textColor = {0, 0, 0};
            SDL_Surface *inputSurface = TTF_RenderText_Solid(font, game->userInput, textColor);
            if (!inputSurface) {
                //printf("Failed to render user input text: %s\n", TTF_GetError());
            } else {
                SDL_Rect inputPosition = {240, 192};
                if (SDL_BlitSurface(inputSurface, NULL, ecran, &inputPosition) < 0) {
                    //printf("Error blitting user input: %s\n", SDL_GetError());
                } else {
                    //printf("User input text blitted: %s\n", game->userInput);
                }
                SDL_FreeSurface(inputSurface);
            }
            TTF_CloseFont(font);
        }

        // Afficher le bouton de confirmation avec effet de survol
        int mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        if (mouseX >= game->buttonArea.x && mouseX <= game->buttonArea.x + game->buttonArea.w &&
            mouseY >= game->buttonArea.y && mouseY <= game->buttonArea.y + game->buttonArea.h) {
            if (SDL_BlitSurface(game->button[1], NULL, ecran, &game->buttonArea) < 0) {
                //printf("Error blitting confirm button (hover): %s\n", SDL_GetError());
            } else {
                //printf("Confirm button blitted (hover state)\n");
            }
        } else {
            if (SDL_BlitSurface(game->button[0], NULL, ecran, &game->buttonArea) < 0) {
                //printf("Error blitting confirm button (normal): %s\n", SDL_GetError());
            } else {
                //printf("Confirm button blitted (normal state)\n");
            }
        }
    } else if (game->s == 2) {
        //printf("Rendering screen 2...\n");
        // Afficher l'image de fond
        SDL_Rect position = {0, 0, game->image2->w, game->image2->h};
        if (SDL_BlitSurface(game->image2, NULL, ecran, &position) < 0) {
            //printf("Error blitting background image2: %s\n", SDL_GetError());
        } else {
            //printf("Background image2 blitted successfully\n");
        }

        // Afficher le bouton quit avec effet de survol
        int mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        if (mouseX >= game->buttonAreaquit.x && mouseX <= game->buttonAreaquit.x + game->buttonAreaquit.w &&
            mouseY >= game->buttonAreaquit.y && mouseY <= game->buttonAreaquit.y + game->buttonAreaquit.h) {
            if (SDL_BlitSurface(game->button2[1], NULL, ecran, &game->buttonAreaquit) < 0) {
                //printf("Error blitting quit button (hover): %s\n", SDL_GetError());
            } else {
                //printf("Quit button blitted (hover state)\n");
            }
        } else {
            if (SDL_BlitSurface(game->button2[0], NULL, ecran, &game->buttonAreaquit) < 0) {
                //printf("Error blitting quit button (normal): %s\n", SDL_GetError());
            } else {
                //printf("Quit button blitted (normal state)\n");
            }
        }

        // Afficher le bouton back avec effet de survol
        if (mouseX >= game->buttonback.x && mouseX <= game->buttonback.x + game->buttonback.w &&
            mouseY >= game->buttonback.y && mouseY <= game->buttonback.y + game->buttonback.h) {
            if (SDL_BlitSurface(game->button3[1], NULL, ecran, &game->buttonback) < 0) {
                //printf("Error blitting back button (hover): %s\n", SDL_GetError());
            } else {
                //printf("Back button blitted (hover state)\n");
            }
        } else {
            if (SDL_BlitSurface(game->button3[0], NULL, ecran, &game->buttonback) < 0) {
                //printf("Error blitting back button (normal): %s\n", SDL_GetError());
            } else {
                //printf("Back button blitted (normal state)\n");
            }
        }
    }

    // Mettre à jour l'affichage
    if (SDL_Flip(ecran) < 0) {
        //printf("Error flipping screen: %s\n", SDL_GetError());
    } else {
        //printf("Screen flipped successfully\n");
    }

    //printf("afficher_menu4 completed\n");
}
void update_button1(Menu1 *m, int hover, int n) {
    // Pointer to the scale variable based on button index
    float *scale = NULL;

    switch (n) {
        case 0: scale = &m->scj; break;
        case 1: scale = &m->sco; break;
        case 2: scale = &m->scm; break;
        case 3: scale = &m->sch; break;
        case 4: scale = &m->scq; break;
        default: return; // Invalid button index
    }

    if (hover) {
        if (*scale < 1.2) {
            *scale += 0.02;
            //Mix_PlayChannel(-1, m->hoverSound, 0);  // Play hover sound
        }
    } else {
        if (*scale > 1.0) {
            *scale -= 0.02;
        }
    }
}

void init_menu2(Menu2 *m) {

    // Chargement des images
    m->image = IMG_Load("images/background.jpg");
    m->oui = IMG_Load("images/oui.png");
    m->non = IMG_Load("images/non.png");
    m->partie = IMG_Load("images/partie.png");
    m->charger = IMG_Load("images/charger.png");
    m->ouiHover = IMG_Load("images/oui1.png");
    m->nonHover = IMG_Load("images/non1.png");
    m->partieHover = IMG_Load("images/partie1.png");
    m->chargerHover = IMG_Load("images/charger1.png");
    m->posecranimg.x = 0;
    m->posecranimg.y = 0;
    m->posecranimg.w = 1000;
    m->posecranimg.h = 900;

    m->posoui.x = (m->image->w)/2 - 300;
    m->posoui.y = (m->image->h)/2;
    m->posoui.w = 100;
    m->posoui.h = 50;
    m->posnon.x = (m->image->w)/2;
    m->posnon.y = (m->image->h)/2;
    m->posnon.w = 100;
    m->posnon.h = 50;

    m->pospartie.x = (m->image->w)/2 - 600;
    m->pospartie.y = (m->image->h)/2;
    m->pospartie.w = 200;
    m->pospartie.h = 50;
    m->poscharger.x = (m->image->w)/2;
    m->poscharger.y = (m->image->h)/2;
    m->poscharger.w = 200;
    m->poscharger.h = 50;





    if (m->image == NULL || m->oui== NULL || m->non == NULL || m->partie == NULL || m->charger == NULL || m->ouiHover == NULL || m->nonHover == NULL || m->partieHover == NULL || m->chargerHover == NULL) {
        //fprintf(stderr, "Erreur de chargement d'une image : %s\n", SDL_GetError());
        clean2(m);
    }
    // Chargement de la musique
    m->musique = Mix_LoadMUS("sounds/music.mp3");
    if (m->musique == NULL) {
        //fprintf(stderr, "Erreur de chargement de la musique : %s\n", Mix_GetError());
        clean2(m);
        SDL_Quit();
    }
    Mix_PlayMusic(m->musique, -1);

    // Chargement du son de clic
    m->clickSound = Mix_LoadWAV("sounds/Menu Button Click.wav");
    if (m->clickSound  == NULL) {
        //fprintf(stderr, "Erreur de chargement du son de clic : %s\n", Mix_GetError());
        clean2(m);
        SDL_Quit();
    }

    // Chargement de la police avec une taille plus grande (36)
    m->police = TTF_OpenFont("arial.ttf", 36);
    if (m->police == NULL) {
        //fprintf(stderr, "Erreur de chargement de la police : %s\n", TTF_GetError());
        clean2(m);
        SDL_Quit();
    }


}

void handle_menu2(SDL_Event* event,Menu2 *m,Menu3 *m1,int *n) {
    while (SDL_PollEvent(event)) {
        if (event->type == SDL_MOUSEMOTION) {
            int x = event->motion.x;
            int y = event->motion.y;

            // Vérifier si la souris survole un bouton
            m->hoverOui = (x >= m->posoui.x && x <= m->posoui.x + m->posoui.w && y >= m->posoui.y && y <= m->posoui.y + m->posoui.h);
            m->hoverNon = (x >= m->posnon.x && x <= m->posnon.x + m->posnon.w && y >= m->posnon.y && y <= m->posnon.y + m->posnon.h);
            m->hoverPartie = (x >= m->pospartie.x && x <= m->pospartie.x + m->pospartie.w && y >= m->pospartie.y && y <= m->pospartie.y + m->pospartie.h);
            m->hoverCharger = (x >= m->poscharger.x && x <= m->poscharger.x + m->poscharger.w && y >= m->poscharger.y && y <= m->poscharger.y + m->poscharger.h);
        } else if (event->type == SDL_MOUSEBUTTONDOWN) {
            int x = event->button.x;
            int y = event->button.y;
            // Jouer le son de clic
            Mix_PlayChannel(-1, m->clickSound, 0);

            // Vérifier si l'utilisateur a cliqué sur "Oui" ou "Non"
            if (m->sousMenu == 0) {
                if (x >= m->posoui.x && x <= m->posoui.x + m->posoui.w && y >= m->posoui.y && y <= m->posoui.y + m->posoui.h) {
                    // L'utilisateur a cliqué sur "Oui"
                    m->sousMenu = 1;
                    break; // Afficher les boutons "Charger le jeu" et "Nouvelle Partie"
                } else if (x >= m->posnon.x && x <= m->posnon.x + m->posnon.w && y >= m->posnon.y && y <= m->posnon.y + m->posnon.h) {
                    // L'utilisateur a cliqué sur "Non"
                    m->sousMenu = 0;
                    break; // Rester sur le sous-menu actuel
                }
            }
            if(m->sousMenu == 1){
                if(x >= m->pospartie.x && x <= m->pospartie.x + m->pospartie.w && y >= m->pospartie.y && y <= m->pospartie.y + m->pospartie.h){
                    init_menu3(m1);
                    *n=2;
                    break;
                };
            }
        }else if(event->type ==SDL_KEYDOWN){
            if (event->key.keysym.sym == SDLK_n && m->sousMenu ==1) {
                Mix_PlayChannel(-1, m->clickSound, 0);
                init_menu3(m1);
                *n = 2;
                break;
            }
        }
    }
}
void handle_menu3(SDL_Event *event, Menu3 *m,Menu1 *m1,Menu4 *m2, int *n) {
    while (SDL_PollEvent(event)) {
        // Gérer les clics
        if (event->type == SDL_MOUSEBUTTONDOWN) {
            int x = event->button.x;
            int y = event->button.y;

            if (m->inSubMenu) {
                if (x >= m->posMono.x && x <= m->posMono.x + m->monoButton->w &&
                    y >= m->posMono.y && y <= m->posMono.y + m->monoButton->h) {
                    m->inSubMenu = 0;
                    m->inMultiMenu = 1;
                    Mix_PlayMusic(m->clickSound, 1);
                    break;
                } else if (x >= m->posMulti.x && x <= m->posMulti.x + m->multiButton->w &&
                           y >= m->posMulti.y && y <= m->posMulti.y + m->multiButton->h) {
                    m->inSubMenu = 0;
                    m->inMultiMenu = 1;
                    Mix_PlayMusic(m->clickSound, 1);
                    break;
                } else if (x >= m->posBack.x && x <= m->posBack.x + m->backButton->w &&
                           y >= m->posBack.y && y <= m->posBack.y + m->backButton->h) {
                    Mix_PlayMusic(m->clickSound, 1);
                    *n=0;
                    break;
                }
            } else if (m->inMultiMenu) {
                if (x >= m->posButton1.x && x <= m->posButton1.x + m->button1->w &&
                    y >= m->posButton1.y && y <= m->posButton1.y + m->button1->h) {
                    Mix_PlayMusic(m->clickSound, 1);
                    break;
                } else if (x >= m->posButton2.x && x <= m->posButton2.x + m->button2->w &&
                           y >= m->posButton2.y && y <= m->posButton2.y + m->button2->h) {
                    Mix_PlayMusic(m->clickSound, 1);
                    break;
                } else if (x >= m->posButton3.x && x <= m->posButton3.x + m->button3->w &&
                           y >= m->posButton3.y && y <= m->posButton3.y + m->button3->h) {
                    Mix_PlayMusic(m->clickSound, 1);
                    break;
                } else if (x >= m->posButton4.x && x <= m->posButton4.x + m->button4->w &&
                           y >= m->posButton4.y && y <= m->posButton4.y + m->button4->h) {
                    Mix_PlayMusic(m->clickSound, 1);break;
                } else if (x >= m->posButton5.x && x <= m->posButton5.x + m->button5->w &&
                           y >= m->posButton5.y && y <= m->posButton5.y + m->button5->h) {
                    Mix_PlayMusic(m->clickSound, 1);
                    init_menu4(m2);
                    *n=3;
                    break;
                } else if (x >= m->posBack.x && x <= m->posBack.x + m->backButton->w &&
                           y >= m->posBack.y && y <= m->posBack.y + m->backButton->h) {
                    m->inMultiMenu = 0;
                    m->inSubMenu=1;
                    *n=0;
                    break; // Retour au menu principal
                }
            }
        }
        if(event->type ==SDL_KEYDOWN){
            if (event->key.keysym.sym == SDLK_RETURN && m->inMultiMenu ==1) {
                m->inMultiMenu = 0;
                m->inSubMenu = 1;
                Mix_PlayMusic(m->clickSound, 1);
                init_menu4(m2);
                *n = 3;
                break;
            }
        }

        // Gérer le mouvement de la souris
        if (event->type == SDL_MOUSEMOTION) {
            int x = event->motion.x;
            int y = event->motion.y;

            m->hoverMono = (x >= m->posMono.x && x <= m->posMono.x + m->monoButton->w &&
                         y >= m->posMono.y && y <= m->posMono.y + m->monoButton->h);
            m->hoverMulti = (x >= m->posMulti.x && x <= m->posMulti.x + m->multiButton->w &&
                          y >= m->posMulti.y && y <= m->posMulti.y + m->multiButton->h);
            m->hoverBack = (x >= m->posBack.x && x <= m->posBack.x + m->backButton->w &&
                         y >= m->posBack.y && y <= m->posBack.y + m->backButton->h);

            m->hoverButton1 = (x >= m->posButton1.x && x <= m->posButton1.x + m->button1->w &&
                            y >= m->posButton1.y && y <= m->posButton1.y + m->button1->h);
            m->hoverButton2 = (x >= m->posButton2.x && x <= m->posButton2.x + m->button2->w &&
                y >= m->posButton2.y && y <= m->posButton2.y + m->button2->h);
            m->hoverButton3 = (x >= m->posButton3.x && x <= m->posButton3.x + m->button3->w &&
                y >= m->posButton3.y && y <= m->posButton3.y + m->button3->h);
            m->hoverButton4 = (x >= m->posButton4.x && x <= m->posButton4.x + m->button4->w &&
                y >= m->posButton4.y && y <= m->posButton4.y + m->button4->h);
            m->hoverButton5 = (x >= m->posButton5.x && x <= m->posButton5.x + m->button5->w &&
                y >= m->posButton5.y && y <= m->posButton5.y + m->button5->h);
        }
    }
}

void afficher_menu2(Menu2 m,SDL_Surface* ecran) {
    // Effacer l'écran
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 0, 0, 0));
    // Afficher l'image de fond
    SDL_BlitSurface(m.image, NULL, ecran, &m.posecranimg);

    // Afficher le sous-menu
    if (m.sousMenu == 0) {
        // Afficher la question "Voulez-vous sauvegarder votre jeu ?" en jaune
        SDL_Color textColor = {255, 255, 0}; // Couleur jaune (R=255, G=255, B=0)
        SDL_Surface* textSurface = TTF_RenderText_Solid(m.police, "Voulez-vous sauvegarder votre jeu ?", textColor);
        if (textSurface == NULL) {
            //fprintf(stderr, "Erreur de rendu du texte : %s\n", TTF_GetError());
        } else {
            SDL_Rect textPos = {650, 450, 0, 0}; // Position du texte (ajustez si nécessaire)
            SDL_BlitSurface(textSurface, NULL, ecran, &textPos);
            SDL_FreeSurface(textSurface);
        }
        // Afficher les boutons "Oui" et "Non" avec l'effet de survol
        SDL_BlitSurface(m.hoverOui ? m.ouiHover : m.oui, NULL, ecran, &m.posoui);
        SDL_BlitSurface(m.hoverNon ? m.nonHover : m.non, NULL, ecran, &m.posnon);
    } else if (m.sousMenu == 1) {
        // Afficher les boutons "Charger le jeu" et "Nouvelle Partie" avec l'effet de survol
        SDL_BlitSurface(m.hoverCharger ? m.chargerHover : m.charger, NULL, ecran, &m.poscharger);
        SDL_BlitSurface(m.hoverPartie ? m.partieHover : m.partie, NULL, ecran, &m.pospartie);
    }
    // Mettre à jour l'écran
    SDL_Flip(ecran);
}
int collision_avec_souris(Menu4 *game, SDL_Rect pos_btn) {
    if (!game || !game->buttonmusic) return 0;

    int x_souris, y_souris;
    SDL_GetMouseState(&x_souris, &y_souris);

    if (x_souris >= pos_btn.x && x_souris <= pos_btn.x + pos_btn.w &&
        y_souris >= pos_btn.y && y_souris <= pos_btn.y + pos_btn.h) {
        Mix_PlayChannel(-1, game->buttonmusic, 0);
        return 1;
    }
    return 0;
}
int collision_avec_souris2(Menu4 *game, SDL_Rect pos_btn) {
    if (!game || !game->buttonmusic2) return 0;

    int x_souris, y_souris;
    SDL_GetMouseState(&x_souris, &y_souris);

    if (x_souris >= pos_btn.x && x_souris <= pos_btn.x + pos_btn.w &&
        y_souris >= pos_btn.y && y_souris <= pos_btn.y + pos_btn.h) {
        Mix_PlayChannel(-1, game->buttonmusic2, 0);
        return 1;
    }
    return 0;
}
int collision_avec_souris3(Menu4 *game, SDL_Rect pos_btn) {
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
