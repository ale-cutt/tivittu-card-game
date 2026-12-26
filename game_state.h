//
// Created by Alessandro Cuttaia on 01/08/2026.
//

#ifndef TIVITTU_GAME_STATE_H
#define TIVITTU_GAME_STATE_H
#include "decks.h"
#include "raylib.h"
#include "player.h"

#define N_PLAYERS 2

typedef struct {
    // Hitbox for drawing and accumulation decks
    Rectangle hitboxDraw[N_PLAYERS];
    Rectangle hitboxAcc[N_PLAYERS];

    //Hitbox for temporary cards to decide
    Rectangle hitboxDrawn[N_PLAYERS];

    //Hitbox of suits decks
    Rectangle hitboxesSuits[N_SUITS];

} t_hitboxes;

typedef struct {
    //Players
    Player players[N_PLAYERS];

    //Decks for the suits
    Deck completeDeck;
    Deck suitsDeck[N_SUITS];

    //=0 if it's player 1 turn, 1 otherwise
    int player_turn;

    float timerComputer;
    float timerTivittu;
} GameState;

GameState GameStateInit();
void GameStateFree(GameState *g);

void manageHumanTurn(GameState *g, int idx, t_hitboxes HitBoxes);
void manageComputerTurn(GameState *gs);

int compatibleAcc(Card card1, Card card2);
int compatibleSuit(Card card, Card top_suit);

GameState NewGame(GameState *g, int starting_idx);

#endif //TIVITTU_GAME_STATE_H