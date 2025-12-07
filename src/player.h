#ifndef PLAYER_H
#define PLAYER_H

#include <SDL.h>

typedef struct {
    float x, y;
    float vx, vy;
    float r;
    int onGround;
    int isPlayer1;
} Player;

void initPlayer(Player *p, float startX, int isPlayer1);
void updatePlayer(Player *p, float dt, int SCREEN_W, int SCREEN_H, int FLOOR_Y);
void drawPlayer(Player *p, SDL_Renderer *renderer);
void handlePlayersCollision(Player *p1, Player *p2);

#endif
