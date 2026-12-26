#include "decks.h"
#include <time.h>


struct deck {
    int N;
    Card *vett;
};

Deck DECKinit() {
    Deck deck = malloc(sizeof(*deck));
    deck->N = 0;
    deck->vett = malloc(N_CARD*sizeof(Card));
    return deck;
}

void fillDeck(Deck deck) {
    Card card;
    for (int i=0; i<N_SUITS;i++) {
        for (int j =1; j<=N_CARD/N_SUITS;j++) {
            card.suit = i;
            card.val = j;
            push(deck, card);
        }
    }
}

void push(Deck deck, Card card) {
    if (deck->N<N_CARD) {
        deck->vett[deck->N] = card;
        deck->N++;
    }
}

Card draw(Deck deck) {
    if (DECKcount(deck)==0)
        return BLANK_CARD;
    Card card;
    deck->N--;
    card = deck->vett[deck->N];
    return card;
}

void reverseDeck(Deck deck1, Deck deck2) {
    Card card;
    while (deck1->N!=0) {
        card = draw(deck1);
        push(deck2, card);
    }
}


void shuffle(Deck deck) {
    srand(time(NULL));
    for (int i = deck->N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck->vett[i];
        deck->vett[i] = deck->vett[j];
        deck->vett[j] = temp;
    }
}

int DECKcount(Deck deck) {
    return deck->N;
}

void DECKfree(Deck deck) {
    free(deck->vett);
    free(deck);
}

Card DECKtop(Deck deck) {
    if (DECKcount(deck)==0)
        return BLANK_CARD;
    return deck->vett[deck->N-1];
}