//
// Created by Alessandro Cuttaia on 20/12/2026.
//

#ifndef TIVITTU_PLAYER_H
#define TIVITTU_PLAYER_H

#include "decks.h"
struct player{
    Deck draw_deck;
    Deck acc_deck;
    Card topDraw;
    int hasDrawn;
    int tivittu;
    int tivittuPhase;
};

typedef struct player *Player;

Player PlayerInit();
void PlayerFree(Player p);

#endif //TIVITTU_PLAYER_H