#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <math.h>

#include "game.h"
#include "player.h"
#include "ball.h"
#include "states.h"
#include "menu.h"
#include "timer.h"
#include "instructions.h"

// External prototype
int gameOverScreen(int screenW, int screenH);

// Global variables
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
TTF_Font *font = NULL;

int SCREEN_W = 1280;
int SCREEN_H = 720;
int FLOOR_Y = 680;

Player p1, p2;
Ball ball;

int scoreLeft = 0;
int scoreRight = 0;

GameState state = STATE_MENU;
Timer matchTimer;

// Goal freeze (after respawn)
int goalFreeze = 0;
Uint64 goalTime = 0;

// Goal hold (before respawn)
int goalHold = 0;
Uint64 goalHoldTime = 0;

int goalW = 90;
int goalH = 200;
int crossbarThickness = 8;

// -----------------------------------------
// DRAW TEXT
// -----------------------------------------
void drawText(const char* text, int x, int y, SDL_Color color)
{
    SDL_Surface* surf = TTF_RenderText_Solid(font, text, color);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);

    SDL_Rect r = { x, y, surf->w, surf->h };
    SDL_RenderCopy(renderer, tex, NULL, &r);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

// -----------------------------------------
// RESET POSITIONS
// -----------------------------------------
void resetPositions()
{
    initPlayer(&p1, SCREEN_W / 4, 1);
    p1.y = FLOOR_Y - p1.r;

    initPlayer(&p2, SCREEN_W * 3 / 4, 0);
    p2.y = FLOOR_Y - p2.r;

    initBall(&ball);
    ball.x = SCREEN_W / 2;
    ball.y = SCREEN_H / 2;
}

