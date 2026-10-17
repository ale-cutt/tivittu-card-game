//
// Created by Alessandro Cuttaia on 01/08/2026.
//

#include "game_state.h"


int accumuloCompatibile(Card card1, Card card2) {
    if (card1.val == 0 || card2.val == 0) return 0;
    return card1.val == card2.val-1 || card1.val == card2.val+1;
}
int semeCompatibile(Card card, Card top_seme) {
    if (card.seme == top_seme.seme && card.val == top_seme.val+1)
        return 1;
    return 0;
}

StatoGioco StatoGiocoInit() {
    StatoGioco game_state;
    //Mazzi giocatori
    game_state.mazzo_pesca_g1 = DECKinit();
    game_state.mazzo_pesca_g2 = DECKinit();
    game_state.mazzo_accumulo_g1 = DECKinit();
    game_state.mazzo_accumulo_g2 = DECKinit();

    //Mazzi semi
    for (int i =0;i<4;i++) {
        game_state.mazzi_seme[i] = DECKinit();
    }

    // Variabili per ricordare l'ultima carta in cima ai mazzi di accumulo
    // Impostiamo val=0 per indicare che il mazzo è vuoto all'inizio
    for (int i=0;i<4;i++) {
        game_state.topSemi[i] = (Card) {0, i};
    }

    game_state.topPescataG1 = (Card) {0, 0};
    game_state.topPescataG2 = (Card) {0, 0};

    game_state.topAccumuloG1 = (Card) {0, 0};
    game_state.topAccumuloG2 = (Card) {0, 0};

    //Variabili per le gestioni dei turni
    game_state.pescataG1 = 0;
    game_state.pescataG2 = 0;
    game_state.tivittuG1 = 0;
    game_state.tivittuG2 = 0;
    game_state.faseTivittuG1 = 0;
    game_state.faseTivittuG2 = 0;
    game_state.turno_giocatore = 0;
    game_state.timerComputer = 0.0f;
    game_state.timerTivittu = 0.0f;
    return game_state;
}
void StatoGiocoFree(StatoGioco *g) {
    DECKfree(g->mazzo_pesca_g1);
    DECKfree(g->mazzo_pesca_g2);
    DECKfree(g->mazzo_accumulo_g1);
    DECKfree(g->mazzo_accumulo_g2);
    for (int i=0;i<4;i++)
        DECKfree(g->mazzi_seme[i]);
}

