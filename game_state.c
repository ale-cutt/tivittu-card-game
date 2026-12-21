//
// Created by Alessandro Cuttaia on 01/08/2026.
//

#include "game_state.h"


int compatibleAcc(Card card1, Card card2) {
    if (card1.val == 0 || card2.val == 0) return 0;
    return card1.val == card2.val-1 || card1.val == card2.val+1;
}
int compatibleSuit(Card card, Card top_seme) {
    if (card.suit == top_seme.suit && card.val == top_seme.val+1)
        return 1;
    return 0;
}

GameState GameStateInit() {
    GameState game_state;
    //Players
    for (int i=0;i<N_PLAYERS;i++) {
        game_state.players[i] = PlayerInit();
    }

    //Mazzi semi
    for (int i =0;i<N_SUITS;i++) {
        game_state.suitsDeck[i] = DECKinit();
    }

    //Complete deck
    game_state.completeDeck = DECKinit();

    game_state.player_turn=0;


    //Variabili per le gestioni dei turni
    game_state.timerComputer = 0.0f;
    game_state.timerTivittu = 0.0f;
    return game_state;
}
void StatoGiocoFree(GameState *g) {
    for (int i =0;i<N_PLAYERS;i++)
        PlayerFree(g->players[i]);
    for (int i=0;i<4;i++)
        DECKfree(g->suitsDeck[i]);
    DECKfree(g->completeDeck);
}

void manageHumanTurn(GameState *g, int idx, t_hitboxes HitBoxes) {
    Player p1 = g->players[idx];
    Player p2 = g->players[1-idx];
    Vector2 mousePos = GetMousePosition();
    //Tivittu penalty
    if (p1->tivittu>0) {
        g->timerTivittu += GetFrameTime();

        if (p1->tivittuPhase == 0) {
            if (g->timerTivittu>0.8f) {
                if (DECKcount(p1->draw_deck) == 0 && DECKcount(p1->acc_deck) > 0) {
                    reverseDeck(p1->acc_deck, p1->draw_deck);
                }

                if (DECKcount(p1->draw_deck) > 0) {
                    p1->topDraw = draw(p1->draw_deck);
                    p1->tivittuPhase= 1;
                    g->timerTivittu = 0.0f;
                }
                else {
                    p1->tivittu=0;
                    g->player_turn = 1-idx;
                    return;
                }
            }
        }
        else if (p1->tivittuPhase == 1) {
            if (g->timerTivittu >= 0.8f) {
                push(p1->acc_deck, p1->topDraw); //Insert in accumulation deck
                p1->topDraw = BLANK_CARD;

                p1->tivittuPhase = 0;
                g->timerTivittu = 0.0f;
                p1->tivittu--;

                if (p1->tivittu == 0) {
                    g->player_turn = 1-idx;
                }
            }
        }
        return;
    }
    if (!p1->hasDrawn) {
        //Drawing
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxDrawG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // If drawing deck is empty but accumulation deck is not, reverse the deck
            if (DECKcount(p1->draw_deck) == 0 && DECKcount(p1->acc_deck) > 0) {
                reverseDeck(p1->acc_deck, p1->draw_deck);
            }

            if (DECKcount(p1->draw_deck) > 0) {
                p1->topDraw = draw(p1->draw_deck);
                p1->hasDrawn=1;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(p1->acc_deck) > 0) {
                p1->topDraw = draw(p1->acc_deck);
                p1->hasDrawn = 1;
            }
        }
    }
    else {
        //Verifying which deck has priority to check for tivittu
        int choice = -1, i;
        for (i=0;i<N_SUITS;i++) {
            if (compatibleSuit(DECKtop(p1->acc_deck), DECKtop(g->suitsDeck[i])) || compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[i]))) {
                choice = i;
                break;
            }
        }

        if (choice <0 && (compatibleAcc(DECKtop(p1->acc_deck), DECKtop(p2->acc_deck)) || compatibleAcc(p1->topDraw, DECKtop(p2->acc_deck)))){
            choice = 4;
        }

        bool moved = false; //if moved==true one extra turn is taken

        //Insert in opponent's accumulation deck
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleAcc(p1->topDraw, DECKtop(p2->acc_deck))) {
                push(p2->acc_deck, p1->topDraw);
                moved = true;
                if (choice>=0 && choice<4) { //It had to be inserted in one of the suits decks
                    p1->tivittu = 3;
                }
            }
        }
        //Insert in bastoni (clubs) deck
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxesSuits[bastoni]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[bastoni]))) {
                push(g->suitsDeck[bastoni], p1->topDraw);
                moved = true;
            }
        }
        //Insert in oro (coins) deck
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxesSuits[oro]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[oro]))) {
                push(g->suitsDeck[oro], p1->topDraw);
                moved = true;
            }
        }
        //Insert in coppe (cups) deck
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxesSuits[coppe]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[coppe]))) {
                push(g->suitsDeck[coppe], p1->topDraw);
                moved = true;
            }
        }
        //Insert in spade (swords) deck
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxesSuits[spade]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[spade]))) {
                push(g->suitsDeck[spade], p1->topDraw);
                moved = true;
            }
        }

        if (moved) {
            p1->topDraw = BLANK_CARD;
            p1->hasDrawn = 0;
        }
        //I can only insert in my own accumulation deck, my turn is finished
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            push(p1->acc_deck, p1->topDraw);
            p1->topDraw = BLANK_CARD;
            p1->hasDrawn = 0;
            if (choice>=0) { //Suits decks or opponent's accumulation deck had priority, tivittu penalty
                p1->tivittu=3;
            }
            else
                g->player_turn = 1-idx;
        }
    }
}

