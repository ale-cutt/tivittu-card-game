#ifndef TIVITTU_RENDER_H
#define TIVITTU_RENDER_H

#include "raylib.h"
#include "decks.h"

typedef struct {
    Card carta;
    Vector2 posizione;
    bool visibile;
}CartaVisiva;

// Inizializza Raylib e carica tutte le texture
void RENDER_Init(int larghezza, int altezza, const char* titolo);

// Scarica le texture e chiude la finestra
void RENDER_Close(void);

// Funzioni helper per disegnare
void RENDER_DisegnaCarta(Card carta, Vector2 pos, float rotazione);
void RENDER_DisegnaRetro(Vector2 pos, float rotazione);

#endif //TIVITTU_RENDER_H