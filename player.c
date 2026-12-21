//
// Created by Alessandro Cuttaia on 20/12/2026.
//

#include "player.h"



Player PlayerInit() {
    Player p = malloc(sizeof(*p));
    p->acc_deck = DECKinit();
    p->draw_deck = DECKinit();
    p->topDraw = BLANK_CARD;
    p->hasDrawn = 0;
    p->tivittu = 0;
    p->tivittuPhase =0;
    return p;
}
void PlayerFree(Player p) {
    DECKfree(p->acc_deck);
    DECKfree(p->draw_deck);
    free(p);
}

