#include <SDL.h>
#include <SDL_ttf.h>
#include "states.h"

extern SDL_Renderer *renderer;
extern TTF_Font *font;
extern int scoreLeft;
extern int scoreRight;

int gameOverScreen(int screenW, int screenH)
{
    SDL_Event e;

    while (1)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) return STATE_MENU;

            if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.scancode == SDL_SCANCODE_R)
                    return STATE_GAME; // rejouer
                if (e.key.keysym.scancode == SDL_SCANCODE_M)
                    return STATE_MENU; // menu
                if (e.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                    return -1; // quitter
            }
        }

        SDL_SetRenderDrawColor(renderer, 40, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_Color white = {255,255,255,255};

        const char *title = "FIN DU MATCH";

        SDL_Surface* s = TTF_RenderText_Solid(font, title, white);
        SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
        SDL_Rect r = { screenW/2 - s->w/2, 120, s->w, s->h };
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s);
        SDL_DestroyTexture(t);

        char result[64];
        if (scoreLeft > scoreRight)
            sprintf(result, "Le joueur 1 gagne !");
        else if (scoreRight > scoreLeft)
            sprintf(result, "Le joueur 2 gagne !");
        else
            sprintf(result, "Match nul !");

        s = TTF_RenderText_Solid(font, result, white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = screenW/2 - s->w/2;
        r.y = 260;
        r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s);
        SDL_DestroyTexture(t);

        s = TTF_RenderText_Solid(font, "[R] rejouer   [M] menu   [ESC] quitter", white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = screenW/2 - s->w/2;
        r.y = 460;
        r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);

        SDL_FreeSurface(s);
        SDL_DestroyTexture(t);

        SDL_RenderPresent(renderer);
    }
}