void gestisciTurnoUmano(StatoGioco *g, t_hitboxes HitBoxes) {

    Vector2 mousePos = GetMousePosition();
    // Devo pescare
    if (g->tivittuG1>0) {
        g->timerTivittu += GetFrameTime(); // Accumula il tempo ad ogni frame

        if (g->faseTivittuG1 == 0) {
            if (g->timerTivittu>0.8f) {
                if (DECKcount(g->mazzo_pesca_g1) == 0 && DECKcount(g->mazzo_accumulo_g1) > 0) {
                    giraMazzo(g->mazzo_accumulo_g1, g->mazzo_pesca_g1);
                    g->topAccumuloG1 = (Card){0, 0};
                }

                if (DECKcount(g->mazzo_pesca_g1) > 0) {
                    g->topPescataG1 = pesca(g->mazzo_pesca_g1); // Usa direttamente la tua variabile
                    g->faseTivittuG1= 1;
                    g->timerTivittu = 0.0f;
                }
                else {
                    g->tivittuG1 = 0;
                    g->turno_giocatore = 2;
                    return;
                }
            }
        }
        else if (g->faseTivittuG1 == 1) {
            if (g->timerTivittu >= 0.8f) {
                push(g->mazzo_accumulo_g1, g->topPescataG1); // La inserisce nel mazzo accumulo
                g->topAccumuloG1 = g->topPescataG1;
                g->topPescataG1 = (Card){0, 0};              // Svuota la carta pescata

                g->faseTivittuG1 = 0;
                g->timerTivittu = 0.0f;
                g->tivittuG1--;

                if (g->tivittuG1 == 0) {
                    g->turno_giocatore = 2;
                }
            }
        }
        return;
    }
    if (!g->pescataG1) {
        //Pesco dal mazzo di pesca
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxPescaG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Se il mazzo di pesca è vuoto ma l'accumulo ha carte, lo rigira
            if (DECKcount(g->mazzo_pesca_g1) == 0 && DECKcount(g->mazzo_accumulo_g1) > 0) {
                giraMazzo(g->mazzo_accumulo_g1, g->mazzo_pesca_g1);
                g->topAccumuloG1 = (Card){0, 0}; // L'accumulo ora è vuoto
            }

            if (DECKcount(g->mazzo_pesca_g1) > 0) {
                g->topPescataG1 = pesca(g->mazzo_pesca_g1);
                g->pescataG1 = 1;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(g->mazzo_accumulo_g1) > 0) {
                g->topPescataG1 = pesca(g->mazzo_accumulo_g1);
                g->pescataG1 = 1;
                g->topAccumuloG1 = DECKtop(g->mazzo_accumulo_g1);
            }
        }
    }
    else {
        //Verifico quale mazzo ha la precedenza per il Tivittu
        int scelta = -1, i;
        for (i=0;i<4;i++) {
            if (semeCompatibile(g->topAccumuloG1, g->topSemi[i]) || semeCompatibile(g->topPescataG1, g->topSemi[i])) {
                scelta = i;
                break;
            }
        }

        if (scelta <0 && (accumuloCompatibile(g->topAccumuloG1, g->topAccumuloG2) || accumuloCompatibile(g->topPescataG1, g->topAccumuloG2))) {
            scelta = 4;
        }

        bool mosso = false;

        //Inserisco nel mazzo avversario
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (accumuloCompatibile(g->topPescataG1, g->topAccumuloG2)) {
                g->topAccumuloG2 = g->topPescataG1;
                push(g->mazzo_accumulo_g2, g->topPescataG1);
                mosso = true;
                if (scelta>=0 && scelta<4) { //andava messo in un mazzo dei semi
                    g->tivittuG1 = 3;
                }
            }
        }
        //Inserisco nel mazzo dei bastoni
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxBastoni) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG1, g->topSemi[bastoni])) {
                g->topSemi[bastoni]= g->topPescataG1;
                push(g->mazzi_seme[bastoni], g->topPescataG1);
                mosso = true;
            }
        }
        //Inserisco nel mazzo oro
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxOro) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG1, g->topSemi[oro])) {
                g->topSemi[oro]= g->topPescataG1;
                push(g->mazzi_seme[oro], g->topPescataG1);
                mosso = true;
            }
        }
        //Inserisco nel mazzo coppe
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxCoppe) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG1, g->topSemi[coppe])) {
                g->topSemi[coppe] = g->topPescataG1;
                push(g->mazzi_seme[coppe], g->topPescataG1);
                mosso = true;
            }
        }
        //Inserisco nel mazzo spade
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxSpade) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG1, g->topSemi[spade])) {
                g->topSemi[spade]= g->topPescataG1;
                push(g->mazzi_seme[spade], g->topPescataG1);
                mosso = true;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxPescaG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(g->mazzo_accumulo_g1)>0 && DECKcount(g->mazzo_pesca_g1)==0) {
                push(g->mazzo_accumulo_g1, g->topPescataG1);
                g->topPescataG1 = (Card) {0,0};
                giraMazzo(g->mazzo_accumulo_g1, g->mazzo_pesca_g1);
                mosso = true;
            }
        }
        if (mosso) {
            g->topPescataG1 = (Card){0,0};
            g->pescataG1 = 0; //Posso ripescare
        }
        //Posso solo inserire nel mio accumulo, finisce il turno
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            g->topAccumuloG1 = g->topPescataG1;
            push(g->mazzo_accumulo_g1, g->topPescataG1);
            g->topPescataG1 = (Card){0,0};
            g->pescataG1 = 0;
            if (scelta>=0) { //andava messa in un mazzo di semi o nel mazzo avversario
                g->tivittuG1=3;
            }
            else
                g->turno_giocatore = 2; //finisce il turno
        }
    }
}