// -----------------------------------------
// INIT GAME
// -----------------------------------------
void initGame()
{
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    window = SDL_CreateWindow(
        "HeadBall SDL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_FULLSCREEN_DESKTOP
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_GetRendererOutputSize(renderer, &SCREEN_W, &SCREEN_H);

    // Sol plus haut
    FLOOR_Y = SCREEN_H - 150;

    font = TTF_OpenFont("fonts/OpenSans-Regular.ttf", 48);

    initTimer(&matchTimer);
    resetPositions();
}

// -----------------------------------------
// GAME LOOP
// -----------------------------------------
void gameLoop()
{
    SDL_Event e;
    Uint64 last = SDL_GetPerformanceCounter();

    while (1)
    {
        // =============== MENU ===============
        if (state == STATE_MENU)
        {
            int choice = menuScreen(renderer, font, SCREEN_W, SCREEN_H);

            if (choice == 0) {
                resetPositions();
                resetTimer(&matchTimer);
                scoreLeft = scoreRight = 0;
                state = STATE_GAME;
            }
            else if (choice == 1) {
                state = STATE_INSTRUCTIONS;
            }
            else return;
        }

        // =============== INSTRUCTIONS ===============
        if (state == STATE_INSTRUCTIONS)
        {
            state = instructionsScreen(SCREEN_W, SCREEN_H);
            continue;
        }

        // =============== GAME OVER ===============
        if (state == STATE_GAMEOVER)
        {
            int result = gameOverScreen(SCREEN_W, SCREEN_H);

            if (result == STATE_GAME)
            {
                resetPositions();
                resetTimer(&matchTimer);
                scoreLeft = scoreRight = 0;
            }

            if (result == STATE_MENU)
                state = STATE_MENU;

            else if (result != STATE_GAME)
                return;

            continue;
        }

        // =============== GAME ===============
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = (now - last) / (float)SDL_GetPerformanceFrequency();
        last = now;

        // Bloquer le temps durant goalHold (0.7s) et goalFreeze (2s)
        if (!goalHold && !goalFreeze)
        {
            updateTimer(&matchTimer);
        }

        float gameTime = matchTimer.matchTime;

        if (gameTime >= 150.f)
        {
            state = STATE_GAMEOVER;
            continue;
        }

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) return;

            if (e.type == SDL_KEYDOWN &&
                e.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
            {
                state = STATE_MENU;
            }
        }

        const Uint8 *k = SDL_GetKeyboardState(NULL);


        // --------------------------------------
        // PHASE 1 : GOAL HOLD (0.7 sec but animé)
        // --------------------------------------
        if (goalHold)
        {
            float holdTime = (now - goalHoldTime) / (float)SDL_GetPerformanceFrequency();

            // Pendant hold :
            // ✔ Les joueurs bougent normalement
            // ✔ La balle rebondit normalement
            // ✔ Pas de nouveau but possible
            // Donc aucun freeze ici, juste empêcher un nouveau but.

            if (holdTime >= 2.0f)
            {
                // FIN DE L’ANIMATION → passage au vrai freeze + reset
                goalHold = 0;

                resetPositions();

                goalFreeze = 1;
                goalTime = now;
            }
        }


        // --------------------------------------
        // PHASE 2 : FREEZE (after respawn)
        // --------------------------------------
        if (goalFreeze)
        {
            float freezeTime = (now - goalTime) / (float)SDL_GetPerformanceFrequency();

            if (freezeTime < 2.f)
            {
                p1.vx = p2.vx = 0;
                p1.vy = p2.vy = 0;
                ball.vx = ball.vy = 0;
                goto RENDER_ONLY;
            }
            else goalFreeze = 0;
        }

        // --------------------------------------
        // INPUT : PLAYER 2
        // --------------------------------------
        p2.vx = 0;
        if (k[SDL_SCANCODE_LEFT])  p2.vx = -380;
        if (k[SDL_SCANCODE_RIGHT]) p2.vx = 380;
        if (k[SDL_SCANCODE_UP] && p2.onGround) p2.vy = -600;
        int shootP2 = k[SDL_SCANCODE_P];

        // --------------------------------------
        // INPUT : PLAYER 1
        // --------------------------------------
        p1.vx = 0;
        if (k[SDL_SCANCODE_A]) p1.vx = -380;
        if (k[SDL_SCANCODE_D]) p1.vx = 380;
        if (k[SDL_SCANCODE_W] && p1.onGround) p1.vy = -600;
        int shootP1 = k[SDL_SCANCODE_SPACE];

        // --------------------------------------
        // PHYSICS
        // --------------------------------------
        updatePlayer(&p1, dt, SCREEN_W, SCREEN_H, FLOOR_Y);
        updatePlayer(&p2, dt, SCREEN_W, SCREEN_H, FLOOR_Y);
        handlePlayersCollision(&p1, &p2);

        updateBall(&ball, dt, SCREEN_W, SCREEN_H, FLOOR_Y);

        handleBallPlayerCollision(&ball, &p1, shootP1);
        handleBallPlayerCollision(&ball, &p2, shootP2);

        // --------------------------------------
        // CROSSBAR COLLISIONS
        // --------------------------------------
        int cageBottom = FLOOR_Y - goalH;
        int cbY = cageBottom - crossbarThickness;

        handleBallCrossbarCollision(&ball, 0, cbY, goalW, crossbarThickness);
        handleBallCrossbarCollision(&ball, SCREEN_W - goalW, cbY, goalW, crossbarThickness);

        // --------------------------------------
        // GOAL DETECTION (TRIGGER HOLD)
        // --------------------------------------
        if (!goalFreeze && !goalHold)
        {
            int cageTop = FLOOR_Y - goalH;
            int cageBottomLimit = FLOOR_Y;

            int insideY =
                (ball.y + ball.r > cageTop) &&
                (ball.y - ball.r < cageBottomLimit);

            // LEFT GOAL
            if (insideY && (ball.x + ball.r < goalW))
            {
                scoreRight++;
                goalHold = 1;
                goalHoldTime = now;
            }

            // RIGHT GOAL
            if (insideY && (ball.x - ball.r > SCREEN_W - goalW))
            {
                scoreLeft++;
                goalHold = 1;
                goalHoldTime = now;
            }
        }

        // --------------------------------------
        // RENDER
        // --------------------------------------
RENDER_ONLY:

        SDL_SetRenderDrawColor(renderer, 120, 200, 255, 255);
        SDL_RenderClear(renderer);

        // Ground
        SDL_SetRenderDrawColor(renderer, 50,180,50,255);
        SDL_Rect ground = {0, FLOOR_Y, SCREEN_W, SCREEN_H - FLOOR_Y};
        SDL_RenderFillRect(renderer, &ground);

        // Goals
        SDL_SetRenderDrawColor(renderer, 255,255,255,255);

        SDL_Rect leftGoal  = {0, FLOOR_Y-goalH, goalW, goalH};
        SDL_Rect rightGoal = {SCREEN_W-goalW, FLOOR_Y-goalH, goalW, goalH};
        SDL_RenderDrawRect(renderer, &leftGoal);
        SDL_RenderDrawRect(renderer, &rightGoal);

        // Crossbars
        SDL_Rect leftBar  = {0, cbY, goalW, crossbarThickness};
        SDL_Rect rightBar = {SCREEN_W-goalW, cbY, goalW, crossbarThickness};
        SDL_RenderFillRect(renderer, &leftBar);
        SDL_RenderFillRect(renderer, &rightBar);

        // Score
        SDL_Color white = {255,255,255,255};
        char buf[32];

        sprintf(buf, "%d", scoreLeft);
        drawText(buf, SCREEN_W/2 - 100, 20, white);

        sprintf(buf, "%d", scoreRight);
        drawText(buf, SCREEN_W/2 + 60, 20, white);

        sprintf(buf, "%02d:%02d", (int)(gameTime/60), (int)gameTime % 60);
        drawText(buf, SCREEN_W/2 - 40, 80, white);

        drawPlayer(&p1, renderer);
        drawPlayer(&p2, renderer);
        drawBall(&ball, renderer);

        if (goalFreeze || goalHold)
        {
            SDL_Color yellow = {255,255,0,255};
            drawText("GOAL !", SCREEN_W/2 - 100, SCREEN_H/2 - 50, yellow);
        }

        SDL_RenderPresent(renderer);
    }
}

// -----------------------------------------
// DESTROY GAME
// -----------------------------------------
void destroyGame()
{
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();
}
