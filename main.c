#include "game_state.h"
#include "render.h"
#include <stdio.h>

#include "raygui.h"


int main(void) {
    // 1. Inizializzazione della logica di gioco
    FILE *fp = fopen("carte.txt", "r");
    if (!fp) return 1;
    Deck mazzo_generale = leggiMazzo(fp);
    fclose(fp);

    //Game State
    StatoGioco gs = StatoGiocoInit();

    //Distribuisco le carte
    mescola(mazzo_generale);
    Card carta;
    while (DECKcount(mazzo_generale)!=0) {
        carta = pesca(mazzo_generale);
        push(gs.mazzo_pesca_g2, carta);
        carta = pesca(mazzo_generale);
        push(gs.mazzo_pesca_g1, carta);
    }

    //Inizializzazione di Raylib
    RENDER_Init(1200, 800, "Tivittu");

    bool inMenu = true, finePartita = false, inGioco = false, giocatoreSingolo = false, multiGiocatore = false, impostazioni = false;
    gs.turno_giocatore = 1; //1->Umano, 2->Computer
    int vincitore = 0;

    // Giocatore 1 (In basso)
    Vector2 posPescaG1 = { 600, 650 };
    Vector2 posAccumuloG1 = { 600, 550 };
    Vector2 posPescataG1 = {750, 650};

    // Giocatore 2 (In alto)
    Vector2 posPescaG2 = { 600, 150 };
    Vector2 posAccumuloG2 = { 600, 250 };
    Vector2 posPescataG2 = {750, 150};

    // Mazzi dei Semi (Colonna a sinistra)
    Vector2 posSemeOro     = { 120, 130 };
    Vector2 posSemeBastoni = { 120, 310 };
    Vector2 posSemeCoppe   = { 120, 490 };
    Vector2 posSemeSpade   = { 120, 670 };


    t_hitboxes HitBoxes;

    //DEFINISCO LE HITBOX

            // Hitbox dei mazzi di pesca e accumulo
            HitBoxes.hitboxPescaG1 = (Rectangle) {
                posPescaG1.x - 80.0f,
                posPescaG1.y - 50.0f,
                160.0f,
                100.0f
            };
            HitBoxes.hitboxAccumuloG1 = (Rectangle) {
                posAccumuloG1.x-80.0f,
                posAccumuloG1.y-50.0f,
                160.0f,
                100.0f
            };
            HitBoxes.hitboxPescaG2 = (Rectangle) {
                posPescaG2.x-80.0f,
                posPescaG2.y-50.0f,
                160.0f,
                100.0f};
            HitBoxes.hitboxAccumuloG2 = (Rectangle) {
                posAccumuloG2.x-80.0f,
                posAccumuloG2.y-50.0f,
                160.0f,
                100.0f
            };

            //Hitbox delle carte temporanee per la decisione
            HitBoxes. hitboxPescataG1 = (Rectangle) {
                posPescataG1.x-50.0f,
                posPescataG1.y-80.0f,
                100.0f,
                160.0f
            };

            HitBoxes.hitboxPescataG2 = (Rectangle) {
                posPescataG2.x-50.0f,
                posPescataG2.y-80.0f,
                100.0f,
                160.0f
            };

            //Hitbox dei mazzi per i semi
            HitBoxes.hitboxBastoni = (Rectangle) {
                posSemeBastoni.x-50.0f,
                posSemeBastoni.y-80.0f,
                100.0f,
                160.0f
            };
            HitBoxes.hitboxOro = (Rectangle) {
                posSemeOro.x-50.0f,
                posSemeOro.y-80.0f,
                100.0f,
                160.0f
            };
            HitBoxes.hitboxSpade = (Rectangle) {
                posSemeSpade.x-50.0f,
                posSemeSpade.y-80.0f,
                100.0f,
                160.0f
            };
            HitBoxes.hitboxCoppe = (Rectangle) {
                posSemeCoppe.x-50.0f,
                posSemeCoppe.y-80.0f,
                100.0f,
                160.0f
            };

    //Game Loop
    while (!WindowShouldClose()) {
        //FASE DI LOGICA
        if (!inGioco) {
        }
        else if (inGioco) {
            const char* textWin;
            int textFontSize = 40, textWinWidth;

            if (DECKcount(gs.mazzo_pesca_g1)==0 && DECKcount(gs.mazzo_accumulo_g1)==0 && gs.topPescataG1.val==0) {
                vincitore =1;
                finePartita = true;
            }
            if (DECKcount(gs.mazzo_pesca_g2)==0 && DECKcount(gs.mazzo_accumulo_g2)==0 && gs.topPescataG2.val==0) {
                vincitore =2;
                finePartita = true;
            }

            //TURNO GIOCATORE 1
            if (gs.turno_giocatore==1) {
                gestisciTurnoUmano(&gs, HitBoxes);
            }
            if (gs.turno_giocatore==2 && giocatoreSingolo) {
                gs.timerComputer += GetFrameTime(); // Accumula il tempo trascorso (in secondi)

                if (gs.timerComputer >= 0.85f) {     // Quando è passato tot tempo
                    gestisciTurnoComputer(&gs);     // ...fai muovere il computer
                    gs.timerComputer = 0.0f;        // Reset del timer
                }
            }
            if (gs.turno_giocatore==2 && multiGiocatore) {
                gestisciTurnoUmano2(&gs, HitBoxes);
            }
        }

        // --- GRAFICA (RENDER) ---
        BeginDrawing();
        ClearBackground(DARKGREEN); // Tavolo da gioco verde
        if (inMenu) {
            const char* titolo  = "Tivittu!";
            int fontSizeTitolo = 40, titoloWidth = MeasureText(titolo, fontSizeTitolo);
            DrawText(titolo, 600-(titoloWidth/2.0f), 100, fontSizeTitolo, WHITE);

            GuiSetStyle(DEFAULT, TEXT_SIZE,22);

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(RED));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(MAROON)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
            if (GuiButton((Rectangle){ 450, 350, 300, 60 }, "Giocatore Singolo")) {
                //Inizia il gioco in giocatore singolo
                inMenu = false;
                inGioco = true;
                giocatoreSingolo = true;
            }

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(YELLOW));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(GOLD)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
            if (GuiButton((Rectangle){ 450, 430, 300, 60 }, "Multigiocatore")) {
                //Inizia il gioco in multigiocatore
                inMenu = false;
                inGioco = true;
                multiGiocatore = true;
            }

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(LIME));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(DARKGREEN)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
            if (GuiButton((Rectangle){ 450, 510, 300, 60 }, "Impostazioni")) {
                // Impostazioni
                impostazioni = true;
            }
        }

        else if (inGioco){
            // --- DISEGNO GIOCATORE 1 ---
            // Disegna mazzo pesca G1 (se ci sono ancora carte)
            if (DECKcount(gs.mazzo_pesca_g1) > 0) {
                RENDER_DisegnaRetro(posPescaG1, 90.0f);
            }
            // Disegna carta in cima all'accumulo G1 (se il valore è diverso da 0)
            if (gs.topAccumuloG1.val != 0) {
                RENDER_DisegnaCarta(gs.topAccumuloG1, posAccumuloG1, 90.0f);
            }
            if (gs.topPescataG1.val!=0) {
                RENDER_DisegnaCarta(gs.topPescataG1, posPescataG1, 0.0f);
            }

            // --- DISEGNO GIOCATORE 2 ---
            if (DECKcount(gs.mazzo_pesca_g2) > 0) {
                RENDER_DisegnaRetro(posPescaG2, 90.0f);
            }
            if (gs.topAccumuloG2.val != 0) {
                RENDER_DisegnaCarta(gs.topAccumuloG2, posAccumuloG2, 90.0f);
            }
            if (gs.topPescataG2.val!=0) {
                RENDER_DisegnaCarta(gs.topPescataG2, posPescataG2, 0.0f);
            }

            // --- DISEGNO MAZZI DEI SEMI (A sinistra) ---
            // Disegniamo dei "segnaposto" per far capire dove andranno le carte
            int fontSize = 18, textWidth;
            const char* testo;
            DrawRectangleLines(posSemeOro.x - 50.0f, posSemeOro.y - 80.0f,    100.0f, 160.0f, Fade(WHITE, 0.3f));
            if (DECKcount(gs.mazzi_seme[oro])==0) {
                testo = "Oro";
                textWidth = MeasureText(testo, fontSize);
                DrawText(testo, posSemeOro.x-(textWidth/2.0f), posSemeOro.y-(fontSize/2.0f), fontSize, WHITE);
            }
            DrawRectangleLines(posSemeBastoni.x - 50.0f, posSemeBastoni.y - 80.0f, 100.0f, 160.0f, Fade(WHITE, 0.3f));
            if (DECKcount(gs.mazzi_seme[bastoni])==0) {
                testo = "Bastoni";
                textWidth = MeasureText(testo, fontSize);
                DrawText(testo, posSemeBastoni.x-(textWidth/2.0f), posSemeBastoni.y-(fontSize/2.0f), fontSize, WHITE);
            }
            DrawRectangleLines(posSemeCoppe.x - 50.0f, posSemeCoppe.y - 80.0f, 100.0f, 160.0f, Fade(WHITE, 0.3f));
            if (DECKcount(gs.mazzi_seme[coppe])==0) {
                testo = "Coppe";
                textWidth = MeasureText(testo, fontSize);
                DrawText(testo, posSemeCoppe.x-(textWidth/2.0f), posSemeCoppe.y-(fontSize/2.0f), fontSize, WHITE);
            }
            DrawRectangleLines(posSemeSpade.x - 50.0f, posSemeSpade.y - 80.0f, 100.0f, 160.0f, Fade(WHITE, 0.3f));
            if (DECKcount(gs.mazzi_seme[spade])==0) {
                testo = "Spade";
                textWidth = MeasureText(testo, fontSize);
                DrawText(testo, posSemeSpade.x-(textWidth/2.0f), posSemeSpade.y-(fontSize/2.0f), fontSize, WHITE);
            }

            // Se ci sono carte nei mazzi dei semi, le disegniamo
            if (gs.topSemi[oro].val != 0) RENDER_DisegnaCarta(gs.topSemi[oro], posSemeOro, 0.0f);
            if (gs.topSemi[bastoni].val != 0) RENDER_DisegnaCarta(gs.topSemi[bastoni], posSemeBastoni, 0.0f);
            if (gs.topSemi[coppe].val != 0) RENDER_DisegnaCarta(gs.topSemi[coppe], posSemeCoppe, 0.0f);
            if (gs.topSemi[spade].val != 0) RENDER_DisegnaCarta(gs.topSemi[spade], posSemeSpade, 0.0f);

            // Qualche testo di aiuto
            DrawText(TextFormat("Turno del giocatore: %d", gs.turno_giocatore), 500, 20, 20, LIGHTGRAY);
            if (gs.tivittuG1>0 || gs.tivittuG2>0) {
                const char* textTivittu = "Tivittu!";
                int textTivittuWidth = MeasureText(textTivittu, 40);
                DrawText(textTivittu, 600-(textTivittuWidth/2.0f), 380, 40, WHITE);
            }
        }
        if (finePartita) {
            int fontSize = 24, textWidth;
            const char* textWin;
            switch (vincitore) {
                case 1: {
                    textWin = "Giocatore 1 ha vinto!";
                    break;
                }
                case 2: {
                    if (giocatoreSingolo == true)
                        textWin = "Avversario ha vinto (Skill Issue Bro)";
                    else
                        textWin = "Giocatore 2 ha vinto!";
                    break;
                }
                default:
                    textWin = "";
            }
            textWidth = MeasureText(textWin, fontSize);
            DrawText(textWin, 600-(textWidth/2.0f), 100, fontSize, WHITE);
            GuiSetStyle(DEFAULT, TEXT_SIZE,22);

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(RED));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(MAROON)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(WHITE));
            if (GuiButton((Rectangle){ 450, 350, 300, 60 }, "Torna al Menù")) {
                inMenu = true;
                inGioco = false;
                giocatoreSingolo = false;
                multiGiocatore = false;
                finePartita = false;
            }

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(YELLOW));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(GOLD)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
            if (GuiButton((Rectangle){ 450, 430, 300, 60 }, "Gioca ancora")) {
                StatoGiocoFree(&gs);
                gs = StatoGiocoInit();
                fp = fopen("carte.txt", "r");
                if (!fp) return 1;
                    mazzo_generale = leggiMazzo(fp);
                fclose(fp);
                mescola(mazzo_generale);
                while (DECKcount(mazzo_generale)!=0) {
                    carta = pesca(mazzo_generale);
                    push(gs.mazzo_pesca_g2, carta);
                    carta = pesca(mazzo_generale);
                    push(gs.mazzo_pesca_g1, carta);
                }
                inMenu = false;
                inGioco = true;
                finePartita = false;
            }

            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, ColorToInt(LIME));
            GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, ColorToInt(DARKGREEN)); // Colore al passaggio del mouse
            GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, ColorToInt(BLACK));
            if (GuiButton((Rectangle){ 450, 510, 300, 60 }, "Esci")) {
                return 1;
            }
        }
        EndDrawing();
        }
    // 4. Pulizia risorse
    RENDER_Close();
    DECKfree(mazzo_generale);
    StatoGiocoFree(&gs);
    return 0;
}