void gestisciTurnoUmano2(StatoGioco *g, t_hitboxes HitBoxes) {

    Vector2 mousePos = GetMousePosition();
    // Devo pescare
    if (g->tivittuG2>0) {
        g->timerTivittu += GetFrameTime(); // Accumula il tempo ad ogni frame

        if (g->faseTivittuG2 == 0) {
            if (g->timerTivittu>0.8f) {
                if (DECKcount(g->mazzo_pesca_g2) == 0 && DECKcount(g->mazzo_accumulo_g2) > 0) {
                    giraMazzo(g->mazzo_accumulo_g2, g->mazzo_pesca_g2);
                    g->topAccumuloG2 = (Card){0, 0};
                }

                if (DECKcount(g->mazzo_pesca_g2) > 0) {
                    g->topPescataG2 = pesca(g->mazzo_pesca_g2); // Usa direttamente la tua variabile
                    g->faseTivittuG2= 1;
                    g->timerTivittu = 0.0f;
                }
                else {
                    g->tivittuG2 = 0;
                    g->turno_giocatore = 1;
                    return;
                }
            }
        }
        else if (g->faseTivittuG2 == 1) {
            if (g->timerTivittu >= 0.8f) {
                push(g->mazzo_accumulo_g2, g->topPescataG2); // La inserisce nel mazzo accumulo
                g->topAccumuloG2 = g->topPescataG2;
                g->topPescataG2 = (Card){0, 0};              // Svuota la carta pescata

                g->faseTivittuG2 = 0;
                g->timerTivittu = 0.0f;
                g->tivittuG2--;

                if (g->tivittuG2 == 0) {
                    g->turno_giocatore = 2;
                }
            }
        }
        return;
    }
    if (!g->pescataG2) {
        //Pesco dal mazzo di pesca
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxPescaG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Se il mazzo di pesca è vuoto ma l'accumulo ha carte, lo rigira
            if (DECKcount(g->mazzo_pesca_g2) == 0 && DECKcount(g->mazzo_accumulo_g2) > 0) {
                giraMazzo(g->mazzo_accumulo_g2, g->mazzo_pesca_g2);
                g->topAccumuloG2 = (Card){0, 0}; // L'accumulo ora è vuoto
            }

            if (DECKcount(g->mazzo_pesca_g2) > 0) {
                g->topPescataG2 = pesca(g->mazzo_pesca_g2);
                g->pescataG2 = 1;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(g->mazzo_accumulo_g2) > 0) {
                g->topPescataG2 = pesca(g->mazzo_accumulo_g2);
                g->pescataG2 = 1;
                g->topAccumuloG2 = DECKtop(g->mazzo_accumulo_g2);
            }
        }
    }
    else {
        //Verifico quale mazzo ha la precedenza per il Tivittu
        int scelta = -1, i;
        for (i=0;i<4;i++) {
            if (semeCompatibile(g->topAccumuloG2, g->topSemi[i]) || semeCompatibile(g->topPescataG2, g->topSemi[i])) {
                scelta = i;
                break;
            }
        }

        if (scelta <0 && (accumuloCompatibile(g->topAccumuloG2, g->topAccumuloG1) || accumuloCompatibile(g->topPescataG2, g->topAccumuloG1))) {
            scelta = 4;
        }

        bool mosso = false;

        //Inserisco nel mazzo avversario
        if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (accumuloCompatibile(g->topPescataG2, g->topAccumuloG1)) {
                g->topAccumuloG1 = g->topPescataG2;
                push(g->mazzo_accumulo_g1, g->topPescataG2);
                mosso = true;
                if (scelta>=0 && scelta<4) { //andava messo in un mazzo dei semi
                    g->tivittuG2 = 3;
                }
            }
        }
        //Inserisco nel mazzo dei bastoni
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxBastoni) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG2, g->topSemi[bastoni])) {
                g->topSemi[bastoni]= g->topPescataG2;
                push(g->mazzi_seme[bastoni], g->topPescataG2);
                mosso = true;
            }
        }
        //Inserisco nel mazzo oro
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxOro) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG2, g->topSemi[oro])) {
                g->topSemi[oro]= g->topPescataG2;
                push(g->mazzi_seme[oro], g->topPescataG2);
                mosso = true;
            }
        }
        //Inserisco nel mazzo coppe
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxCoppe) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG2, g->topSemi[coppe])) {
                g->topSemi[coppe] = g->topPescataG2;
                push(g->mazzi_seme[coppe], g->topPescataG2);
                mosso = true;
            }
        }
        //Inserisco nel mazzo spade
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxSpade) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (semeCompatibile(g->topPescataG2, g->topSemi[spade])) {
                g->topSemi[spade]= g->topPescataG2;
                push(g->mazzi_seme[spade], g->topPescataG2);
                mosso = true;
            }
        }
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxPescaG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (DECKcount(g->mazzo_accumulo_g2)>0 && DECKcount(g->mazzo_pesca_g2)==0) {
                push(g->mazzo_accumulo_g2, g->topPescataG2);
                g->topPescataG2 = (Card) {0,0};
                giraMazzo(g->mazzo_accumulo_g2, g->mazzo_pesca_g2);
                mosso = true;
            }
        }
        if (mosso) {
            g->topPescataG2 = (Card){0,0};
            g->pescataG2 = 0; //Posso ripescare
        }
        //Posso solo inserire nel mio accumulo, finisce il turno
        else if (CheckCollisionPointRec(mousePos, HitBoxes.hitboxAccumuloG2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            g->topAccumuloG2 = g->topPescataG2;
            push(g->mazzo_accumulo_g2, g->topPescataG2);
            g->topPescataG2 = (Card){0,0};
            g->pescataG2 = 0;
            if (scelta>=0) { //andava messa in un mazzo di semi o nel mazzo avversario
                g->tivittuG2=3;
            }
            else
                g->turno_giocatore = 1; //finisce il turno
        }
    }
}

void gestisciTurnoComputer(StatoGioco *gs) {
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

StatoGioco NuovaPartita() {

}