void manageHumanTurn(GameState *gs) {
    int i;
    int scelta; //memorizzo dove mettere la carta di accumulo se e' possibile utilizzarla, altrimenti devo pescare dal mazzo di pesca

    //FASE 1: fase di pesca
    if (gs->pescataG2==0) {
        //Verifico se posso usare l'accumulo
        scelta = -1;
        for (i=0;i<4;i++) {
            if (semeCompatibile(gs->topAccumuloG2, gs->topSemi[i])) {
                scelta = i;
                break;
            }
        }
        //Se con la carta di accumulo posso fare push sui semi o sull'accumulo avversario la pesco
        if (scelta>=0 || accumuloCompatibile(gs->topAccumuloG2, gs->topAccumuloG1)) {
            gs->topPescataG2 = pesca(gs->mazzo_accumulo_g2);
            if (DECKcount(gs->mazzo_accumulo_g2)>0)
                gs->topAccumuloG2 = DECKtop(gs->mazzo_accumulo_g2);
            else
                gs->topAccumuloG2 = (Card){0,0};
        }
        //altrimenti pesco dal mazzo di pesca
        else {
            if (DECKcount(gs->mazzo_pesca_g2)==0 && DECKcount(gs->mazzo_accumulo_g2)>0) {
                giraMazzo(gs->mazzo_accumulo_g2, gs->mazzo_pesca_g2);
                gs->topAccumuloG2 = (Card){0, 0};
            }

            if (DECKcount(gs->mazzo_pesca_g2)>0)
                gs->topPescataG2 = pesca(gs->mazzo_pesca_g2);
        }
        gs->pescataG2=1;
    }
    //FASE 2: piazzo la carta
    else {
        scelta = -1;

        // Cerca se può metterla in uno dei semi
        for (i = 0; i < 4; i++) {
            if (semeCompatibile(gs->topPescataG2, gs->topSemi[i])) {
                scelta = i;
                break;
            }
        }

        if (scelta >= 0) {
            push(gs->mazzi_seme[scelta], gs->topPescataG2);
            gs->topSemi[scelta] = gs->topPescataG2;
            gs->topPescataG2 = (Card){0, 0};
            gs->pescataG2 = 0; // Ha piazzato, può ripescare! (Fase 1)
        }
        else if (accumuloCompatibile(gs->topPescataG2, gs->topAccumuloG1)) {
            push(gs->mazzo_accumulo_g1, gs->topPescataG2);
            gs->topAccumuloG1 = gs->topPescataG2;
            gs->topPescataG2 = (Card){0, 0};
            gs->pescataG2 = 0; // Ha piazzato, può ripescare! (Fase 1)
        }
        else {
            // Non può fare nulla, la mette nel suo accumulo e PASSA IL TURNO
            push(gs->mazzo_accumulo_g2, gs->topPescataG2);
            gs->topAccumuloG2 = gs->topPescataG2;
            gs->topPescataG2 = (Card){0, 0};
            gs->pescataG2 = 0;
            gs->turno_giocatore = 1; // Fine turno, tocca a te
        }
    }
}

GameState NuovaPartita() {

}