#include "decks.h"
#include <time.h>


struct deck {
    int N;
    Card *vett;
};

Deck DECKinit() {
    Deck mazzo = malloc(sizeof(*mazzo));
    mazzo->N = 0;
    mazzo->vett = malloc(40*sizeof(Card));
    return mazzo;
}

void push(Deck mazzo, Card carta) {
    if (mazzo->N<40) {
        mazzo->vett[mazzo->N] = carta;
        mazzo->N++;
    }
}

Card pesca(Deck mazzo) {
    if (DECKcount(mazzo)==0)
        return (Card) {0, 0};
    Card carta;
    mazzo->N--;
    carta = mazzo->vett[mazzo->N];
    return carta;
}

void giraMazzo(Deck mazzo1, Deck mazzo2) {
    Card carta;
    while (mazzo1->N!=0) {
        carta = pesca(mazzo1);
        push(mazzo2, carta);
    }
}

Deck leggiMazzo(FILE *fp) {
    Deck mazzo = DECKinit();
    Card carta;
    for (int i=0;i<40;i++) {
        fscanf(fp, "%d: %d", &carta.seme, &carta.val);
        push(mazzo, carta);
    }
    return mazzo;
}

void mescola(Deck mazzo) {
    srand(time(NULL));
    for (int i = mazzo->N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = mazzo->vett[i];
        mazzo->vett[i] = mazzo->vett[j];
        mazzo->vett[j] = temp;
    }
}

int DECKcount(Deck mazzo) {
    return mazzo->N;
}

void DECKfree(Deck mazzo) {
    free(mazzo->vett);
    free(mazzo);
}

Card DECKtop(Deck mazzo) {
    return mazzo->vett[mazzo->N-1];
}