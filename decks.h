#ifndef TIVITTU_DECKS_H
#define TIVITTU_DECKS_H
#include <stdio.h>
#include <stdlib.h>

typedef enum {coppe, oro, bastoni, spade}t_seme;


typedef struct card {
    int val;
    t_seme seme;
} Card;

typedef struct deck *Deck;

Deck DECKinit();
void push(Deck mazzo, Card carta);
Card pesca(Deck mazzo);
void giraMazzo(Deck mazzo1, Deck mazzo2); //metto mazzo1 in mazzo2
Deck leggiMazzo(FILE *fp);
void mescola(Deck mazzo);
int DECKcount(Deck mazzo);
void DECKfree(Deck mazzo);
Card DECKtop(Deck mazzo);

#endif //TIVITTU_DECKS_H