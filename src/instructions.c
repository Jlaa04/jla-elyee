#include <SDL.h>
#include <SDL_ttf.h>
#include "states.h"
#include "instructions.h"

// Ces variables existent dans game.c
extern SDL_Renderer *renderer;
extern TTF_Font *font;

GameState instructionsScreen(int screenW, int screenH)
{
    SDL_Event e;

    // ---------------------------------------
    // Vérifier si la police est chargée
    // ---------------------------------------
    if (!font)
    {
        return STATE_MENU;
    }

    const char* lines[] = {
        "INSTRUCTIONS",
        "",
        "Joueur 1 (Rouge) :",
        "Q = Gauche",
        "D = Droite",
        "Z = Saut",
        "ESPACE = Tir",
        "",
        "Joueur 2 (Bleu) :",
        "Fleche Gauche/Droite = Deplacement",
        "Fleche Haut = Saut",
        "P = Tir",
        "",
        "Appuyez sur ESC pour revenir"
    };

    const int lineCount = sizeof(lines) / sizeof(lines[0]);

    while (1)
    {
        // ================================
        // EVENTS
        // ================================
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                return STATE_MENU;

            if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                    return STATE_MENU;
            }
        }

        // ================================
        // RENDER
        // ================================
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderClear(renderer);

        SDL_Color white = {255, 255, 255, 255};

        for (int i = 0; i < lineCount; i++)
        {
            SDL_Surface* s = TTF_RenderText_Solid(font, lines[i], white);

            // Empêcher SEGFAULT
            if (!s)
            {

                continue;
            }

            SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);

            if (!t)
            {

                SDL_FreeSurface(s);
                continue;
            }

            SDL_Rect r = { screenW/2 - s->w/2, 60 + i*40, s->w, s->h };
            SDL_RenderCopy(renderer, t, NULL, &r);

            SDL_FreeSurface(s);
            SDL_DestroyTexture(t);
        }

        SDL_RenderPresent(renderer);
    }
}
