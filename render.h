#ifndef TIVITTU_RENDER_H
#define TIVITTU_RENDER_H

#include "raylib.h"
#include "decks.h"

#define CARD_WIDTH 100.0f
#define CARD_HEIGHT 160.0f

typedef struct {
    Card card;
    Vector2 pos;
    bool visible;
}CartaVisiva;

// Initializes Raylib and loads all the textures
void RENDER_Init(int width, int height, const char* title);

//Unloads the texture and closes the window
void RENDER_Close(void);

//Helper functions to draw the card asset
void RENDER_DrawCard(Card card, Vector2 pos, float rotation);
void RENDER_DrawBack(Vector2 pos, float rotation);

#endif //TIVITTU_RENDER_H