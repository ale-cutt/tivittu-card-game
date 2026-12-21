
#include "render.h"
#include <stdio.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define CARTA_LARGHEZZA 100.0f
#define CARTA_ALTEZZA   160.0f

// Usiamo 'static' così la matrice di texture è accessibile SOLO in questo file (incapsulamento)
static Texture2D carteTex[N_SUITS][(N_CARD/N_SUITS)+1];
static Texture2D retroTex;

void RENDER_Init(int larghezza, int altezza, const char* titolo) {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);
    InitWindow(larghezza, altezza, titolo);
    SetTargetFPS(60);

    // Caricamento carte
    for (int seme = 0; seme < 4; seme++) {
        for (int val = 1; val <= 10; val++) {
            int numeroFile = (seme * 10) + val;
            const char* path = TextFormat("assets/Carte_Siciliane/%d.png", numeroFile);
            carteTex[seme][val] = LoadTexture(path);

            //miglioro la qualità
            GenTextureMipmaps(&carteTex[seme][val]); // Genera livelli di dettaglio
            SetTextureFilter(carteTex[seme][val], TEXTURE_FILTER_BILINEAR); // Filtro trilineare
        }
    }



    // Caricamento retro
    retroTex = LoadTexture("assets/retro.png");
    // --- MIGLIORAMENTO QUALITÀ RETRO ---
    GenTextureMipmaps(&retroTex);
    SetTextureFilter(retroTex, TEXTURE_FILTER_BILINEAR);
}

void RENDER_Close(void) {
    for (int seme = 0; seme < 4; seme++) {
        for (int val = 1; val <= 10; val++) {
            UnloadTexture(carteTex[seme][val]);
        }
    }
    UnloadTexture(retroTex);
    CloseWindow();
}

void RENDER_DisegnaCarta(Card carta, Vector2 pos, float rotazione) {
    // Sicurezza sui limiti
    if (!(carta.suit >= 0 && carta.suit < 4 && carta.val >= 1 && carta.val <= 10)) return;

    Texture2D tex = carteTex[carta.suit][carta.val];

    //Definiamo il rettangolo SORGENTE (la parte dell'immagine originale da usare)
    // Usiamo l'intera immagine originale.
    Rectangle sourceRec = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };

    // Definiamo il rettangolo di DESTINAZIONE (dove e quanto grande disegnarla)
    // Le coordinate 'x, y' qui indicheranno dove sarà posizionata l'ORIGINE (il pivot).
    Rectangle destRec = { pos.x, pos.y, CARTA_LARGHEZZA, CARTA_ALTEZZA};

    // Definiamo l'ORIGINE della rotazione (il pivot)
    // Per far ruotare la carta su se stessa, l'origine deve essere il suo centro.
    // L'origine è relativa all'angolo in alto a sinistra del rettangolo di destinazione.
    Vector2 origin = { CARTA_LARGHEZZA / 2.0f, CARTA_ALTEZZA/ 2.0f };

    // Disegniamo con DrawTexturePro
    // destRec: dice a Raylib dove posizionare e quanto grande fare la carta
    // origin: dice a Raylib quale punto all'interno della carta deve essere usato come pivot
    //         e posizionato sulle coordinate destRec.x/y.
    DrawTexturePro(tex, sourceRec, destRec, origin, rotazione, WHITE);
}

void RENDER_DisegnaRetro(Vector2 pos, float rotazione) {
    Rectangle src = { 0.0f, 0.0f, (float)retroTex.width, (float)retroTex.height };
    Rectangle dest = { pos.x, pos.y, CARTA_LARGHEZZA, CARTA_ALTEZZA };
    Vector2 origin = { CARTA_LARGHEZZA / 2.0f, CARTA_ALTEZZA / 2.0f };

    DrawTexturePro(retroTex, src, dest, origin, rotazione, WHITE);
}