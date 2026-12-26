//
// Created by Alessandro Cuttaia on 01/08/2026.
//

#include "game_state.h"


int compatibleAcc(Card card1, Card card2) {
    if (card1.val == 0 || card2.val == 0) return 0;
    return card1.val == card2.val-1 || card1.val == card2.val+1;
}
int compatibleSuit(Card card, Card top_suit) {
    if (card.val==0)
        return 0;
    if (top_suit.val==0) return (card.val==1); //empty deck
    if (card.suit == top_suit.suit && card.val == top_suit.val+1)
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
    fillDeck(game_state.completeDeck);
    shuffle(game_state.completeDeck);

    game_state.player_turn=0;


    //Variabili per le gestioni dei turni
    game_state.timerComputer = 0.0f;
    game_state.timerTivittu = 0.0f;
    return game_state;
}
void GameStateFree(GameState *g) {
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
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxDraw[idx]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            //Checking for tivittu
            Card accTop  = DECKtop(p1->acc_deck);
            bool accPlayable = (accTop.val!=0) && (compatibleSuit(accTop, DECKtop(g->suitsDeck[accTop.suit])) ||
                compatibleAcc(accTop, DECKtop(p2->acc_deck)));

            //Even though the card on the accumulation deck was playable you drew, tivittu penalty
            if (accPlayable) {
                p1->tivittu = 3;
                p1->tivittuPhase = 0;
                g->timerTivittu = 0.0f;
                return;
            }
            // If drawing deck is empty but accumulation deck is not, reverse the deck
            if (DECKcount(p1->draw_deck) == 0 && DECKcount(p1->acc_deck) > 0) {
                reverseDeck(p1->acc_deck, p1->draw_deck);
            }

            if (DECKcount(p1->draw_deck) > 0) {
                p1->topDraw = draw(p1->draw_deck);
                p1->hasDrawn=1;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAcc[idx]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(p1->acc_deck) > 0) {
                p1->topDraw = draw(p1->acc_deck);
                p1->hasDrawn = 1;
            }
        }
    }
    else {
        //Verifying which deck has priority to check for tivittu
        int choice = -1, i;
        if (p1->topDraw.val!=0 &&
            (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[p1->topDraw.suit]))))
            choice = p1->topDraw.suit;

        else if (compatibleAcc(p1->topDraw, DECKtop(p2->acc_deck)))
            choice = 4;

        bool moved = false; //if moved==true one extra turn is taken

        //Insert in opponent's accumulation deck
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAcc[1-idx]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (compatibleAcc(p1->topDraw, DECKtop(p2->acc_deck))) {
                push(p2->acc_deck, p1->topDraw);
                moved = true;
                if (choice>=0 && choice<N_SUITS) { //It had to be inserted in one of the suits decks
                    p1->tivittu = 3;
                    p1->tivittuPhase = 0;
                    g->timerTivittu = 0.0f;
                }
            }
        }
        //Insert only in the correct suits deck, don't check the other hitboxes
        else if (p1->topDraw.val !=0 && CheckCollisionPointRec(mousePos, HitBoxes.hitboxesSuits[p1->topDraw.suit]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            int s = p1->topDraw.suit;
            if (compatibleSuit(p1->topDraw, DECKtop(g->suitsDeck[s]))) {
                push(g->suitsDeck[s], p1->topDraw);
                moved = true;
            }
        }

            if (moved) {
                p1->topDraw = BLANK_CARD;
                p1->hasDrawn = 0;
            }
            //I can only insert in my own accumulation deck, my turn is finished
            else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAcc[idx]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                push(p1->acc_deck, p1->topDraw);
                p1->topDraw = BLANK_CARD;
                p1->hasDrawn = 0;
                if (choice>=0) { //Suits decks or opponent's accumulation deck had priority, tivittu penalty
                    p1->tivittu=3;
                    p1->tivittuPhase =0;
                    g->timerTivittu = 0.0f;
                }
                else
                    g->player_turn = 1-idx;
            }
        }
    }

void manageComputerTurn(GameState *gs){
    int i;
    int choice; //If I can use the card on top of the accumulation deck I memorize where I can insert it, otherwise I draw
    Player cp = gs->players[1];
    Player human = gs->players[0];
    //PHASE 1: drawing phase
    if (cp->hasDrawn==0) {
        //Verifying if I can use the accumulation deck top card
        Card topAcc = DECKtop(cp->acc_deck);
        bool accPlayable = (topAcc.val!=0) && (compatibleSuit(topAcc, DECKtop(gs->suitsDeck[topAcc.suit])) ||
        compatibleAcc(topAcc, DECKtop(human->acc_deck)));

        if (accPlayable)
            cp->topDraw = draw(cp->acc_deck);
        //Otherwise I draw
        else {
            if (DECKcount(cp->draw_deck)==0 && DECKcount(cp->acc_deck)>0)
                reverseDeck(cp->acc_deck, cp->draw_deck);

            if (DECKcount(cp->draw_deck)>0)
                cp->topDraw = draw(cp->draw_deck);
        }
        if (cp->topDraw.val!=0)
            cp->hasDrawn = 1;
    }
    //PHASE 2: play the card
    else {
        choice = -1;

        // Look for the suits
        if (cp->topDraw.val!=0 && compatibleSuit(cp->topDraw, DECKtop(gs->suitsDeck[cp->topDraw.suit])))
            choice = cp->topDraw.suit;
        else if (cp->topDraw.val!=0 && compatibleAcc(cp->topDraw, DECKtop(human->acc_deck))) {
            choice = 4;
        }

        if (choice >= 0 && choice <N_SUITS) {
            push(gs->suitsDeck[choice], cp->topDraw);
        }
        else if (compatibleAcc(cp->topDraw, DECKtop(human->acc_deck))) {
            push(human->acc_deck, cp->topDraw);
        }
        else {
            //Can't do anything else, play it in its own accumulation deck and pass the turn
            push(cp->acc_deck, cp->topDraw);
            gs->player_turn = 0; // End of the computer's turn
        }
        cp->topDraw = BLANK_CARD;
        cp->hasDrawn = 0;
    }
}

GameState NewGame(GameState *g, int starting_idx) {
    if (g!=NULL)
        GameStateFree(g);
    GameState new_g = GameStateInit();

    //Dealing the cards
    Card card;
    while (DECKcount(new_g.completeDeck)>0) {
        card = draw(new_g.completeDeck);
        push(new_g.players[starting_idx]->draw_deck, card);
        card = draw(new_g.completeDeck);
        push(new_g.players[1-starting_idx]->draw_deck, card);
    }
    new_g.player_turn = starting_idx;
    return new_g;
}