#ifndef TIVITTU_DECKS_H
#define TIVITTU_DECKS_H
#include <stdio.h>
#include <stdlib.h>

#define N_CARD 40
#define N_SUITS 4

//Keeping the traditional italian names for suits
// Cups, Coins, Clubs, Swords
typedef enum {coppe, oro, bastoni, spade}t_suit;


typedef struct card {
    int val;
    t_suit suit;
} Card;

#define BLANK_CARD (Card){0, 0}

typedef struct deck *Deck;

Deck DECKinit();
void fillDeck(Deck deck);
void push(Deck deck, Card card);
Card draw(Deck deck);
void reverseDeck(Deck deck1, Deck deck2); //put deck1 in deck2
void shuffle(Deck deck);
int DECKcount(Deck deck);
void DECKfree(Deck deck);
Card DECKtop(Deck deck);

#endif //TIVITTU_DECKS_H