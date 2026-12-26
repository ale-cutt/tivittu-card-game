
#include "render.h"
#include <stdio.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"



static Texture2D cardsTex[N_SUITS][(N_CARD/N_SUITS)+1];
static Texture2D backTex;

void RENDER_Init(int width, int height, const char* title) {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
    InitWindow(width, height, title);
    SetTargetFPS(60);

    //Loading cards
    for (int suit = 0; suit < N_SUITS; suit++) {
        for (int val = 1; val <= N_CARD/N_SUITS; val++) {
            int numberFile = (suit * N_CARD/N_SUITS) + val;
            const char* path = TextFormat("assets/Carte_Siciliane/%d.png", numberFile);
            cardsTex[suit][val] = LoadTexture(path);

            //Improving the quality
            GenTextureMipmaps(&cardsTex[suit][val]);
            SetTextureFilter(cardsTex[suit][val], TEXTURE_FILTER_BILINEAR);
        }
    }



    // Loading the back of the cards
    backTex = LoadTexture("assets/retro.png");
    // Improving the quality
    GenTextureMipmaps(&backTex);
    SetTextureFilter(backTex, TEXTURE_FILTER_BILINEAR);
}

void RENDER_Close(void) {
    for (int seme = 0; seme < N_CARD; seme++) {
        for (int val = 1; val <= N_CARD/N_SUITS; val++) {
            UnloadTexture(cardsTex[seme][val]);
        }
    }
    UnloadTexture(backTex);
    CloseWindow();
}

void RENDER_DrawCard(Card card, Vector2 pos, float rotation) {
    // Check on the bounds
    if (!(card.suit >= 0 && card.suit < N_SUITS && card.val >= 1 && card.val <= N_CARD/N_SUITS)) return;

    Texture2D tex = cardsTex[card.suit][card.val];

    //As a source we use the whole image
    Rectangle sourceRec = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };

    // Define the rectangle destination, where the card will be drawn
    Rectangle destRec = { pos.x, pos.y, CARD_WIDTH, CARD_HEIGHT};

    //Define the origin for rotation
    Vector2 origin = { CARD_WIDTH / 2.0f, CARD_HEIGHT/ 2.0f };


    DrawTexturePro(tex, sourceRec, destRec, origin, rotation, WHITE);
}

void RENDER_DrawBack(Vector2 pos, float rotazione) {
    Rectangle src = { 0.0f, 0.0f, (float)backTex.width, (float)backTex.height };
    Rectangle dest = { pos.x, pos.y, CARD_WIDTH, CARD_HEIGHT };
    Vector2 origin = { CARD_WIDTH / 2.0f, CARD_HEIGHT / 2.0f };

    DrawTexturePro(backTex, src, dest, origin, rotazione, WHITE);
}