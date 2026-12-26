#include "game_state.h"
#include "render.h"
#include <stdio.h>

#include "raygui.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

#define CARDS_X_POS 600
#define DRAWN_X_POS 750

#define P1_DRAW_Y_POS 650
#define P1_ACC_Y_POS 550
#define P1_DRAWN_Y_POS 650

#define P2_DRAW_Y_POS 150
#define P2_ACC_Y_POS 250
#define P2_DRAWN_Y_POS 150

#define SUITS_X_POS 120

#define COPPE_Y_POS 130
#define ORO_Y_POS 310
#define BASTONI_Y_POS 490
#define SPADE_Y_POS 670

typedef enum {SCREEN_MENU, SCREEN_PLAYING, SCREEN_GAMEOVER, SCREEN_SETTINGS } AppScreen;
typedef enum {MODE_SINGLEPLAYER, MODE_MULTIPLAYER} GameMode;
typedef enum {ENG, ITA} Language;


int main(void) {
    // Initializing game logic

    //Game State
    GameState gs = NewGame(NULL, 0);

    //Raylib initialization
    RENDER_Init(SCREEN_WIDTH, SCREEN_HEIGHT, "Tivittu");

    int winner = 0;

    // Player 1 (index 0, bottom of the screen) and Player 2 (index 1, top of the screen)
    Vector2 posDraw[N_PLAYERS] = {{ CARDS_X_POS, P1_DRAW_Y_POS }, { CARDS_X_POS, P2_DRAW_Y_POS}};
    Vector2 posAcc[N_PLAYERS] = {{ CARDS_X_POS, P1_ACC_Y_POS }, { CARDS_X_POS, P2_ACC_Y_POS }};
    Vector2 posDrawn[N_PLAYERS] = {{DRAWN_X_POS, P1_DRAWN_Y_POS}, {DRAWN_X_POS, P2_DRAWN_Y_POS}};

    // Suits decks positions
    Vector2 posSuits[N_SUITS] = {{ SUITS_X_POS, COPPE_Y_POS }, { SUITS_X_POS, ORO_Y_POS},
        { SUITS_X_POS, BASTONI_Y_POS }, { SUITS_X_POS, SPADE_Y_POS}};


    t_hitboxes HitBoxes;

    //DEFINISCO LE HITBOX

    // Hitbox for drawing and accumulation decks

    for (int i=0;i<N_PLAYERS;i++) {
        HitBoxes.hitboxDraw[i] = (Rectangle){
            posDraw[i].x - CARD_HEIGHT/2.0,
            posDraw[i].y - CARD_WIDTH/2.0,
            CARD_HEIGHT,
            CARD_WIDTH
        };

        HitBoxes.hitboxAcc[i] = (Rectangle){
            posAcc[i].x - CARD_HEIGHT/2.0,
            posAcc[i].y - CARD_WIDTH/2.0,
            CARD_HEIGHT,
            CARD_WIDTH
        };

        HitBoxes.hitboxDrawn[i] = (Rectangle){
            posDrawn[i].x - CARD_WIDTH/2.0,
            posDrawn[i].y - CARD_HEIGHT/2.0,
            CARD_WIDTH,
            CARD_HEIGHT
        };
    }

    //HitBoxes for suits decks
    for (int i =0;i<N_SUITS;i++) {
        HitBoxes.hitboxesSuits[i] = (Rectangle){
            posSuits[i].x - CARD_WIDTH/2.0,
                posSuits[i].y - CARD_HEIGHT/2.0,
                CARD_WIDTH,
                CARD_HEIGHT
            };
    }

    AppScreen app_screen = SCREEN_MENU;
    GameMode game_mode = MODE_SINGLEPLAYER;
    Language language = ITA;

    bool shouldExit = false;
    //Game Loop
    while (!WindowShouldClose() && !shouldExit) {
        //===== LOGIC PHASE =====
        switch (app_screen) {
            case SCREEN_PLAYING: {
                const char* textWin;
                int textFontSize = 40, textWinWidth;

                for (int i=0;i<N_PLAYERS;i++) {
                    if (DECKcount(gs.players[i]->draw_deck)==0 && DECKcount(gs.players[i]->acc_deck)==0 && gs.players[i]->topDraw.val==0) {
                        winner = i;
                        app_screen = SCREEN_GAMEOVER;
                    }
                }

                //PLAYER1's TURN
                if (gs.player_turn==0) {
                    manageHumanTurn(&gs,0, HitBoxes);
                }
                //PLAYER2's TURN
                else if (gs.player_turn==1) {

                    switch (game_mode) {
                        case MODE_SINGLEPLAYER: {
                            gs.timerComputer += GetFrameTime(); // Accumula il tempo trascorso (in secondi)

                            if (gs.timerComputer >= 0.85f) {     // Quando è passato tot tempo
                                manageComputerTurn(&gs);     // ...fai muovere il computer
                                gs.timerComputer = 0.0f;        // Reset del timer
                            }
                            break;
                        }
                        case MODE_MULTIPLAYER: {
                            manageHumanTurn(&gs,1, HitBoxes);
                            break;
                        }
                        default:
                            break;
                    }

                }
                break;
            }
            case SCREEN_SETTINGS:{break;}
            case SCREEN_GAMEOVER:{break;}
            case SCREEN_MENU:{break;}
            default: break;
        }

        //===== RENDER PHASE =====
        BeginDrawing();
        ClearBackground(DARKGREEN); // Tavolo da gioco verde
        switch (app_screen) {
            case SCREEN_MENU: {
                const char* title  = "Tivittu!";
                int fontSizeTitle = 40, titleWidth = MeasureText(title, fontSizeTitle);
                DrawText(title, 600-(titleWidth/2.0f), 100, fontSizeTitle, WHITE);

                GuiSetStyle(DEFAULT, TEXT_SIZE,22);

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(RED));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(MAROON)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
                char* text;
                switch (language) {
                    case ITA: {text = "Giocatore Singolo"; break;}
                    case ENG: {text = "SinglePlayer"; break;}
                    default: {text = "Giocatore Singolo"; break;}
                }
                if (GuiButton((Rectangle){ 450, 350, 300, 60 }, text)) {
                    //Starts the game in single player
                    gs = NewGame(&gs, 0);
                    game_mode = MODE_SINGLEPLAYER;
                    app_screen = SCREEN_PLAYING;
                }

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(YELLOW));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(GOLD)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
                switch (language) {
                    case ITA: {text = "Multigiocatore"; break;}
                    case ENG: {text = "Multiplayer"; break;}
                    default: {text = "Multigiocatore"; break;}
                }
                if (GuiButton((Rectangle){ 450, 430, 300, 60 }, text)) {
                    //Starts the game in multiplayer
                    gs = NewGame(&gs, 0);
                    game_mode = MODE_MULTIPLAYER;
                    app_screen = SCREEN_PLAYING;
                }

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(LIME));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(DARKGREEN)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
                switch (language) {
                    case ITA: {text = "Impostazioni"; break;}
                    case ENG: {text = "Settings"; break;}
                    default: {text = "Impostazioni"; break;}
                }
                if (GuiButton((Rectangle){ 450, 510, 300, 60 }, text)) {
                    //Settings
                    app_screen = SCREEN_SETTINGS;
                }
                break;
            }
            case SCREEN_PLAYING:{
                // === DRAWING THE PLAYERS ===

                for (int i =0;i<N_PLAYERS;i++) {

                    //Drawing the drawing decks
                    if (DECKcount(gs.players[i]->draw_deck) > 0) {
                        RENDER_DrawBack(posDraw[i], 90.0f);
                    }

                    // Drawing the top cards of the accumulation decks
                    RENDER_DrawCard(DECKtop(gs.players[i]->acc_deck), posAcc[i], 90.0f);


                    if (gs.players[i]->topDraw.val!=0) {
                        RENDER_DrawCard(gs.players[i]->topDraw, posDrawn[i], 0.0f);
                    }
                }

                // --- DISEGNO MAZZI DEI SEMI (A sinistra) ---
                char *suitsIta[N_SUITS] = {"Coppe", "Oro", "Bastoni", "Spade"};
                char *suitsEng[N_SUITS] = {"Cups", "Coins", "Clubs", "Swords"};
                int fontSize = 18, textWidth;
                const char* testo;

                for (int i=0;i<N_SUITS;i++) {
                    DrawRectangleLines(posSuits[i].x - CARD_WIDTH/2.0f, posSuits[i].y - CARD_HEIGHT/2.0f,    CARD_WIDTH, CARD_HEIGHT, Fade(WHITE, 0.3f));
                    //Placeholders in case there are no cards in the suits decks yet
                    if (DECKcount(gs.suitsDeck[i])==0) {
                        switch (language) {
                            case ITA: {testo = suitsIta[i]; break;}
                            case ENG: {testo = suitsEng[i]; break;}
                            default: {testo = suitsIta[i]; break;}
                        }
                        textWidth = MeasureText(testo, fontSize);
                        DrawText(testo, posSuits[i].x-(textWidth/2.0f), posSuits[i].y-(fontSize/2.0f), fontSize, WHITE);
                    }
                    //If the suits decks are not empty, we draw the top card
                    else
                        RENDER_DrawCard(DECKtop(gs.suitsDeck[i]), posSuits[i], 0.0f);
                }




                // Qualche testo di aiuto
                char *textTurn;
                switch (language) {
                    case ITA: {textTurn = "Turno del giocatore: %d"; break;}
                    case ENG: {textTurn = "Player %d's turn"; break;}
                    default: {textTurn = "Turno del giocatore: %d"; break;}
                }
                DrawText(TextFormat(textTurn, gs.player_turn+1), 500, 20, 20, LIGHTGRAY);
                if (gs.players[0]->tivittu>0 || gs.players[1]->tivittu>0) {
                    const char* textTivittu = "Tivittu!";
                    int textTivittuWidth = MeasureText(textTivittu, 40);
                    DrawText(textTivittu, 600-(textTivittuWidth/2.0f), 380, 40, WHITE);
                }
                break;
            }
            case SCREEN_GAMEOVER: {
                int fontSize = 24, textWidth;
                const char* textWin;
                switch (winner) {
                    case 0: {
                        switch (language) {
                            case ITA: {textWin = "Giocatore 1 ha vinto!"; break;}
                            case ENG: {textWin = "Player 1 won!"; break;}
                            default: {textWin = "Giocatore 1 ha vinto!"; break;}
                        }
                        break;
                    }
                    case 1: {
                        switch (language) {
                            case ITA: {
                                switch (game_mode) {
                                    case MODE_SINGLEPLAYER: {textWin = "Avversario ha vinto! (Skill Issue bro, perdere contro il bot...)"; break;}
                                    case MODE_MULTIPLAYER: {textWin = "Giocatore 2 ha vinto!"; break;}
                                    default: break;
                                }
                                break;
                            }
                            case ENG: {
                                switch (game_mode) {
                                    case MODE_SINGLEPLAYER: {textWin = "The computer won! (Skill Issue bro, losing against a bot, c'mon...)"; break;}
                                    case MODE_MULTIPLAYER: {textWin = "Player 2 won!"; break;}
                                    default: break;
                                }
                            }
                        }
                        break;
                    }
                    default: {
                        textWin = "";
                        break;
                    }
                }
                textWidth = MeasureText(textWin, fontSize);
                DrawText(textWin, 600-(textWidth/2.0f), 100, fontSize, WHITE);
                GuiSetStyle(DEFAULT, TEXT_SIZE,22);

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(RED));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(MAROON)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
                if (GuiButton((Rectangle){ 450, 350, 300, 60 }, "Torna al Menù")) {
                    app_screen = SCREEN_MENU;
                }

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(YELLOW));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(GOLD)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
                if (GuiButton((Rectangle){ 450, 430, 300, 60 }, "Gioca ancora")) {
                    gs = NewGame(&gs, 0);
                    app_screen = SCREEN_PLAYING;
                }

                GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(LIME));
                GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(DARKGREEN)); // Colore al passaggio del mouse
                GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
                if (GuiButton((Rectangle){ 450, 510, 300, 60 }, "Esci")) {
                    shouldExit = true;
                }
                break;
            }
            case SCREEN_SETTINGS:{break;}
            }
                EndDrawing();
        }
        // 4. Pulizia risorse
        RENDER_Close();
        GameStateFree(&gs);
        return 0;
    }