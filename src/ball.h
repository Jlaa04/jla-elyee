#ifndef BALL_H
#define BALL_H

#include <SDL.h>
#include "player.h"   // <-- IMPORTANT : ajoute ceci !!!

typedef struct {
    float x, y;       // Position
    float vx, vy;     // Vitesse
    int r;            // Rayon
} Ball;

// Balle
void initBall(Ball *b);
void updateBall(Ball *b, float dt, int SCREEN_W, int SCREEN_H, int FLOOR_Y);

// Collisions
void handleBallPlayerCollision(Ball *b, Player *p, int isShooting);
void handleBallCrossbarCollision(Ball *b, int crossbarX, int crossbarY, int crossbarW, int crossbarThickness);

// Rendu
void drawBall(Ball *b, SDL_Renderer *renderer);
void handleBallCrossbarCollision(Ball *b, int x, int y, int width, int height);

#endif
