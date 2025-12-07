#include "player.h"
#include <SDL.h>
#include <math.h>


void initPlayer(Player *p, float startX, int isPlayer1) {
    p->x = startX;
    p->y = 450;
    p->vx = 0;
    p->vy = 0;
    p->r = 40;
    p->onGround = 1;
    p->isPlayer1 = isPlayer1;   // J1 = 1, J2 = 0
}

void updatePlayer(Player *p, float dt, int SCREEN_W, int SCREEN_H, int FLOOR_Y)
{
    // Gravité
    if (!p->onGround)
        p->vy += 1500 * dt;

    // MAJ position
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Sol
    if (p->y + p->r >= FLOOR_Y) {
        p->y = FLOOR_Y - p->r;
        p->vy = 0;
        p->onGround = 1;
    } else {
        p->onGround = 0;
    }

    // Limites écran
    if (p->x - p->r < 0) p->x = p->r;
    if (p->x + p->r > SCREEN_W) p->x = SCREEN_W - p->r;
}

void drawPlayer(Player *p, SDL_Renderer *renderer)
{
    // Couleur selon joueur
    if (p->isPlayer1)
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);   // ROUGE
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);   // BLEU

    // Dessin du cercle
    for (int w = -p->r; w <= p->r; w++) {
        for (int h = -p->r; h <= p->r; h++) {
            if (w*w + h*h <= p->r*p->r)
                SDL_RenderDrawPoint(renderer, p->x + w, p->y + h);
        }
    }
}
void handlePlayersCollision(Player *p1, Player *p2)
{
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;

    float dist = sqrtf(dx*dx + dy*dy);
    float minDist = p1->r + p2->r;

    if (dist < minDist)
    {
        if (dist < 0.001f)
            dist = 0.001f;

        // Normal
        float nx = dx / dist;
        float ny = dy / dist;

        // Anti-collage
        float overlap = (minDist - dist);

        p1->x -= nx * overlap * 0.5f;
        p1->y -= ny * overlap * 0.5f;

        p2->x += nx * overlap * 0.5f;
        p2->y += ny * overlap * 0.5f;

        // Vitesse relative
        float rvx = p2->vx - p1->vx;
        float rvy = p2->vy - p1->vy;

        float normalVel = rvx * nx + rvy * ny;

        // rebond léger
        float impulse = -(normalVel) * 0.6f;

        p1->vx -= impulse * nx;
        p1->vy -= impulse * ny;

        p2->vx += impulse * nx;
        p2->vy += impulse * ny;
    }
}

