#include "menu.h"

int menuScreen(SDL_Renderer *renderer, TTF_Font *font, int screenW, int screenH)
{
    SDL_Event e;
    int choice = 0;  // 0 = jouer, 1 = instructions, 2 = quitter

    const char* options[] = { "JOUER", "INSTRUCTIONS", "QUITTER" };

    while (1)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) return 2;

            if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.scancode)
                {
                    case SDL_SCANCODE_UP:
                        if (choice > 0) choice--;
                        break;
                    case SDL_SCANCODE_DOWN:
                        if (choice < 2) choice++;
                        break;
                    case SDL_SCANCODE_RETURN:
                        return choice;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        SDL_Color white = {255,255,255,255};
        SDL_Color yellow = {255,255,0,255};

        for (int i = 0; i < 3; i++)
        {
            SDL_Color c = (i == choice) ? yellow : white;
            SDL_Surface *s = TTF_RenderText_Solid(font, options[i], c);
            SDL_Texture *t = SDL_CreateTextureFromSurface(renderer, s);

            SDL_Rect r = { screenW/2 - s->w/2, 250 + i*70, s->w, s->h };
            SDL_RenderCopy(renderer, t, NULL, &r);

            SDL_FreeSurface(s);
            SDL_DestroyTexture(t);
        }

        SDL_RenderPresent(renderer);
    }
}

