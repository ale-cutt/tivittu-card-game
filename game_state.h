//
// Created by Alessandro Cuttaia on 01/08/2026.
//

#ifndef TIVITTU_GAME_STATE_H
#define TIVITTU_GAME_STATE_H
#include "decks.h"
#include "raylib.h"

typedef struct {
    // Hitbox dei mazzi di pesca e accumulo
    Rectangle hitboxPescaG1;
    Rectangle hitboxAccumuloG1;
    Rectangle hitboxPescaG2;
    Rectangle hitboxAccumuloG2;

    //Hitbox delle carte temporanee per la decisione
    Rectangle hitboxPescataG1;
    Rectangle hitboxPescataG2;

    //Hitbox dei mazzi per i semi
    Rectangle hitboxBastoni;
    Rectangle hitboxOro;
    Rectangle hitboxSpade;
    Rectangle hitboxCoppe;

} t_hitboxes;

typedef struct {
    //Mazzi
    Deck mazzo_pesca_g1, mazzo_accumulo_g1;
    Deck mazzo_pesca_g2, mazzo_accumulo_g2;
    Deck mazzi_seme[4];

    //Carte in cima ai mazzi
    Card topAccumuloG1, topAccumuloG2;
    Card topPescataG1, topPescataG2;
    Card topSemi[4];

    int pescataG1, pescataG2; //stato del turno
    int turno_giocatore; //se =1 giocatore, =2 computer
    int tivittuG1, tivittuG2;
    int faseTivittuG1, faseTivittuG2;
    float timerComputer;
    float timerTivittu;
} StatoGioco;

StatoGioco StatoGiocoInit();
void StatoGiocoFree(StatoGioco *g);

void gestisciTurnoUmano(StatoGioco *g, t_hitboxes HitBoxes);
void gestisciTurnoUmano2(StatoGioco *g, t_hitboxes HitBoxes);
void gestisciTurnoComputer(StatoGioco *gs);

int accumuloCompatibile(Card card1, Card card2);
int semeCompatibile(Card card, Card top_seme);

#endif //TIVITTU_GAME_STATE_H